#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <time.h>

#define CACHE_LINE 64
#define STEPS 20000000ULL
#define REPEAT 10

typedef struct {
    uint64_t next;
    unsigned char padding[56];
} Node;

_Static_assert(sizeof(Node) == 64,
               "Ukuran node harus 64 byte");

volatile uint64_t sink;

double waktu() {
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return t.tv_sec + t.tv_nsec / 1e9;
}

uint64_t random64() {
    return ((uint64_t)rand() << 31)
           ^ (uint64_t)rand();
}

int main() {

    size_t ukuran_kb[] = {
        4, 8, 16, 32, 64,
        128, 256, 512,
        1024, 2048, 4096,
        8192, 16384, 32768,
        65536, 131072,
        262144, 524288
    };

    int jumlah = sizeof(ukuran_kb)
                 / sizeof(ukuran_kb[0]);

    srand(42);

    printf("Working_Set_KiB,Pengulangan,Waktu_ns\n");

    for (int k = 0; k < jumlah; k++) {

        size_t bytes = ukuran_kb[k] * 1024;
        size_t n = bytes / sizeof(Node);

        Node *a = NULL;

        if (posix_memalign(
                (void **)&a, CACHE_LINE, bytes) != 0) {
            fprintf(stderr, "Alokasi gagal\n");
            return 1;
        }

        for (size_t i = 0; i < n; i++) {
            a[i].next = i;
            a[i].padding[0] = 0;
        }

        // Algoritma Sattolo: membentuk satu siklus
        for (size_t i = n - 1; i > 0; i--) {

            size_t j = random64() % i;

            uint64_t temp = a[i].next;
            a[i].next = a[j].next;
            a[j].next = temp;
        }

        uint64_t idx = 0;

        // Warm-up
        for (uint64_t i = 0; i < STEPS; i++) {
            idx = a[idx].next;
        }

        sink = idx;

        // Pengukuran aktual
        for (int r = 0; r < REPEAT; r++) {

            double awal = waktu();

            for (uint64_t i = 0; i < STEPS; i++) {
                idx = a[idx].next;
            }

            double durasi = waktu() - awal;

            sink = idx;

            double ns = durasi * 1e9 / STEPS;

            printf("%zu,%d,%.6f\n",
                   ukuran_kb[k], r + 1, ns);

            fflush(stdout);
        }

        free(a);
    }

    return 0;
}
