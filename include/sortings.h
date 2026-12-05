#pragma once

#include "container.h"
#include "command-line_arguments.h"
#include "struct_publication.h"

#include <stdio.h>

typedef int (*Comparator)(const void *a, const void *b);


void sort_data(FILE *in, FILE *out, SortType sort_type);
