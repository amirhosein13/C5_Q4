# Graph Reconstruction (`graph`) — TPS task package

Source: ICPC 2026 Asia East Regionals (Chengdu), problem G, adapted to IOI style
(function interface + grader, 0-indexed vertices, subtasks).

* Persian statement: `statement/statement-fa.md` / `statement/statement-fa.pdf`
* English statement: `statement/statement-en.md` / `statement/statement-en.pdf` (rebuild both with `statement/build.sh`)
* CMS package (admin-panel upload only): `cms_upload/` — rebuild with `cms_upload/make_cms_package.sh`
* Upload guide (Persian): `CMS_UPLOAD_GUIDE.md`

## Limits

| | |
|---|---|
| Time limit | 1 s (model solution ≤ 0.1 s on every test incl. grader I/O) |
| Memory limit | 256 MiB |
| Task type | Batch, compiled with grader (`grader.cpp` + `graph.h`), stdin/stdout |
| Checker | custom (answer not unique), CMS protocol |

## Intended solution — O(n²) per call

Let `m` be the number of edges, `d_i` degrees, `e_ij ∈ {0,1}` adjacency, `f_i = e_0i`,
`V' = {1..n-1}`, `N = n-1`, `P = N-3 = n-4`.
For `i, j ∈ V'`: `A[i][j] = m − d_i − d_j + e_ij`.

1. **Row sums.** `R_i = Σ_{j∈V', j≠i} A[i][j] = P·(m − d_i) + d_0 − f_i`.
2. **Decode differences.** `R_i − R_1 = P·(d_1 − d_i) + (f_1 − f_i)` with `f_1 − f_i ∈ {−1,0,1}`.
   For `P ≥ 3` (n ≥ 7) the residue mod P determines `f_1 − f_i` uniquely, and then `d_i − d_1`.
3. **One scalar left.** `s_ij = A[i][j] + (d_i − d_1) + (d_j − d_1) = (m − 2d_1) + e_ij`, so
   `K = m − 2d_1` is `min s` or `max s − 1` (both only if all `s` equal: internal graph complete/empty).
   `f_1` is forced unless all `f_1 − f_i = 0` (then `f_1 ∈ {0,1}`).
4. Try the ≤ 4 candidates, verify each in O(n²) and return a valid one. Every valid graph is one of
   these candidates, so a valid one is always found.
5. **n ≤ 6** (P ≤ 2, decoding ambiguous / impossible): precompute once, for every graph on n vertices,
   the matrix signature → graph (2^15 graphs for n = 6) and look it up.

Correctness was checked **exhaustively for every graph with n ≤ 8** (270,866,464 graphs) and on
300k random larger graphs: `stress/stress_model.cpp` (links any solution, checks its answer and
that the validator's enumeration of *all* valid graphs contains the original graph).

## Subtasks

| # | Score | Constraints | Rewarded idea |
|---|---|---|---|
| 0 | 0 | sample | – |
| 1 | 8 | n ≤ 6, T ≤ 20 | brute force over all graphs |
| 2 | 12 | n ≤ 15, T ≤ 20 | brute force over neighbours of 0 + row-sum formulas |
| 3 | 15 | n ≥ 7, some valid graph has vertex 0 isolated | row sums give m and all degrees directly (needs 64-bit) |
| 4 | 25 | n ≥ 7, generic (0 has a neighbour and a non-neighbour; 1..n−1 has an edge and a non-edge) | decoding the row sums modulo n−4 |
| 5 | 40 | none | + ambiguous/degenerate cases + small n |

Tests of smaller subtasks are included in larger ones where valid (sub2 ⊇ samples, sub1; full ⊇ all).
Test names: `SS-TT` (SS = subtask where the test is defined).

## Validators

`validator/graphcore.h` reads the input strictly and enumerates **all** valid graphs of every call
(exact, by the theory above for n ≥ 7, by full enumeration for n ≤ 6). The global validator requires
at least one; `validator-sub3` requires one with vertex 0 isolated; `validator-sub4` requires a generic one.

## Checker

`checker/checker.cpp` (no testlib; CMS protocol: `checker input correct_output contestant_output`,
score on stdout, message on stderr). It checks the grader's output secret, 0/1 tokens, symmetry,
zero diagonal, and recomputes every `A[i][j]`. `checker/test_checker.sh` tests it on 13 correct/wrong outputs.

## Solutions and verdicts (all verified with `tps invoke`; ✓ = correct, WA, TLE)

| Solution | samples | sub1 (8) | sub2 (12) | sub3 (15) | sub4 (25) | full (40) | Score |
|---|---|---|---|---|---|---|---|
| model.cpp | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | 100 |
| correct_guess_d0.cpp | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | 100 |
| brute.cpp (stress reference) | ✓ | ✓ | TLE | TLE | TLE | TLE | 8 |
| sub2_fbrute.cpp | ✓ | ✓ | ✓ | TLE | TLE | TLE | 20 |
| sub3_isolated.cpp | WA | WA | WA | ✓ | WA | WA | 15 |
| sub4_generic.cpp | WA | WA | WA | WA | ✓ | WA | 25 |
| wa_sub3_int_overflow.cpp | WA | WA | WA | WA | WA | WA | 0 |
| wa_f1zero.cpp | ✓ | ✓ | WA | ✓ | ✓ | WA | 48 |
| wa_f1one.cpp | ✓ | ✓ | WA | WA | ✓ | WA | 33 |
| wa_Klo.cpp | ✓ | ✓ | WA | WA | ✓ | WA | 33 |
| wa_Khi.cpp | ✓ | ✓ | WA | WA | ✓ | WA | 33 |
| wa_noverify.cpp | ✓ | ✓ | WA | WA | ✓ | WA | 33 |
| wa_mod_negative.cpp | ✓ | ✓ | WA | ✓ | WA | WA | 23 |
| wa_ignore_f.cpp | WA | ✓ | WA | ✓ | WA | WA | 23 |
| wa_offbyone_P.cpp | WA | ✓ | WA | WA | WA | WA | 8 |
| wa_small_n5.cpp | ✓ | WA | WA | ✓ | ✓ | WA | 40 |
| tle_rebuild_table.cpp | ✓ | ✓ | ✓ | ✓ | ✓ | TLE | 60 |
| tle_cubic.cpp | ✓ | ✓ | ✓ | TLE | TLE | TLE | 20 |

Timing: model ≤ 0.07 s on every test (TL 1 s); all TLE solutions run past the 3 s hard limit.
