#pragma once

#include "struct_publication.h"

typedef struct Node {
    Publication data;
    struct Node *prev;
    struct Node *next;
} Node;

typedef struct {
    Node *head;
    Node *tail;
    int size;
} Container;

void container_init(Container *container);

int container_size(const Container *container);

Publication container_get(const Container *container, int index);

Node *container_begin(const Container *container);
Node *container_end(const Container *container);

Node *container_next(const Node *node);
Node *container_prev(const Node *node);

void container_push_front(Container *container, const Publication *pub);
void container_push_back(Container *container, const Publication *pub);
void container_insert(Container *container, int index, const Publication *pub);

void container_pop_front(Container *container);
void container_pop_back(Container *container);
void container_erase(Container *container, int index);

void container_swap(Container *container, int index1, int index2);

void container_from_array(Container *container, const Publication *array, int size);
Publication *container_to_array(const Container *container, int *size);

void container_clear(Container *container);
