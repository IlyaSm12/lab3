#include "container.h"
#include "struct_publication.h"
#include <stdlib.h>



















static void stack_push(Container *self, const Publication *pub)
{
    Node *node = malloc(sizeof(Node));
    if (!node) return;
    
    pub_copy(&node->data, pub);
    node->prev = NULL;
    node->next = NULL;
    
    if (self->tail == NULL) {
        self->head = node;
        self->tail = node;
    } else {
        node->prev = self->tail;
        self->tail->next = node;
        self->tail = node;
    }
    self->size++;
}

static Publication stack_pop(Container *self)
{
    Publication empty = {0};
    
    if (self->tail == NULL)
        return empty;
    
    Node *temp = self->tail;
    Publication data;
    pub_copy(&data, &temp->data);
    
    self->tail = self->tail->prev;
    if (self->tail) {
        self->tail->next = NULL;
    } else {
        self->head = NULL;
    }
    
    free(temp);
    self->size--;
    
    return data;
}

static Publication stack_peek(const Container *self)
{
    Publication empty = {0};
    
    if (self->tail == NULL)
        return empty;
    
    return self->tail->data;
}

static int stack_is_empty(const Container *self)
{
    return self->size == 0;
}
























static int get_size(const Container *self)
{
    return self->size;
}

static Publication get(const Container *self, int index)
{
    Publication empty = {0};
    
    if (index < 0 || index >= self->size)
        return empty;
    
    Node *current = self->head;
    for (int i = 0; i < index; i++) {
        current = current->next;
    }
    return current->data;
}

static Node *get_begin(const Container *self)
{
    return self->head;
}

static Node *get_end(const Container *self)
{
    return self->tail;
}

static Node *get_next(const Node *node)
{
    if (node == NULL)
        return NULL;
    return node->next;
}

static Node *get_prev(const Node *node)
{
    if (node == NULL)
        return NULL;
    return node->prev;
}

static void insert(Container *self, int index, const Publication *pub)
{
    if (index < 0 || index > self->size) return;
    
    Container left, right;
    container_init(&left);
    container_init(&right);
    
    Node *current = self->head;
    int pos = 0;
    
    while (current) {
        Publication data = current->data;
        Node *next = current->next;
        
        if (pos < index) {
            left.stack.push(&left, &data);
        } else {
            right.stack.push(&right, &data);
        }
        
        current = next;
        pos++;
    }
    
    self->methods.clear(self);

    int left_size = 0;
    Publication *left_array = left.methods.to_array(&left, &left_size);
    if (left_array) {
        for (int i = 0; i < left_size; i++) {
            self->stack.push(self, &left_array[i]);
        }
        free(left_array);
    }
    
    self->stack.push(self, pub);
    
    int right_size = 0;
    Publication *right_array = right.methods.to_array(&right, &right_size);
    if (right_array) {
        for (int i = 0; i < right_size; i++) {
            self->stack.push(self, &right_array[i]);
        }
        free(right_array);
    }
    
    left.methods.clear(&left);
    right.methods.clear(&right);
}

static void erase(Container *self, int index)
{
    if (index < 0 || index >= self->size) return;
    
    if (index == 0) {
        Node *temp = self->head;
        self->head = self->head->next;
        if (self->head) {
            self->head->prev = NULL;
        } else {
            self->tail = NULL;
        }
        free(temp);
        self->size--;
        return;
    }
    
    if (index == self->size - 1) {
        self->stack.pop(self);
        return;
    }
    
    Node *current = self->head;
    for (int i = 0; i < index; i++) {
        current = current->next;
    }
    
    current->prev->next = current->next;
    current->next->prev = current->prev;
    free(current);
    self->size--;
}

static void swap(Container *self, int index1, int index2)
{
    if (index1 < 0 || index1 >= self->size ||
        index2 < 0 || index2 >= self->size ||
        index1 == index2) return;
    
    Node *node1 = self->head;
    for (int i = 0; i < index1; i++) {
        node1 = node1->next;
    }
    
    Node *node2 = self->head;
    for (int i = 0; i < index2; i++) {
        node2 = node2->next;
    }
    
    Publication temp;
    pub_copy(&temp, &node1->data);
    pub_copy(&node1->data, &node2->data);
    pub_copy(&node2->data, &temp);
}

static void from_array(Container *self, const Publication *array, int size)
{
    self->methods.clear(self);
    for (int i = 0; i < size; i++) {
        self->stack.push(self, &array[i]);
    }
}

static Publication *to_array(const Container *self, int *size)
{
    *size = self->size;
    if (self->size == 0) return NULL;
    
    Publication *array = malloc(sizeof(Publication) * self->size);
    if (!array) return NULL;
    
    Node *current = self->head;
    for (int i = 0; i < self->size; i++) {
        pub_copy(&array[i], &current->data);
        current = current->next;
    }
    
    return array;
}

static void clear(Container *self)
{
    Node *current = self->head;
    while (current) {
        Node *next = current->next;
        free(current);
        current = next;
    }
    self->head = NULL;
    self->tail = NULL;
    self->size = 0;
}






















void container_init(Container *container)
{
    container->head = NULL;
    container->tail = NULL;
    container->size = 0;

    container->stack.push = &stack_push;
    container->stack.pop = &stack_pop;
    container->stack.peek = &stack_peek;
    container->stack.is_empty = &stack_is_empty;
    
    container->methods.get_size = &get_size;
    container->methods.get = &get;
    container->methods.begin = &get_begin;
    container->methods.end = &get_end;
    container->methods.next = &get_next;
    container->methods.prev = &get_prev;
    container->methods.insert = &insert;
    container->methods.erase = &erase;
    container->methods.swap = &swap;
    container->methods.from_array = &from_array;
    container->methods.to_array = &to_array;
    container->methods.clear = &clear;
}