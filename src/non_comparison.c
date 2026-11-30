#include "sorting.h"
#include <stdlib.h>
#include <stdio.h>

/**
 * @brief Sorts an array of non-negative integers by counting the occurrences
 *        of each value (Integer Sort / Counting Sort) — O(n + k).
 *
 * @param x Pointer to the array of non-negative integers to be sorted.
 * @param n Number of elements in the array.
 */
void integer_sort(int *a, size_t n) {
    if (n <= 1) {
        return;
    }

    int max = a[0];
    for (size_t i = 1; i < n; i++) {
        if (a[i] < 0) fprintf(stderr, "Integer sort does not support negative numbers.");
        if (a[i] > max) {
            max = a[i];
        }
    }

    int *y = (int *)calloc(max + 1, sizeof(int));
    if (y == NULL) {
        perror("Errore di allocazione memoria");
        exit(EXIT_FAILURE);
    }

    for (size_t i = 0; i < n; i++) {
        y[a[i]]++;
    }

    size_t j = 0;
    for (int i = 0; i <= max; i++) {
        while (y[i] > 0) {
            a[j] = i;
            j++;
            y[i]--;
        }
    }

    free(y);
}

// Support structs for linked-list buckets (internal to this file)
typedef struct Node {
    int d;
    struct Node *next;
} Node;

typedef struct {
    Node *head;
    Node *tail;
} List;

/**
 * @brief Appends a value to the tail of a linked list in O(1) time (preserves stability).
 *
 * @param l Pointer to the target list (bucket).
 * @param val Integer value to append.
 */
static void append_list(List *l, int val) {
    Node *new_node = (Node *)malloc(sizeof(Node));
    if (new_node == NULL) {
        perror("Error allocating memory");
        exit(EXIT_FAILURE);
    }
    new_node->d = val;
    new_node->next = NULL;

    if (l->head == NULL) {
        l->head = new_node;
        l->tail = new_node;
    } else {
        l->tail->next = new_node;
        l->tail = new_node;
    }
}

/**
 * @brief Distributes the elements of a into b buckets based on the t-th digit
 *        in base b and copies them back in order — O(n + b).
 *
 * @param a Array of non-negative integers to be sorted by the t-th digit.
 * @param n Number of elements in the array.
 * @param b Numerical base (number of buckets, e.g., 10).
 * @param t Digit position to consider (0 = units, 1 = tens, ...).
 */
static void bucket_sort(int *a, size_t n, int b, size_t t) {
    List *buckets = (List *)malloc((size_t)b * sizeof(List));
    if (buckets == NULL) {
        perror("Error allocating memory");
        exit(EXIT_FAILURE);
    }
    for (int i = 0; i < b; i++) {
        buckets[i].head = NULL;
        buckets[i].tail = NULL;
    }

    long long pow_b = 1;
    for (size_t i = 0; i < t; i++) {
        pow_b *= b;
    }

    for (size_t i = 0; i < n; i++) {
        int digit = (int)((a[i] / pow_b) % b);
        append_list(&buckets[digit], a[i]);
    }

    size_t k = 0;
    for (int i = 0; i < b; i++) {
        Node *curr = buckets[i].head;
        while (curr != NULL) {
            a[k++] = curr->d;
            Node *to_free = curr;
            curr = curr->next;
            free(to_free);
        }
    }

    free(buckets);
}

/**
 * @brief Sorts an array of non-negative integers digit by digit from least
 *        significant to most significant (Radix Sort) — O(d * (n + b)).
 *
 * @param a Array of non-negative integers to be sorted.
 * @param n Number of elements in the array.
 */
void radix_sort(int *a, size_t n) {
    if (a == NULL || n <= 1) {
        return;
    }

    int max = a[0];
    for (size_t i = 0; i < n; i++) {
        if (a[i] < 0) {
            fprintf(stderr, "radix_sort error: negative values are not supported\n");
            return;
        }
        if (a[i] > max) {
            max = a[i];
        }
    }

    size_t t = 0;
    long long pow_b = 1;
    while (max / pow_b > 0) {
        bucket_sort(a, n, 10, t);
        t++;
        pow_b *= 10;
    }
}