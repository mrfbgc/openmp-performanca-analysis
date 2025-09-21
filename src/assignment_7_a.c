#include <stdio.h>
#include <stdlib.h>
#include <omp.h>
#include <time.h>

double getTimeStamp() {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec + ts.tv_nsec * 1.0e-9;
}

void daxpy(int N, double *a, double *b, double s, int repeat) {
    for (int r = 0; r < repeat; ++r) {
        #pragma omp parallel for
        for (int i = 0; i < N; ++i)
            a[i] += s * b[i];
    }
}

int main(int argc, char **argv) {
    if (argc < 3) {
        printf("Usage: %s <N> <threads>\n", argv[0]);
        return 1;
    }

    int N = atoi(argv[1]);
    int threads = atoi(argv[2]);
    double *a = aligned_alloc(64, N * sizeof(double));
    double *b = aligned_alloc(64, N * sizeof(double));
    double s = 2.5;

    omp_set_num_threads(threads);

    for (int i = 0; i < N; ++i) {
        a[i] = 1.0;
        b[i] = 2.0;
    }

    // Warm-up parallel region to trigger thread pinning
    #pragma omp parallel
    {
        int tid = omp_get_thread_num();
    }

    int repeat = 1;
    double t0, t1;
    do {
        repeat *= 2;
        t0 = getTimeStamp();
        daxpy(N, a, b, s, repeat);
        t1 = getTimeStamp();
    } while ((t1 - t0) < 0.2);

    double time = t1 - t0;
    double flops = (double)N * 2 * repeat / time;
    printf("N=%d, Threads=%d, Time=%.3f s, Performance=%.3f GFlop/s\n", N, threads, time, flops * 1e-9);

    free(a); free(b);
    return 0;
}
