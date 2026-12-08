#include "container_VList.h"
#include "comparators.h"
#include "cycle_sort_VList.h"
#include <stdlib.h>

void cycle_sort_vlist(VList *vl, Comparator cmp)
{
    int n = vlist_get_size(vl);
    if (n <= 1) return;

    for (int cycle_start = 0; cycle_start < n - 1; cycle_start++) {
        Publication item;
        vlist_get(vl, cycle_start, &item);

        // Находим правильную позицию для item
        int pos = cycle_start;
        for (int i = cycle_start + 1; i < n; i++) {
            Publication current;
            vlist_get(vl, i, &current);
            if (cmp(&current, &item) < 0) {
                pos++;
            }
        }

        if (pos == cycle_start) continue;

        Publication at_pos;
        vlist_get(vl, pos, &at_pos);
        while (cmp(&item, &at_pos) == 0) {
            pos++;
            vlist_get(vl, pos, &at_pos);
        }

        Publication temp = at_pos;
        vlist_set(vl, pos, &item);
        item = temp;

        while (pos != cycle_start) {
            pos = cycle_start;
            for (int i = cycle_start + 1; i < n; i++) {
                Publication current;
                vlist_get(vl, i, &current);
                if (cmp(&current, &item) < 0) {
                    pos++;
                }
            }

            vlist_get(vl, pos, &at_pos);
            while (cmp(&item, &at_pos) == 0) {
                pos++;
                vlist_get(vl, pos, &at_pos);
            }

            temp = at_pos;
            vlist_set(vl, pos, &item);
            item = temp;
        }
    }
}