#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void bubble_sort(int arr[], int n) {
    for (int i = 0; i < n-1; i++)
        for (int j = 0; j < n-i-1; j++)
            if (arr[j] > arr[j+1]) {
                int t = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = t;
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

    clock_t start = clock();
    bubble_sort(arr, n);
    clock_t end = clock();

    printf("Sequential Sort Time: %lf sec\n",
           (double)(end - start) / CLOCKS_PER_SEC);

    return 0;
}

