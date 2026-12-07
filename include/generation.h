#pragma once

#include "container.h"

#include <stdio.h>

#define TITLES_COUNT 30
#define SURNAME_COUNT 40
#define INITIALS_COUNT 30
#define JOURNAL_COUNT 30
#define MAX_YEAR_GENERATE 2026
#define MIN_YEAR_GENERATE 1985
#define MAX_VOLUME_GENERATE 15
#define MAX_PAGES_GENERATE 1000
#define MAX_CITATIONS_GENERATE 500



void generate_data(FILE *out, int count);
void generate_data_to_container(Container *c, int count);
