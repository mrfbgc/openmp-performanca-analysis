#!/bin/bash

# Array of loop sizes (N) — logarithmic progression
Ns=(100 316 1000 3162 10000 31622 100000 316228 1000000 3162277 10000000 31622776 100000000)
threads=18
outfile="results_compare.csv"

# Write CSV header
echo "N,Threads,Mode,Time,GFLOP" > $outfile

# Fix CPU frequency to 2.0 GHz using likwid (optional)
if command -v likwid-setFrequencies &> /dev/null; then
  echo "Setting CPU frequency to 2.0 GHz"
  likwid-setFrequencies -g 0 -c 0-35 -f 2.0GHz
fi

# Set OpenMP environment
export OMP_NUM_THREADS=$threads
export OMP_PLACES=cores
export OMP_PROC_BIND=close

# Loop over N and both execution modes: fused and inside
for N in "${Ns[@]}"; do
  for mode in fused inside; do
    echo "Running: N=$N Threads=$threads Mode=$mode"
    
    # Run benchmark and extract the output
    output=$(./assignment_7_b $N $threads $mode | grep GFlop)
    
    # Parse time and GFLOP/s from output
    time=$(echo $output | sed -n 's/.*Time=\([0-9.]*\).*/\1/p')
    gflops=$(echo $output | sed -n 's/.*GFlop\/s=\([0-9.]*\).*/\1/p')

    # Append to CSV file
    echo "$N,$threads,$mode,$time,$gflops" >> $outfile
  done
done

echo "Benchmark complete. Results saved to: $outfile"
