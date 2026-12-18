"""Independent check. Run with Python 3.10+ without -O."""
from functools import reduce
from itertools import combinations, product
from math import gcd
from operator import or_


def primitive(x, y):
    g = gcd(x, y)
    return x // g, y // g


def covered(points, x, y):
    seen = set()
    for i, j in points:
        if (x, y) == (i, j):
            return True
        a, b = primitive(i-x, j-y)
        key = (a, b) if (a, b) > (0, 0) else (-a, -b)
        if key in seen:
            return True
        seen.add(key)
    return False


def placements():
    # Take only one order of each basis pair
    # and use positive y first to fix signs.
    steps = [(a, b) for a in range(-12, 13) for b in range(13) if b or a > 0]
    count = passed = 0
    for (a, b), (c, d) in combinations(steps, 2):
        w, h = 4*(abs(a)+abs(c)), 4*(abs(b)+abs(d))
        if a*d == b*c or w > 48 or h > 48:
            continue
        count += (97-2*w)*(97-2*h)
        points = [(a*i+c*j, b*i+d*j) for i in range(-4, 5) for j in range(-4, 5)]
        # Every translation contains the relative bounding rectangle.
        probes = [(w, h), (w, -h), (w-1, h), (w, h-1), (0, 1), (1, 0)]
        probes += [(w-i, sign*(h-j)) for i in range(5) for j in range(5)
                   for sign in (-1, 1)]
        if any(not covered(points, x, y) for x, y in probes):
            continue
        # Independently enumerate affine lines as integer equations.
        lines = set()
        for (x, y), (i, j) in combinations(points, 2):
            u, v = primitive(j-y, x-i)
            if (u, v) < (0, 0):
                u, v = -u, -v
            lines.add((u, v, u*x+v*y))
        centres = set(product(range(w, 97-w), range(h, 97-h)))
        # Every hole rules out all board centres whose window includes it.
        for x in sorted(range(-96+w, 97-w), key=abs):
            ys = set()
            for u, v, t in lines:
                if not v:
                    if u*x == t:
                        break
                elif (t-u*x) % v == 0:
                    ys.add((t-u*x)//v)
            else:
                for y in sorted(range(-96+h, 97-h), key=abs):
                    if y not in ys:
                        centres = {(i, j) for i, j in centres
                                   if not (0 <= i+x < 97 and 0 <= j+y < 97)}
                        if not centres:
                            break
            if not centres:
                break
        if centres:
            assert {(a, b), (c, d)} == {(0, 11), (11, 0)}
            assert centres == set(product(range(44, 53), repeat=2))
            passed += len(centres)
    assert (count, passed) == (10733320, 81)
    print('Placements and survivors', count, passed, flush=True)


def bits(m):
    while m:
        yield m & -m
        m &= m - 1


def constraints(x, y):
    p = [(x+11*i, y+11*j) for i, j in product(range(9), repeat=2)]
    hits = [set() for _ in range(97**2)]
    for i, j in combinations(range(81), 2):
        a, b = p[i]
        dx, dy = primitive(p[j][0]-a, p[j][1]-b)
        pair = (1 << i) | (1 << j)
        for sign in (-1, 1):
            u, v = a, b
            while 0 <= u < 97 and 0 <= v < 97:
                hits[97*u+v].add(pair)
                u += sign*dx
                v += sign*dy
    forced = 0
    for h in hits:
        assert h
        forced |= reduce(int.__and__, h)
    clauses = set()
    for h in hits:
        options = {pair & ~forced for pair in h}
        if 0 in options:
            continue
        single = sum(e for e in options if e.bit_count() == 1)
        options = [e for e in options if e.bit_count() == 1 or not e & single]
        if len(options) <= 5:
            # Hitting every such clause is necessary for buying one full option.
            for selection in product(*(bits(e) for e in options)):
                clauses.add(reduce(or_, selection))
    return hits, forced, clauses


def audit(x, y):
    hits, forced, clauses = constraints(x, y)
    index = {1 << i: 0 for i in range(81)}
    rows = []
    for c in sorted(clauses, key=lambda a: (a.bit_count(), a)):
        if any((c ^ b) in clauses for b in bits(c)):
            continue
        for b in bits(c):
            index[b] |= 1 << len(rows)
        rows.append(c)
    overlap = [reduce(or_, (index[b] for b in bits(c))) for c in rows]
    survivors, covers = [], []

    def visit(unhit, yes, no, left):
        if not unhit:
            # Without this check we would need to consider proper supersets.
            assert left == 0
            survivors.append(yes)
            if all(any(pair & yes == pair for pair in h) for h in hits):
                covers.append(yes)
            return
        if not left:
            return
        q, budget, choice = unhit, left, 0
        while q:
            i = (q & -q).bit_length()-1
            e = rows[i] & ~no
            if not e:
                return
            if not choice or e.bit_count() < choice.bit_count():
                choice = e
            if e.bit_count() == 1:
                break
            q &= ~overlap[i]
            budget -= 1
            if budget < 0:
                return
        # Branch on the first selected member of a required clause.
        for b in bits(choice):
            visit(unhit & ~index[b], yes | b, no, left-1)
            no |= b

    visit((1 << len(rows))-1, forced, 0, 60-forced.bit_count())
    print(x, y, forced.bit_count(), len(rows), len(survivors), len(covers), flush=True)
    if (x, y) == (4, 4):
        assert len(survivors) == 2 and len(covers) == 1
        actual = [i for i in range(81) if covers[0] >> i & 1]
        print('indices', *actual)
        assert len(actual) == 60
    else:
        assert not survivors


if __name__ == '__main__':
    if not __debug__:
        raise SystemExit('Assertions required')
    placements()
    print('x y forced clauses candidates covers')
    for x in range(5):
        for y in range(x, 5):
            audit(x, y)
