"""Small direct check of the upper bound, independent of both searches."""
from itertools import combinations, product
from pathlib import Path
import csv

root = Path(__file__).resolve().parent
if not __debug__:
    raise SystemExit('Run with assertions enabled')
with (root.parent/'covers.csv').open() as f:
    record = next(row for row in csv.DictReader(f) if row['n'] == '97')
marks = [tuple(map(int, token.split(':'))) for token in record['points'].split()]
assert len(marks) == len(set(marks)) == 60
for path in ('search.txt', 'audit.txt'):
    line, = [s for s in (root/path).read_text().splitlines() if s.startswith('indices ')]
    indices = list(map(int, line.split()[1:]))
    assert [(4+11*(i//9), 4+11*(i%9)) for i in indices] == marks

for n in range(89, 98):
    start = (97-n)//2
    axis = range(start, start+n)
    assert all(x in axis and y in axis for x, y in marks)
    for x, y in product(axis, repeat=2):
        assert any((x-i)*(v-j) == (y-j)*(u-i)
                   for (i, j), (u, v) in combinations(marks, 2)), (x, y)
    print(n, 'by', n, 'covers all', n*n, 'sites')
