#include "sorting.h"
#include <stdlib.h>
#include <stdio.h>

/**
 * @brief Ordina un array di interi non negativi contando le occorrenze di ciascun valore (Integer Sort / Counting Sort) — O(n + k).
 * @param x Puntatore all'array di interi non negativi da ordinare.
 * @param n Numero di elementi dell'array.
 */
void integer_sort(int *a, size_t n) {
    if (n <= 1) {
        return;
    }

    // Trova il valore massimo per dimensionare correttamente l'array delle frequenze
    int max = a[0];
    for (size_t i = 1; i < n; i++) {
        if (a[i] < 0) fprintf(stderr, "Integer sort does not support negative numbers.");
        if (a[i] > max) {
            max = a[i];
        }
    }

    // Alloca y di dimensione (max + 1) e lo inizializza tutto a 0
    int *y = (int *)calloc(max + 1, sizeof(int));
    if (y == NULL) {
        perror("Errore di allocazione memoria");
        exit(EXIT_FAILURE);
    }

    // Conta le occorrenze di ogni elemento
    for (size_t i = 0; i < n; i++) {
        y[a[i]]++;
    }

    // Ricostruisce l'array ordinato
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