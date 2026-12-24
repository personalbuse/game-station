"""Loopback ACK, Python adapter → host SSE and send → host SSE timings."""
import argparse
import asyncio
import contextlib
import hashlib
import http.client
import json
import math
import os
import platform
import queue
import select
import shutil
import subprocess
import sys
import tempfile
import threading
import time
from pathlib import Path
from urllib.parse import urlsplit

import websockets

HERE = Path(__file__).resolve().parent
WARMUP, ROUNDS, HZ = 30, 600, 60
clock = time.monotonic_ns


def connection(address):
    url = urlsplit(address)
    assert url.hostname == "127.0.0.1"
    return http.client.HTTPConnection(url.hostname, url.port, timeout=10)


def request(address, path="/api/host", method="GET"):
    with contextlib.closing(connection(address)) as conn:
        conn.request(method, path, headers={"Origin": address})
        res = conn.getresponse()
        if not 200 <= res.status < 300:
            raise RuntimeError(f"{method} {path}: {res.status}")
        return json.loads(res.read() or b"null")


@contextlib.contextmanager
def start(cmd, root, env):
    with subprocess.Popen(cmd, env=env, cwd=root, stdout=subprocess.PIPE, text=True) as proc:
        try:
            if not select.select([proc.stdout], [], [], 10)[0]:
                raise TimeoutError("server startup")
            parts = proc.stdout.readline().strip().split()
            if not parts:
                raise RuntimeError(f"Server exited during startup: {cmd[0]}")
            address = parts[-1]
            assert address.startswith("http://127.0.0.1:")
            yield proc, address
        finally:
            if proc.poll() is None:
                proc.terminate()
                try:
                    proc.wait(timeout=5)
                except subprocess.TimeoutExpired:
                    proc.kill()


def read_sse(address, events):
    with contextlib.closing(connection(address)) as conn:
        conn.request("GET", "/api/inputs")
        res = conn.getresponse()
        assert res.status == 200
        for line in res:
            received = clock()
            if not line.startswith(b"data:"):
                continue
            state = json.loads(line[5:])
            if not state["running"]:
                return
            events.put((received, state["controls"]))


async def input_event(peer, seq, pressed):
    ws, rev = peer
    payload = json.dumps(dict(type="input", rev=rev, id=seq, controls=["A"] if pressed else []))
    start_ns = clock()
    await ws.send(payload)
    response = await asyncio.wait_for(ws.recv(), timeout=3)
    elapsed = clock() - start_ns
    assert json.loads(response) == {"type": "ack", "id": seq}
    return start_ns, elapsed


async def run_rounds(station, address, host):
    events = queue.Queue()
    rows = [[] for _ in range(4)]
    async with contextlib.AsyncExitStack() as stack:
        peers = []
        for index, code in enumerate(host["codes"]):
            ws = await stack.enter_async_context(websockets.connect(
                "ws" + address[4:] + "/ws", origin=address))
            await ws.send(json.dumps({"code": code}))
            state = json.loads(await ws.recv())
            assert state["slot"] == index + 1
            peers.append((ws, state["rev"]))
        reader = threading.Thread(target=read_sse, args=(station, events), daemon=True)
        reader.start()
        assert events.get(timeout=3)[1] == [[], [], [], []]
        started = clock()
        for seq in range(WARMUP + ROUNDS):
            pressed = seq % 2 == 0
            if seq == WARMUP:
                measured_start = clock()
            acks = await asyncio.gather(*(input_event(peer, seq, pressed) for peer in peers))
            # watch can combine different players' changes. Do not send a
            # second transition from any player until all four have arrived.
            arrivals = {}
            while len(arrivals) < 4:
                received, controls = events.get(timeout=3)
                for i, held in enumerate(controls):
                    if held == (["A"] if pressed else []):
                        arrivals.setdefault(i, received)
            for i, (sent, ack) in enumerate(acks):
                rows[i].append((sent, ack, arrivals[i]))
            await asyncio.sleep(max(0, (seq + 1) / HZ - (clock() - started) / 1e9))
    return rows, reader, round((clock() - measured_start) / 1e9, 3)


def percentile(ns):
    ordered = sorted(ns)
    return {f"p{q}": round(ordered[math.ceil(len(ns) * q / 100) - 1] / 1e6, 4)
            for q in (50, 95, 99)}


