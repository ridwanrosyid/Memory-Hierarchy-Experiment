
# Memory Hierarchy Experiment

## Research Title

Pengaruh Pola Akses Data terhadap Kinerja Hierarki Memori pada Lingkungan Virtual x86-64

## Authors

- Mohammad Nurdiansyah
- Muhammad Ridwan Rosyid
- Fachrezi Nugraha

Computer Science, Universitas Yatsi Madani, Indonesia.

## Research Overview

This study investigates the impact of data access patterns on memory hierarchy performance in a virtualized x86-64 environment using four computational experiments implemented in C.

## Experiments

| Experiment | Description | Measurements |
|---|---|---:|
| E1 | Row-major and column-major matrix traversal | 50 |
| E2 | Strided memory access | 110 |
| E3 | Pointer chasing latency | 180 |
| E4 | Matrix multiplication and loop optimization | 60 |
| Total | | 400 |

## Experimental Environment

- Platform: Google Colab
- Architecture: x86-64
- Programming language: C
- Compiler: GCC
- Compiler flags: -O2 -fno-tree-vectorize
- Execution: Single-thread
- Timer: CLOCK_MONOTONIC
- Data analysis: Python and Pandas
- Visualization: Matplotlib

Detailed system specifications are provided in spesifikasi_perangkat.txt.

## Source Code

- matrix_sum.c
- stride_access.c
- pointer_chasing.c
- matrix_multiplication.c

## Research Data

This repository provides raw experimental measurements, statistical summaries, and research figures.

All reported experimental results are based on measurements conducted in Google Colab.

## Reproduction Instructions

Compile and execute the programs using GCC:

```bash
gcc -O2 -fno-tree-vectorize matrix_sum.c -o matrix_sum -lm
./matrix_sum

gcc -O2 -fno-tree-vectorize stride_access.c -o stride_access
./stride_access

gcc -O2 -fno-tree-vectorize pointer_chasing.c -o pointer_chasing
./pointer_chasing

gcc -O2 -fno-tree-vectorize matrix_multiplication.c -o matrix_multiplication -lm
./matrix_multiplication
```

Performance measurements may vary depending on hardware, virtualization, and runtime conditions.

## Research Figures

### Experiment 1 - Matrix Traversal

![Experiment 1](Gambar_1_Eksperimen_Matriks.png)

### Experiment 2 - Strided Access

![Experiment 2](Gambar_2_Eksperimen_Stride.png)

### Experiment 3 - Memory Latency

![Experiment 3](Gambar_3_Eksperimen_Latensi.png)

### Experiment 4 - Matrix Multiplication

![Experiment 4](Gambar_4_Eksperimen_Perkalian.png)

## Limitations

The experiments were conducted in a virtualized environment. Hardware cache misses were not directly measured, and absolute performance results should not be generalized to other systems.

## Publication Status

Research manuscript prepared for submission to Jurnal Pustaka Data.

## Contact

Muhammad Ridwan Rosyid
Universitas Yatsi Madani
