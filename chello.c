#include <stdio.h>

extern void saxpy_asm(int n, float a, const float x[], const float y[], float z[]);

void saxpy_c(int n, float a, const float x[], const float y[], float z[]) {
    for (int i = 0; i < n; i++) {
        z[i] = a * x[i] + y[i];
    }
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

    return 0;
}