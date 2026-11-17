#include "sorting.h"

/**
 * @brief Swaps the values of two integers using pointers.
 *
 * @param x Pointer to the first integer.
 * @param y Pointer to the second integer.
 */
void swap(int *x, int *y) {
    int temp = *x;
    *x = *y;
    *y = temp;
}