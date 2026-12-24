"""Run an isolated Controller instance. stdout is a private NDJSON pipe."""
import asyncio
import base64
import http.client
import json
import os
import secrets
import socket
import sys
from pathlib import Path

import uvicorn
from starlette.datastructures import Headers
from starlette.responses import HTMLResponse, Response

# Controller versions can print startup or diagnostic messages. Keep the
# private NDJSON stream separate from all application logging.
protocol = sys.stdout
sys.stdout = sys.stderr
root, config, port, phone_menu = sys.argv[1:]
sys.path.insert(0, root)
from game import Store, profile
from server import create_app


class Phones:
    def __init__(self, path):
        # Inputs merges equal keys across players. Keep Controller's unique
        # default key per button and preserve only the phone-edited layouts.
        store = Store(path)
        slots = profile()
        self.buttons = {}
        for i, slot in enumerate(slots):
            slot["layout"] = store.slots[i]["layout"]
            for control, key in slot["keys"].items():
                if key in self.buttons:
                    raise ValueError("Controller requires distinct keys for every seat")
                self.buttons[key] = (i, control)
        store.change(lambda d: d.update(
            active="Game-Station", count=4, output="keyboard", profiles={"Game-Station": slots}))
        self.held = [set() for _ in slots]
        self.connected = [False] * 4
        self.ready = False
        self.host_code = None
        self.home_request = 0
        page = (Path(root) / "dist/index.html").read_text(encoding="utf-8")
        self.page = page.replace("</body>", '<script type="module" src="/game-station/menu.js"></script></body>')
        self.app = create_app(path, keyboard_factory=lambda: self)

    def publish(self, **extra):
        if self.ready:
            print(json.dumps(dict(connected=self.connected, home_request=self.home_request,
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

    async def __call__(self, scope, receive, send):
        if scope["type"] == "http":
            path, method = scope["path"], scope["method"]
            if method == "GET" and path in ("/play", "/"):
                return await HTMLResponse(self.page, headers={"Cache-Control": "no-cache"})(scope, receive, send)
            if method == "GET" and path == "/game-station/menu.js":
                return await Response(phone_menu, media_type="text/javascript")(scope, receive, send)
            if path == "/game-station/home" and method in ("GET", "POST"):
                headers = Headers(scope=scope)
                code = headers.get("x-controller-code", "")
                allowed = (self.host_code and self.connected[0] and code.isascii()
                           and secrets.compare_digest(code, self.host_code))
                if method == "POST":
                    allowed = allowed and headers.get("origin") == "http://" + headers.get("host", "")
                    if allowed:
                        self.home_request += 1
                        self.publish()
                return await Response(status_code=204 if allowed else 403,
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
            if slot is None and message["type"] == "websocket.send":
                state = json.loads(message["text"])
                slot = state["slot"] - 1
                self.connected[slot] = True
                self.publish()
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
    return dict(address=host["address"], qr=qr), host["codes"][0]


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

        loop = asyncio.get_running_loop()
        loop.add_reader(sys.stdin, shutdown)
        task = asyncio.create_task(server.serve(sockets=[listener]))
        try:
            while not server.started and not task.done():
                await asyncio.sleep(0.01)
            if server.started and not server.should_exit:
                info, phones.host_code = await asyncio.to_thread(invitations, listener.getsockname()[1])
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
