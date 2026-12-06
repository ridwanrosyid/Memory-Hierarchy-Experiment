#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
#include <time.h>

volatile double sink;

double waktu() {
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return t.tv_sec + t.tv_nsec / 1e9;
}

int min(int a, int b) {
    return a < b ? a : b;
}

// Metode 1: IJK
void ijk(double *A, double *B, double *C, int n) {
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            for (int k = 0; k < n; k++)
                C[i*n+j] += A[i*n+k] * B[k*n+j];
}

// Metode 2: IKJ
void ikj(double *A, double *B, double *C, int n) {
    for (int i = 0; i < n; i++)
        for (int k = 0; k < n; k++)
            for (int j = 0; j < n; j++)
                C[i*n+j] += A[i*n+k] * B[k*n+j];
}

// Metode 3 dan 4: Tiling
void tiling(double *A, double *B, double *C,
            int n, int block) {

    for (int ii = 0; ii < n; ii += block)
        for (int kk = 0; kk < n; kk += block)
            for (int jj = 0; jj < n; jj += block)

                for (int i = ii;
                     i < min(ii+block,n); i++)

                    for (int k = kk;
                         k < min(kk+block,n); k++)

                        for (int j = jj;
                             j < min(jj+block,n); j++)

                            C[i*n+j] +=
                            A[i*n+k] * B[k*n+j];
}

void jalankan(int metode, double *A, double *B,
              double *C, int n) {

    if (metode == 0)
        ijk(A,B,C,n);
    else if (metode == 1)
        ikj(A,B,C,n);
    else if (metode == 2)
        tiling(A,B,C,n,32);
    else
        tiling(A,B,C,n,64);
}

int main() {

    int ukuran[] = {256, 512, 1024};

    const char *nama[] = {
        "IJK", "IKJ", "Tiling32", "Tiling64"
    };

    printf("N,Metode,Pengulangan,Waktu_ms\n");

    for (int u = 0; u < 3; u++) {

        int n = ukuran[u];

        size_t total = (size_t)n * n;
        size_t bytes = total * sizeof(double);

        double *A = malloc(bytes);
        double *B = malloc(bytes);
        double *C = malloc(bytes);
        double *ref = calloc(total, sizeof(double));

        if (!A || !B || !C || !ref) {
            fprintf(stderr, "Alokasi gagal\n");
            free(A);
            free(B);
            free(C);
            free(ref);
            return 1;
        }

        for (size_t i = 0; i < total; i++) {
            A[i] = (double)(i % 13) / 13.0;
            B[i] = (double)(i % 17) / 17.0;
        }

        // Hasil referensi
        ijk(A,B,ref,n);

        // Warm-up setiap metode
        for (int m = 0; m < 4; m++) {
            memset(C,0,bytes);
            jalankan(m,A,B,C,n);
            sink = C[0];
        }

        // Lima kali pengulangan
        for (int r = 0; r < 5; r++) {

            for (int t = 0; t < 4; t++) {

                // Rotasi urutan metode
                int m = (t + r) % 4;

                memset(C,0,bytes);

                double awal = waktu();

                jalankan(m,A,B,C,n);

                double durasi =
                    (waktu() - awal) * 1000;

                double checksum = 0;

                for (size_t i = 0; i < total; i++) {

                    if (!isfinite(C[i]) ||
                        fabs(C[i]-ref[i]) >
                        1e-8 * (1.0 + fabs(ref[i]))) {

                        fprintf(stderr,
                                "Hasil tidak sesuai\n");

                        free(A);
                        free(B);
                        free(C);
                        free(ref);
                        return 1;
                    }

                    checksum += C[i];
                }

                sink = checksum;

                printf("%d,%s,%d,%.6f\n",
                       n,nama[m],r+1,durasi);

                fflush(stdout);
            }
        }

        free(A);
        free(B);
        free(C);
        free(ref);
    }

    return 0;
}
