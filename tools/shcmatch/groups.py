"""Find candidate source-file groups in a US workspace. Stdlib only.

    python3 -I -B tools/shcmatch/groups.py ct1|ct2 [--pool-aware] [--output PATH]

Legacy mode writes groups-<game>.tsv in SHCWORK. It groups on raw bsr words
whose destination is a listed function entry. Keep its group IDs for saved candidates.

Pool-aware mode writes groups-pool-<game>.tsv. It checks reachable direct branches,
actual PC-relative literal slots, and shared MOVA anchors. Each row's half-open range
is a boundary hypothesis, not an exact source unit. The observed pool ranges cover
only bytes read as scalar literals, not unreferenced literals, padding, or tables.
Shared MOVA anchors join their users but do not add bytes to the range.
"""
import argparse
from bisect import bisect_left
from collections import defaultdict
import os
from pathlib import Path
import runpy
import struct


DIRECT = {'bra', 'bsr', 'bt', 'bf', 'bt/s', 'bf/s'}
DELAYED = {'bra', 'bsr', 'bt/s', 'bf/s', 'jsr', 'jmp', 'rts', 'rte', 'braf', 'bsrf'}


def function_table(path):
    # Keep the first name for each entry address, in the same order as legacy groups.
    functions = {}
    for line in path.read_text().splitlines():
        fields = line.split()
        if len(fields) >= 4 and fields[0] == 'F':
            address = int(fields[1], 16)
            functions.setdefault(address, (address, int(fields[2]), fields[3]))
    return sorted(functions.values())


def source_files(resdir):
    result = next(iter(sorted(resdir.glob('*.fn.tsv'))), None)
    if result is None:
        return {}
    file_of = {}
    for line in result.read_text().splitlines():
        source, name, _ = line.split('\t')
        file_of[name] = source
    return file_of


def group_names(functions, indices, file_of):
    names = [functions[index][2] for index in indices]
    files = sorted({file_of.get(name, '?') for name in names})
    return files, names


