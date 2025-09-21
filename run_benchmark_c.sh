#!/bin/bash

# Fixed problem size (N = 10^8)
N=100000000
OUTFILE="bandwidth_scaling.csv"

# Create header for output file
echo "Threads,Bandwidth_GBps" > $OUTFILE

# Loop over thread counts from 1 to 18
for t in {1..18}; do
  export OMP_NUM_THREADS=$t
  export OMP_PLACES=cores
  export OMP_PROC_BIND=close

  echo "Running with $t threads..."
  
  # Run and extract bandwidth from output
  out=$(./assignment_7_c $N $t | grep Bandwidth)
  bw=$(echo $out | sed -n 's/.*Bandwidth=\([0-9.]*\) GB.*/\1/p')

  # Append result to CSV file
  echo "$t,$bw" >> $OUTFILE
done

echo "✅ Done. Results saved to $OUTFILE"
