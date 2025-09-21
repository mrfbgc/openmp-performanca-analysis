#!/bin/bash
# run_benchmark_3.sh
# Run ln2_parallel for 1 to 36 threads and record runtimes in CSV

set -e  # Exit on error

EXE=./assignment_7_3          # Executable name
OUT_CSV="results_ln2.csv"   # Output CSV file

# Set OpenMP thread affinity and pinning
export OMP_PLACES=cores
export OMP_PROC_BIND=close

# Write CSV header
echo "Threads,Time(s)" > $OUT_CSV

# Loop through 1 to 36 OpenMP threads
for t in $(seq 1 36); do
    export OMP_NUM_THREADS=$t

    # Warm-up to eliminate cold cache effect
    $EXE > /dev/null

    # Actual timed run
    TIME=$($EXE | grep "Runtime:" | awk '{print $2}')
    echo "$t,$TIME" | tee -a $OUT_CSV
done

echo "Benchmarking complete."
