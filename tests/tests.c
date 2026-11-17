#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include "sorting.h"

// verifies array is sorted
bool is_sorted(const int *arr, size_t n) {
    for (size_t i = 1; i < n; i++) {
        if (arr[i - 1] > arr[i]) return false;
    }
    return true;
}

int main(void) {
    int empty[] = {};
    bubble_sort(empty, 0);

    int single[] = {42};
    bubble_sort(single, 1);
    assert(is_sorted(single, 1));

    int duplicates_neg[] = {5, -2, 5, 0, -10, -2};
    bubble_sort(duplicates_neg, 6);
    assert(is_sorted(duplicates_neg, 6));

    return 0;
}