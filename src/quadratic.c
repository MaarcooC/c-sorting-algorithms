#include "sorting.h"

/**
 * @brief Sorts an array in ascending order by repeatedly comparing and
 *        swapping adjacent out-of-order elements (Bubble Sort) — O(n^2).
 *
 * @param a Pointer to the array to be sorted.
 * @param n Number of elements in the array.
 */
void bubble_sort(int *a, int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (a[j] > a[j + 1]) {
                swap(&a[j], &a[j + 1]);
            }
        }
    }
}