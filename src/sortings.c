#include "sortings.h"
#include "csv.h"

















static int cmp_by_year_asc(const Publication *a, const Publication *b)
{
    if (a->year < b->year)
        return -1;
    if (a->year > b->year)
        return 1;
    return 0;
}

static int cmp_by_year_desc(const Publication *a, const Publication *b)
{
    if (a->year > b->year)
        return -1;
    if (a->year < b->year)
        return 1;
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














static void cocktail_sort(Container *c, Comparator cmp)
{
    int n = c->methods.get_size(c);
    if (n <= 1) return;

    int left = 0;
    int right = n - 1;
    bool swapped = 1;

    while (swapped) {
        swapped = 0;

        for (int i = left; i < right; i++) {
            Publication a = c->methods.get(c, i);
            Publication b = c->methods.get(c, i + 1);
            if (cmp(&a, &b) > 0) {
                c->methods.swap(c, i, i + 1);
                swapped = 1;
            }
        }

        if (!swapped) break;

        swapped = 0;
        right--;


        for (int i = right - 1; i >= left; i--) {
            Publication a = c->methods.get(c, i);
            Publication b = c->methods.get(c, i + 1);
            if (cmp(&a, &b) > 0) {
                c->methods.swap(c, i, i + 1);
                swapped = 1;
            }
        }

        left++;
    }
}






















static int partition(Container *c, Comparator cmp, int low, int high)
{
    Publication pivot = c->methods.get(c, low);
    int i = low - 1;
    int j = high + 1;

    while (1) {
        Publication pi, pj;
        
        do {
            i++;
            pi = c->methods.get(c, i);
        } while (cmp(&pi, &pivot) < 0);

        do {
            j--;
            pj = c->methods.get(c, j);
        } while (cmp(&pj, &pivot) > 0);

        if (i >= j)
            return j;

        c->methods.swap(c, i, j);
    }
}

static void quick_sort(Container *c, Comparator cmp, int low, int high)
{
    if (low < high) {
        int p = partition(c, cmp, low, high);
        quick_sort(c, cmp, low, p);
        quick_sort(c, cmp, p + 1, high);
    }
}


















void sort_data(FILE *in, FILE *out, SortType sort_type)
{
    Container c;
    container_init(&c);

    read_csv(in, &c);

    Comparator cmp;

    // if (sort_type == SORT_DESC) cmp = cmp_by_year_desc;
    // else cmp = cmp_by_year_asc;

    if (sort_type == SORT_DESC) cmp = cmp_by_citations_desc;
    else cmp = cmp_by_citations_asc;

    int n = c.methods.get_size(&c);
    quick_sort(&c, cmp, 0, n - 1);
    // cocktail_sort(&c, cmp);

    write_csv(out, &c);

    c.methods.clear(&c);
}