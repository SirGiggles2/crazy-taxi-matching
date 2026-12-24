#!/usr/bin/env python3
"""How many basic blocks does Sega's code show?   python3 tools/shcmatch/blocks.py ct1|ct2 [function ...]   (repo root)

SHC stops optimising across blocks in a function with more than 256 blocks of its own (docs/findings/shc-webs.md, "The size limit").
This counts the blocks of Sega's code from its branches, which is only a guide: `&&` and `||` add blocks here and none in the compiler, early
returns and folded tests the other way round. For your own C, webs.py --raw is the exact answer: above the limit it prints no block table.
Without names: every row of functions.txt with more than 200 blocks. Prints counts only.
`table` marks a computed jump: the cases behind it are not followed, the true count is higher.
"""
import os, sys

REPO = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
LIMIT = 256


def signed(v, bits):
    return v - (1 << bits) if v >> (bits - 1) else v


def count(words):
    """(blocks, a computed jump was met): follows the branches from the first word, so literal pools are not read as code."""
    n, todo, seen, starts, table = len(words), [0], set(), {0}, False
    while todo:
        i = todo.pop()
        while 0 <= i < n and i not in seen:
            seen.add(i)
            w = words[i]
            top, slot = w >> 8, None
            if top in (0x89, 0x8B, 0x8D, 0x8F):                         # bt, bf, bt/s, bf/s
                to, after = i + 2 + signed(w & 0xFF, 8), i + (2 if top & 4 else 1)
                slot = i + 1 if top & 4 else None
            elif w >> 12 == 0xA:                                        # bra
                to, after, slot = i + 2 + signed(w & 0xFFF, 12), None, i + 1
            elif w == 0x000B or w & 0xF0FF in (0x0023, 0x402B):         # rts, braf, jmp
                table |= w != 0x000B
                to, after, slot = None, None, i + 1
            else:
                i += 1
                continue
            if slot is not None and slot < n:
                seen.add(slot)
            for t in (to, after):
                if t is not None and 0 <= t < n:
                    starts.add(t)
                    todo.append(t)
            break
    return len(starts), table


def functions(game):
    """[(name, words)] for every F row of functions.txt."""
    root = os.path.join(REPO, game + '-us')
    base = int(open(os.path.join(root, 'BASE')).read(), 16)
    rom = open(os.path.join(root, '1ST_READ.BIN'), 'rb').read()
    for l in map(str.split, open(os.path.join(root, 'functions.txt'))):
        if len(l) > 3 and l[0] == 'F':
            a = int(l[1], 16) - base
            yield l[3], [int.from_bytes(rom[i:i + 2], 'little') for i in range(a, a + int(l[2]), 2)]


def main():
    if len(sys.argv) < 2 or sys.argv[1] not in ('ct1', 'ct2'):
        sys.exit(__doc__)
    want = sys.argv[2:]
    for name, words in functions(sys.argv[1]):
        n, table = count(words)
        if name in want or not want and n > 200:
            print('%-32s %4d blocks  %s%s' % (name, n, 'more than 256' if n > LIMIT else 'below 256', '  table' if table else ''))


if __name__ == '__main__':
    main()
