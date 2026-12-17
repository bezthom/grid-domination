# Geometric domination on square grids

**Two finite searches · 17 December 2026**

How few points can you mark on an *n* × *n* grid so that every grid site lies on a straight line through two different marks? How does the answer change if no three marks may be collinear?

On the **31 × 31** grid, imposing all the symmetries of a square gives an exact answer to both questions. **20** marks suffice when triples are allowed. **28** are needed when they are forbidden. There is one minimizing pattern in the first case and six in the second.

![Two fully symmetric 31 by 31 patterns, with 20 and 28 marks respectively](grid31.svg)

Each colored point is a mark. The small dots are the other sites. The diagrams show one minimizing pattern for each rule. Lines are infinite Euclidean lines, so a site beyond either endpoint counts.

## 1. Exact results under full square symmetry

The board is the integer square from 0 to *n* − 1 in each coordinate. A pattern must be unchanged by **all** four rotations and four reflections. Write D₄(n) for the minimum under this symmetry condition, and I₄(n) for the minimum when collinear triples are forbidden as well. The latter sets are inclusion-maximal no-three-in-line sets, since adding any unmarked site would create a triple.

[The complete table](symmetry.csv) gives minima, counts and one example per problem for every side from 2 through 40. Counts refer to distinct subsets of the fixed board. Each is already invariant under all eight symmetries.

| Side | D₄(n) | Count | I₄(n) | Count |
| ---: | ---: | ---: | ---: | ---: |
| 8 | 8 | 2 | 12 | 6 |
| 18 | 12 | 1 | 16 | 1 |
| 31 | 20 | 1 | 28 | 6 |
| 36 | 28 | 46 | 28 | 3 |
| 39 | 32 | 609 | 32 | 7 |
| 40 | 28 | 2 | 36 | 2,869 |

Symmetry matters. On side 39 the unrestricted construction below needs only 28 marks. The symmetric minimum there is 32.

### Why the enumeration is exhaustive

1. A symmetric set is a union of orbits. Each orbit has one representative with 0 ≤ x ≤ y ≤ floor((n−1)/2). Reflecting each coordinate independently and interchanging them generates the entire orbit. Orbit weights are 1, 4 or 8.
2. For each pair of orbits, allowing a repeated orbit, take every pair of distinct marks in them. Divide the coordinate difference by the gcd of its components. Stepping in both directions along this primitive vector visits every lattice site of the line on the board. Record each **third** site's orbit, excluding the two endpoints. Applying a square symmetry preserves the endpoint orbits, so every site of each recorded orbit occurs this way.
3. For selected orbits S, let T be the union of those third-site masks over all selected orbit pairs. With at least two marks, coverage is equivalent to S ∪ T being the whole board. A selected point automatically lies on a line with another selected point. Independence is equivalent to S ∩ T being empty.
4. [The C++ search](enumerate.cpp) adds orbits in increasing index order, which reaches every subset once before pruning. Positive weights rule out a better or tied solution above the current size bound. A triple persists under additions. A cover's strict supersets cost more and cannot restore independence. These are the only reasons to skip branches. Ties are counted. The initial cap of 36 is sufficient because witnesses were found for both objectives on every board in the table. The program fails explicitly if the cap is insufficient.

The lower bounds are computer-assisted enumeration results. The example coordinates by themselves establish only upper bounds.

## 2. Smaller covers without symmetry or independence requirements

Let D(n) be the ordinary geometric domination number. [Explicit coordinates](covers.csv) prove the following **finite** upper bounds. The table has one row for each of 94 consecutive sizes.

| Inclusive range | Guaranteed number of marks at most |
| --- | ---: |
| 31–124 | floor(4n/5) |
| 59–124 | floor(3n/4) |
| 89–124 | floor(2n/3) |

These are construction bounds. They make no assertion about optimality or sizes beyond 124.

The following comparisons use the Mathar entries as tabulated in [Zhang et al., Table 7](https://arxiv.org/abs/2606.26399v2). The comparison is to that specific table, which omits some derived bounds. Other constructions may equal or improve these numbers.

| Side | Mathar entry in Table 7 | Marks here |
| ---: | ---: | ---: |
| 31 | 25 | 20 |
| 64 | 55 | 44 |
| 91 | 80 | 60 |
| 102 | 90 | 68 |
| 111 | 100 | 72 |

### Construction

Start with a small *k* × *k* grid whose adjacent coordinates are separated by a spacing *d*, with a margin *m* on each side. Its ambient board has side (*k*−1)*d* + 1 + 2*m*. Search over whole symmetry orbits on the small grid, but require coverage on **every** site of the ambient board. A simultaneous symmetry on both endpoints lets the search fix the first endpoint in its orbit and vary the second over its entire orbit.

For example, the **97 × 97** board uses *k* = 9, *d* = 11 and *m* = 4. Reflect and swap these nine coordinate pairs to obtain 60 marks covering all 9,409 sites.

    (15,15)  (15,48)  (26,26)  (4,15)  (4,26)
    (4,37)   (15,26)  (15,37)  (26,37)

[The recipes](recipes.csv) specify each seed. A smaller board can be cut out if it keeps all marks, since the same lines cover the retained sites. To add one row and column, mark their shared corner and one other site on each. For *j* ≥ 2 new rows and columns, mark two cyclic diagonals of the new *j* × *j* corner. Each new row and column then has two marks. These extensions follow the standard edge construction discussed in Zhang et al. in their comparison with Mathar.

Side 101 uses a separate local change after cropping a 102-side seed. Remove (23,67) and (56,56), then add (89,100). Direct checking confirms that the resulting 67 points cover the board. This step brings side 101 below the two-thirds threshold.

## Reproduction

The Python programs use only the standard library. Run from this directory with Python 3.9 or later and assertions enabled.

```sh
python3 verify.py
python3 reconstruct.py > rebuilt.csv
diff -u covers.csv rebuilt.csv
```

[verify.py](verify.py) solves each line equation column by column using integer division. It checks all 78 symmetric examples, including independence where required, all 94 unrestricted covers and all three finite bounds. It also recomputes both minima and counts for sides 2–18 by a second method that uses full-board determinant tests and combinations by orbit size. For sides 19–40, the exact counts rely on the C++ enumeration.

```sh
g++ -std=c++17 -O3 enumerate.cpp -o enumerate
./enumerate > reproduced.csv
diff -u symmetry.csv reproduced.csv

g++ -std=c++17 -O3 coarse.cpp -o coarse
./coarse 9 11 4
```

For a quick check, run `./enumerate 31 31`. The full search takes longer, especially at side 39. The coarse search takes *k*, spacing and margin. It tries costs up to the smaller of 96 and the side length and prints one cover if found. Use [reconstruct.py](reconstruct.py) to rebuild the supplied coordinates directly from the recipes. Each `x:y` token is one ordered pair, using zero-based coordinates.

## Context and limitations

- [Aichholzer, Eppstein and Hainzl, Geometric Dominating Sets](https://arxiv.org/abs/2203.13170), especially §4, discuss both minimization problems and give small-board counts and examples. Counting patterns fixed by all symmetries differs from identifying rotated or reflected copies of arbitrary patterns.
- [Zhang, Zhuang, Wang and Kaplan, Geometry-Aware MCTS for Extremal Problems in Combinatorial Geometry](https://arxiv.org/abs/2606.26399), version 2, discuss symmetric constructions for both objectives.
- [OEIS A116446](https://oeis.org/A116446) indexes a board of side *n* by *n* − 1.

This is an AI-assisted computational research note. The results have not been independently peer reviewed. No priority claim is made.
