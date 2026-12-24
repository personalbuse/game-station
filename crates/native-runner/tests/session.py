"""Actual loopback HTTP + WS regressions with free libdragon ROMs.

Run with controller/.venv/bin/python (websockets installed), from any cwd.
The script creates a private station root and uses an ephemeral TCP port.
No user game data or running station is modified.
"""
import asyncio
import json
import os
import pathlib
import shutil
import signal
import struct
import subprocess
import tempfile
import time
import urllib.error
import urllib.request

import websockets

ROOT = pathlib.Path(__file__).resolve().parents[3]
HTTP = urllib.request.build_opener(urllib.request.ProxyHandler({}))


def request(base, path, data=None, method=None):
    body = json.dumps(data).encode() if data is not None else b"" if method == "POST" else None
    req = urllib.request.Request(base + path, body, method=method,
                                 headers={"Origin": base, "Content-Type": "application/json"})
    try:
        with HTTP.open(req, timeout=40) as response:
            raw = response.read()
            return json.loads(raw) if raw else None
    except urllib.error.HTTPError as error:
        raise AssertionError((path, error.code, error.read().decode(errors="replace"))) from error


async def read_until(socket, condition, seconds=10):
    async with asyncio.timeout(seconds):
        while True:
            value = await socket.recv()
            if condition(value):
                return value


class StreamReader:
    def __init__(self, queue):
        self.queue = queue

    async def recv(self):
        item = await self.queue.get()
        if isinstance(item, BaseException):
            raise item
        return item


async def validate_media(socket, require_audio=False):
    jpeg = await read_until(socket, lambda v: isinstance(v, bytes) and v[0] == 1)
    _, sequence, width, height = struct.unpack_from("<BIHH", jpeg)
    assert sequence >= 0 and width > 0 and height > 0
    assert jpeg[9:11] == b"\xff\xd8" and jpeg[-2:] == b"\xff\xd9"
    if require_audio:
        pcm = await read_until(socket, lambda v: isinstance(v, bytes) and v[0] == 2)
        _, _, rate = struct.unpack_from("<BII", pcm)
        assert 4000 <= rate <= 192000 and len(pcm) > 9 and (len(pcm) - 9) % 4 == 0
    return width, height


async def wait_status(base, condition, seconds=12):
    async with asyncio.timeout(seconds):
        while True:
            status = await asyncio.to_thread(request, base, "/api/session")
            if condition(status):
                return status
            await asyncio.sleep(0.05)


def children(pid):
    # Query the owned station process's threads. Tokio may spawn a process on any.
    found = set()
    for task in pathlib.Path(f"/proc/{pid}/task").glob("*/children"):
        try:
            found.update(int(x) for x in task.read_text().split())
        except FileNotFoundError:
            pass
    return found


def runner_children(pid):
    found = set()
    for child in children(pid):
        try:
            cmd = pathlib.Path(f"/proc/{child}/cmdline").read_bytes().split(b"\0")
            if cmd and b"native-runner" in cmd[0]:
                found.add(child)
        except FileNotFoundError:
            pass
    return found


