#!/bin/bash

Ns=(10 16 25 40 63 100 158 251 398 631 1000 1584 2511 3981 6309 10000 15848 25118 39810 63095 100000 158489 251188 398107 630957 1000000 1584893 2511886 3981071 6309573 10000000 15848931 25118864 39810717 63095734 100000000)
threads=(1 2 4 8 12 18)

echo "N,Threads,Time,GFLOP/s" > results.csv

for t in "${threads[@]}"; do
  export OMP_NUM_THREADS=$t
  export KMP_AFFINITY=granularity=fine,compact,1,0

  for n in "${Ns[@]}"; do
    output=$(./daxpy_omp $n $t | tail -1)
    echo "$output" >> results.csv
  done
done
