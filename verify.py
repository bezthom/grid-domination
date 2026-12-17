"""Standard-library checks using exact integer line equations. Python 3.9+."""
from collections import Counter
import csv
from itertools import combinations, product
from pathlib import Path

ROOT = Path(__file__).resolve().parent


def read(name):
    with (ROOT / name).open(encoding="utf-8") as f:
        yield from csv.DictReader(f)


def parse(field):
    return [tuple(map(int, item.split(":"))) for item in field.split()]


def orbit(n, p):
    x, y = p
    points = set()
    for _ in range(4):
        points.update([(x, y), (y, x)])
        x, y = n - 1 - y, x
    return frozenset(points)


def check(n, points, size, independent=False):
    """Solve (b-y)(u-x) = (a-x)(v-y) one column at a time."""
    assert len(set(points)) == len(points) == size
    assert all(0 <= x < n and 0 <= y < n for x, y in points)
    selected, covered = set(points), set()
    for (x, y), (a, b) in combinations(points, 2):
        if x == a:
            line = {(x, v) for v in range(n)}
        else:
            line = set()
            for u in range(n):
                q, r = divmod((b-y)*(u-x), a-x)
                if r == 0 and 0 <= y+q < n:
                    line.add((u, y+q))
        if independent:
            assert len(line & selected) == 2
        covered.update(line)
    assert len(covered) == n*n, (n, len(covered))


def small_counts(n, limits):
    """Independent enumeration by orbit sizes. No incumbent pruning."""
    grid = list(product(range(n), repeat=2))
    blocks = sorted(set(orbit(n, p) for p in grid), key=min)
    bysize = {w: [i for i, o in enumerate(blocks) if len(o) == w]
              for w in (1, 4, 8)}
    # Full board masks, obtained by determinants without stepping along lines.
    bits = {p: 1 << i for i, p in enumerate(grid)}
    selected = [sum(bits[p] for p in o) for o in blocks]
    pair = {}
    for i, left in enumerate(blocks):
        for j, right in enumerate(blocks[:i+1]):
            mask = 0
            for (x,y), (a,b) in product(left, right):
                if (x,y) == (a,b):
                    continue
                for u,v in grid:
                    if (u,v) in ((x,y),(a,b)):
                        continue
                    if (a-x)*(v-y) == (b-y)*(u-x):
                        mask |= bits[u,v]
            pair[i,j] = pair[j,i] = mask
    counts = {t: Counter() for t in limits}
    cap = max(limits.values())
    for c in range(len(bysize[1])+1):
        for a in range((cap-c)//4+1):
            for b in range((cap-c-4*a)//8+1):
                size = c+4*a+8*b
                if size < 2:
                    continue
                for u,v,w in product(combinations(bysize[1], c),
                                     combinations(bysize[4], a),
                                     combinations(bysize[8], b)):
                    indices = u+v+w
                    used = sum(selected[i] for i in indices)
                    third = 0
                    for i in indices:
                        for j in indices:
                            third |= pair[i,j]
                    if (used | third) == (1 << (n*n))-1:
                        counts['D'][size] += 1
                        if not (used & third):
                            counts['I'][size] += 1
    return {t: (min(c), c[min(c)]) for t,c in counts.items()}


def main():
    exact = {}
    for row in read("symmetry.csv"):
        n, t = int(row['n']), row['problem']
        size, count = int(row['size']), int(row['count'])
        reps = parse(row['representatives'])
        assert all(0 <= x <= y <= (n-1)//2 for x,y in reps)
        points = [p for r in reps for p in orbit(n, r)]
        check(n, points, size, t == 'I')
        assert count >= 1 and (n,t) not in exact
        exact[n,t] = size,count
    assert set(exact) == set(product(range(2,41), 'DI'))
    print('Verified all 78 symmetric witnesses.')
    sizes = {}
    for row in read('covers.csv'):
        n, size = int(row['n']), int(row['size'])
        check(n, parse(row['points']), size)
        assert n not in sizes
        sizes[n] = size
    assert set(sizes) == set(range(31,125))
    for start, a, b in [(31,4,5), (59,3,4), (89,2,3)]:
        assert all(b*sizes[n] <= a*n for n in range(start,125))
    print('Verified 94 covers and all three finite-range bounds.')
    for n in range(2,19):
        targets = {t: exact[n,t] for t in 'DI'}
        assert small_counts(n, {t: targets[t][0] for t in 'DI'}) == targets, n
    print('Independent exhaustive recount agrees for both problems on n=2..18.')


if __name__ == '__main__':
    if not __debug__:
        raise SystemExit('Run without -O so assertions are active.')
    main()
