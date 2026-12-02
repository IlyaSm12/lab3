#pragma once

#include "container.h"
#include <stdio.h>

#define MAX_STR_LENGTH 1024

void read_csv(FILE *in, Container *container);
void write_csv(FILE *out, const Container *container);
