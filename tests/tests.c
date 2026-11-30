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
void run_tests_for(const char *name, SortFunc sort_fn, bool allows_negative) {
    printf("Testing %-15s ... ", name);

    // 1.empty / null
    sort_fn(NULL, 0);

    // 2. single element
    int single[] = {42};
    sort_fn(single, 1);
    assert(is_sorted(single, 1));

    // 3. already sorted
    int sorted[] = {0, 1, 3, 5, 10, 42};
    sort_fn(sorted, 6);
    assert(is_sorted(sorted, 6));

    // 4. reversed
    int reversed[] = {42, 10, 5, 3, 1, 0};
    sort_fn(reversed, 6);
    assert(is_sorted(reversed, 6));

    // 5. Duplicates and zeros
    int duplicates[] = {5, 2, 5, 0, 10, 2, 0};
    sort_fn(duplicates, 7);
    assert(is_sorted(duplicates, 7));

    // 6. negatives numbers only for supported algorithms
    if (allows_negative) {
        int negatives[] = {5, -2, 5, 0, -10, -2};
        sort_fn(negatives, 6);
        assert(is_sorted(negatives, 6));
    }

    printf("OK\n");
}

int main(void) {
    run_tests_for("Bubble Sort", bubble_sort, true);
    run_tests_for("Selection Sort", sel_sort, true);
    run_tests_for("Insertion Sort", ins_sort, true);
    run_tests_for("Merge sort", call_merge_sort, true);
    run_tests_for("Quick sort", call_quick_sort, true);
    run_tests_for("Heap sort", heap_sort, true);
    run_tests_for("Integer sort", integer_sort, false);
    run_tests_for("Radix sort", radix_sort, false);

    printf("\nAll tests passed successfully!\n");
    return 0;
}