# Checks for the list of extremal graphs (Theorem 1.3, Section 5)

`sh run_checks.sh WORKDIR` runs everything here except the m = 11 run (a few minutes on 4 cores; needs g++, Python 3 and nauty's `nauty-geng`). Our outputs are in results/; results/check_cores_m11.txt summarises a separate run of check_cores.cpp over all 902,818,087 graphs with m = 11 (`nauty-geng -cq 11 r/40 | ./check_cores 24` for r = 0..39). None of this is part of the proof.

- check_cores.cpp: for every 2-edge-connected graph H read from standard input, every x and every 1 <= K <= 24, lists the cases with W(H,x,K) = F(m,K). It prints OTHER for a case that is not in Theorem 1.3 and ABOVE for a value above F; neither occurs. (For m <= 7 it is replaced by check_spreads.cpp, which also covers pendant vertices at the clique.)
- check_spreads.cpp: every 2-edge-connected H with 3 to 8 vertices and every distribution of k pendant vertices on it; equality holds exactly for the cases of Theorem 1.3.
- check_structure.cpp: every connected graph with 5 to 9 vertices; compares the graphs with equality in Lemma 3.4 with the structure found in the proof of Proposition 5.3.
- compare_counts.py: compares the number of extremal graphs for n <= 11 in ../cutedges/data with Theorem 1.3.
- check_optimal_a.py: Proposition 5.1 for m <= 120.
