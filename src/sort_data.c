#include "comparators.h"
#include "container.h"
#include "sortings.h"
#include "sort_data.h"
#include "csv.h"

void sort_data(FILE *in, FILE *out, SortType sort_type)
{
    Container c;
    container_init(&c);

    read_csv(in, &c);


    Comparator cmp;
    if(sort_type == SORT_DESC) cmp = cmp_desc;
    else cmp = cmp_asc;

    int n = c.methods.get_size(&c);
    if (n > 1) {
        quick_sort(&c, cmp, sizeof(Publication)); 
        // cocktail_sort(&c, cmp, sizeof(Publication));
    }

    write_csv(out, &c);
    c.methods.clear(&c);
}