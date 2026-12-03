#include <stdio.h>
#include <stdlib.h>
#include <windows.h>

enum { BENCHMARK_TRIALS = 30 };

typedef void (*SaxpyKernel)(int n, float a, const float x[],
    const float y[], float z[]);

typedef enum {
    BENCHMARK_OK,
    BENCHMARK_NO_MEMORY,
    BENCHMARK_INCORRECT
} BenchmarkResult;

extern void saxpy_asm(int n, float a, const float x[], const float y[], float z[]);

void saxpy_c(int n, float a, const float x[], const float y[], float z[]) {
#ifdef _MSC_VER
#pragma loop(no_vector)
#endif
    for (int i = 0; i < n; i++) {
        z[i] = a * x[i] + y[i];
    }
}

static double average_kernel_ms(SaxpyKernel kernel, int n, float a,
    const float x[], const float y[], float z[], LONGLONG ticks_per_second) {
    LONGLONG total_ticks = 0;
    // Preserve every call when Release builds optimize the C kernel.
    SaxpyKernel volatile call_target = kernel;

    call_target(n, a, x, y, z); // Untimed warm-up.
    for (int trial = 0; trial < BENCHMARK_TRIALS; trial++) {
        SaxpyKernel run = call_target;
        LARGE_INTEGER start;
        LARGE_INTEGER end;

        QueryPerformanceCounter(&start);
        run(n, a, x, y, z);
        QueryPerformanceCounter(&end);

        total_ticks += end.QuadPart - start.QuadPart;
    }

    return (double)total_ticks * 1000.0 / (double)ticks_per_second / BENCHMARK_TRIALS;
}

static BenchmarkResult benchmark_vectors(int power, LONGLONG ticks_per_second) {
    const int n = 1 << power;
    const float a = 2.0f;
    const size_t bytes = (size_t)n * sizeof(float);
    const ULONGLONG total_bytes = 4ULL * bytes;
    MEMORYSTATUSEX memory = { 0 };
    memory.dwLength = (DWORD)sizeof(memory);

    if (GlobalMemoryStatusEx(&memory) && total_bytes > memory.ullAvailPhys) {
        printf("Skipping 2^%d: four arrays need %.2f GiB of available RAM.\n",
            power, (double)total_bytes / (1ULL << 30));
        return BENCHMARK_NO_MEMORY;
    }

    float* x = malloc(bytes);
    float* y = malloc(bytes);
    float* z_c = malloc(bytes);
    float* z_asm = malloc(bytes);
    BenchmarkResult result = BENCHMARK_NO_MEMORY;

    if (x == NULL || y == NULL || z_c == NULL || z_asm == NULL) {
        printf("Skipping 2^%d: could not allocate all four vectors.\n", power);
    }
    else {
        int c_errors = 0;
        int asm_errors = 0;

        printf("\nBenchmark n = 2^%d (%d), %d timed runs per kernel\n",
            power, n, BENCHMARK_TRIALS);
        fflush(stdout);

        for (int i = 0; i < n; i++) {
            x[i] = (float)(i % 101 + 1);
            y[i] = (float)(i % 97 + 11);
            z_c[i] = -1.0f;
            z_asm[i] = -2.0f;
        }

        double c_ms = average_kernel_ms(saxpy_c, n, a, x, y, z_c, ticks_per_second);
        double asm_ms = average_kernel_ms(saxpy_asm, n, a, x, y, z_asm, ticks_per_second);

        printf("\nFirst 10 results for n = %d\n", n);

        for (int i = 0; i < n; i++) {
            float expected = (float)(2 * (i % 101 + 1) + (i % 97 + 11));

            if (i < 10) {
                printf("Z[%d]  C = %.1f  ASM = %.1f\n", i, z_c[i], z_asm[i]);
            }

            if (z_c[i] != expected) {
                if (c_errors == 0) {
                    printf("First C error at %d: expected %.1f, got %.1f\n",
                        i, expected, z_c[i]);
                }
                c_errors++;
            }

            if (z_asm[i] != z_c[i]) {
                if (asm_errors == 0) {
                    printf("First ASM mismatch at %d: C = %.1f, ASM = %.1f\n",
                        i, z_c[i], z_asm[i]);
                }
                asm_errors++;
            }
        }

        if (c_errors == 0) {
            printf("C correctness: PASS (%d elements checked)\n", n);
        }
        else {
            printf("C correctness: FAIL (%d errors)\n", c_errors);
        }

        if (asm_errors == 0) {
            printf("ASM matches C: PASS (%d elements checked)\n", n);
        }
        else {
            printf("ASM matches C: FAIL (%d mismatches)\n", asm_errors);
        }

        if (c_errors == 0 && asm_errors == 0) {
            printf("Average kernel time: C = %.6f ms | ASM = %.6f ms\n", c_ms, asm_ms);
            result = BENCHMARK_OK;
        }
        else {
            result = BENCHMARK_INCORRECT;
        }
    }

    free(z_asm);
    free(z_c);
    free(y);
    free(x);
    return result;
}

static int check_example(void) {
    const int n = 3;
    const float a = 2.0f;
    const float x[] = { 1, 2, 3 };
    const float y[] = { 11, 12, 13 };
    const float expected[] = { 13, 16, 19 };
    float z_c[3] = { 0 };
    float z_asm[3] = { 0 };
    int c_correct = 1;
    int asm_matches_c = 1;

    saxpy_c(n, a, x, y, z_c);
    saxpy_asm(n, a, x, y, z_asm);
 
    for (int i = 0; i < n; i++) {
        printf("Z[%d]  C = %.1f  ASM = %.1f\n", i, z_c[i], z_asm[i]);

        if (z_c[i] != expected[i]) {
            c_correct = 0;
        }

        if (z_asm[i] != z_c[i]) {
            asm_matches_c = 0;
        }
    }

    if (c_correct) {
        printf("C correctness: PASS\n");
    }
    else {
        printf("C correctness: FAIL\n");
    }

    if (asm_matches_c) {
        printf("ASM matches C: PASS\n");
    }
    else {
        printf("ASM matches C: FAIL\n");
    }

    return c_correct && asm_matches_c;
}

int main(void) {
    if (!check_example()) {
        return EXIT_FAILURE;
    }

    LARGE_INTEGER frequency;
    if (!QueryPerformanceFrequency(&frequency)) {
        fputs("Could not read the performance counter frequency.\n", stderr);
        return EXIT_FAILURE;
    }

    if (benchmark_vectors(20, frequency.QuadPart) != BENCHMARK_OK ||
        benchmark_vectors(24, frequency.QuadPart) != BENCHMARK_OK ||
        benchmark_vectors(27, frequency.QuadPart) != BENCHMARK_OK) {
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}