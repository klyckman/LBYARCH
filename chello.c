#include <stdio.h>

void saxpy_c(int n, float a, const float x[], const float y[], float z[]) {
    for (int i = 0; i < n; i++) {
        z[i] = a * x[i] + y[i];
    }
}

int main() {
    const float x[] = { 1, 2, 3 };
    const float y[] = { 11, 12, 13 };
    const float expected[] = { 13, 16, 19 };
    float z[3] = { 0 };
    int correct = 1;

    saxpy_c(3, 2.0f, x, y, z);

    for (int i = 0; i < 3; i++) {
        printf("Z[%d] = %.1f\n", i, z[i]);

        if (z[i] != expected[i]) {
            correct = 0;
        }
    }

    if (correct) {
        puts("C correctness: PASS");
    }
    else {
        puts("C correctness: FAIL");
    }

    return !correct;
}