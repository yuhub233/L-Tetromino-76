"""Independent certificate checker for the 16 x 19 {4,6} L tiling.
No external packages. Run: python verify.py [data/grid.txt]
"""
from collections import Counter, defaultdict
from pathlib import Path
import sys


def require(condition, message):
    if not condition:
        raise ValueError(message)


def verify(rows):
    require(len(rows) == 19 and all(len(r) == 16 for r in rows), 'Expected 19 rows of 16 cells')
    tiles = defaultdict(set)
    adj = defaultdict(set)
    for y, row in enumerate(rows):
        for x, tile in enumerate(row):
            tiles[tile].add((x, y))
            for i, j in ((x - 1, y), (x, y - 1)):
                if i < 0 or j < 0:
                    continue
                other = rows[j][i]
                if tile != other:
                    adj[tile].add(other)
                    adj[other].add(tile)
    require(set(tiles) == set(range(1, 77)), 'Labels must be the integers 1 through 76')
    for a, s in tiles.items():
        # A run of length 3 plus one square perpendicular to an end of it.
        is_L = any(s == {(x, y), (x+u, y+v), (x+2*u, y+2*v), (x-k*v, y+k*u)}
                   for x, y in s for u, v in ((1,0), (-1,0), (0,1), (0,-1)) for k in (-1, 1))
        require(is_L, f'Tile {a} is not an L tetromino')
        # Recompute independently, without scanning cell edges.
        direct = {b for b, t in tiles.items() if a != b and
                  any(abs(x-i) + abs(y-j) == 1 for x, y in s for i, j in t)}
        require(direct == adj[a], f'Contact check failed at tile {a}')
    counts = Counter(len(adj[a]) for a in tiles)
    require(counts == {4:38, 6:38}, f'Incorrect degree counts: {counts}')
    return adj


if __name__ == '__main__':
    path = Path(sys.argv[1]) if len(sys.argv) > 1 else Path(__file__).resolve().parent / 'data' / 'grid.txt'
    rows = [list(map(int, row.split())) for row in path.read_text(encoding='ascii').splitlines() if row.strip()]
    adj = verify(rows)
    print('PASS: 16 x 19 = 304 cells; 76 L tetrominoes; 38 of degree 4, 38 of degree 6.')
    print('Distinct unordered contacts:', sum(map(len, adj.values())) // 2)
    print('Tile   Degree   Neighbours')
    for a in sorted(adj):
        print(f'{a:4}   {len(adj[a]):6}   ' + ' '.join(map(str, sorted(adj[a]))))
