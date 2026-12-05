#include "sortings.h"
#include "csv.h"

#include <stdlib.h>
#include <string.h>


















void cocktail_sort(Container *c, Comparator cmp, size_t elem_size)
{
    int n = c->methods.get_size(c);
    if (n <= 1) return;

    int left = 0;
    int right = n - 1;
    int swapped = 1;

    while (swapped) {
        swapped = 0;

        for (int i = left; i < right; i++) {
            void *a = c->methods.get_ptr(c, i);
            void *b = c->methods.get_ptr(c, i + 1);
            if (cmp(a, b) > 0) {
                c->methods.swap(c, i, i + 1);
                swapped = 1;
            }
        }

        if (!swapped) break;
        swapped = 0;
        right--;

        for (int i = right - 1; i >= left; i--) {
            void *a = c->methods.get_ptr(c, i);
            void *b = c->methods.get_ptr(c, i + 1);
            if (cmp(a, b) > 0) {
                c->methods.swap(c, i, i + 1);
                swapped = 1;
            }
        }
        left++;
    }
}





















static int partition(Container *c, Comparator cmp, size_t elem_size, int low, int high)
{
    void *pivot = malloc(elem_size);
    if (!pivot) return low;
    memcpy(pivot, c->methods.get_ptr(c, low), elem_size);

    int i = low - 1;
    int j = high + 1;

    while (1) {
        do {
            i++;
        } while (cmp(c->methods.get_ptr(c, i), pivot) < 0);

        do {
            j--;
        } while (cmp(c->methods.get_ptr(c, j), pivot) > 0);

        if (i >= j) {
            free(pivot);
            return j;
        }

        c->methods.swap(c, i, j);
    }
}

void quick_sort(Container *c, Comparator cmp, size_t elem_size, int low, int high)
{
    if (low < high) {
        int p = partition(c, cmp, elem_size, low, high);
        quick_sort(c, cmp, elem_size, low, p);
        quick_sort(c, cmp, elem_size, p + 1, high);
    }
}
