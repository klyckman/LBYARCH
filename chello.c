#include <stdio.h>
#include <stdlib.h>

extern void saxpy_asm(int n, float a, const float x[], const float y[], float z[]);

void saxpy_c(int n, float a, const float x[], const float y[], float z[]) {
    for (int i = 0; i < n; i++) {
        z[i] = a * x[i] + y[i];
    }
}

static void check_large_vectors() {
    const int n = 1 << 20;
    const float a = 2.0f;
    size_t bytes = (size_t)n * sizeof(float);

    float* x = malloc(bytes);
    float* y = malloc(bytes);
    float* z_c = malloc(bytes);
    float* z_asm = malloc(bytes);

    if (x == NULL || y == NULL || z_c == NULL || z_asm == NULL) {
        printf("Could not allocate vectors for n = %d.\n", n);
    }
    else {
        int c_errors = 0;
        int asm_errors = 0;

        for (int i = 0; i < n; i++) {
            x[i] = (float)(i % 101 + 1);
            y[i] = (float)(i % 97 + 11);
            z_c[i] = -1.0f;
            z_asm[i] = -2.0f;
        }

        saxpy_c(n, a, x, y, z_c);
        saxpy_asm(n, a, x, y, z_asm);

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
    }

    free(z_asm);
    free(z_c);
    free(y);
    free(x);
}

int main(void) {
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

	check_large_vectors();

    return 0;
}