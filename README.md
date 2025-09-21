# Assignment 7 – Programming Techniques for Supercomputers

This project contains implementations and benchmarks related to high-performance computing (HPC) using OpenMP.
The tasks focus on parallelization strategies, memory bandwidth analysis, and scalability experiments.
Specifically, the project benchmarks the DAXPY kernel under different OpenMP parallelization schemes and approximates the natural logarithm of 2 using numerical integration.

## Contents
- `assignment_7_a.c`  
- `assignment_7_b.c`  
- `assignment_7_c.c`  
- `assignment_7_3.c`  
- `run_benchmark_a.sh`  
- `run_benchmark_b.sh`  
- `run_benchmark_c.sh`  
- `run_benchmark_3.sh`  
- `assignment_7.pdf` (assignment report)

---

## Task 1 – DAXPY Benchmark (Basic OpenMP Parallelization)
**File:** `assignment_7_a.c`  
**Script:** `run_benchmark_a.sh`

- Implements the DAXPY kernel (`a[i] += s * b[i]`) with OpenMP parallelization.  
- Program is executed for different vector sizes (`N`) and thread counts.  
- The repetition factor (`repeat`) is dynamically increased until the runtime exceeds 0.2 seconds.  
- `run_benchmark_a.sh`:  
  - Tests a logarithmic range of `N` values.  
  - Runs with `threads = {1, 2, 4, 8, 12, 18}`.  
  - Stores results in `results.csv`.  

---

## Task 2 – Fused vs. Inside Parallelization
**File:** `assignment_7_b.c`  
**Script:** `run_benchmark_b.sh`

- Two different OpenMP approaches are compared:  
  - **Fused:** Parallel region outside, loop inside (`daxpy_fused`).  
  - **Inside:** Parallel region inside, repetition loop within parallel block (`daxpy_parallel_inside`).  
- `run_benchmark_b.sh`:  
  - Uses a fixed thread count (18).  
  - Runs both execution modes for multiple values of `N`.  
  - Saves results in `results_compare.csv`.  
  - Performance can be visualized with plotting.  

---

## Task 3 – Memory Bandwidth Scaling
**File:** `assignment_7_c.c`  
**Script:** `run_benchmark_c.sh`

- Fixed problem size: `N = 10^8`.  
- Measures DAXPY performance in terms of memory bandwidth (GB/s).  
- Each configuration is repeated 5 times, and the best result is selected.  
- Bandwidth is calculated as:  
  ```
  24 bytes per iteration (2 loads + 1 store)
  bandwidth = total_bytes / runtime
  ```
- `run_benchmark_c.sh`:  
  - Varies thread count from 1 to 18.  
  - Stores results in `bandwidth_scaling.csv`.  

---

## Task 4 – ln(2) Approximation with OpenMP
**File:** `assignment_7_3.c`  
**Script:** `run_benchmark_3.sh`

- Approximates ln(2) using the midpoint rule integration:  
  \[
  \ln(2) = \int_0^1 \frac{1}{1+x} dx
  \]
- Parallelized with OpenMP reduction.  
- `run_benchmark_3.sh`:  
  - Runs with 1 to 36 threads.  
  - Records runtimes in `results_ln2.csv`.  

---

## Outputs
- `results.csv` → Task 1 (basic DAXPY benchmark)  
- `results_compare.csv` → Task 2 (fused vs. inside comparison)  
- `bandwidth_scaling.csv` → Task 3 (memory bandwidth scaling)  
- `results_ln2.csv` → Task 4 (ln(2) parallel speedup)  

---

## Compilation & Execution
First, compile all `.c` files:
```bash
gcc -O3 -fopenmp assignment_7_a.c -o daxpy_omp
gcc -O3 -fopenmp assignment_7_b.c -o assignment_7_b
gcc -O3 -fopenmp assignment_7_c.c -o assignment_7_c
gcc -O3 -fopenmp assignment_7_3.c -o assignment_7_3
```

Then run the benchmark scripts:
```bash
./run_benchmark_a.sh
./run_benchmark_b.sh
./run_benchmark_c.sh
./run_benchmark_3.sh
```

---

## License
This project is licensed under the MIT License.

---

## Author
Mehmet Arif Bagci - mehmet.a.bagc@fau.de
