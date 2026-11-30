#include <assert.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include "sorting.h"

typedef void (*SortFunc)(int *, size_t);

// verify array is sorted correctly
bool is_sorted(const int *arr, size_t n) {
    for (size_t i = 1; i < n; i++) {
        if (arr[i - 1] > arr[i]) return false;
    }
    return true;
}

// run test cases to check algorithms 
void run_tests_for(const char *name, SortFunc sort_fn) {
    printf("Testing %-15s ... ", name);

    // empy array / NULL
    sort_fn(NULL, 0);

    //  Single element
    int single[] = {42};
    sort_fn(single, 1);
    assert(is_sorted(single, 1));

    // already sorted
    int sorted[] = {-5, -1, 0, 3, 10, 42};
    sort_fn(sorted, 6);
    assert(is_sorted(sorted, 6));

    // reversed sorted array
    int reversed[] = {42, 10, 3, 0, -1, -5};
    sort_fn(reversed, 6);
    assert(is_sorted(reversed, 6));

    // Duplicates and negative numbers
    int duplicates_neg[] = {5, -2, 5, 0, -10, -2};
    sort_fn(duplicates_neg, 6);
    assert(is_sorted(duplicates_neg, 6));

    printf("OK\n");
}

int main(void) {
    run_tests_for("Bubble Sort", bubble_sort);
    run_tests_for("Selection Sort", sel_sort);
    run_tests_for("Insertion Sort", ins_sort);
    run_tests_for("Merge sort", call_merge_sort);
    run_tests_for("Quick sort", call_quick_sort);
    run_tests_for("Heap sort", heap_sort);

    printf("\nAll tests passed successfully!\n");
    return 0;
}