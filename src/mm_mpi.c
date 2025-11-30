#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    int rank, size;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if (argc < 3) {
        if (rank == 0)
            printf("Usage: %s rows cols\n", argv[0]);
        MPI_Finalize();
        return 1;
    }

    int n = atoi(argv[1]);
    int m = atoi(argv[2]);

    int rows_per_proc = n / size;

    double **A = NULL;
    double **B = malloc(m * sizeof(double*));
    double **C = malloc(rows_per_proc * sizeof(double*));

    for (int i = 0; i < rows_per_proc; i++)
        C[i] = malloc(m * sizeof(double));

    for (int i = 0; i < m; i++)
        B[i] = malloc(m * sizeof(double));

    if (rank == 0) {
        A = malloc(n * sizeof(double*));
        for (int i = 0; i < n; i++)
            A[i] = malloc(m * sizeof(double));

        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++)
                A[i][j] = rand() % 10;
    }

    for (int i = 0; i < m; i++)
        for (int j = 0; j < m; j++)
            B[i][j] = rand() % 10;

    MPI_Bcast(&B[0][0], m * m, MPI_DOUBLE, 0, MPI_COMM_WORLD);

    double *Ablock = malloc(rows_per_proc * m * sizeof(double));

    if (rank == 0) {
        MPI_Scatter(&A[0][0], rows_per_proc * m, MPI_DOUBLE,
                    Ablock, rows_per_proc * m, MPI_DOUBLE,
                    0, MPI_COMM_WORLD);
    } else {
        MPI_Scatter(NULL, 0, MPI_DOUBLE,
                    Ablock, rows_per_proc * m, MPI_DOUBLE,
                    0, MPI_COMM_WORLD);
    }

    double start = MPI_Wtime();

    for (int i = 0; i < rows_per_proc; i++)
        for (int j = 0; j < m; j++) {
            C[i][j] = 0;
            for (int k = 0; k < m; k++)
                C[i][j] += Ablock[i * m + k] * B[k][j];
        }

    double end = MPI_Wtime();
    if (rank == 0)
        printf("MPI Time: %lf seconds\n", end - start);

    MPI_Finalize();
    return 0;
}

