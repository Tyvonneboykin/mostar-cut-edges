# A Kelmans-shifting proof of the maximum Mostar index, and graphs with given cut edges

Tyvonne Boykin, Von Base Enterprises. Paper dated 29 December 2026.

- Paper: [mostar_max_v4_cutedges.pdf](mostar_max_v4_cutedges.pdf) (12 pages), LaTeX source: [mostar_max_v4_cutedges.tex](mostar_max_v4_cutedges.tex)
- Code and data for the computer checks: [anc/](anc/) (see [anc/README.md](anc/README.md))

## Abstract

The Mostar index of a connected graph G is Mo(G) = sum over edges uv of |n_G(u,v) - n_G(v,u)|, where n_G(u,v) is the number of vertices closer to u than to v. Došlić et al. conjectured in 2018 that the complete split graph S_{n/3,2n/3} maximises Mo among graphs on n vertices. Chen, Liu, Ren and Wang recently proved that for every connected graph on n >= 3 vertices Mo(G) <= f(n) := max_{1<=a<=n-1} a(n-a)(n-a-1), with equality exactly for K_a joined to an independent set of n-a vertices, a = floor(n/3) or, when n = 2 (mod 3), a = floor(n/3)+1. We give a second, independent proof by a different method. It runs through the distance-free bound Mo**(G) = sum over edges uv of (n - 2 min{d(u),d(v)} + |N(u) ∩ N(v)|) of Werner, Pardey and Rautenbach, and shows that a Kelmans transformation applied to a suitably chosen pair of vertices never decreases Mo**, which reduces the problem to threshold graphs. Following the equality case through the shifts, we show that every graph on n >= 3 vertices, connected or not, with Mo**(G) = f(n) has a universal vertex. Together these settle the maximum of Mo**, which Werner listed as open; both facts can also be derived from the argument of Chen et al. We also study the maximum M(n,k) of Mo over connected graphs on n vertices with exactly k cut edges: we prove a lower bound for all n and 1 <= k <= n-3, prove by computer that it is exact whenever n-k <= 11, and conjecture that it is exact in general. An upper bound for this problem in a recent preprint does not hold, and we give a counterexample.

## What was proved first elsewhere, and what this paper adds

- The maximum Mostar index and its extremal graphs were proved first by N. Chen, M. Liu, Z. Ren and G. Wang, arXiv:2612.45132 (28 December 2026). This paper gives a second, independent proof by a different method (Kelmans shifting through the bound Mo**).
- The universal-vertex result for Mo** and the maximum of Mo** are proved here explicitly; as the paper notes, both can also be derived from the argument of Chen et al.
- The results on graphs with exactly k cut edges (Section 7) are new to our knowledge: the lower bound M(n,k) >= k(n-2) + F(n-k,k) for all n and 1 <= k <= n-3, a computer-assisted proof that it is exact whenever n-k <= 11, a conjecture that it is exact in general, and a counterexample to the upper bound in S. M. Hosamani, arXiv:2604.06839.

## Rerunning the computer checks

Requirements: Linux, gcc, Python 3, and nauty's geng (Debian/Ubuntu package `nauty`, binary `nauty-geng`).

    cd anc/cutedges
    gcc -O3 -o envelope envelope.c
    for m in 3 4 5 6 7 8 9 10; do nauty-geng -cq $m | ./envelope > env_m$m.txt; done
    python3 check_envelope.py 10

Full instructions for every check, including the m = 11 run and the checks of Sections 2 to 6, are in [anc/README.md](anc/README.md). Sections 2 to 6 of the paper do not depend on computation; Theorem 7.4 (the exact value for n-k <= 11) is computer-assisted.
