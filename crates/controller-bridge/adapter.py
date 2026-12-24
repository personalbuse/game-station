"""Run an isolated Controller instance. stdout is a private NDJSON pipe."""
import asyncio
import base64
import http.client
import json
import os
import secrets
import socket
import sys
from copy import deepcopy
from pathlib import Path

import uvicorn
from starlette.datastructures import Headers
from starlette.responses import HTMLResponse, JSONResponse, Response

# Controller versions can print startup or diagnostic messages. Keep the
# private NDJSON stream separate from all application logging.
protocol = sys.stdout
sys.stdout = sys.stderr
root, config, port, phone_menu = sys.argv[1:]
sys.path.insert(0, root)
from game import Store, profile
from server import create_app

# Game profiles shared by every phone. Inputs keeps using Controller's unique
# default keys; profiles only change the phone layout, labels and visible
# controls while Game-Station translates the button names for each console.
N64_LABELS = {"X": "C↓", "Y": "C↑", "Select": "C←", "R2": "C→", "L2": "Z"}
HIDDEN = ["X", "Y", "L1", "L2", "R1", "R2"]
PROFILES = {
    "Game-Station": {"hidden": [], "labels": {}},
    "NES": {"hidden": HIDDEN, "labels": {}},
    "SNES": {"hidden": ["L2", "R2"], "labels": {}},
    "GB/GBC": {"hidden": HIDDEN, "labels": {}},
    "GBA": {"hidden": ["X", "Y", "L2", "R2"], "labels": {}},
    "PS1": {"hidden": [], "labels": {}},
    "N64": {"hidden": [], "labels": N64_LABELS},
    "N64 Pokémon Stadium": {"hidden": [], "labels": N64_LABELS},
}
PROFILE_NAMES = list(PROFILES)
DEFAULT_LAYOUTS = {
    "N64 Pokémon Stadium": {
        "pad": [18, 64, 50],
        "A": [90, 70, 17],
        "B": [74, 84, 17],
        "Y": [78, 36, 15],
        "X": [78, 57, 15],
        "Select": [65, 46.5, 15],
        "R2": [91, 46.5, 15],
        "L1": [10, 13, 16],
        "L2": [24, 23, 16],
        "R1": [90, 13, 16],
        "Start": [50, 86, 13],
    },
}


