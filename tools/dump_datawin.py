#!/usr/bin/env python3
"""Print the structure of a GameMaker data.win file (no game content is printed).

Usage: python dump_datawin.py path/to/data.win
"""
import struct
import sys


def main(path):
    with open(path, "rb") as f:
        total = f.seek(0, 2)
        f.seek(0)
        magic = f.read(4)
        print(f"file size: {total} bytes")
        print(f"magic: {magic!r}")
        if magic != b"FORM":
            print("Not a GameMaker FORM file.")
            return
        form_size = struct.unpack("<I", f.read(4))[0]
        print(f"FORM size: {form_size} bytes")
        pos = 8
        end = min(8 + form_size, total)
        print("chunks:")
        while pos + 8 <= end:
            f.seek(pos)
            tag = f.read(4)
            size = struct.unpack("<I", f.read(4))[0]
            print(f"  {tag.decode('ascii', 'replace')}  {size} bytes  at {pos}")
            if tag == b"GEN8":
                body = f.read(min(size, 64))
                print(f"  GEN8 first bytes (hex): {body[:32].hex()}")
            pos += 8 + size


if __name__ == "__main__":
    if len(sys.argv) != 2:
        print(__doc__)
        sys.exit(1)
    main(sys.argv[1])
