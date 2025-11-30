#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

void bubble_sort(int arr[], int n) {
    for (int i = 0; i < n-1; i++) {
        #pragma omp parallel for
        for (int j = 0; j < n-i-1; j++)
            if (arr[j] > arr[j+1]) {
                int t = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = t;
            }
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s size\n", argv[0]);
        return 1;
    }

    int n = atoi(argv[1]);
    int *arr = malloc(n * sizeof(int));

    for (int i = 0; i < n; i++)
        arr[i] = rand() % 10000;

    double start = omp_get_wtime();
    bubble_sort(arr, n);
    double end = omp_get_wtime();

    printf("OpenMP Sort Time: %lf sec\n", end - start);

    return 0;
}