class Phones:
    def __init__(self, path):
        # Inputs merges equal keys across players. Keep Controller's unique
        # default key per button and preserve the phone-edited layouts of each
        # game profile.
        store = Store(path)
        base = profile()
        self.buttons = {}
        for i, slot in enumerate(base):
            for control, key in slot["keys"].items():
                if key in self.buttons:
                    raise ValueError("Controller requires distinct keys for every seat")
                self.buttons[key] = (i, control)
        old = store.data.get("profiles", {})
        old_active = store.data.get("active")
        profiles = {}
        for name in PROFILE_NAMES:
            slots = deepcopy(base)
            existing = old.get(name)
            if not isinstance(existing, list) or len(existing) != len(slots):
                existing = None
            for i, slot in enumerate(slots):
                layout = {}
                if existing and isinstance(existing[i], dict):
                    candidate = existing[i].get("layout")
                    if isinstance(candidate, dict):
                        layout = deepcopy(candidate)
                elif name in DEFAULT_LAYOUTS:
                    layout = deepcopy(DEFAULT_LAYOUTS[name])
                slot["layout"] = layout
            profiles[name] = slots
        self.active = old_active if old_active in profiles else "Game-Station"
        self.auto_profile = self.active
        store.change(lambda d: d.update(
            active=self.active, count=4, output="keyboard", profiles=profiles))
        self.held = [set() for _ in base]
        self.connected = [False] * 4
        self.ready = False
        self.codes = []
        self.home_request = 0
        self.escape_request = 0
        page = (Path(root) / "dist/index.html").read_text(encoding="utf-8")
        self.page = page.replace("</body>", '<script type="module" src="/game-station/menu.js"></script></body>')
        self.app = create_app(path, keyboard_factory=lambda: self)

    def publish(self, **extra):
        if self.ready:
            print(json.dumps(dict(connected=self.connected, home_request=self.home_request,
                                  escape_request=self.escape_request,
                                  controls=list(map(sorted, self.held)), **extra)), file=protocol, flush=True)

    def emit(self, events):
        for key, down in events:
            i, button = self.buttons[key]
            if down:
                self.held[i].add(button)
            else:
                self.held[i].discard(button)
        self.publish()

    def close(self):
        self.ready = False

    def slot_for(self, headers):
        code = headers.get("x-controller-code", "")
        if not code.isascii() or not self.codes:
            return None
        for i, expected in enumerate(self.codes):
            if expected and self.connected[i] and secrets.compare_digest(code, expected):
                return i
        return None

    @staticmethod
    def same_origin(headers):
        return headers.get("origin") == "http://" + headers.get("host", "")

    async def host_command(self, payload):
        """Invoke Controller's local host endpoint without exposing it to LAN."""
        body = json.dumps(payload).encode()
        host = f"127.0.0.1:{os.getenv('PORT', '8080')}"
        scope = {
            "type": "http", "asgi": {"version": "3.0"}, "http_version": "1.1",
            "method": "POST", "scheme": "http", "path": "/api/host", "raw_path": b"/api/host",
            "query_string": b"", "root_path": "",
            "headers": [
                (b"host", host.encode()), (b"origin", f"http://{host}".encode()),
                (b"content-type", b"application/json"),
                (b"content-length", str(len(body)).encode()),
            ],
            "client": ("127.0.0.1", 0), "server": ("127.0.0.1", int(os.getenv("PORT", "8080"))),
        }
        delivered = False
        status = 0

        async def receive():
            nonlocal delivered
            if not delivered:
                delivered = True
                return {"type": "http.request", "body": body, "more_body": False}
            return {"type": "http.disconnect"}

        async def send(message):
            nonlocal status
            if message["type"] == "http.response.start":
                status = message["status"]

        await self.app(scope, receive, send)
        return status == 200

    async def switch_profile(self, name, automatic=False):
        if name not in PROFILES:
            return False
        if automatic:
            self.auto_profile = name
        if name == self.active:
            return True
        if not await self.host_command({"action": "profile", "value": name}):
            return False
        self.active = name
        return True

    def profiles_payload(self, host):
        return {
            "active": self.active,
            "auto": self.auto_profile,
            "manual": self.active != self.auto_profile,
            "host": host,
            "profiles": [{"id": name, "name": name} for name in PROFILE_NAMES],
            "views": PROFILES,
        }

    async def read_body(self, receive):
        chunks = []
        while True:
            message = await receive()
            if message["type"] != "http.request":
                break
            chunks.append(message.get("body", b""))
            if not message.get("more_body", False):
                break
        return b"".join(chunks)

    async def __call__(self, scope, receive, send):
        if scope["type"] == "http":
            path, method = scope["path"], scope["method"]
            headers = Headers(scope=scope)
            if method == "GET" and path in ("/play", "/"):
                return await HTMLResponse(self.page, headers={"Cache-Control": "no-cache"})(scope, receive, send)
            if method == "GET" and path == "/game-station/menu.js":
                return await Response(phone_menu, media_type="text/javascript")(scope, receive, send)
            if path in ("/game-station/home", "/game-station/escape") and method in ("GET", "POST"):
                allowed = self.slot_for(headers) == 0
                if method == "POST":
                    allowed = allowed and self.same_origin(headers)
                    if allowed:
                        if path.endswith("/home"):
                            self.home_request += 1
                        else:
                            self.escape_request += 1
                        self.publish()
                return await Response(status_code=204 if allowed else 403,
                                      headers={"Cache-Control": "no-store"})(scope, receive, send)
            if path == "/game-station/profiles" and method == "GET":
                slot = self.slot_for(headers)
                if slot is None:
                    return await Response(status_code=403, headers={"Cache-Control": "no-store"})(scope, receive, send)
                return await JSONResponse(self.profiles_payload(slot == 0),
                                          headers={"Cache-Control": "no-store"})(scope, receive, send)
            if path == "/game-station/profile" and method == "POST":
                allowed = self.slot_for(headers) == 0 and self.same_origin(headers)
                if not allowed:
                    return await Response(status_code=403, headers={"Cache-Control": "no-store"})(scope, receive, send)
                try:
                    body = json.loads(await self.read_body(receive))
                    name = body.get("profile")
                except (ValueError, AttributeError):
                    name = None
                if not isinstance(name, str) or not await self.switch_profile(name):
                    return await JSONResponse({"error": "Perfil no disponible"}, status_code=400,
                                              headers={"Cache-Control": "no-store"})(scope, receive, send)
                return await JSONResponse(self.profiles_payload(True),
                                          headers={"Cache-Control": "no-store"})(scope, receive, send)
        if scope["type"] == "http" and scope["method"] == "POST":
            # Do not allow the keyboard mapping to change underneath Inputs.
            return await Response(status_code=405)(scope, receive, send)
        if scope["type"] != "websocket":
            return await self.app(scope, receive, send)
        slot = None

        async def observe(message):
            nonlocal slot
            # Only an authenticated connection receives an initial state.
            if message["type"] == "websocket.send":
                try:
                    state = json.loads(message["text"])
                except (TypeError, ValueError):
                    state = None
                if isinstance(state, dict):
                    if slot is None and "slot" in state:
                        slot = state["slot"] - 1
                        self.connected[slot] = True
                        self.publish()
                    if isinstance(state.get("profile"), str) and state["profile"] in PROFILES:
                        self.active = state["profile"]
            await send(message)

        try:
            await self.app(scope, receive, observe)
        finally:
            if slot is not None:
                self.connected[slot] = False
                self.held[slot].clear()
                self.publish()


