# Ancillary files

The folder allsizes/ belongs to "The maximum Mostar index of graphs with a given number of cut edges"; see its own README. Everything else belongs to
"A Kelmans-shifting proof of the maximum Mostar index, and graphs with given cut edges".

Requirements: Linux, gcc, Python 3, nauty's geng (Debian/Ubuntu package "nauty", binary nauty-geng).
Compile and run programs outside this folder if your filesystem forbids execution.

## cutedges/ - Theorem (computer-assisted): M(n,k) = k(n-2) + F(n-k,k) whenever n-k <= 11
- envelope.c: reads connected graphs (graph6) on stdin, keeps the 2-edge-connected ones, and for every vertex x records the best
  weighted core score for each K, plus the line (slope, intercept) for large K. envelope_fast.c is the same with explicit K only
  up to m-2 (used for m = 11).
- check_envelope.py: exact comparison with the formula F(m,K) for every integer K >= 0, and the several-pieces comparison.
- data/env_m*.txt: outputs used in the paper (m = 10 and 11 were split into 4 parts with geng's res/mod).
- allmax.c: exhaustive maximum of Mo for each number k of cut edges (independent check, n <= 11); data/allmax_n*.txt.
- formula.py: F(m,K) and the best core. mo.py: plain scorer (needs networkx).

    gcc -O3 -o envelope envelope.c
    for m in 3 4 5 6 7 8 9 10; do nauty-geng -cq $m | ./envelope > env_m$m.txt; done
    python3 check_envelope.py 10      # run in the folder holding the env_m*.txt files

  For m = 11 use parts: nauty-geng -cq 11 i/4 | ./envelope_fast > env_m11_p$i.txt for i = 0..3 (several hours).
  Rerun 29 Dec 2026 from this bundle: m = 3..10 outputs identical to data/, check passes; allmax identical for n = 4..9.

## main/ - checks of Sections 2-6 (not needed for the proofs)
- gen.c: lists all graphs up to isomorphism (gen n g(n-1).bin g(n).bin; gen 1 - g1.bin), counts match OEIS A000088 for n <= 10.
- ucheck.c (with lib.h): uniqueness steps on every graph n <= 10 (./ucheck n DIR, DIR holds g{n}.bin). Output: ucheck_rerun.txt.
- shift4.c: the shift lemma for every admissible (x,y) on every graph n <= 10 (./shift4 DIR n). Output: shift4_rerun.txt.
- thresh.c: all threshold graphs n <= 24. multipartite.py: all complete multipartite graphs (python3 multipartite.py 45).
- randchain.py: random graphs up to 40 vertices, full shift chains.
- check_mos_maximisers.py: checks the description of all graphs with Mo** = f(n) in Concluding remarks (1), from the
  equality conditions of Chen, Liu, Ren and Wang, on every graph n = 3..9 (nauty-geng -q n | python3 check_mos_maximisers.py n)
  and every graph with a universal vertex for n = 10 (nauty-geng -q 9 | python3 adduniv.py | python3 check_mos_maximisers.py 10).

## n12/ - exhaustive maximum of Mo over all connected graphs on 12 vertices
- mostar.c (scorer), mostar_v4_multi_cell.py (the Colab driver that ran it), check_parts.py (re-adds the 8,000 part files).
  The part files themselves are not included here; they are available from the author.
