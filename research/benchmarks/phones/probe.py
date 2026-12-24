"""Test-only Controller entry points. Neither mode writes to Controller."""
import asyncio
import importlib.util
import json
import os
import socket
import sys
import time
from pathlib import Path

controller = Path(os.environ["PROBE_CONTROLLER"])
sys.path.insert(0, str(controller))
spec = importlib.util.spec_from_file_location("original_controller", controller / "server.py")
original = importlib.util.module_from_spec(spec)
spec.loader.exec_module(original)


def create_app(path, keyboard_factory):
    # Imported by the real adapter through a temporary server.py symlink.
    class Timestamped:
        def __init__(self):
            self.inner = keyboard_factory()
            self.samples = []

        def emit(self, events):
            self.samples.append((time.monotonic_ns(), events))
            self.inner.emit(events)

        def close(self):
            self.inner.close()
            (path.parent / "timestamps.json").write_text(json.dumps(self.samples))

    return original.create_app(path, keyboard_factory=Timestamped)


async def independent():
    # An unrelated Controller instance with isolated configuration and no uinput.
    import uvicorn
    from game import Store

    class Sink:
        def emit(self, events):
            pass

        def close(self):
            pass

    path = Path("independent.json")
    Store(path).change(lambda data: data.update(count=3))
    app = original.create_app(path, keyboard_factory=Sink)
    with socket.create_server(("127.0.0.1", 0)) as sock:
        server = uvicorn.Server(uvicorn.Config(app, access_log=False, proxy_headers=False,
                                               log_level="warning"))
        task = asyncio.create_task(server.serve(sockets=[sock]))
        while not server.started and not task.done():
            await asyncio.sleep(0.01)
        if server.started:
            print("http://127.0.0.1:" + str(sock.getsockname()[1]), flush=True)
        await task


if __name__ == "__main__":
    asyncio.run(independent())
