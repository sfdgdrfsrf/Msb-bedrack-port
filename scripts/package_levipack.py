#!/usr/bin/env python3
"""Create a minimal LeviLauncher native-mod package using only Python stdlib."""
import argparse
import json
import struct
import zipfile
import zlib
from pathlib import Path

def png_icon():
    # Small 64x64 opaque purple icon with a white pixel-art M.
    w = h = 64
    rows = []
    for y in range(h):
        row = bytearray([0])
        for x in range(w):
            purple = (40, 28, 78, 255)
            white = (245, 242, 255, 255)
            on = (x in range(13, 20) or x in range(44, 51) or
                  (y in range(13, 22) and x in range(20, 27)) or
                  (y in range(13, 22) and x in range(37, 44)) or
                  (y in range(22, 30) and x in range(27, 37)) or
                  (y in range(30, 51) and x in range(27, 37)))
            row.extend(white if on else purple)
        rows.append(bytes(row))
    def chunk(kind, data):
        return struct.pack(">I", len(data)) + kind + data + struct.pack(">I", zlib.crc32(kind + data) & 0xffffffff)
    raw = b"".join(rows)
    return (b"\x89PNG\r\n\x1a\n" +
            chunk(b"IHDR", struct.pack(">2I5B", w, h, 8, 6, 0, 0, 0)) +
            chunk(b"IDAT", zlib.compress(raw, 9)) + chunk(b"IEND", b""))

def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--library", required=True, type=Path)
    parser.add_argument("--output", required=True, type=Path)
    args = parser.parse_args()
    if not args.library.is_file():
        raise SystemExit(f"Missing native library: {args.library}")
    manifest = {
        "type": "preload-native",
        "name": "MSB Bedrock",
        "author": "MSB Bedrock contributors",
        "description": "Sandboxed Luau scripting runtime for Minecraft Bedrock on LeviLauncher.",
        "version": "0.1.0",
        "entry": "libMSBBedrock.so",
        "icon": "icon.png",
        "overwrite_files": ["icon.png"],
        "overwrite_folders": []
    }
    args.output.parent.mkdir(parents=True, exist_ok=True)
    with zipfile.ZipFile(args.output, "w", zipfile.ZIP_DEFLATED, compresslevel=9) as z:
        z.writestr("manifest.json", json.dumps(manifest, indent=2) + "\n")
        z.write(args.library, "libMSBBedrock.so")
        z.writestr("icon.png", png_icon())
    with zipfile.ZipFile(args.output) as z:
        names = set(z.namelist())
        assert names == {"manifest.json", "libMSBBedrock.so", "icon.png"}, names
        assert json.loads(z.read("manifest.json")) == manifest
    print(f"Created {args.output}")

if __name__ == "__main__":
    main()
