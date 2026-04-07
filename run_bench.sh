#!/usr/bin/env bash
set -euo pipefail

make

echo "mode,n,threads,threshold,time_seconds" > results.csv

sizes=(10000 100000 1000000 5000000)
threads=(1 2 4 8)
threshold=1000

for n in "${sizes[@]}"; do
  t=$(./mergesort_seq "$n" 2>&1 >/dev/null)
  echo "seq,$n,1,NA,$t" | tee -a results.csv

  for th in "${threads[@]}"; do
    t=$(./mergesort_par "$n" "$th" "$threshold" 2>&1 >/dev/null)
    echo "par,$n,$th,$threshold,$t" | tee -a results.csv
  done
done