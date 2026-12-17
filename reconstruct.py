"""Rebuild every coordinate list from its compact construction recipe."""
from verify import orbit, parse, read
import csv
import sys


def build(row):
    n, j, side, k, d, m, size = (int(row[key]) for key in
        ('n', 'extra_edges', 'seed_side', 'k', 'spacing', 'margin', 'seed_size'))
    assert side == (k-1)*d+1+2*m
    seed = set().union(*(orbit(side, p) for p in parse(row['representatives'])))
    assert len(seed) == size
    assert all(v in range(m,side-m,d) for p in seed for v in p)
    t = n-j
    assert side >= t
    shift = (side-t)//2
    pts = {(x-shift, y-shift) for x,y in seed}
    assert all(0 <= v < t for p in pts for v in p)
    if j == 1:
        pts.update([(0,t),(t,0),(t,t)])
    elif j >= 2:
        for i in range(j):
            pts.update([(t+i,t+i), (t+i,t+(i+1)%j)])
    if n == 101:
        pts.remove((23,67))
        pts.remove((56,56))
        pts.add((89,100))
    return n, len(pts), ' '.join(f'{x}:{y}' for x,y in sorted(pts))


if __name__ == '__main__':
    writer = csv.writer(sys.stdout, lineterminator='\n')
    writer.writerow(['n','size','points'])
    for row in read('recipes.csv'):
        writer.writerow(build(row))