async def main(base, station, data_root):
    games = await asyncio.to_thread(request, base, "/api/games")
    ids = {game["name"]: game["id"] for game in games}

    async def start(name, ports=None):
        args = {"game_id": ids[name], "core": "gopher64"}
        if ports is not None:
            args["ports"] = ports
        s = await asyncio.to_thread(request, base, "/api/session/start", args)
        assert s["active"] and s["game_id"] == ids[name]
        print("start", name, s["backend"], flush=True)
        return s

    # Start Controller before opening the media socket so its Python startup
    # does not leave the viewer unread long enough to trip the send timeout.
    phones = await asyncio.to_thread(request, base, "/api/phones", method="POST")
    address = phones["address"]
    codes = (await asyncio.to_thread(request, address, "/api/host"))["codes"]
    async with websockets.connect(base.replace("http", "ws", 1) + "/api/stream",
                                  origin=base, max_size=9 * 1024 * 1024) as socket:
        # Drain media continuously even while the test runs HTTP or phone calls,
        # like a real viewer, so intentional viewer send timeouts do not close it.
        queue = asyncio.Queue()
        async def pump():
            try:
                while True:
                    await queue.put(await socket.recv())
            except BaseException as error:
                await queue.put(error)
        pump_task = asyncio.create_task(pump())
        media = StreamReader(queue)
        first = await start("timers")
        assert await validate_media(media)
        paused = await asyncio.to_thread(request, base, "/api/session/pause", {"paused": True})
        assert paused["active"] and paused["paused"]
        saved = await asyncio.to_thread(request, base, "/api/session/save", method="POST")
        assert saved["active"] and saved["paused"]
        assert (data_root / "saves" / f"{ids['timers']}.battery").is_file()
        await asyncio.to_thread(request, base, "/api/session/state/1", {"action": "save"})
        await asyncio.to_thread(request, base, "/api/session/state/1", {"action": "load"})
        assert (data_root / "saves" / f"{ids['timers']}.state1").is_file()

        # Starting a second game while the first one is paused must reap the
        # first process and persist its battery automatically.
        previous = runner_children(station.pid)
        await start("mixertest")
        assert previous.isdisjoint(runner_children(station.pid))
        width, height = await validate_media(media, require_audio=True)
        print("video+audio", width, height, flush=True)

        # Send four authenticated phone inputs while browser input words are zero.
        ports = [{"source": f"phone{i}", "strength": 80, "deadzone": 5} for i in range(4)]
        await asyncio.to_thread(request, base, "/api/session/mapping", {"ports": ports})
        await socket.send(bytes(16))
        peers = []
        revisions=[]
        try:
            for index in range(4):
                peer = await websockets.connect("ws" + address[4:] + "/ws", origin=address)
                peers.append(peer)
                await peer.send(json.dumps({"code": codes[index]}))
                info = json.loads(await peer.recv())
                revisions.append(info["rev"])
                await peer.send(json.dumps({"type":"input", "controls":["A", "up", "right"], "rev":info["rev"], "id":101}))
                assert json.loads(await peer.recv()) == {"type":"ack", "id":101}
            expected = 128 | (70 << 16) | (70 << 24)
            await wait_status(base, lambda s: s.get("input_words") == [expected] * 4)
            async def words_received(expected_words):
                return await read_until(media,lambda v:isinstance(v,str) and json.loads(v).get("input_words")==expected_words)
            await words_received([expected]*4)
            samples=int(os.environ.get("GS_INPUT_SAMPLES","0"))
            ack_times=[]
            forwarded_times=[]
            async def phone_batch(control,sequence):
                began=time.perf_counter()
                async def press(index,peer):
                    await peer.send(json.dumps({"type":"input","controls":[control],"rev":revisions[index],"id":sequence}))
                    assert json.loads(await peer.recv())=={"type":"ack","id":sequence}
                    return (time.perf_counter()-began)*1000
                ack=await asyncio.gather(*(press(index,peer) for index,peer in enumerate(peers)))
                word=((80 if control=="right" else -80)&255)<<16
                await words_received([word]*4)
                return ack,(time.perf_counter()-began)*1000
            for i in range(samples):
                ack,forwarded=await phone_batch("right" if i%2==0 else "left",200+i)
                ack_times.extend(ack)
                forwarded_times.append(forwarded)
            if samples:
                def p95(values):return sorted(values)[int(.95*(len(values)-1))]
                print(f"Phone ACK {len(ack_times)} samples: p95 {p95(ack_times):.2f} ms; four-input forwarding p95 {p95(forwarded_times):.2f} ms",flush=True)
                for index,peer in enumerate(peers):
                    await peer.send(json.dumps({"type":"input","controls":["A","up","right"],"rev":revisions[index],"id":900}))
                    assert json.loads(await peer.recv())=={"type":"ack","id":900}
                await words_received([expected]*4)
            ports[0]["source"]="keyboard"
            await asyncio.to_thread(request,base,"/api/session/mapping",{"ports":ports})
            await socket.send(struct.pack("<4I",128,0,0,0))
            await words_received([128,expected,expected,expected])
            await socket.send(bytes(16))
            await words_received([0,expected,expected,expected])
            ports[0]["source"]="phone0"
            await asyncio.to_thread(request,base,"/api/session/mapping",{"ports":ports})
            await words_received([expected]*4)
            print("mixed keyboard and three phones",flush=True)
            await peers[0].close()
            await wait_status(base, lambda s: s.get("input_words") == [0, expected, expected, expected])
            print("four direct phone inputs and release", flush=True)
        finally:
            for peer in peers:
                await peer.close()

        # Kill the runner only, never Controller. Recovery does not depend on
        # a browser-side reset or native renderer process remaining healthy.
        for pid in children(station.pid):
            cmd = pathlib.Path(f"/proc/{pid}/cmdline").read_bytes().split(b"\0")
            if b"native-runner" in cmd[0]:
                os.kill(pid, signal.SIGKILL)
                break
        else:
            raise AssertionError("owned runner not found")
        failed = await wait_status(base, lambda s: not s["active"] and s["error"])
        print("fault recovered", failed["error"], flush=True)
        await start("helloworld")
        await validate_media(media)
        stopped = await asyncio.to_thread(request, base, "/api/session/stop", method="POST")
        assert not stopped["active"]
        assert (await asyncio.to_thread(request, base, "/api/phones"))["running"]
        print("close and restart PASS", flush=True)


with tempfile.TemporaryDirectory(prefix="gs-session-test-") as folder:
    root = pathlib.Path(folder)
    (root / "assets").mkdir()
    (root / "assets/frontend_bg.wasm").touch()
    (root / "bin").mkdir()
    (root / "ROMS/N64").mkdir(parents=True)
    examples = ROOT / "research/tools/libdragon/examples"
    for name in ("timers", "mixertest", "helloworld"):
        nested = examples / name / f"{name}.z64"
        flat = examples / f"{name}.z64"
        source = nested if nested.is_file() else flat
        shutil.copy(source, root / f"ROMS/N64/{name}.z64")
    runner = pathlib.Path(os.environ.get("GS_TEST_RUNNER", ROOT / "bin/native-runner"))
    shutil.copy(runner, root / "bin/native-runner")
    env = dict(os.environ, STATION_HOST="127.0.0.1", STATION_PORT="0", PHONE_PORT="0",
               MANDOS_IP="127.0.0.1", CONTROLLER_DIR=str(ROOT.parent / "controller"))
    station = subprocess.Popen([ROOT / "bin/game-station"], cwd=root, env=env,
                               stdout=subprocess.PIPE, text=True)
    try:
        line = station.stdout.readline().strip()
        assert line.startswith("Game-Station  http://"), line
        asyncio.run(main(line.split()[-1], station, root))
    finally:
        station.terminate()
        try:
            station.wait(timeout=12)
        except subprocess.TimeoutExpired:
            station.kill()
            station.wait()
