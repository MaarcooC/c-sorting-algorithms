#define _POSIX_C_SOURCE 199309L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "sorting.h"

double get_time_ms(struct timespec start, struct timespec end) {
    return (end.tv_sec - start.tv_sec) * 1000.0 + 
           (end.tv_nsec - start.tv_nsec) / 1e6;
}

void fill_array(int *arr, size_t n, const char *type) {
    for (size_t i = 0; i < n; i++) {
        if (strcmp(type, "sorted") == 0) arr[i] = (int)i;
        else if (strcmp(type, "reversed") == 0) arr[i] = (int)(n - i);
        else arr[i] = rand(); // "random"
    }
}

int main(void) {
    srand(42); // fixed seed
    size_t sizes[] = {1000, 2500, 5000, 10000, 20000};
    const char *cases[] = {"random", "sorted", "reversed"};
    int runs = 5; // iteration (for time calculation)
    volatile int sink = 0;

    // CSV FILE INDEX
    printf("algo,case,n,time_ms\n");

    for (int c = 0; c < 3; c++) {
        for (int s = 0; s < 5; s++) {
            size_t n = sizes[s];
            int *base = malloc(n * sizeof(int));
            int *work = malloc(n * sizeof(int));
            fill_array(base, n, cases[c]);

            double total_ms = 0.0;
            for (int r = 0; r < runs; r++) {
                memcpy(work, base, n * sizeof(int)); // reset array
                
                struct timespec t0, t1;
                clock_gettime(CLOCK_MONOTONIC, &t0);
                bubble_sort(work, n);
                clock_gettime(CLOCK_MONOTONIC, &t1);

                sink ^= work[0]; // dead code elimination
                total_ms += get_time_ms(t0, t1);
            }

            printf("bubble,%s,%zu,%.4f\n", cases[c], n, total_ms / runs);
            free(base);
            free(work);
        }
    }
    return 0;
}