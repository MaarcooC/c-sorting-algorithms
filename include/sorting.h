#ifndef SORTING_H
#define SORTING_H
#include <stddef.h>

void swap(int *x, int *y);
void bubble_sort(int *a, size_t n);
void sel_sort(int *a, size_t n);
void ins_sort(int *a, size_t n);

#endif