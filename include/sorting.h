#ifndef SORTING_H
#define SORTING_H
#include <stddef.h>

void swap(int *x, int *y);
void bubble_sort(int *a, size_t n);
void sel_sort(int *a, size_t n);
void ins_sort(int *a, size_t n);
void call_merge_sort(int *a, size_t n);
void merge(int *a, int p, int m, int r);
void merge_sort(int *a, int p, int r);
void call_quick_sort(int *a, size_t n);
void quick_sort(int *a, int i, int f);
int partition(int *a, int i, int f);
void heap_sort(int *a, size_t n);
void heapify(int *a, size_t v, size_t n);
void fixheap(int *a, size_t v, size_t n);
void integer_sort(int *a, size_t n);

#endif