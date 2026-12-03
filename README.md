## Disclaimer
WE removed the other values, like 2^30, since our machines could only consistently handle 2^28, and even then, it wasn't running as reliably as we'd like. 
 
 ## Benchmark results

We did not include other values such as ^30 due to machine specs preventing us from doing so. RAM is very expensive.

## Benchmark Results - Yasuda

Each result is the average of 30 timed calls to the kernel. Setup, printing, and correctness checks were excluded from the timing. The build configuration is not shown in the console capture.

| Vector size | Elements | C average (ms) | NASM average (ms) | NASM time reduction vs. C |
| --- | ---: | ---: | ---: | ---: |
| 2^20 | 1,048,576 | 3.667283 | 0.536243 | 85.38% |
| 2^24 | 16,777,216 | 63.637313 | 12.601250 | 80.20% |
| 2^28 | 268,435,456 | 1056.994427 | 203.539707 | 80.74% |

## Performance Analysis

In this run, the NASM kernel had a lower average execution time at all three vector sizes, taking 80.20% to 85.38% less time than C. At the largest size, NASM took 203.54 ms on average, compared with 1056.99 ms for C, a difference of about 853.45 ms per call. These results describe this run and should not be treated as an optimized comparison unless the build configuration is confirmed.

## Correctness

Both kernels produced the expected sample outputs of 13.0, 16.0, and 19.0. The C reference check passed at every benchmark size, and the NASM output matched C at every element, including all 268,435,456 elements in the largest run.

## Correctness Evidence
![Yasuda Correctness Evidence Image](docs/Yasuda_Correctness_Evidence.png)

## Benchmark Results - Mejia