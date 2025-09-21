#include <stdio.h>
#include <omp.h>
#include <math.h>

// Simple timestamp function using OpenMP wall time
double getTimeStamp() {
    return omp_get_wtime();
}

// Compute ln(2) using midpoint rule integration
double compute_ln2(int N) {
    double sum = 0.0;
    double delta_x = 1.0 / (double)N;

    // Parallel for loop with reduction on sum
    #pragma omp parallel for reduction(+:sum)
    for (int i = 0; i < N; ++i) {
        double x = (i + 0.5) * delta_x;
        sum += 1.0 / (1.0 + x);
    }

    return sum * delta_x;
}

int main() {
    int N = 100000000;  // Large number of intervals
    double ln2, start, end;

    start = getTimeStamp();
    ln2 = compute_ln2(N);
    end = getTimeStamp();

    printf("OMP_NUM_THREADS = %d\n", omp_get_max_threads());
    printf("Approximated ln(2) = %.15f\n", ln2);
    printf("Runtime: %.6f s\n", end - start);

    return 0;
}
