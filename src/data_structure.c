#include "sorting.h"
#include <stdlib.h>

/**
 * @brief Restores the Max-Heap property in the subtree rooted at v by
 *        sifting the node down toward the leaves (sift-down) — O(log n).
 *
 * @param a Array representing the binary heap.
 * @param v Root index of the node to heapify.
 * @param n Current heap size (number of active nodes).
 */
void fixheap(int a[], size_t v, size_t n) {
    size_t sx = 2 * v + 1;

    if (sx >= n) {
        return;
    }

    size_t u = sx;
    size_t dx = 2 * v + 2;
    if (dx < n && a[dx] > a[u]) {
        u = dx;
    }

    if (a[v] < a[u]) {
        swap(&a[v], &a[u]);
        fixheap(a, u, n);
    }
}

/**
 * @brief Recursively transforms the subtree rooted at v into a Max-Heap — O(n).
 *
 * @param a Array to be converted into a Max-Heap.
 * @param v Root index of the current subtree.
 * @param n Total number of elements in the array.
 */
void heapify(int a[], size_t v, size_t n) {
    if (v >= n) {
        return;
    }

    heapify(a, 2 * v + 1, n);
    heapify(a, 2 * v + 2, n);
    fixheap(a, v, n);         
}

/**
 * @brief Sorts an array in ascending order by building a Max-Heap and repeatedly
 *        extracting the maximum element to the end (Heap Sort) — O(n log n).
 *
 * @param a Array to be sorted.
 * @param n Number of elements in the array.
 */
void heap_sort(int a[], size_t n) {
    if (n <= 1) {
        return;
    }

    heapify(a, 0, n);

    for (size_t i = n - 1; i > 0; i--) {
        swap(&a[0], &a[i]);
        fixheap(a, 0, i);
    }
}