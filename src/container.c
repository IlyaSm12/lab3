#include "container.h"
#include "struct_publication.h"
#include <stdlib.h>







void container_init(Container *container);

















static void stack_push(Container *self, const void *data)
{
    Node *node = malloc(sizeof(Node));
    if (!node) return;
    
    pub_copy(&node->data, (const Publication *)data);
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

static void stack_pop(Container *self, void *out)
{
    if (self->tail == NULL) return;
    
    Node *temp = self->tail;
    pub_copy((Publication *)out, &temp->data);
    
    self->tail = self->tail->prev;
    if (self->tail) {
        self->tail->next = NULL;
    } else {
        self->head = NULL;
    }
    
    free(temp);
    self->size--;
}

static void stack_peek(const Container *self, void *out)
{
    if (self->tail == NULL) return;
    pub_copy((Publication *)out, &self->tail->data);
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

static void *get_ptr(Container *self, int index)
{
    if (index < 0 || index >= self->size) return NULL;
    
    Node *current = self->head;
    for (int i = 0; i < index; i++) {
        current = current->next;
    }
    return &current->data;
}

static void set(Container *self, int index, const Publication *pub)
{
    if (index < 0 || index >= self->size) return;
    
    Node *current = self->head;
    for (int i = 0; i < index; i++) {
        current = current->next;
    }
    
    pub_copy(&current->data, pub);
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

    Container new_c;
    container_init(&new_c);

    Node *current = self->head;
    int pos = 0;

    while (current && pos < index) {
        new_c.stack.push(&new_c, &current->data);
        current = current->next;
        pos++;
    }

    new_c.stack.push(&new_c, pub);

    while (current) {
        new_c.stack.push(&new_c, &current->data);
        current = current->next;
    }

    Container t1;
    container_init(&t1);
    void *buf = malloc(sizeof(Publication));
    while (!new_c.stack.is_empty(&new_c)) {
        new_c.stack.pop(&new_c, buf);
        t1.stack.push(&t1, buf);
    }
    free(buf);

    Node *old_head = self->head;
    while (old_head) {
        Node *next = old_head->next;
        free(old_head);
        old_head = next;
    }

    self->head = t1.head;
    self->tail = t1.tail;
    self->size = t1.size;

    t1.head = NULL;
    t1.tail = NULL;
    t1.size = 0;
}

static void erase(Container *self, int index)
{
    if (index < 0 || index >= self->size) return;

    Container new_c;
    container_init(&new_c);

    Node *current = self->head;
    int pos = 0;

    while (current) {
        if (pos != index) {
            new_c.stack.push(&new_c, &current->data);
        }
        current = current->next;
        pos++;
    }
    Container t1;
    container_init(&t1);
    void *buf = malloc(sizeof(Publication));
    while (!new_c.stack.is_empty(&new_c)) {
        new_c.stack.pop(&new_c, buf);
        t1.stack.push(&t1, buf);
    }
    free(buf);

    Node *old_head = self->head;
    while (old_head) {
        Node *next = old_head->next;
        free(old_head);
        old_head = next;
    }

    self->head = t1.head;
    self->tail = t1.tail;
    self->size = t1.size;

    t1.head = NULL;
    t1.tail = NULL;
    t1.size = 0;
}

static void swap(Container *self, int index1, int index2)
{
    int size = self->methods.get_size(self);
    if (index1 < 0 || index1 >= size ||
        index2 < 0 || index2 >= size ||
        index1 == index2) return;
    
    Publication p1 = self->methods.get(self, index1);
    Publication p2 = self->methods.get(self, index2);
    
    self->methods.set(self, index1, &p2);
    self->methods.set(self, index2, &p1);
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
    container->methods.get_ptr = &get_ptr;
    container->methods.set = &set;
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