## Disclaimer
WE removed the other values, like 2^30, since our machines could only consistently handle 2^28, and even then, it wasn't running as reliably as we'd like. 
 
 ## Benchmark results

We built the benchmark from the x64 Visual Studio developer command prompt using MSVC `/O2` for C and NASM `-f win64` for assembly. Each result is the average of 30 timed calls to the kernel, excluding setup, printing, and correctness checks.

| Vector size | Elements | C average (ms) | NASM average (ms) | C time reduction vs. NASM |
| --- | ---: | ---: | ---: | ---: |
| 2^20 | 1,048,576 | 0.409950 | 0.423870 | 3.28% |
| 2^24 | 16,777,216 | 12.360400 | 12.473507 | 0.91% |
| 2^28 | 268,435,456 | 200.865363 | 208.792707 | 3.80% |

## Performance analysis

The optimized C kernel had a lower mean execution time at all three vector sizes, although the gap was small: 0.91% to 3.80% relative to NASM. At the largest size, C saved about 7.93 ms per call. These results show that the two implementations performed similarly on the test machine. The averages alone do not establish whether the small differences are repeatable across benchmark sessions.

## Correctness

Both kernels produced the expected sample outputs of 13.0, 16.0, and 19.0. The C reference check passed at every benchmark size, and the NASM output matched C at every element, including all 268,435,456 elements in the largest run.

## Correctness Evidence

![Correctness Evidence for C & Assembly](docs/Correctness_Evidence.jpg)
