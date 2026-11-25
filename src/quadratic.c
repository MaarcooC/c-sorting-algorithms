#include "sorting.h"

/**
 * @brief Sorts an array in ascending order by repeatedly comparing and
 *        swapping adjacent out-of-order elements (Bubble Sort) — O(n^2).
 *
 * @param a Pointer to the array to be sorted.
 * @param n Number of elements in the array.
 */
void bubble_sort(int *a, size_t n) {
    if (a == NULL || n < 2) return;

    for (size_t i = 0; i < n - 1; i++) {
        for (size_t j = 0; j < n - 1 - i; j++) {
            if (a[j] > a[j + 1]) {
                swap(&a[j], &a[j + 1]);
            }
        }
    }
}

/**
 * @brief Sorts an array in ascending order by repeatedly selecting the
 *        minimum remaining element at each step (Selection Sort) — O(n^2).
 *
 * @param a Pointer to the array to be sorted.
 * @param n Number of elements in the array.
 */
void sel_sort(int *a, size_t n) {
    if (a == NULL || n < 2) return;

    for (size_t k = 0; k < n - 1; k++) {
        size_t m = k;
        for (size_t j = k + 1; j < n; j++) {
            if (a[j] < a[m]) {
                m = j;
            }
        }
        if (m != k) {
            swap(&a[m], &a[k]);
        }
    }
}

/**
 * @brief Sorts an array in ascending order by inserting each element into
 *        its proper position within the already sorted portion (Insertion Sort) — O(n^2).
 *
 * @param a Pointer to the array to be sorted.
 * @param n Number of elements in the array.
 */
void ins_sort(int *a, size_t n) {
    if (a == NULL || n < 2) return;
    for (size_t k = 0; k < n - 1; k++) {
        int x = a[k + 1];
        int j = (int)k;
        while (j >= 0 && a[j] > x) {
            a[j + 1] = a[j];
            j--;
        }
        a[j + 1] = x;
    }
}