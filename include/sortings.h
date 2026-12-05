#pragma once

#include "container.h"
#include "command-line_arguments.h"
#include "struct_publication.h"

#include <stdio.h>

typedef int (*Comparator)(const void *a, const void *b);


void cocktail_sort(Container *c, Comparator cmp, size_t elem_size);
void quick_sort(Container *c, Comparator cmp, size_t elem_size);