def summarize(rows, timestamps, host):
    by_key = {slot["keys"]["A"]: [] for slot in host["slots"]}
    for emitted, changes in timestamps:
        [(key, down)] = changes
        assert down == (len(by_key[key]) % 2 == 0)
        by_key[key].append(emitted)
    per_seat = {}
    pooled = []
    for seat, (records, starts) in enumerate(zip(rows, by_key.values(), strict=True), 1):
        samples = []
        for (sent, ack, arrival), emitted in zip(records, starts, strict=True):
            assert sent <= emitted <= arrival
            samples.append((ack, arrival - emitted, arrival - sent))
        samples = samples[WARMUP:]
        assert len(samples) == ROUNDS
        per_seat[f"J{seat}"] = samples
        pooled.extend(samples)
    names = ["controller_ack_rtt", "adapter_emit_to_host_sse", "phone_send_to_host_sse"]
    return {key: {metric: percentile(values) for metric, values in zip(names, zip(*samples))}
            for key, samples in dict(per_seat, pooled=pooled).items()}


def main(station_dir, root, ui):
    controller = Path(os.environ.get("CONTROLLER_DIR", station_dir.parent / "controller")).resolve()
    launcher = station_dir / "bin/game-station"
    proxy = root / "instrumented"
    proxy.mkdir()
    for name in ("dist", "game.py", ".venv"):
        (proxy / name).symlink_to(controller / name)
    (proxy / "server.py").symlink_to(HERE / "probe.py")
    shutil.copytree(station_dir / "assets", root / "assets", ignore=shutil.ignore_patterns("covers"))
    env = dict(os.environ, STATION_PORT="0", PHONE_PORT="0", MANDOS_IP="127.0.0.1",
               CONTROLLER_DIR=str(proxy), PROBE_CONTROLLER=str(controller))
    cmd = [controller / ".venv/bin/python", "-IBu", HERE / "probe.py"]
    result = {}
    with start(cmd, root, env) as (other, independent):
        previous = request(independent)
        original_profile = (root / "independent.json").read_bytes()
        with start([launcher], root, env) as (_, station):
            address = request(station, "/api/phones", "POST")["address"]
            host = request(address)
            assert address != independent
            rows, reader, result["measured_seconds"] = asyncio.run(run_rounds(station, address, host))
            request(station, "/api/phones", "DELETE")
            reader.join(3)
            assert not reader.is_alive()
            assert request(station, "/api/phones")["running"] is False
            times = json.loads((root / "config/timestamps.json").read_text())
            result["milliseconds"] = summarize(rows, times, host)
            print(json.dumps(result["milliseconds"]["pooled"]), file=sys.stderr)
            if ui:
                address = request(station, "/api/phones", "POST")["address"]
                result["ui"] = json.loads(subprocess.check_output(
                    ["node", HERE / "ui.cjs", address], timeout=45, cwd=root))
                saved = request(address)["slots"][0]["layout"]
                assert "A" in saved
                request(station, "/api/phones", "DELETE")
                address = request(station, "/api/phones", "POST")["address"]
                assert request(address)["slots"][0]["layout"] == saved
                result["ui"]["layout_after_controller_restart"] = True
                request(station, "/api/phones", "DELETE")
        assert other.poll() is None
        assert previous == request(independent)
        assert original_profile == (root / "independent.json").read_bytes()
        result["independent_controller_alive_host_and_profile_unchanged"] = True
    return dict(platform=platform.platform(), python=platform.python_version(),
                websockets=websockets.__version__, launcher_sha256=hashlib.sha256(launcher.read_bytes()).hexdigest(),
                clients=4, target_hz_per_client=HZ, warmup_per_client=WARMUP,
                samples_per_client=ROUNDS, total_samples=4 * ROUNDS, **result)


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Enable assertions for this benchmark")
    parser = argparse.ArgumentParser()
    parser.add_argument("--station", type=Path, default=HERE.parents[2])
    parser.add_argument("--ui", action="store_true")
    opts = parser.parse_args()
    with tempfile.TemporaryDirectory() as tmp:
        print(json.dumps(main(opts.station.resolve(), Path(tmp), opts.ui), indent=2))
