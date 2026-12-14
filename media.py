"""Fetch and verify the two screening files used by the website and Mirador."""

import argparse
from hashlib import sha256
from pathlib import Path
import sys
import tempfile
from urllib.request import Request, urlopen

BASE = "https://github.com/krishnerkar/coco-land-of-the-dead/releases/download/v1.0.0/"
ROOT = Path(__file__).resolve().parent / "web"
FILES = {
    "film.mp4": (
        "El_hilo_de_oro_HD.mp4",
        "5feec99d3fcdc11421a5853d1d2cb83d4d32254c80daa85ee365899a7daa1e06",
    ),
    "first-light.mp4": (
        "First_light_HD.mp4",
        "43d66ffe705f943b19406cada9eaa1c173bb666ba62c9e75ffdab9d56dfa260f",
    ),
}


def digest(path):
    result = sha256()
    with path.open("rb") as source:
        for chunk in iter(lambda: source.read(1024 * 1024), b""):
            result.update(chunk)
    return result.hexdigest()


def ensure(path, name, expected, check):
    if not path.exists():
        if check:
            raise FileNotFoundError(f"Missing {path.name}. Run python3 media.py first.")
        print(f"Fetching {name}", flush=True)
        request = Request(BASE + name, headers={"User-Agent": "El-hilo-de-oro/1.0"})
        with tempfile.TemporaryDirectory(dir=path.parent) as temp:
            part = Path(temp) / name
            with urlopen(request, timeout=90) as source, part.open("xb") as target:
                for chunk in iter(lambda: source.read(1024 * 1024), b""):
                    target.write(chunk)
            if digest(part) != expected:
                raise ValueError(f"Download failed the SHA-256 check for {name}.")
            if path.exists():
                raise FileExistsError(path)
            part.rename(path)
    if digest(path) != expected:
        raise ValueError(f"Unexpected contents in {path}. Move it aside to fetch a fresh copy.")
    print(f"Checked {path.name}")


def serve(port):
    try:
        from aiohttp import web
    except ImportError:
        sys.exit("For the local server, install aiohttp with python3 -m pip install aiohttp")

    async def get(request):
        path = (ROOT / request.match_info["name"]).resolve()
        if path.is_dir():
            if not request.path.endswith("/"):
                raise web.HTTPPermanentRedirect(location=request.path + "/")
            path = (path / "index.html").resolve()
        if not path.is_relative_to(ROOT) or not path.is_file():
            raise web.HTTPNotFound()
        # FileResponse supports the byte ranges needed to scrub the film.
        return web.FileResponse(path)

    app = web.Application()
    app.router.add_get("/{name:.*}", get)
    web.run_app(app, host="127.0.0.1", port=port)


if __name__ == "__main__":
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument("--check", action="store_true", help="Only check local copies")
    cli.add_argument("--serve", action="store_true", help="Run the local site after verification")
    cli.add_argument("--port", type=int, default=8000)
    args = cli.parse_args()
    for local, (remote, expected) in FILES.items():
        ensure(ROOT / "media" / local, remote, expected, args.check)
    if args.serve:
        serve(args.port)
