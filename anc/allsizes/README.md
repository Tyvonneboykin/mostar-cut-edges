# Checks for "The maximum Mostar index of graphs with a given number of cut edges" (all sizes)

`sh run_checks.sh WORKDIR` runs everything in this folder (about a minute on 3 cores; needs gcc and Python 3). Our outputs are in results/.

- lemmaV_small.py: the finite check used in the proof (Lemma 3.7, core sizes 5 to 11); its output is Table 1 of the paper.
- lemmaV_large.py, lemma_gamma.py, corollary_range.py: numerical checks of Lemma 3.7 for m >= 12, Lemma 3.8 and Corollary 1.2.
- check_configurations.c (with theta.h): Lemmas 3.4 and 3.5 and the final bound on every connected graph with 5 to 8 vertices.
- anneal_configurations.c (with theta.h): random search for a configuration above the bound; none found. The runs in
  results/anneal_configurations_three_layers.txt force three non-empty layers.
- anneal_graphs.c: random search for a weighted graph with 12 to 26 vertices above the bound; none found.

Only lemmaV_small.py is part of the proof. The exhaustive enumeration for cores with at most 11 vertices is in ../cutedges/; the proof no longer needs it.
