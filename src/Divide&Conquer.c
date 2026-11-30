#include "sorting.h"
#include <stdlib.h>

/**
 * @brief Wrapper function that provides a standard interface for Merge Sort,
 *        allowing compatibility with the generic sorting benchmark and test suite.
 *
 * @param a Pointer to the array to be sorted.
 * @param n Number of elements in the array.
 */
void call_merge_sort(int *a, size_t n) {
    if (a == NULL || n < 2) return;
    merge_sort(a, 0, n - 1);
}

/**
 * @brief Merges two contiguous sorted subarrays a[p..m] and a[m+1..r]
 *        into a single sorted segment — O(n).
 *
 * @param a Array containing the two subarrays.
 * @param p Starting index of the first subarray.
 * @param m Ending index of the first subarray (midpoint).
 * @param r Ending index of the second subarray.
 */
void merge(int a[], int p, int m, int r) {
    int n1 = m - p + 1;
    int n2 = r - m;

    int *L = (int *)malloc(n1 * sizeof(int));
    int *R = (int *)malloc(n2 * sizeof(int));

    for (int i = 0; i < n1; i++) {
        L[i] = a[p + i];
    }
    for (int j = 0; j < n2; j++) {
        R[j] = a[m + 1 + j];
    }

    int i = 0, j = 0, k = p;

    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) {
            a[k] = L[i];
            i++;
        } else {
            a[k] = R[j];
            j++;
        }
        k++;
    }

    while (i < n1) {
        a[k] = L[i];
        i++;
        k++;
    }

    while (j < n2) {
        a[k] = R[j];
        j++;
        k++;
    }

    free(L);
    free(R);
}

/**
 * @brief Recursively sorts the segment a[p..r] using a Divide and Conquer
 *        strategy (Merge Sort) — O(n log n).
 *
 * @param a Array to be sorted.
 * @param p Starting index of the segment.
 * @param r Ending index of the segment.
 */
void merge_sort(int a[], int p, int r) {
    if (p < r) {
        int m = p + (r - p) / 2;
        merge_sort(a, p, m);
        merge_sort(a, m + 1, r);
        merge(a, p, m, r);
    }
}

/**
 * @brief Wrapper function that provides a standard interface for Quick Sort,
 *        allowing compatibility with the generic sorting benchmark and test suite.
 *
 * @param a Pointer to the array to be sorted.
 * @param n Number of elements in the array.
 */
void call_quick_sort(int *a, size_t n) {
    if (a == NULL || n < 2) return;
    quick_sort(a, 0, n - 1);
}

/**
 * @brief Partitions the segment a[i..f] around the pivot a[i], moving elements
 *        <= pivot to the left and elements > pivot to the right.
 *
 * @param a Array to be partitioned.
 * @param i Starting index of the segment (initial pivot position).
 * @param f Ending index of the segment.
 * @return Final index of the pivot after partitioning.
 */
int partition(int a[], int i, int f) {
    int x = a[i];
    int inf = i;
    int sup = f + 1;

    while (1) {
        do {
            inf++;
        } while (inf <= f && a[inf] <= x);

        do {
            sup--;
        } while (a[sup] > x);

        if (inf < sup) {
            swap(&a[inf], &a[sup]);
        } else {
            break;
        }
    }

    swap(&a[i], &a[sup]);
    return sup;
}

/**
 * @brief Recursively sorts the segment a[i..f] by partitioning it around
 *        a pivot (Quick Sort) — O(n log n) average, O(n^2) worst case.
 *
 * @param a Array to be sorted.
 * @param i Starting index of the segment.
 * @param f Ending index of the segment.
 */
void quick_sort(int a[], int i, int f) {
    if (i >= f) {
        return;
    }

    int m = partition(a, i, f);
    quick_sort(a, i, m - 1);
    quick_sort(a, m + 1, f);
}