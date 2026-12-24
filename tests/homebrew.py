"""Use the station HTTP API against actual locally compiled libdragon ROMs."""
import hashlib,json,os,subprocess,tempfile,urllib.request
from pathlib import Path
root=Path(__file__).resolve().parents[1]
examples=Path(os.environ.get("LIBDRAGON",root/"research/tools/libdragon"))/"examples"
with tempfile.TemporaryDirectory() as tmp:
    path=Path(tmp)
    (path/"assets").mkdir()
    (path/"assets/frontend_bg.wasm").touch()
    (path/"bin").mkdir()
    (path/"bin/native-runner").symlink_to(root/"bin/native-runner")
    server=subprocess.Popen([root/"bin/game-station"],env=dict(os.environ,STATION_PORT="0",STATION_HOST="127.0.0.1"),cwd=tmp,stdout=subprocess.PIPE,text=True)
    try:
        base=server.stdout.readline().split()[-1]
        def request(route,data=None,method=None):
            req=urllib.request.Request(base+"/api/"+route,data,{"Origin":base},method=method)
            with urllib.request.urlopen(req,timeout=10) as response:return response.read()
        for name in ["helloworld","joypadtest","rdpqdemo","timers","mixertest"]:
            nested = examples / name / f"{name}.z64"
            flat = examples / f"{name}.z64"
            rom = (nested if nested.is_file() else flat).read_bytes()
            digest=hashlib.sha256(rom).hexdigest()
            game=json.loads(request("import/"+name+".z64",rom))["game"]
            assert game["id"]==digest
            assert request("rom/"+digest)==rom
            request(f"save/{digest}/state",b"test state","PUT")
            (path/"ROMS/N64"/(name+".z64")).rename(path/"ROMS/N64"/(name+"-moved.z64"))
            request("games")
            assert request(f"save/{digest}/state")==b"test state"
            print(name,len(rom),game["region"],digest)
    finally:
        server.terminate()
        server.wait(timeout=10)
