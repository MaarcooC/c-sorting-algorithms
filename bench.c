#define _POSIX_C_SOURCE 199309L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "sorting.h"

// standard function type 
typedef void (*SortFunc)(int *, size_t);

// help structure for csv file
typedef struct {
    const char *name;
    SortFunc func;
} Algorithm;

double get_time_ms(struct timespec start, struct timespec end) {
    return (end.tv_sec - start.tv_sec) * 1000.0 + 
           (end.tv_nsec - start.tv_nsec) / 1e6;
}

void fill_array(int *arr, size_t n, const char *type) {
    for (size_t i = 0; i < n; i++) {
        if (strcmp(type, "sorted") == 0) arr[i] = (int)i;
        else if (strcmp(type, "reversed") == 0) arr[i] = (int)(n - i);
        else arr[i] = rand() % (int)n;
    }
}

int main(void) {
    srand(42);

    // algorithms
    Algorithm algos[] = {
        {"Bubble", bubble_sort},
        {"Selection sort", sel_sort},
        {"Insertion sort", ins_sort},
        {"Merge sort", call_merge_sort},
        {"Quick sort", call_quick_sort},
        {"Heap sort", heap_sort},
        {"Integer sort", integer_sort},
        {"Radix sort", radix_sort}
    };
    size_t num_algos = sizeof(algos) / sizeof(algos[0]);

    size_t sizes[] = {1000, 2500, 5000, 10000, 20000};
    size_t num_sizes = sizeof(sizes) / sizeof(sizes[0]);
    
    const char *cases[] = {"random", "sorted", "reversed"};
    int runs = 5;
    volatile int sink = 0;

    printf("algo,case,n,time_ms\n");

    // cicles algorithms
    for (size_t a = 0; a < num_algos; a++) {
        for (int c = 0; c < 3; c++) {
            for (size_t s = 0; s < num_sizes; s++) {
                size_t n = sizes[s];
                int *base = malloc(n * sizeof(int));
                int *work = malloc(n * sizeof(int));
                fill_array(base, n, cases[c]);

                double total_ms = 0.0;
                for (int r = 0; r < runs; r++) {
                    memcpy(work, base, n * sizeof(int));

                    struct timespec t0, t1;
                    clock_gettime(CLOCK_MONOTONIC, &t0);
                    
                    // dinamically calls current algorithm
                    algos[a].func(work, n);
                    
                    clock_gettime(CLOCK_MONOTONIC, &t1);

                    sink ^= work[0];
                    total_ms += get_time_ms(t0, t1);
                }

                printf("%s,%s,%zu,%.4f\n", algos[a].name, cases[c], n, total_ms / runs);
                free(base);
                free(work);
            }
        }
    }
    return 0;
}