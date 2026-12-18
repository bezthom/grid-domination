# Why 59 marks need a different layout

**A finite result about geometric domination · 18 December 2026**

On a 97 × 97 board, mark some of the grid sites. Each pair of marks draws a straight line that continues in both directions. The goal is to cover all 9,409 sites with as few marks as possible. Three or more marks on one line are allowed.

[The earlier table](../covers.csv) gave a 60-mark example. Is the choice of a symmetric pattern the reason the search stopped at 60? Would shifting or tilting the 9 × 9 grid of candidate sites let us use 59?

**Result.** Among all subsets of all integer affine copies of a 9 × 9 grid fitting inside the board, there is exactly one cover of size at most 60. It is the original 60-mark set. The search imposed no symmetry on the chosen subset. This rules out a 59-mark solution in this family. The unrestricted minimum could still be smaller.

![The 81 candidate sites of the surviving layout, with 32 forced and 28 other selected points](layout.svg)

## Scope and coordinates

Use coordinates from 0 to 96. A layout consists of the 81 points

$$c+i u+j v, \qquad -4\le i,j\le4,$$

where the center and both step vectors are integral and the vectors are linearly independent. Every candidate must fit on the board, even an unused one. This includes rectangular, rotated and sheared layouts with integer steps. It excludes irregular spacing and partially clipped layouts.

The unique solution has center (48,48) and steps (11,0) and (0,11). The nine allowed coordinates along either axis are 4, 15, 26, 37, 48, 59, 70, 81 and 92. Read the row for 97 in [covers.csv](../covers.csv) for the exact marks. In both program outputs, index $9i+j$ denotes $(4+11i,4+11j)$ for the centered solution, with $0\le i,j\le8$.

## Computational proof

**1. Which layouts could possibly work?** If the full 81-point layout misses a site, every subset misses it too. For steps $(a,b),(c,d)$ the horizontal and vertical half-spans are $w=4(|a|+|c|)$ and $h=4(|b|+|d|)$. Both must be at most 48. Thus all components are in the interval from −12 to 12. We can negate either vector or exchange the vectors without changing the layout. After fixing signs and order and rejecting zero determinants, there are 11,880 step pairs. Each allows $(97-2w)(97-2h)$ centers.

[search.cpp](search.cpp) steps along every line by its primitive integer direction, obtained by dividing the vector between endpoints by the gcd of its two coordinates. It marks all hits in the relative window from −96 to 96 in both axes. This includes every possible target relative to a legal center. A two-dimensional prefix sum of unmarked sites counts holes in each translated board.

Of **10,733,320 placements**, only 81 survive. They all have step vectors (0,11) and (11,0). Their lower left corners range independently from 0 to 8 in each coordinate. Reflection sends an offset $x$ to $8-x$. Swapping axes and reflecting therefore leaves 15 cases $0\le x\le y\le4$. We use these transformations on the whole board only. We test every possible subset within each representative layout, subject to the sound pruning below.

**2. Which marks are necessary?** For each board site, list all pairs of candidates on a line through it, by a zero cross product. A cover must buy both endpoints of at least one pair in every list. The search keeps two disjoint sets of candidates, chosen and excluded.

* Drop a target once its list has a chosen pair. Ignore pairs touching excluded candidates. An empty list rules out the branch.
* If an endpoint is needed by every remaining pair for a target, choose it. In the centered layout this forces 32 marks immediately.
* For an uncovered site, pool all the as-yet unchosen endpoints from its viable pairs. Any completion needs at least one or two points from this pool, according to the cheapest pair. Sum those costs only for disjoint pools. If the total plus the number already chosen exceeds 60, prune.
* Otherwise branch on including or excluding one undecided candidate. Every completion belongs to exactly one branch. If coverage is achieved, the program fails explicitly for a size below 60. At size 60 no proper superset is in scope.

The only successful representative is (4,4). The centered layout is fixed by all eight board symmetries, so the single counted solution is unique even on the labeled board. The counts for every offset appear in [search.txt](search.txt).

**3. Independent check.** [audit.py](audit.py) reverses the geometry tests. It checks full layouts using direction collisions at compulsory sites inside the bounding box, then integer line equations and elimination of centers whose boards include a hole. For the subset search it generates pairs by walking along lines.

After removing forced endpoints from each option, the checker uses only targets with at most five remaining options, discarding redundant options that contain a cheaper one. From each such target, take one endpoint from each option in every possible way. Every resulting set must intersect any completion, since the completion includes an entire option. These necessary conditions give a relaxed problem.

The checker branches on the first selected member of an unmet set and prunes by counting pairwise disjoint unmet sets. It asserts that no branch meets all constraints below size 60. Exactly two 60-point sets survive the relaxation, both centered. Testing all 9,409 sites eliminates one. [audit.txt](audit.txt) records the counts. Neither proof depends on floating point, a solver's tolerance or a random seed.

## Reproduce

From this directory, use Python 3.10+ and a C++17 compiler with unsigned 128-bit integer support, such as GCC on x86-64 Linux.

```sh
g++ -std=c++17 -O3 search.cpp -o search
./search > search.out && diff -u search.txt search.out
python3 audit.py > audit.out && diff -u audit.txt audit.out
python3 verify.py
```

[verify.py](verify.py) checks that the two reported witnesses agree with the original coordinates and verifies all nine crops from 89 to 97 directly. The crops are upper bounds only. A 60-point cover on a smaller board need not be optimal even within its own family.

## Context

* [Aichholzer, Eppstein and Hainzl, Geometric Dominating Sets](https://arxiv.org/abs/2203.13170) formulate the unrestricted and general-position problems. Only the unrestricted rule on collinear triples is used here.
* [Zhang et al., Geometry-Aware MCTS for Extremal Problems in Combinatorial Geometry](https://arxiv.org/abs/2606.26399) provide computational context. This note asks what happens when symmetry requirements on the selected points are removed but the layout is still constrained.
* [Ge, Shu and Xu, Economical lattice coverings by determined segments](https://arxiv.org/abs/2608.03301) address asymptotic growth. The question here concerns a specific finite board and a restricted class of placements.

This is an AI-assisted computational note. The restricted question is posed here as a follow-up to the earlier construction. No claim is made of priority, independent peer review or a global lower bound of 60.
