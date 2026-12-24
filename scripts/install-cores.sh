#!/bin/sh
# Instala los núcleos libretro precompilados para Linux x86-64.
# Los hashes fijan exactamente los binarios publicados por Libretro Buildbot.
set -eu
cd "$(dirname "$0")/.."
mkdir -p bin/cores
base="${LIBRETRO_BUILDBOT:-https://buildbot.libretro.com/nightly/linux/x86_64/latest}"
python3 - "$base" <<'PY'
import hashlib, io, os, shutil, sys, urllib.request, zipfile
base = sys.argv[1]
cores = {
    "nestopia": "602ef81cf64b58a62aa610c640ac5fa0f17512c74e85278858ade5441853363d",
    "mgba": "96937faa2959e946ade42a13c3628aadbea171a87c9f36e9941eb80881c608c6",
    "bsnes": "c3903e2eb69ce8f64d32edb919cf8f5425b9e8a7a9136e663b97ffced10d66b5",
    "blastem": "bfec479e8b69e22a074e8144d3dd1df67ee6109ff72722376ffc8deaa2a5480a",
    "gearsystem": "c49dc485931ae6460ff7c598b13f76f46326dde464244c9a245b229edeaec40f",
    "mednafen_pce_fast": "3bcaf3946c82044273db8aee9ccd5293267cad4972034d6b27fe79fef370f90f",
    "mednafen_ngp": "bc943a3d5b853f9490c05a9fed35888b78fa7e9ede693c97a8b4b10daba58a2b",
    "mednafen_wswan": "a2b7f050112e5695a69487fe3f9e727bc22a09a478ea31c1240e0fb0c80527f9",
    "mednafen_psx": "028c999dcf7d6d5ac71992ce7df11f03e07c71f3335a4b80b717859776471e60",
}
for name, expected in cores.items():
    target = f"bin/cores/{name}_libretro.so"
    if os.path.isfile(target) and os.access(target, os.X_OK):
        continue
    print(f"Descargando núcleo {name}…", flush=True)
    url = f"{base}/{name}_libretro.so.zip"
    data = urllib.request.urlopen(url, timeout=120).read()
    actual = hashlib.sha256(data).hexdigest()
    if actual != expected:
        raise SystemExit(f"Hash inesperado para {name}: {actual}")
    with zipfile.ZipFile(io.BytesIO(data)) as archive:
        for member in archive.namelist():
            if member.endswith(".so"):
                out = f"bin/cores/{os.path.basename(member)}"
                with archive.open(member) as src, open(out, "wb") as dst:
                    shutil.copyfileobj(src, dst)
                os.chmod(out, 0o755)
                break
        else:
            raise SystemExit(f"El paquete {name} no contiene ninguna biblioteca .so")
PY
