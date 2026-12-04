# SAXPY Benchmark Results

**Demo Link:** https://youtu.be/crYi691GeVM
 

We ran the C and x86-64 NASM implementations of SAXPY on two machines. Yasuda completed the benchmark at `2^28` elements, and Mejia completed it at `2^27` elements on a machine with 4 GB of RAM.

Each table reports the average execution time in milliseconds over 30 timed calls per kernel at each vector size. Timing covered only the kernel call. Memory allocation, input initialization, printing, and correctness checks took place outside the timed interval.

## Benchmark Results - Yasuda

| Vector size | Elements | C average (ms) | NASM average (ms) |
| --- | ---: | ---: | ---: |
| 2^20 | 1,048,576 | 3.667283 | 0.536243 |
| 2^24 | 16,777,216 | 63.637313 | 12.601250 |
| 2^28 | 268,435,456 | 1056.994427 | 203.539707 |

### Performance Analysis

Both kernels took longer as the vector size increased. NASM recorded the lower average execution time at all three sizes. At `2^28` elements, C averaged 1056.99 ms per call, while NASM averaged 203.54 ms. 

### Correctness

Both kernels produced the expected sample outputs of 13.0, 16.0, and 19.0. The C output passed the expected-value check at every benchmark size, and the NASM output matched C at every index, including all 268,435,456 elements at `2^28`.

### Correctness Evidence

![Yasuda's console output showing the C and NASM correctness checks](docs/Yasuda_Correctness_Evidence.png)

## Benchmark Results - Mejia

Mejia ran the same kernels using the Debug x64 configuration in Visual Studio.

| Vector size | Elements | C average (ms) | NASM average (ms) |
| --- | ---: | ---: | ---: |
| 2^20 | 1,048,576 | 2.850433 | 1.507860 |
| 2^24 | 16,777,216 | 56.915550 | 29.251113 |
| 2^27 | 134,217,728 | 291.621747 | 159.327253 |

### Performance Analysis

NASM recorded the lower average execution time at all three sizes in this Debug x64 run. As the vector size increased from `2^20` to `2^27` elements, the C average rose from 2.85 ms to 291.62 ms per call, while the NASM average rose from 1.51 ms to 159.33 ms.

### Correctness

Both kernels produced the expected sample outputs of 13.0, 16.0, and 19.0. At each benchmark size, the program displayed the first ten elements of both output vectors and checked every element. All three C checks passed, and NASM matched C at every index, including all 134,217,728 elements at `2^27`.

### Correctness Evidence

![Mejia's console output showing the C and NASM correctness checks](docs/Mejia_Correctness_Evidence.png)