def invitations(bound_port):
    def get(path):
        conn = http.client.HTTPConnection("127.0.0.1", bound_port, timeout=3)
        try:
            conn.request("GET", path)
            response = conn.getresponse()
            if response.status != 200:
                raise RuntimeError(f"Controller returned {response.status} for {path}")
            return response.read()
        finally:
            conn.close()

    host = json.loads(get("/api/host"))
    qr = ["data:image/svg+xml;base64," + base64.b64encode(get(f"/api/qr/{i}")).decode()
          for i in range(1, 5)]
    return dict(address=host["address"], qr=qr), host["codes"]


async def main():
    if not (Path(root) / "dist/index.html").is_file():
        raise FileNotFoundError("Controller dist/index.html")
    bind = "127.0.0.1" if os.getenv("MANDOS_IP") == "127.0.0.1" else "0.0.0.0"
    with socket.create_server((bind, int(port))) as listener:
        os.environ["PORT"] = str(listener.getsockname()[1])
        phones = Phones(Path(config) / "controller.json")
        server = uvicorn.Server(uvicorn.Config(
            phones, interface="asgi3", access_log=False, log_level="warning",
            ws_max_size=4096, proxy_headers=False, timeout_graceful_shutdown=1))

        def shutdown():
            loop.remove_reader(sys.stdin)
            server.should_exit = True

        def commands():
            line = sys.stdin.readline()
            if line == "":
                shutdown()
                return
            try:
                command = json.loads(line)
            except (TypeError, ValueError):
                return
            profile = command.get("profile") if isinstance(command, dict) else None
            if isinstance(profile, str):
                asyncio.create_task(phones.switch_profile(profile, automatic=True))

        loop = asyncio.get_running_loop()
        loop.add_reader(sys.stdin, commands)
        task = asyncio.create_task(server.serve(sockets=[listener]))
        try:
            while not server.started and not task.done():
                await asyncio.sleep(0.01)
            if server.started and not server.should_exit:
                info, phones.codes = await asyncio.to_thread(invitations, listener.getsockname()[1])
                phones.ready = True
                phones.publish(running=True, **info)
            await task
        finally:
            shutdown()
            await task


try:
    asyncio.run(main())
except Exception as exc:
    print(json.dumps({"error": str(exc)}), file=protocol, flush=True)
    raise
