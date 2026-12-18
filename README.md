# Exact minimum cyclic difference cover sizes for 12 periods

**SAAD SHAIZI** · Research software and preprint · CC BY 4.0

[Read the paper](Exact-Minimum-Cyclic-Difference-Covers.pdf) · [LaTeX source](paper/main.tex) · [Witnesses](schedules.json) · [Run transcripts](runs/)

A difference cover D modulo n realizes every residue as (x − y) mod n for x and y in D. The computed minima are as follows.

| Periods | Minimum size | Size excluded by exhaustive search |
| --- | ---: | ---: |
| 134, 136, 138, 140, 142, 144, 146, 148 | 14 | 13 |
| 164, 166, 168, 170 | 15 | 14 |

The included witnesses establish upper bounds. The lower bounds depend on the correctness of the finite searches and their implementations. No claim of publication priority or peer review is made. For 164, [cole-dexter PR 3](https://github.com/cole-dexter/research/pull/3) already supplied the upper bound of 15. Here the search excludes 14. [Crazykimwipe v1.1.0](https://github.com/Crazykimwipe/cyclic-difference-covers/releases/tag/v1.1.0) inspired the extra modular projection check at 144.

## Reproduce

In this folder, with Python 3 and GNU g++ with C++17 and 128-bit integer support, run

    python3 verify.py
    python3 verify.py --full

Use normal Python with assertions enabled. The first command checks each difference set and independently intersects each schedule with every shifted copy. The second also recompiles all three verification programs, reruns them and checks the raw logs byte for byte. It takes several minutes on some machines. The programs ship as source without executables. Arguments and fixed array sizes are intended for the supplied cases only.

For the 144 case alone, run

    g++ -O3 -std=c++17 proof.cpp -o proof
    ./proof 7
    ./proof 8
    ./proof 9
    g++ -O3 -std=c++17 crosscheck.cpp -o check
    ./check

## Why this finite enumeration suffices

For a period 2H, a schedule S meets every shifted copy exactly when S−S is the entire cyclic group. Monotonicity under adjoining points lets us exclude all smaller covers by testing one size below the witness. Translate the larger parity class to even positions. Express S as 2A union (2B+1), with A and B modulo H, sizes s and h, s ≥ h. There must be at least H ordered cross pairs, hence 2sh ≥ H. A class of size 0 or 1 cannot work in the supplied cases. At least floor(H/2) unordered within-class pairs are needed, one for each circular distance 1 through floor(H/2). Each extra occurrence of an already covered distance uses up one unit of the fixed surplus. This gives the pruning rule in proof.cpp.

Choose A lexicographically least after translation and multiplication by a unit modulo H. Every unit lifts to an odd unit modulo 2H, by adding H when H is odd and the multiplier even. A translation of A lifts to an even translation of S. The second smallest point g in this representative is the smallest gcd of any nonzero pair difference with H. Indeed multiplying a difference d by units gives exactly the residues with gcd(d,H). To map d to its gcd, invert d/gcd(d,H) modulo H/gcd(d,H), choosing the lift coprime also to the remaining primes by the Chinese remainder theorem. Thus g divides H, and every cyclic gap is at least g. A partial set already mapping to a triple 0,g,z with z smaller than its third point cannot become the least representative on appending larger points. The full lexicographic check removes any remaining nonminimal images. These symmetries are used only on A.

If A misses distance d, some oriented pair of B has difference d. Translate B independently to start with 0 and d. The other points are enumerated in increasing order, including points below d. If A covers every distance, anchor B only at 0. Restore all H possible translations of B when checking the odd differences. For the odd residue 2t+1, negation changes t to H−1−t. With F=B−A, a relative shift b works exactly when (F+b) union (−1−F−b) fills all H residues. A bit mask tests this condition. If 2|F| < H no shift can work.

The logs for proof.cpp are cumulative within each split. The pairs column counts completions passing the even test before the odd test. A cover found ends the binary with status 1. Period 130 at size 13 is a positive control, with its output verified as a witness. No such cover occurred in the twelve lower-bound runs.

## Second implementation for 144

crosscheck.cpp removes the multiplier reduction. It starts A at a shortest gap and breaks ties by cyclic rotation only. It uses distance counters and an upper bound on remaining pairs, anchors B at the first missing distance instead of the last, and tests odd distances by direct loops over all shifts with no bit rotations. The splits 7+6, 8+5 and 9+4 exhaust 13-point possibilities by the cross-pair bound. The two programs count different numbers of representatives. Both find zero covers. These are two implementations by the same author and share the parity argument.

## Discovery

search.cpp is an optional simulated annealing heuristic with deterministic initialization. For example, compile with g++ -O3 -std=c++17 search.cpp -o search and run ./search 144 14 2500. A line with holes=0 gives an upper bound. Failure establishes nothing. The stored witnesses were translated and multiplied by units to favor adjacent awake slots and shorter maximum gaps within each affine family. Global optimality is claimed only for the number of active slots.

## Prior work

- Adam Savard, Difference Covers (2015), Table 4.7. https://adamsavard.com/static/html/UndergradThesis.pdf
- Harri Haanpää, Minimum Sum and Difference Covers of Abelian Groups (2004). https://cs.uwaterloo.ca/journals/JIS/VOL7/Haanpaa/haanpaa.pdf
- Taras Banakh and Volodymyr Gavrylkiv, Difference bases in cyclic groups. https://arxiv.org/abs/1702.02631

## Additional check and build

For 144, Check144.cpp enumerates histograms at moduli 9, 18, 36 and 72 without symmetry reduction. The inequalities in Section 6 of the paper already fail for every histogram at 72. The full driver includes this check. On its own, use the following commands.

    g++ -std=c++17 -O3 Check144.cpp -o check144
    ./check144

To rebuild the manuscript, enter the paper directory and run pdflatex main.tex twice. The table source is self-contained. A SHA-256 manifest covers the files at the root and in subdirectories, excluding itself and Git metadata. On Linux run sha256sum -c SHA256SUMS from the root.

## Authorship and reuse

SAAD SHAIZI, 2026. The entire original release, including the code, data, logs and paper, is licensed under [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/). OpenAI ChatGPT (Codex) assisted with research, design, coding, computation and drafting. The author's separately reported C++ check is not part of the bundled implementation. See CITATION.cff for attribution metadata.
