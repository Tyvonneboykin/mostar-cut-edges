# The maximum Mostar index of graphs with a given number of cut edges

Tyvonne Boykin, Von Base Enterprises. This repository holds two papers. The first appeared on 29 December 2026. The second appeared the same day and was extended twice on 30 December 2026 and corrected on 31 December 2026.

## New: the cut-edge formula for every n, and all extremal graphs

- Paper: [mostar_cut_edges_all_n.pdf](mostar_cut_edges_all_n.pdf) (27 pages, fourth version, 31 December 2026), LaTeX source: [mostar_cut_edges_all_n.tex](mostar_cut_edges_all_n.tex)

Let M(n,k) be the largest Mostar index of a connected graph on n vertices with exactly k cut edges. The paper proves

    M(n,k) = k(n-2) + F(n-k,k)   for all n and 1 <= k <= n-3,

where F(m,K) is an explicit maximum over complete split graphs on m vertices. This was Conjecture 7.5 of the first paper below, which this paper turns into a theorem. The proof covers every size and is by hand, except for a short finite check of integer inequalities ([lemmaV_small.py](anc/allsizes/lemmaV_small.py), Table 1 of the paper). For n-k >= 7 the paper also shows that the maximum is attained with a clique of between floor((n-k+1)/3) and (n-k)/2 vertices, and with the k pendant edges at a vertex of the independent set.

New in the third version (Theorem 1.3, Section 5): the complete list of the graphs that attain M(n,k). Put m = n-k. For m >= 8 they are

- complete split graphs on m vertices (a clique of a vertices joined to b = m-a independent vertices, for the one or two optimal values of a) with the k pendant edges at independent vertices: all at one vertex if k >= b, and spread in any way if k < b;
- if m is even and k >= (m/2)(m/2 - 1), one more graph: the split graph with a = b = m/2 with one clique edge deleted, and all pendant edges at one independent vertex.

For m <= 7 the list has a few more cases. The proof is by hand; the check programs are in [anc/extremal/](anc/extremal/).

The 10-page version of 29 December proved the case n-k >= 12 by hand and used the computer enumeration of the first paper ([anc/cutedges/](anc/cutedges/)) for n-k <= 11. That enumeration is now only an independent check. The earlier versions are in this repository's history (commits 7d9059f and cc91cc5). Further checks: [anc/allsizes/](anc/allsizes/).

Status: the proofs were developed largely with Claude, an AI model made by Anthropic, and the proofs of the formula and of the list of extremal graphs were checked by separate instances of Claude. The work has not yet been peer reviewed.

## First paper: A Kelmans-shifting proof of the maximum Mostar index, and graphs with given cut edges

- Paper: [mostar_max_v4_cutedges.pdf](mostar_max_v4_cutedges.pdf) (12 pages), LaTeX source: [mostar_max_v4_cutedges.tex](mostar_max_v4_cutedges.tex)
- Code and data for the computer checks: [anc/](anc/) (see [anc/README.md](anc/README.md))

### Abstract of the first paper

The Mostar index of a connected graph G is Mo(G) = sum over edges uv of |n_G(u,v) - n_G(v,u)|, where n_G(u,v) is the number of vertices closer to u than to v. Došlić et al. conjectured in 2018 that the complete split graph S_{n/3,2n/3} maximises Mo among graphs on n vertices. Chen, Liu, Ren and Wang recently proved that for every connected graph on n >= 3 vertices Mo(G) <= f(n) := max_{1<=a<=n-1} a(n-a)(n-a-1), with equality exactly for K_a joined to an independent set of n-a vertices, a = floor(n/3) or, when n = 2 (mod 3), a = floor(n/3)+1. We give a second, independent proof by a different method. It runs through the distance-free bound Mo**(G) = sum over edges uv of (n - 2 min{d(u),d(v)} + |N(u) ∩ N(v)|) of Werner, Pardey and Rautenbach, and shows that a Kelmans transformation applied to a suitably chosen pair of vertices never decreases Mo**, which reduces the problem to threshold graphs. Following the equality case through the shifts, we show that every graph on n >= 3 vertices, connected or not, with Mo**(G) = f(n) has a universal vertex. Together these settle the maximum of Mo**, which Werner listed as open; both facts can also be derived from the argument of Chen et al. We also study the maximum M(n,k) of Mo over connected graphs on n vertices with exactly k cut edges: we prove a lower bound for all n and 1 <= k <= n-3, prove by computer that it is exact whenever n-k <= 11, and conjecture that it is exact in general. An upper bound for this problem in a recent preprint does not hold, and we give a counterexample.

## What was proved first elsewhere, and what these papers add

- The maximum Mostar index and its extremal graphs were proved first by Y. Li, [Hexagon 2612.08418v1](https://hexagonmath.org/2612.08418v1) (26 December 2026), and by N. Chen, M. Liu, Z. Ren and G. Wang, arXiv:2612.45132 (28 December 2026). Public priority belongs to them. The first paper gives another proof by a different method (Kelmans shifting through the bound Mo**).
- The universal-vertex result for Mo** and the maximum of Mo** are proved explicitly in the first paper; both also follow from Theorem 2 of Li, which gives more, and can be derived from the argument of Chen et al.
- That the upper bound in S. M. Hosamani, arXiv:2604.06839, fails was first made public on 27 November 2026 by the GitHub user vmoney12 ([math-conjecture-hunts](https://github.com/vmoney12/math-conjecture-hunts), folder chemical-indices/hosamani-mostar-cut-edges), with a counterexample and the exact values of M(n,k) for n <= 10.
- Correction, 31 December 2026: the first paper and the first three versions of the second paper named only Chen et al. as first and presented the counterexample without this credit. The current version of the second paper is correct; the first paper is kept as it was posted.
- The results on graphs with exactly k cut edges are new to our knowledge: the lower bound M(n,k) >= k(n-2) + F(n-k,k) for all n and 1 <= k <= n-3 and a computer-assisted proof that it is exact whenever n-k <= 11 (first paper, Section 7), the proof that it is exact for all n-k >= 3 (new paper; it uses the idea of Chen et al. to order the vertices by degree and count triangles), and the list of all extremal graphs for 1 <= k <= n-3 (new paper, Theorem 1.3).

## Rerunning the computer checks

Requirements: Linux, gcc, Python 3, and nauty's geng (Debian/Ubuntu package `nauty`, binary `nauty-geng`).

    cd anc/cutedges
    gcc -O3 -o envelope envelope.c
    for m in 3 4 5 6 7 8 9 10; do nauty-geng -cq $m | ./envelope > env_m$m.txt; done
    python3 check_envelope.py 10

Full instructions for every check, including the m = 11 run and the checks of Sections 2 to 6, are in [anc/README.md](anc/README.md). Sections 2 to 6 of the first paper do not depend on computation; Theorem 7.4 (the exact value for n-k <= 11) is computer-assisted; the new paper proves it without that enumeration. The checks for the new paper run with `sh anc/allsizes/run_checks.sh WORKDIR` and `sh anc/extremal/run_checks.sh WORKDIR`.
