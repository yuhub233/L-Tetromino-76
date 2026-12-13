"""Audit the archived evidence, not the exhaustiveness of the two searches."""
from pathlib import Path
import re

from verify import require, verify

ROOT = Path(__file__).resolve().parent
DATA = ROOT / 'data'
SEARCH = ROOT / 'search'


def matrix(text):
    return [list(map(int, row.split())) for row in text.splitlines() if row.strip()]


def normalized(rows):
    labels = {}
    return tuple(tuple(labels.setdefault(x, len(labels) + 1) for x in row) for row in rows)


def check_grids():
    grid = matrix((DATA / 'grid.txt').read_text('ascii'))
    adj = verify(grid)
    listing = (DATA / 'neighbors.txt').read_text('ascii').splitlines()
    contacts = sum(map(len, adj.values())) // 2
    require(contacts == 190 and listing[1] == f'Distinct unordered contacts: {contacts}',
            'Incorrect contact total')
    expected = [[n, len(adj[n]), *sorted(adj[n])] for n in sorted(adj)]
    require(matrix('\n'.join(listing[3:])) == expected, 'Neighbour list differs from grid')
    html = (ROOT / 'index.html').read_text('utf-8')
    embedded = re.findall(r'<pre id="grid">(.*?)</pre>', html, re.S)
    require(len(embedded) == 1 and matrix(embedded[0]) == grid, 'Web grid differs from grid.txt')
    print('PASS: grid, web page and all 76 neighbour lists agree; 190 contacts.')

    text = (DATA / 'four-grids.txt').read_text('ascii').strip()
    grids = [matrix(block) for block in re.split(r'\n[ \t]*\n', text)]
    for rows in grids:
        verify(rows)
    orbit = {normalized(u) for t in (grid, grid[::-1]) for u in (t, [row[::-1] for row in t])}
    require(len(grids) == len(orbit) == 4 and orbit == {normalized(t) for t in grids},
            'Unexpected symmetry class')
    header, body = (DATA / 'classes.txt').read_text('ascii').split('\n', 1)
    require(header == 'Class 1 (4 orientations)' and matrix(body) == grid,
            'The saved class representative differs from grid.txt')
    print('PASS: four distinct valid placements, one symmetry class.')
    return orbit


def dimensions(min_area):
    return {(w, area // w) for area in range(min_area, 305, 8) for w in range(2, area + 1)
            if w * w <= area and area % w == 0}


def check_join():
    lines = (SEARCH / 'enumeration.txt').read_text('ascii').splitlines()
    require(lines[0] == 'width height stored joins legal max_sixes balanced', 'Bad log header')
    totals, table = {}, {}
    for line in lines[1:-1]:
        w, h, stored, pairs, legal, highest, balanced = map(int, line.split())
        size = w, h
        require(size not in totals and stored >= 0 and 0 <= balanced <= legal <= pairs,
                f'Invalid counts at {size}')
        require(0 <= highest <= w*h//4 and (legal or not highest), f'Invalid maximum at {size}')
        if legal:
            table[size] = legal, highest, balanced
        totals[size] = balanced
    require(set(totals) == dimensions(32) and len(totals) == 160, 'Incomplete primary log')
    require(lines[-1] == f'Boards: {len(totals)}; balanced tilings: {sum(totals.values())}',
            'Invalid primary log summary')
    require(table == {(8, 12): (1, 4, 0), (12, 22): (16, 25, 0),
                      (12, 24): (104, 33, 0), (16, 19): (20, 38, 4)},
            'Published table differs from the main enumeration')
    return totals


def replay(trace):
    # Offsets from the first free cell, in the order used by second-check/search.c.
    # This checks a single reported path, without exploring any alternatives.
    shapes = (
        ((1, 0), (2, 0), (0, 1)), ((1, 0), (2, 0), (2, 1)),
        ((0, 1), (1, 1), (2, 1)), ((-2, 1), (-1, 1), (0, 1)),
        ((0, 1), (0, 2), (1, 0)), ((0, 1), (0, 2), (1, 2)),
        ((1, 0), (1, 1), (1, 2)), ((0, 1), (0, 2), (-1, 2)),
    )
    require(re.fullmatch('[0-7]{76}', trace), 'Malformed first-solution trace')
    rows = [[0] * 16 for _ in range(19)]
    for label, digit in enumerate(trace, 1):
        x, y = next((i, j) for j, row in enumerate(rows) for i, cell in enumerate(row) if not cell)
        for dx, dy in ((0, 0), *shapes[int(digit)]):
            i, j = x + dx, y + dy
            require(0 <= i < 16 and 0 <= j < 19 and rows[j][i] == 0,
                    f'Invalid placement in second search at tile {label}')
            rows[j][i] = label
    verify(rows)
    return normalized(rows)


def check_direct(totals, orbit):
    direct, traces = {}, {}
    for n in range(3):
        path = SEARCH / 'second-check' / f'run{n}.txt'
        for line in path.read_text('ascii').splitlines():
            fields = line.split()
            if fields[0] == 'first':
                _, w, h, trace = fields
                size = int(w), int(h)
                require(size not in traces, 'Duplicate solution trace')
                traces[size] = trace
            elif fields[1] == 'START' or fields[3] == 'running':
                continue
            else:
                _, w, h, state, nodes, count, full, _ = fields
                size = int(w), int(h)
                require(state == 'DONE' and size not in direct, f'Incomplete or repeated: {size}')
                require(0 <= int(count) <= int(full) <= int(nodes), f'Invalid direct counts: {size}')
                if size == (16, 19):
                    require(int(nodes) == 6685024326, 'Unexpected 16 x 19 node count')
                direct[size] = int(count)
    require(set(direct) == dimensions(8) and len(direct) == 166, 'Incomplete direct log')
    require(all(totals.get(k, 0) == v for k, v in direct.items()), 'Search counts disagree')
    require(set(traces) == {(16, 19)} and replay(traces[16, 19]) in orbit,
            'First direct solution does not match the catalogue')
    print('PASS: both logs agree on 160 dimensions; six extra small boards have no solutions.')
    print('PASS: the recorded 76-step trace reconstructs a catalogued solution.')
    print('Evidence audit only. No exhaustive search was run.')


if __name__ == '__main__':
    symmetry_class = check_grids()
    check_direct(check_join(), symmetry_class)