def legacy_groups(game, functions, exe, base, file_of, output):
    start_idx = {address: index for index, (address, _, _) in enumerate(functions)}
    parent = list(range(len(functions)))

    def find(index):
        while parent[index] != index:
            parent[index] = parent[parent[index]]
            index = parent[index]
        return index

    def union(a, b):
        ra, rb = find(a), find(b)
        if ra != rb:
            parent[max(ra, rb)] = min(ra, rb)

    n_bsr = 0
    for i, (address, size, _) in enumerate(functions):
        offset = address - base
        if offset < 0 or offset + size > len(exe):
            continue
        for k in range(size // 2):
            word = struct.unpack_from('<H', exe, offset + 2 * k)[0]
            if word >> 12 != 0xB:
                continue
            disp = word & 0xFFF
            if disp & 0x800:
                disp -= 0x1000
            target = address + 2 * k + 4 + 2 * disp
            j = start_idx.get(target)
            if j is None or j == i:
                continue
            n_bsr += 1
            for index in range(min(i, j), max(i, j) + 1):
                union(min(i, j), index)
    groups = defaultdict(list)
    for index in range(len(functions)):
        groups[find(index)].append(index)
    multi = sorted((group for group in groups.values() if len(group) > 1), key=lambda group: group[0])
    one_file = 0
    with output.open('w') as stream:
        for n, group in enumerate(multi):
            files, names = group_names(functions, group, file_of)
            one_file += len(files) == 1
            start, (last, size, _) = functions[group[0]][0], functions[group[-1]]
            stream.write('%d\t%08x\t%08x\t%d\t%s\t%s\n' % (n, start, last + size, len(group), ','.join(files), ' '.join(names)))
    in_groups = sum(map(len, multi))
    coverage = 100.0 * in_groups / len(functions) if functions else 0
    print('%s: functions %d, bsr calls to listed functions %d' % (game, len(functions), n_bsr))
    print('groups of 2+ functions: %d, covering %d functions (%.1f%% of all)' % (len(multi), in_groups, coverage))
    print('largest groups (functions): %s' % sorted(map(len, multi), reverse=True)[:8])
    print('groups whose functions already sit in one gen file: %d of %d' % (one_file, len(multi)))


def merge_ranges(ranges):
    """Merge overlapping half-open ranges, including adjacent ranges."""
    merged = []
    for start, end in sorted(ranges):
        if merged and start <= merged[-1][1]:
            previous_start, previous_end = merged[-1]
            merged[-1] = (previous_start, max(previous_end, end))
        else:
            merged.append((start, end))
    return merged


def pool_evidence(exe, base, functions, decode, reachable):
    """Collect function dependencies without interpreting literal values as addresses."""
    image_end = base + len(exe)
    starts = [address for address, _, _ in functions]
    start_idx = {address: i for i, address in enumerate(starts)}
    ends = []
    code = set()
    branches = defaultdict(set)
    slots = defaultdict(set)
    anchors = defaultdict(set)
    truncated = 0

    for i, (start, size, _) in enumerate(functions):
        next_start = starts[i + 1] if i + 1 < len(starts) else image_end
        end = min(start + max(0, size), next_start, image_end)
        ends.append(max(start, end))
        if start < base or start % 2 or start + 2 > end:
            continue
        truncated += end < start + size
        end -= (end - start) % 2  # reachable() reads complete halfwords
        words = {
            pc: decode(struct.unpack_from('<H', exe, pc - base)[0], pc)
            for pc in reachable(exe, base, start, end)
        }
        delay_slots = {pc + 2 for pc, (text, _, _, _) in words.items() if text.split()[0] in DELAYED}
        code.update(words)
        for pc, (text, pool, width, target) in words.items():
            if pc in delay_slots:
                continue  # direct branches and PC-relative loads are illegal in a delay slot
            op = text.split()[0]
            j = start_idx.get(target)
            if op in DIRECT and j is not None and j != i:
                branches[i].add((pc, op, j))
            if pool is not None and base <= pool and pool + width <= image_end:
                slots[pool].add((i, width))
            if op == 'mova' and target is not None and base <= target < image_end:
                anchors[target].add(i)

    # A conflicting address may be a bad catalogue boundary or alternate entry.
    # Keep it out of the observed data and out of the hypotheses.
    rejected = 0
    for pool, users in list(slots.items()):
        if any(pc in code for pc in range(pool, pool + max(width for _, width in users), 2)):
            del slots[pool]
            rejected += 1
    anchors = {address: users for address, users in anchors.items() if address not in code}
    return starts, ends, branches, slots, anchors, truncated, rejected


def pool_groups(game, functions, exe, base, file_of, output, decode, reachable):
    starts, ends, branches, slots, anchors, truncated, rejected = pool_evidence(
        exe, base, functions, decode, reachable,
    )
    by_function = defaultdict(set)
    intervals = []
    shared_slots = {}
    for pool, records in slots.items():
        users = {index for index, _ in records}
        if len(users) > 1:
            shared_slots[pool] = users
        for index, width in records:
            end = pool + width
            by_function[index].add((pool, end))
            # A PC-relative literal can be after other entries in the same unit.
            # Stop before any entry exactly at the end of the observed slot.
            intervals.append((index, max(index + 1, bisect_left(starts, end))))
    for i, edges in branches.items():
        intervals.extend((min(i, j), max(i, j) + 1) for _, _, j in edges)
    shared_anchors = {address: users for address, users in anchors.items() if len(users) > 1}
    intervals.extend((min(users), max(users) + 1) for users in shared_anchors.values())

    # Merge only intervals sharing at least one function. Adjacent source units stay separate.
    groups = []
    for first, stop in sorted(intervals):
        if groups and first < groups[-1][1]:
            previous_first, previous_stop = groups[-1]
            groups[-1] = (previous_first, max(previous_stop, stop))
        else:
            groups.append((first, stop))

    with output.open('w') as stream:
        stream.write('hypothesis_id\tstart\tend_exclusive\tfunctions\tgen_files\tnames\t'
                     'observed_pool_ranges\tshared_pool_slots\tdirect_branches\tshared_mova_anchors\n')
        for n, (first, stop) in enumerate(groups):
            indices = range(first, stop)
            files, names = group_names(functions, indices, file_of)
            pools = merge_ranges(slot for index in indices for slot in by_function[index])
            end = max(max(ends[first:stop]), pools[-1][1] if pools else 0)
            shared = [address for address, users in shared_slots.items() if min(users) in indices]
            edges = sorted(edge for index in indices for edge in branches[index])
            mova = [address for address, users in shared_anchors.items() if min(users) in indices]
            stream.write('\t'.join((
                str(n), f'{starts[first]:08x}', f'{end:08x}', str(len(indices)), ','.join(files), ' '.join(names),
                ','.join(f'{a:08x}-{b:08x}' for a, b in pools), ','.join(f'{address:08x}' for address in sorted(shared)),
                ','.join(f'{pc:08x}:{op}:{starts[j]:08x}' for pc, op, j in edges),
                ','.join(f'{address:08x}' for address in sorted(mova)),
            )) + '\n')
    print(f'{game}: {len(functions)} functions, {len(groups)} unit hypotheses, '
          f'{sum(map(len, branches.values()))} direct branches between entries, '
          f'{len(shared_slots)} shared literal slots, {len(shared_anchors)} shared MOVA anchors')
    print(f'capped {truncated} catalogue spans; ignored {rejected} literal slots that overlap reachable code')


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('game', choices=('ct1', 'ct2'))
    parser.add_argument('--pool-aware', action='store_true')
    parser.add_argument('--output', type=Path)
    args = parser.parse_args()
    work = Path(os.environ.get('SHCWORK', '~/shcmatch-work')).expanduser()
    workspace = work / f'ws-{args.game}'
    legacy_output = work / f'groups-{args.game}.tsv'
    output = args.output or (work / f'groups-pool-{args.game}.tsv' if args.pool_aware else legacy_output)
    if args.pool_aware and output.resolve() == legacy_output.resolve():
        parser.error('--pool-aware needs its own output path, separate from the legacy group table')
    base = int((workspace / 'BASE').read_text().strip(), 16)
    exe = (workspace / '1ST_READ.BIN').read_bytes()
    functions = function_table(workspace / 'functions.txt')
    file_of = source_files(work / f'res-{args.game}')
    if args.pool_aware:
        path = workspace / 'tools/shdis.py'
        if not path.is_file():
            path = workspace / 'tools/sim/shdis.py'
        decoder = runpy.run_path(str(path))
        pool_groups(args.game, functions, exe, base, file_of, output, decoder['decode'], decoder['reachable'])
    else:
        legacy_groups(args.game, functions, exe, base, file_of, output)
    print(f'written: {output}')


if __name__ == '__main__':
    main()
