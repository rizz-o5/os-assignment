#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(int argc, char *argv[]) {
    if (argc < 3) {
        printf("Usage: %s rows cols\n", argv[0]);
        return 1;
    }

    int n = atoi(argv[1]);
    int m = atoi(argv[2]);

    double **A = (double **)malloc(n * sizeof(double*));
    double **B = (double **)malloc(m * sizeof(double*));
    double **C = (double **)malloc(n * sizeof(double*));

    for (int i = 0; i < n; i++) {
        A[i] = (double*)malloc(m * sizeof(double));
        C[i] = (double*)malloc(m * sizeof(double));
    }
    for (int i = 0; i < m; i++)
        B[i] = (double*)malloc(m * sizeof(double));

    // fill matrices
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            A[i][j] = rand() % 10;

    for (int i = 0; i < m; i++)
        for (int j = 0; j < m; j++)
            B[i][j] = rand() % 10;

    clock_t start = clock();

    // matrix multiply
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++) {
            C[i][j] = 0;
            for (int k = 0; k < m; k++)
                C[i][j] += A[i][k] * B[k][j];
        }

    clock_t end = clock();
    double t = (double)(end - start) / CLOCKS_PER_SEC;

    printf("Sequential Time: %lf seconds\n", t);

    return 0;
}

