#include "sortings.h"
#include "csv.h"

#include <stdlib.h>
#include <string.h>
















int cmp_by_year_asc(const void *a, const void *b)
{
    const Publication *pa = (const Publication *)a;
    const Publication *pb = (const Publication *)b;
    
    int ay = pub_get_year(pa);
    int by = pub_get_year(pb);
    
    if (ay < by) return -1;
    if (ay > by) return 1;
    return 0;
}

int cmp_by_year_desc(const void *a, const void *b)
{
    const Publication *pa = (const Publication *)a;
    const Publication *pb = (const Publication *)b;
    
    int ay = pub_get_year(pa);
    int by = pub_get_year(pb);
    
    if (ay > by) return -1;
    if (ay < by) return 1;
    return 0;
}

static int cmp_by_citations_asc(const Publication *a, const Publication *b)
{
    if (a->citations < b->citations)
        return -1;
    if (a->citations > b->citations)
        return 1;
    return 0;
}

static int cmp_by_citations_desc(const Publication *a, const Publication *b)
{
    if (a->citations > b->citations)
        return -1;
    if (a->citations < b->citations)
        return 1;
    return 0;
}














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

static void quick_sort(Container *c, Comparator cmp, size_t elem_size, int low, int high)
{
    if (low < high) {
        int p = partition(c, cmp, elem_size, low, high);
        quick_sort(c, cmp, elem_size, low, p);
        quick_sort(c, cmp, elem_size, p + 1, high);
    }
}


















void sort_data(FILE *in, FILE *out, SortType sort_type)
{
    Container c;
    container_init(&c);

    read_csv(in, &c);


    Comparator cmp;
    if(sort_type == SORT_DESC) cmp = cmp_by_year_desc;
    else cmp = cmp_by_year_asc;

    int n = c.methods.get_size(&c);
    if (n > 1) {
        quick_sort(&c, cmp, sizeof(Publication), 0, n - 1); 
    }

    write_csv(out, &c);
    c.methods.clear(&c);
}