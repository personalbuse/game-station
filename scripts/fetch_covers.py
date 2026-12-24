#!/usr/bin/env python3
"""Download box art for the local Game-Station catalog from Libretro Thumbnails.

Only images are downloaded; ROMs are never fetched. Files are stored under
assets/covers/<sha256>.png and are intentionally ignored by Git.
"""
import argparse
import concurrent.futures
import hashlib
import json
import os
import sys
import tempfile
import time
import urllib.error
import urllib.parse
import urllib.request
from pathlib import Path

THUMBNAILS = {
    "N64": "Nintendo - Nintendo 64",
    "NES": "Nintendo - Nintendo Entertainment System",
    "SNES": "Nintendo - Super Nintendo Entertainment System",
    "GB": "Nintendo - Game Boy",
    "GBC": "Nintendo - Game Boy Color",
    "GBA": "Nintendo - Game Boy Advance",
    "Genesis": "Sega - Mega Drive - Genesis",
    "Master System": "Sega - Master System - Mark III",
    "Game Gear": "Sega - Game Gear",
    "PC Engine": "NEC - PC Engine - TurboGrafx-16",
    "Neo Geo Pocket": "SNK - Neo Geo Pocket",
    "Neo Geo Pocket Color": "SNK - Neo Geo Pocket Color",
    "WonderSwan": "Bandai - WonderSwan",
    "WonderSwan Color": "Bandai - WonderSwan Color",
    "PS1": "Sony - PlayStation",
}
REPO_BASE = "https://raw.githubusercontent.com/libretro-thumbnails/{repo}/master/{kind}/{name}"
# Libretro Thumbnails uses underscores in repository names, and URL-encoded
# folder names for some systems.
def repo_name(folder: str) -> str:
    return folder.replace(" ", "_").replace("-", "_-_").replace("___", "_-_")


def candidate_repos(folder: str) -> list[str]:
    candidates = []
    for value in [
        folder.replace(" ", "_"),
        folder.replace(" ", "_").replace(" - ", "_-_"),
        folder.replace(" - ", "_-_").replace(" ", "_"),
    ]:
        if value not in candidates:
            candidates.append(value)
    return candidates


def url_for(folder: str, kind: str, filename: str) -> list[str]:
    encoded = urllib.parse.quote(filename, safe="")
    return [
        f"https://raw.githubusercontent.com/libretro-thumbnails/{repo}/master/{kind}/{encoded}"
        for repo in candidate_repos(folder)
    ]


def atomic_write(path: Path, data: bytes) -> None:
    fd, tmp = tempfile.mkstemp(prefix=".cover-", dir=str(path.parent))
    try:
        with os.fdopen(fd, "wb") as handle:
            handle.write(data)
            handle.flush()
            os.fsync(handle.fileno())
        os.chmod(tmp, 0o644)
        os.replace(tmp, path)
    finally:
        try:
            os.unlink(tmp)
        except FileNotFoundError:
            pass


REGION_TAGS = {
    "(J)": "(Japan)",
    "(U)": "(USA)",
    "(E)": "(Europe)",
    "(UE)": "(USA, Europe)",
    "(JU)": "(Japan, USA)",
    "(JE)": "(Japan, Europe)",
}


def stem_variants(stem: str) -> list[str]:
    """Libretro/No-Intro names differ from GoodTools tags such as (J) or [!]."""
    import re

    variants = []

    def add(value: str) -> None:
        value = value.strip()
        if value and value not in variants:
            variants.append(value)

    add(stem)
    cleaned = re.sub(r"\s*\[[^\]]*\]", "", stem).strip()
    add(cleaned)
    for source in (stem, cleaned):
        translated = source
        for tag, name in REGION_TAGS.items():
            translated = translated.replace(tag, name)
        add(translated)
        # No-Intro often drops "(Rev 1)" and similar revision suffixes.
        add(re.sub(r"\s*\((?:Rev|Version|v)[^)]*\)", "", translated).strip())
    return variants


def fetch(system: str, stem: str) -> bytes | None:
    folder = THUMBNAILS.get(system)
    if not folder:
        return None
    variants = stem_variants(stem)
    for kind in ("Named_Boxarts", "Named_Snaps"):
        for candidate in variants:
            for url in url_for(folder, kind, candidate + ".png"):
                request = urllib.request.Request(
                    url, headers={"User-Agent": "Game-Station/1.0 (local LAN)"}
                )
                try:
                    with urllib.request.urlopen(request, timeout=20) as response:
                        data = response.read(8 * 1024 * 1024 + 1)
                    if len(data) <= 8 * 1024 * 1024 and data.startswith(b"\x89PNG\r\n\x1a\n"):
                        return data
                except urllib.error.HTTPError as error:
                    if error.code == 404:
                        continue
                except (urllib.error.URLError, TimeoutError, OSError):
                    continue
    return None


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--root", default=".")
    parser.add_argument("--only", default="", help="comma separated SHA-256 ids")
    parser.add_argument("--force", action="store_true")
    args = parser.parse_args()
    root = Path(args.root).resolve()
    covers = root / "assets" / "covers"
    covers.mkdir(parents=True, exist_ok=True)
    index_path = root / "config" / "library-index.json"
    try:
        index = json.loads(index_path.read_text())
    except (OSError, json.JSONDecodeError):
        print("No hay índice de biblioteca; ejecuta primero el escaneo.")
        return 0
    only = {v.strip() for v in args.only.split(",") if v.strip()}
    jobs = []
    for path_str, entry in index.items():
        game_id = entry.get("id", "")
        if len(game_id) != 64:
            continue
        if only and game_id not in only:
            continue
        path = Path(path_str)
        # PS1 packages live in ROMS/PS1/<package>/<file>, one level deeper
        # than cartridge systems; resolve the system folder from the path
        # relative to ROMS when possible.
        try:
            relative = path.resolve().relative_to((root / "ROMS").resolve())
            system = relative.parts[0] if relative.parts else ""
        except (OSError, ValueError):
            system = path.parent.name
        if system not in THUMBNAILS:
            continue
        existing = list(covers.glob(f"{game_id}.*"))
        if existing and not args.force:
            continue
        jobs.append((game_id, system, path.stem))
    seen = set()
    unique_jobs = []
    for job in jobs:
        if job[0] not in seen:
            seen.add(job[0])
            unique_jobs.append(job)
    if not unique_jobs:
        print("COVERS 0 0")
        return 0
    downloaded = 0
    failed = []
    def work(job):
        game_id, system, stem = job
        data = fetch(system, stem)
        if data is None:
            return job, False
        atomic_write(covers / f"{game_id}.png", data)
        return job, True
    with concurrent.futures.ThreadPoolExecutor(max_workers=4) as pool:
        for job, ok in pool.map(work, unique_jobs):
            if ok:
                downloaded += 1
            else:
                failed.append(f"{job[1]}/{job[2]}")
    print(f"COVERS {downloaded} {len(failed)}")
    if failed:
        print("Sin coincidencia: " + ", ".join(failed[:30]))
    return 0


if __name__ == "__main__":
    sys.exit(main())
