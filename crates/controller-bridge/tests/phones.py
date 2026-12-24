"""Four real WebSocket clients. Wait at each barrier for Rust assertions."""
import asyncio
import json
import sys
from contextlib import AsyncExitStack
from urllib.request import build_opener, ProxyHandler

import websockets

address = sys.argv[1]
with build_opener(ProxyHandler({})).open(address + "/api/host", timeout=3) as host:
    codes = json.load(host)["codes"]


async def connect(stack, index):
    ws = await stack.enter_async_context(websockets.connect(
        "ws" + address[4:] + "/ws", origin=address))
    await ws.send(json.dumps(dict(code=codes[index])))
    state = json.loads(await ws.recv())
    assert state["slot"] == index + 1
    return ws, state["rev"]


async def press(ws, rev, controls):
    await ws.send(json.dumps(dict(type="input", controls=controls, rev=rev, id=101)))
    assert json.loads(await ws.recv()) == {"type": "ack", "id": 101}


async def main():
    async with AsyncExitStack() as stack:
        peers = [await connect(stack, i) for i in range(4)]
        for peer in peers:
            await press(*peer, ["A", "up", "right"])
        input()
        await peers[0][0].close()
        input()
        await press(*await connect(stack, 0), ["R2", "Select"])
        input()


asyncio.run(main())
