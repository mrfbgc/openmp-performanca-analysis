#include <stdio.h>
#include <stdlib.h>
#include <omp.h>
#include <time.h>
#include <string.h>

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

void daxpy_parallel_inside(int N, double *a, double *b, double s, int repeat) {
    #pragma omp parallel
    {
        for (int r = 0; r < repeat; ++r) {
            #pragma omp for
            for (int i = 0; i < N; ++i)
                a[i] += s * b[i];
        }
    }
}

int main(int argc, char **argv) {
    if (argc < 4) {
        printf("Usage: %s <N> <threads> <mode: fused|inside>\n", argv[0]);
        return 1;
    }

    int N = atoi(argv[1]);
    int threads = atoi(argv[2]);
    char *mode = argv[3];

    double *a = aligned_alloc(64, N * sizeof(double));
    double *b = aligned_alloc(64, N * sizeof(double));
    double s = 2.5;

    omp_set_num_threads(threads);

    for (int i = 0; i < N; ++i) {
        a[i] = 1.0;
        b[i] = 2.0;
    }

    // Warm-up region to trigger thread pinning
    #pragma omp parallel
    {
        int tid = omp_get_thread_num();
    }

    int repeat = 1;
    double t0, t1;
    do {
        repeat *= 2;
        t0 = getTimeStamp();
        if (strcmp(mode, "fused") == 0)
            daxpy_fused(N, a, b, s, repeat);
        else if (strcmp(mode, "inside") == 0)
            daxpy_parallel_inside(N, a, b, s, repeat);
        else {
            fprintf(stderr, "Invalid mode: %s (use fused or inside)\n", mode);
            return 2;
        }
        t1 = getTimeStamp();
    } while ((t1 - t0) < 0.2);

    double time = t1 - t0;
    double gflops = (double)N * 2 * repeat / time * 1e-9;

    printf("N=%d, Threads=%d, Mode=%s, Time=%.3f, GFlop/s=%.3f\n", N, threads, mode, time, gflops);

    free(a);
    free(b);
    return 0;
}
