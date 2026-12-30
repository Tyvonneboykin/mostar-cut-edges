#!/bin/sh
# Runs every check in this folder. Usage: sh run_checks.sh WORKDIR   (about 15 minutes on 3 cores, WORKDIR must be writable)
set -e
here=$(cd "$(dirname "$0")" && pwd); w=$1; mkdir -p "$w"; cd "$w"
gcc -O3 -o gen "$here/../main/gen.c"; gcc -O3 -o check_configurations "$here/check_configurations.c" -lm
gcc -O3 -march=native -o anneal_configurations "$here/anneal_configurations.c" -lm; gcc -O3 -march=native -o anneal_graphs "$here/anneal_graphs.c" -lm
for s in lemmaV_small lemmaV_large lemma_gamma corollary_range; do python3 "$here/$s.py" > $s.txt; done
./gen 1 - g1.bin; for n in 2 3 4 5 6 7 8; do ./gen $n g$((n-1)).bin g$n.bin; done
for m in 5 6 7 8; do ./check_configurations $m; done > check_configurations.txt
for m in 5 6 7 8 9 10 12 14; do for K in 1 2 3 4 $((m/2)) $m $((2*m)) $((m-1)); do echo "$m $K"; done; done | sort -n | uniq > jobs1
xargs -P 3 -L 1 sh -c './anneal_configurations $0 $1 6 200000 0' < jobs1 | sort > anneal_configurations.txt
xargs -P 3 -L 1 sh -c './anneal_configurations $0 $1 6 200000 1' < jobs1 | sort > anneal_configurations_three_layers.txt
for m in 12 13 14 15 16 18 20 22 24 26; do for K in 1 2 3 $((m/4)) $((m/3)) $((m/2)) $((2*m/3)) $((m-3)) $m $((3*m/2)) $((3*m)); do echo "$m $K"; done; done | sort -n | uniq > jobs2
xargs -P 3 -L 1 sh -c './anneal_graphs $0 $1 0 6 150000 1' < jobs2 | sort > anneal_graphs.txt
echo "violations (should be 0): $(cat *.txt | grep -c VIOL)"
