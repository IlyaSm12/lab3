#pragma once

#include "struct_publication.h"

#define VLIST_INITIAL_BLOCK_SIZE 1

typedef struct VListBlock VListBlock;

struct VListBlock {
    Publication *data;
    int size;
    int capacity;
    VListBlock *prev;
};


typedef struct VList {
    VListBlock *head;
    int total_size;
} VList;

// void vlist_init(VList *vl);
// void vlist_clear(VList *vl);

// void vlist_push(VList *vl, const Publication *pub);
// void vlist_pop(VList *vl, Publication *pub);
// void vlist_peek(const VList *vl, Publication *pub);
// int vlist_is_empty(const VList *vl);

// int vlist_get_size(const VList *vl);
// void vlist_get(const VList *vl, int index, Publication *pub);
// void vlist_set(VList *vl, int index, const Publication *pub);

// void vlist_insert(VList *vl, int index, const Publication *pub);
// void vlist_erase(VList *vl, int index);
// void vlist_swap(VList *vl, int index1, int index2);

// void vlist_from_array(VList *vl, const Publication *array, int size);
// Publication* vlist_to_array(const VList *vl, int *size);
