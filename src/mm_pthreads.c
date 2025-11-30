#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

int n, m, num_threads;
double **A, **B, **C;

void *worker(void *arg) {
    int id = (int)(long)arg;
    int start = id * (n / num_threads);
    int end = (id == num_threads - 1) ? n : start + (n / num_threads);

    for (int i = start; i < end; i++)
        for (int j = 0; j < m; j++) {
            C[i][j] = 0;
            for (int k = 0; k < m; k++)
                C[i][j] += A[i][k] * B[k][j];
        }

    return NULL;
}

int main(int argc, char *argv[]) {
    if (argc < 4) {
        printf("Usage: %s rows cols threads\n", argv[0]);
        return 1;
    }

    n = atoi(argv[1]);
    m = atoi(argv[2]);
    num_threads = atoi(argv[3]);

    A = malloc(n * sizeof(double*));
    B = malloc(m * sizeof(double*));
    C = malloc(n * sizeof(double*));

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

    pthread_t threads[num_threads];

    clock_t start = clock();

    for (int i = 0; i < num_threads; i++)
        pthread_create(&threads[i], NULL, worker, (void*)(long)i);

    for (int i = 0; i < num_threads; i++)
        pthread_join(threads[i], NULL);

    clock_t end = clock();
    printf("Pthreads Time: %lf seconds\n",
        (double)(end - start) / CLOCKS_PER_SEC);

    return 0;
}

