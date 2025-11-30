#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

int main(int argc, char *argv[]) {
    if (argc < 3) {
        printf("Usage: %s rows cols\n", argv[0]);
        return 1;
    }

    int n = atoi(argv[1]);
    int m = atoi(argv[2]);

    double **A = malloc(n * sizeof(double*));
    double **B = malloc(m * sizeof(double*));
    double **C = malloc(n * sizeof(double*));

    for (int i = 0; i < n; i++) {
        A[i] = malloc(m * sizeof(double));
        C[i] = malloc(m * sizeof(double));
    }
    for (int i = 0; i < m; i++)
        B[i] = malloc(m * sizeof(double));

    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            A[i][j] = rand() % 10;

    for (int i = 0; i < m; i++)
        for (int j = 0; j < m; j++)
            B[i][j] = rand() % 10;

    double start = omp_get_wtime();

    #pragma omp parallel for
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++) {
            C[i][j] = 0;
            for (int k = 0; k < m; k++)
                C[i][j] += A[i][k] * B[k][j];
        }

    double end = omp_get_wtime();
    printf("OpenMP Time: %lf seconds\n", end - start);

    return 0;
}

