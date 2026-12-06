#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <time.h>

volatile uint64_t sink;

double waktu() {
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return t.tv_sec + t.tv_nsec / 1e9;
}

uint64_t akses_stride(int32_t *a, size_t n, size_t s) {
    uint64_t sum = 0;

    for (size_t offset = 0; offset < s; offset++) {
        for (size_t i = offset; i < n; i += s) {
            sum += a[i];
        }
    }

    return sum;
}

int main() {
    size_t n = (size_t)1 << 25;

    int stride[] = {
        1, 2, 4, 8, 16, 32,
        64, 128, 256, 1024, 4096
    };

    int32_t *a = malloc(n * sizeof(int32_t));

    if (a == NULL) {
        fprintf(stderr, "Alokasi memori gagal\n");
        return 1;
    }

    uint64_t expected = 0;

    for (size_t i = 0; i < n; i++) {
        a[i] = i % 100;
        expected += a[i];
    }

    printf("Stride,Pengulangan,Waktu_ns\n");

    for (int k = 0; k < 11; k++) {
        size_t s = stride[k];

        // Warm-up
        sink = akses_stride(a, n, s);

        for (int r = 0; r < 10; r++) {
            double awal = waktu();

            uint64_t sum = akses_stride(a, n, s);

            double durasi = waktu() - awal;
            sink = sum;

            if (sum != expected) {
                fprintf(stderr, "Hasil tidak sesuai\n");
                free(a);
                return 1;
            }

            double ns = durasi * 1e9 / n;

            printf("%zu,%d,%.6f\n", s, r + 1, ns);
        }
    }

    free(a);

    return 0;
}
