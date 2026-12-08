#pragma once

#include "container_VList.h"

typedef int (*Comparator)(const void *a, const void *b);


void cycle_sort_vlist(VList *vl, Comparator cmp);

