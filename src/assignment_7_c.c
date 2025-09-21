#include <stdio.h>
#include <stdlib.h>
#include <omp.h>
#include <time.h>
#include <string.h>

#define N_RUNS 5
#define MIN_RUNTIME 0.2  // seconds

double getTimeStamp() {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec + ts.tv_nsec * 1.0e-9;
}

void daxpy_fused(int N, double *a, double *b, double s, int repeat) {
    for (int r = 0; r < repeat; ++r) {
        #pragma omp parallel for
        for (int i = 0; i < N; ++i)
            a[i] += s * b[i];
    }
}

void initialize_vectors(double *a, double *b, int N) {
    for (int i = 0; i < N; ++i) {
        a[i] = 1.0;
        b[i] = 2.0;
    }
}

int main(int argc, char **argv) {
    if (argc < 3) {
        printf("Usage: %s <N> <threads>\n", argv[0]);
        return 1;
    }

    int N = atoi(argv[1]);
    int threads = atoi(argv[2]);
    omp_set_num_threads(threads);

    double *a = aligned_alloc(64, N * sizeof(double));
    double *b = aligned_alloc(64, N * sizeof(double));
    double s = 2.5;

    // Warm-up to ensure thread pinning
    #pragma omp parallel
    {
        int tid = omp_get_thread_num();
    }

    double best_time = 1e9;
    int best_repeat = 0;

    for (int run = 0; run < N_RUNS; ++run) {
        initialize_vectors(a, b, N);
        int repeat = 1;
        double t0, t1;

        do {
            repeat *= 2;
            initialize_vectors(a, b, N);
            t0 = getTimeStamp();
            daxpy_fused(N, a, b, s, repeat);
            t1 = getTimeStamp();
        } while ((t1 - t0) < MIN_RUNTIME);

        double time = t1 - t0;
        if (time < best_time) {
            best_time = time;
            best_repeat = repeat;
        }
    }

    // 24 bytes per iteration (2 loads + 1 store)
    double bytes = (double)N * best_repeat * 24;
    double bandwidth = bytes / best_time / 1e9;

    printf("N=%d, Threads=%d, Time=%.3f s, Bandwidth=%.2f GB/s\n",
           N, threads, best_time, bandwidth);

    free(a);
    free(b);
    return 0;
}
