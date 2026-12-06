#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

volatile double sink;

double waktu() {
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return t.tv_sec + t.tv_nsec / 1e9;
}

double row_major(double *a, int n) {
    double sum = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            sum += a[(size_t)i * n + j];
        }
    }
    return sum;
}

double column_major(double *a, int n) {
    double sum = 0;
    for (int j = 0; j < n; j++) {
        for (int i = 0; i < n; i++) {
            sum += a[(size_t)i * n + j];
        }
    }
    return sum;
}

int main() {
    int ukuran[] = {256, 512, 1024, 2048, 4096};
    int pengulangan = 10;

    printf("N,Pengulangan,Row_ms,Column_ms\n");

    for (int k = 0; k < 5; k++) {
        int n = ukuran[k];
        size_t total = (size_t)n * n;

        double *a = malloc(total * sizeof(double));
        if (a == NULL) {
            fprintf(stderr, "Alokasi memori gagal\n");
            return 1;
        }

        for (size_t i = 0; i < total; i++) {
            a[i] = (double)(i % 100);
        }

        // Warm-up
        sink = row_major(a, n);
        sink = column_major(a, n);

        for (int r = 0; r < pengulangan; r++) {
            double awal, row, col, s1, s2;

            if (r % 2 == 0) {
                awal = waktu();
                s1 = row_major(a, n);
                row = (waktu() - awal) * 1000;
                sink = s1;

                awal = waktu();
                s2 = column_major(a, n);
                col = (waktu() - awal) * 1000;
                sink = s2;
            } else {
                awal = waktu();
                s2 = column_major(a, n);
                col = (waktu() - awal) * 1000;
                sink = s2;

                awal = waktu();
                s1 = row_major(a, n);
                row = (waktu() - awal) * 1000;
                sink = s1;
            }

            if (fabs(s1 - s2) > 1e-6) {
                fprintf(stderr, "Hasil tidak sama\n");
                free(a);
                return 1;
            }

            printf("%d,%d,%.6f,%.6f\n",
                   n, r + 1, row, col);
        }

        free(a);
    }

    return 0;
}
