#!/usr/bin/env python3
"""List code between functions that has no row in functions.txt.

    python3 tools/shcmatch/holes.py ct1 [START-END]

functions.txt gives each function's code size without its pool. What lies between two rows should be pool words
that some instruction loads, or alignment. Halfwords that nothing loads and that hold an `rts` are a function
without a row. codediff.py never scores such a function, and the function behind it gets the wrong scratch
registers, so look here before any register work (CT1 0C02F65C cost two sweeps).

"end of" means that the function in front branches into it: its size is too small. "after" means a function of its own
(or one that only its neighbours reach by `bsr`). Prints address, size up to the delay slot of the last `rts`, and the row in front. Prints no game bytes.
A gap behind `mova` can hold a jump table: the words from the table's start are left out, so code behind a
table in the same gap is not found.
"""
import os
import struct
import sys

RTS = 0x000B
NOP = 0x0009


def read_rows(text):
    """[(address, size, name)] of the F rows, sorted."""
    rows = []
    for line in text.splitlines():
        f = line.split()
        if len(f) >= 4 and f[0] == "F":
            rows.append((int(f[1], 16), int(f[2]), f[3]))
    return sorted(rows)


def references(half, rows):
    """(addresses of halfwords loaded by pc-relative instructions, addresses taken by mova)."""
    used, tables = set(), set()
    for start, size, _ in rows:
        for pc in range(start, start + size, 2):
            op = half(pc)
            if op is None:
                break
            disp = op & 0xFF
            if op >> 12 == 0x9:
                used.add(pc + 4 + disp * 2)
            elif op >> 12 == 0xD:
                a = (pc & ~3) + 4 + disp * 4
                used.update((a, a + 2))
            elif op >> 8 == 0xC7:
                tables.add((pc & ~3) + 4 + disp * 4)
    return used, tables


def branches_into(half, row, address, size):
    """True when a branch of the function reaches the stretch: its size in functions.txt is too small."""
    for pc in range(row[0], row[0] + row[1], 2):
        op = half(pc) or 0
        if op >> 8 in (0x89, 0x8B, 0x8D, 0x8F):
            target = pc + 4 + 2 * ((op & 0xFF) - ((op & 0x80) << 1))
        elif op >> 12 == 0xA:
            target = pc + 4 + 2 * ((op & 0xFFF) - ((op & 0x800) << 1))
        else:
            continue
        if address <= target < address + size:
            return True
    return False


def holes(image, base, rows, limit=0x1000):
    """[(address, size, name of the row in front, that row is too short)]. Gaps above `limit` bytes are data."""
    def half(a):
        o = a - base
        return struct.unpack_from("<H", image, o)[0] if 0 <= o <= len(image) - 2 else None

    used, tables = references(half, rows)
    found = []
    for (start, size, name), (following, _, _) in zip(rows, rows[1:]):
        a = start + size
        if not 0 < following - a <= limit:
            continue
        run = []
        while a <= following:
            free = a < following and a not in used and a not in tables
            if free:
                run.append(a)
            else:
                while run and half(run[0]) in (NOP, 0):
                    run.pop(0)
                last = max((x for x in run if half(x) == RTS), default=None)
                if last is not None:
                    length = min(last + 4, run[-1] + 2) - run[0]
                    found.append((run[0], length, name, branches_into(half, (start, size), run[0], length)))
                run = []
                if a in tables:
                    break
            a += 2
    return found


def main(argv):
    if not 2 <= len(argv) <= 3 or argv[1] not in ("ct1", "ct2"):
        sys.exit(__doc__)
    folder = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", argv[1] + "-us")
    lo, hi = (int(x, 16) for x in argv[2].split("-")) if len(argv) == 3 else (0, 1 << 32)
    image = open(os.path.join(folder, "1ST_READ.BIN"), "rb").read()
    base = int(open(os.path.join(folder, "BASE")).read().split()[0], 16)
    rows = read_rows(open(os.path.join(folder, "functions.txt")).read())
    found = [h for h in holes(image, base, rows) if lo <= h[0] < hi]
    for address, size, name, tail in found:
        print("%08X %5d bytes, %s %s" % (address, size, "end of" if tail else "after", name))
    print("%d stretches of code without a row, %d bytes; %d of them are the end of the function in front"
          % (len(found), sum(h[1] for h in found), sum(h[3] for h in found)))


if __name__ == "__main__":
    main(sys.argv)
