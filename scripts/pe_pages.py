"""Prints a CRC-32 per section and per 4 KiB page of a PE program, by virtual address.

Two copies of a game (two CRC-32 of the same program) are compared without sharing them: each owner
runs this on their copy, then the two listings are diffed. The pages that differ give the addresses
where the copies differ; a hook's patch sites and fixed reads outside them are the same in both.

    python scripts/pe_pages.py sdaemon.exe > 8DB683D1.txt
    python scripts/pe_pages.py --diff 8467C744.txt 8DB683D1.txt
"""
import struct
import sys
import zlib

PAGE = 0x1000


def listing(path):
    data = open(path, "rb").read()
    lines = ["file %08X %d bytes" % (zlib.crc32(data), len(data))]
    pe = struct.unpack_from("<I", data, 0x3C)[0]
    if data[pe:pe + 4] != b"PE\0\0":
        raise SystemExit("%s: not a PE file" % path)
    sections, opt_size = struct.unpack_from("<HH", data, pe + 6)[0], struct.unpack_from("<H", data, pe + 20)[0]
    stamp = struct.unpack_from("<I", data, pe + 8)[0]
    image_base = struct.unpack_from("<I", data, pe + 24 + 28)[0]
    lines.append("stamp %08X base %08X" % (stamp, image_base))
    lines.append("headers %08X" % zlib.crc32(data[:0x400]))
    table = pe + 24 + opt_size
    for i in range(sections):
        name, vsize, va, raw_size, raw = struct.unpack_from("<8sIIII", data, table + 40 * i)
        name = name.rstrip(b"\0").decode("latin-1")
        body = data[raw:raw + raw_size]
        lines.append("section %-8s va %08X vsize %08X raw %08X crc %08X" % (name, image_base + va, vsize, raw_size, zlib.crc32(body)))
        for off in range(0, raw_size, PAGE):
            lines.append("page %08X %s %08X" % (image_base + va + off, name, zlib.crc32(body[off:off + PAGE])))
    return lines


def diff(a, b):
    pages_a = dict(l.split()[1:4:2] for l in open(a) if l.startswith("page "))
    pages_b = dict(l.split()[1:4:2] for l in open(b) if l.startswith("page "))
    for line_a, line_b in zip(open(a), open(b)):
        if not line_a.startswith("page ") and line_a != line_b:
            print("- " + line_a.rstrip() + "\n+ " + line_b.rstrip())
    differ = sorted(va for va in set(pages_a) | set(pages_b) if pages_a.get(va) != pages_b.get(va))
    print("%d of %d pages differ" % (len(differ), len(pages_a)))
    for va in differ:
        print("page %s: %s / %s" % (va, pages_a.get(va, "-"), pages_b.get(va, "-")))


if __name__ == "__main__":
    if len(sys.argv) == 4 and sys.argv[1] == "--diff":
        diff(sys.argv[2], sys.argv[3])
    elif len(sys.argv) == 2:
        print("\n".join(listing(sys.argv[1])))
    else:
        raise SystemExit(__doc__)
