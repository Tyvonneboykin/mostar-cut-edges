#!/bin/sh
# Usage: sh run_checks.sh WORKDIR   (WORKDIR must be writable and allow running programs)
set -e
here=$(cd "$(dirname "$0")" && pwd); w=$1; mkdir -p "$w"; cd "$w"
for p in check_cores check_spreads check_structure; do g++ -O3 -march=native -o $p "$here/$p.cpp"; done
python3 "$here/compare_counts.py" "$here/../cutedges/data" > compare_counts.txt
python3 "$here/check_optimal_a.py" > check_optimal_a.txt
for j in "3 30" "4 24" "5 20" "6 14" "7 8" "8 5"; do set -- $j; echo "m=$1, k<=$2"; nauty-geng -cq $1 | ./check_spreads $2; done > check_spreads.txt
for m in 5 6 7 8; do echo "m=$m"; nauty-geng -cq $m | ./check_structure 24; done > check_structure.txt
seq 0 3 | xargs -P 4 -I{} sh -c 'nauty-geng -cq 9 {}/4 | ./check_structure 24 > s9_{}.txt'; echo "m=9 (four parts)" >> check_structure.txt; cat s9_?.txt >> check_structure.txt
for m in 8 9; do echo "m=$m"; nauty-geng -cq $m | ./check_cores 24; done > check_cores.txt
seq 0 3 | xargs -P 4 -I{} sh -c 'nauty-geng -cq 10 {}/4 | ./check_cores 24 > c10_{}.txt'; echo "m=10 (four parts)" >> check_cores.txt; cat c10_?.txt >> check_cores.txt
echo "problems (should be 0): $(cat *.txt | grep -c 'OTHER\|ABOVE\|BAD\|MISMATCH\|UNEXPECTED\|ERROR\|MAX BUT')"
