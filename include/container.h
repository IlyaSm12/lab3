#pragma once

#include "struct_publication.h"


typedef struct Node Node;

struct Node {
    Publication data;
    Node *prev;
    Node *next;
};

typedef struct Container Container;

void container_init(Container *container);


typedef struct {
    void (*push)(Container *self, const void *data);
    void (*pop)(Container *self, void *out);
    void (*peek)(const Container *self, void *out);
    int (*is_empty)(const Container *self);
} StackMethods;


typedef struct {
    int (*get_size)(const Container *self);
    Publication (*get)(const Container *self, int index);
    void *(*get_ptr)(Container *self, int index);
    void (*set)(Container *self, int index, const Publication *pub);
    Node *(*begin)(const Container *self);
    Node *(*end)(const Container *self);
    Node *(*next)(const Node *node);
    Node *(*prev)(const Node *node);
    void (*insert)(Container *self, int index, const Publication *pub);
    void (*erase)(Container *self, int index);
    void (*swap)(Container *self, int index1, int index2);
    void (*from_array)(Container *self, const Publication *array, int size);
    Publication *(*to_array)(const Container *self, int *size);
    void (*clear)(Container *self);
} ContainerMethods;

struct Container {
    Node *head;
    Node *tail;
    int size;
    
    StackMethods stack;
    ContainerMethods methods;
};


