# A minimum balanced {4,6} tiling by L tetrominoes

[Project](../README.md) · [中文](RESULT.zh-CN.md) · [Reproduction guide](../search/README.md)

L-Tetromino-76 contributors · Computational note · 13 December 2026

## 1. A construction that answers the question

**Question.** In [The 28 question marks](https://gist.github.com/Kapersky1337/37ba671c386670441988cfeb7d9b44cd/7574a7055d451a613e9f63b98c0a0849b38e14e2), under *Two squares*, Zeel Patel asks if one can beat 144 tiles after dropping the quarter-turn symmetry requirement. The general problem is from [Erich Friedman, Math Magic, November 2019](https://erich-friedman.github.io/mathmagic/1119.html).

**Yes: 76 tiles in a 16 × 19 rectangle.** The certificate is [grid.txt](../data/grid.txt), illustrated in [tiling.png](../figures/tiling.png). Rotations and reflections are allowed. Each label occupies three consecutive cells together with a cell joined perpendicularly at one end. Ignore corner contacts and count each pair sharing an edge just once. There are 38 tiles of degree 4 and 38 of degree 6, or 190 unordered contacts. For instance, tile 1 touches 2, 7, 8 and 9; tile 38 touches 30, 32, 40, 41, 46 and 47. Running [verify.py](../verify.py) from the repository root checks the shapes and counts contacts by two independent definitions. This certificate suffices for the affirmative answer.

## 2. A finite search for the minimum

**Computational result.** There is no smaller balanced rectangle, and the minimum is unique up to symmetry. Neither search imposes any symmetry. Equal counts require an even number of tiles, hence an area divisible by eight. A degree-six tile needs at least six other tiles, so area is at least 32. Width one cannot work. For width at most height, these restrictions leave 160 dimension pairs through area 304, including four at area 304.

The four dimensions at area 304 are 2 × 152, 4 × 76, 8 × 38 and 16 × 19. There are 156 eligible smaller rectangles. Tile labels carry no information; reflected placements are counted separately when distinct.

## 3. Why the main enumeration covers every solution

The [primary program](../search/enumerate.c) reserves a two-row band immediately below the first ⌊(h − 1)/2⌋ rows, where h is the board height. An L tetromino has height at most three and thus cannot meet both the region strictly above and the region strictly below the reserved rows. Enumerate the two outer regions independently, allowing tiles to extend into the reserved rows. A placement must cover the first vacant cell of the region in scan order, so its first cell is forced. All eight orientations are tried, including reflections. The lower search works from the bottom edge inwards, without imposing any relation between the halves. A tile meeting neither outer region must be horizontal and lie entirely in the reserved rows. Place any disjoint subset of these extra tiles on the upper side in increasing first-cell order, including the empty subset. Join two prefixes precisely when their occupancies of the two rows are complementary. This is a bijection: every full tiling has one such decomposition and every compatible pair covers the board exactly once. The hash table retains all prefixes and explicitly checks mask equality.

The only local pruning uses a tile's current number of distinct neighbours d and the number r of distinct adjacent uncovered cells. Its final degree must be in [d + (r>0), d+r], since any further neighbour must cover a distinct such cell. Reject only if neither 4 nor 6 is possible. This is necessary even when the remaining cells belong to the opposite prefix. Only a new tile and the existing tiles it touches require updates. Every joined board is recounted from scratch. Storage-limit errors stop the program, rather than being counted as zero solutions.

## 4. Counts and symmetry

These are the only dimensions with any allowed-degree tilings in the [main log](../search/enumeration.txt). The second column does not yet require equal populations.

| Fixed board | Degrees all in {4,6} | Maximum number of sixes | Balanced |
|---|---:|---:|---:|
|8 by 12|1|4|0|
|12 by 22|16|25|0|
|12 by 24|104|33|0|
|16 by 19|20|38|4|

Every other candidate dimension has zero in the first count. The four balanced grids, with labels normalized by first occurrence, are precisely the four distinct rectangular symmetries of one grid ([four grids](../data/four-grids.txt)). The transformations are identity, reflection in either midline and a half-turn. Thus 304 / 4 = **76** tiles are necessary and sufficient, with one symmetry class.

## 5. Cross-check and limitations

The [second program](../search/second-check/search.c) fills the board directly in row-major order. It also rejects any branch in which more than half of the final population is already forced to one degree. All 160 shared balanced counts agree; the direct search additionally records zero on six smaller boards of areas 8, 16 and 24. Its [16 × 19 log](../search/second-check/run0.txt) records 6,685,024,326 nodes. Both methods rely on the same elementary degree bound, so agreement is useful but not a formal proof of either implementation.

[The audit](../audit.py) checks the saved evidence, including reconstructing the first solution from the second program's orientation sequence. It does not establish that the searches visited every necessary branch. OpenAI models assisted with this work. The result is offered for independent scrutiny, without a claim of priority or peer review.
