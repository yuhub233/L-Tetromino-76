# 76 L tetrominoes in a balanced rectangle

**[Explore the interactive tiling](https://yuhub233.github.io/L-Tetromino-76/?lang=en)** · [Verification runs](https://github.com/yuhub233/L-Tetromino-76/actions/workflows/check.yml) · [Releases](https://github.com/yuhub233/L-Tetromino-76/releases)

**English** · [简体中文](README.zh-CN.md)　|　[Research note](notes/RESULT.md) · [Grid](data/grid.txt) · [Reproduce the search](search/README.md)

Can fewer than 144 identical L tetrominoes tile a rectangle with half the tiles touching four neighbours and the other half touching six? **Yes. A 16 × 19 rectangle needs just 76 tiles.** No symmetry is imposed.

<p align="center">
  <a href="figures/tiling.png"><img src="figures/tiling.png" width="490" alt="16 by 19 rectangle tiled by 76 numbered L tetrominoes. Mint tiles have four neighbours, orange tiles six. There are 38 of each."></a>
</p>

**Offline use.** Download [index.html](index.html) and open it in a browser. It works offline, in English and Chinese. Select tile **1** to see its four neighbours, or tile **38** to see six. Press **Esc** to reset.

## What the evidence shows

1. **Existence.** Rotations and reflections of the L are allowed. Two tiles are neighbours if they share at least one unit edge. Count a pair only once; corner contact does not count. The [numbered grid](data/grid.txt) gives 38 tiles of each degree, hence (38 × 4 + 38 × 6) / 2 = **190 distinct pairs**. This grid alone answers the question.
2. **Minimum and uniqueness, by exhaustive computation.** The search found no balanced tiling on any of the 156 eligible smaller rectangles. Of the four eligible dimensions at area 304, only 16 × 19 works. Its [four placements](data/four-grids.txt) are the same tiling up to rotation and reflection. A separately implemented search agrees on every shared dimension. See the [coverage and pruning argument](notes/RESULT.md).

## Verify without running a search

From the repository root, with Python 3.9+ and no third-party packages:

```sh
python verify.py
python audit.py
```

`verify.py` checks every L shape and computes contacts two ways. Its output should match [neighbors.txt](data/neighbors.txt). `audit.py` also checks the web page's grid, all four placements, their symmetry class, the saved search counts and the second search's first solution. **Checking saved evidence is not a new exhaustive search.** The [reproduction guide](search/README.md) explains how to run the two C programs separately.

## Question and provenance

- Erich Friedman, [*Math Magic*, November 2019](https://erich-friedman.github.io/mathmagic/1119.html): balanced rectangle tilings by congruent polyominoes.
- Zeel Patel, [*The 28 question marks*, 13 December 2026](https://gist.github.com/Kapersky1337/37ba671c386670441988cfeb7d9b44cd/7574a7055d451a613e9f63b98c0a0849b38e14e2), **Two squares → Remaining question**. The 144-tile construction has quarter-turn symmetry. The 76-tile result concerns the unrestricted problem, not the symmetric minimum.

OpenAI models assisted with research, programming, verification and writing. The two search programs use different enumeration strategies; they are not two external peer reviews. Independent checks, corrections and relevant prior work are welcome. No claim of priority or peer review is made.

## Citation and reuse

Suggested credit: **L-Tetromino-76 contributors, *76 L tetrominoes in a balanced rectangle* (2026)**. When citing a computation, include the repository URL and the commit you checked. See [CITATION.cff](CITATION.cff).

**Code:** [MIT](LICENSE). **Original text, figures and data compilations, where protected:** [CC BY 4.0](LICENSES/CC-BY-4.0.txt). [Scope and attribution](NOTICE.md).
