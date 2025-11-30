#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

int *arr;
int n, num_threads;

void *sort_half(void *arg) {
    int part = (int)(long)arg;
    int start = part * (n/num_threads);
    int end = (part == num_threads - 1) ? n : start + (n/num_threads);

    for (int i = start; i < end - 1; i++)
        for (int j = start; j < end - (i-start) - 1; j++)
            if (arr[j] > arr[j+1]) {
                int t = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = t;
            }

    return NULL;
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        printf("Usage: %s size threads\n", argv[0]);
        return 1;
    }

    n = atoi(argv[1]);
    num_threads = atoi(argv[2]);
    arr = malloc(n * sizeof(int));

    for (int i = 0; i < n; i++)
        arr[i] = rand() % 10000;

    pthread_t threads[num_threads];
    clock_t start = clock();

    for (int i = 0; i < num_threads; i++)
        pthread_create(&threads[i], NULL, sort_half, (void*)(long)i);

    for (int i = 0; i < num_threads; i++)
        pthread_join(threads[i], NULL);

    clock_t end = clock();
    printf("Pthreads Sort Time: %lf sec\n",
           (double)(end - start) / CLOCKS_PER_SEC);

    return 0;
}

