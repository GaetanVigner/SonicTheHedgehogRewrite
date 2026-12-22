#!/usr/bin/env python3
"""Extract an Xbox 360 XDVDFS disc image (XGD2 or XGD3 game partition) into a folder.

$SystemUpdate is skipped. Usage: xiso_extract.py <image.iso> <output dir> [--list]
"""

import argparse
import pathlib
import struct

SECTOR = 2048
MAGIC = b"MICROSOFT*XBOX*MEDIA"
BASES = (0, 0xFD90000, 0x2080000)


def volume(image):
    for base in BASES:
        image.seek(base + 32 * SECTOR)
        header = image.read(32)
        if header.startswith(MAGIC):
            sector, size = struct.unpack_from("<II", header, 20)
            return base, sector, size
    raise ValueError("XDVDFS volume descriptor not found")


def entries(image, base, sector, size):
    if size == 0:
        return
    image.seek(base + sector * SECTOR)
    data = image.read(size)
    if len(data) != size:
        raise ValueError("truncated directory")
    visited = set()

    def node(offset):
        if offset in visited or offset + 14 > size:
            return
        visited.add(offset)
        left, right, child_sector, child_size, flags, name_len = struct.unpack_from("<HHIIBB", data, offset)
        if left == 0xFFFF:  # padding
            return
        if not name_len or offset + 14 + name_len > size:
            raise ValueError("invalid directory entry")
        name = data[offset + 14 : offset + 14 + name_len].decode("latin-1")
        if left:
            yield from node(left * 4)
        yield name, child_sector, child_size, flags
        if right:
            yield from node(right * 4)

    yield from node(0)


def walk(image, base, sector, size, prefix=""):
    for name, child_sector, child_size, flags in entries(image, base, sector, size):
        path = f"{prefix}{name}"
        if flags & 0x10:
            yield path + "/", child_sector, child_size, True
            yield from walk(image, base, child_sector, child_size, path + "/")
        else:
            yield path, child_sector, child_size, False


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("image", type=pathlib.Path)
    parser.add_argument("output", type=pathlib.Path)
    parser.add_argument("--list", action="store_true")
    args = parser.parse_args()
    total = 0
    with args.image.open("rb") as image:
        base, sector, size = volume(image)
        for path, file_sector, file_size, is_dir in list(walk(image, base, sector, size)):
            if path.lower().startswith("$systemupdate"):
                continue
            target = args.output / path
            if args.list:
                print(f"{path}\t{file_size}")
                continue
            if is_dir:
                target.mkdir(parents=True, exist_ok=True)
                continue
            target.parent.mkdir(parents=True, exist_ok=True)
            if target.exists() and target.stat().st_size == file_size:
                total += file_size
                continue
            image.seek(base + file_sector * SECTOR)
            with target.open("wb") as output:
                remaining = file_size
                while remaining:
                    chunk = image.read(min(remaining, 4 * 1024 * 1024))
                    if not chunk:
                        raise ValueError(f"truncated file {path}")
                    output.write(chunk)
                    remaining -= len(chunk)
            total += file_size
    print(f"{total} bytes")


if __name__ == "__main__":
    main()
