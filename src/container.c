#include "container.h"

#include <stdlib.h>

void container_init(Container *container)
{
    container->head = NULL;
    container->tail = NULL;
    container->size = 0;
}

int container_size(const Container *container)
{
    return container->size;
}

Publication container_get(const Container *container, int index)
{
    if (index < 0 || index >= container->size) {
        Publication empty = {0};
        return empty;
    }

    Node *current = container->head;
    for (int i = 0; i < index; i++) {
        current = current->next;
    }
    return current->data;
}

Node *container_begin(const Container *container)
{
    return container->head;
}

Node *container_end(const Container *container)
{
    return container->tail;
}

Node *container_next(const Node *node)
{
    if (node == NULL)
        return NULL;
    return node->next;
}

Node *container_prev(const Node *node)
{
    if (node == NULL)
        return NULL;
    return node->prev;
}

static Node *create_node(const Publication *pub)
{
    Node *node = malloc(sizeof(Node));
    if (!node) return NULL;
    node->data = *pub;
    node->prev = NULL;
    node->next = NULL;
    return node;
}

void container_push_front(Container *container, const Publication *pub)
{
    Node *node = create_node(pub);
    if (!node) return;

    if (container->head == NULL) {
        container->head = node;
        container->tail = node;
    } else {
        node->next = container->head;
        container->head->prev = node;
        container->head = node;
    }
    container->size++;
}

void container_push_back(Container *container, const Publication *pub)
{
    Node *node = create_node(pub);
    if (!node) return;

    if (container->tail == NULL) {
        container->head = node;
        container->tail = node;
    } else {
        node->prev = container->tail;
        container->tail->next = node;
        container->tail = node;
    }
    container->size++;
}

void container_insert(Container *container, int index, const Publication *pub)
{
    if (index < 0 || index > container->size) return;

    if (index == 0) {
        container_push_front(container, pub);
        return;
    }
    if (index == container->size) {
        container_push_back(container, pub);
        return;
    }

    Node *current = container->head;
    for (int i = 0; i < index; i++) {
        current = current->next;
    }

    Node *node = create_node(pub);
    if (!node) return;

    node->prev = current->prev;
    node->next = current;
    current->prev->next = node;
    current->prev = node;
    container->size++;
}

void container_pop_front(Container *container)
{
    if (container->head == NULL) return;

    Node *temp = container->head;
    container->head = container->head->next;

    if (container->head) {
        container->head->prev = NULL;
    } else {
        container->tail = NULL;
    }

    free(temp);
    container->size--;
}

void container_pop_back(Container *container)
{
    if (container->tail == NULL) return;

    Node *temp = container->tail;
    container->tail = container->tail->prev;

    if (container->tail) {
        container->tail->next = NULL;
    } else {
        container->head = NULL;
    }

    free(temp);
    container->size--;
}

void container_erase(Container *container, int index)
{
    if (index < 0 || index >= container->size) return;

    if (index == 0) {
        container_pop_front(container);
        return;
    }
    if (index == container->size - 1) {
        container_pop_back(container);
        return;
    }

    Node *current = container->head;
    for (int i = 0; i < index; i++) {
        current = current->next;
    }

    current->prev->next = current->next;
    current->next->prev = current->prev;
    free(current);
    container->size--;
}

void container_swap(Container *container, int index1, int index2)
{
    if (index1 < 0 || index1 >= container->size ||
        index2 < 0 || index2 >= container->size ||
        index1 == index2) return;

    Node *node1 = container->head;
    for (int i = 0; i < index1; i++) {
        node1 = node1->next;
    }

    Node *node2 = container->head;
    for (int i = 0; i < index2; i++) {
        node2 = node2->next;
    }

    Publication temp = node1->data;
    node1->data = node2->data;
    node2->data = temp;
}

void container_from_array(Container *container, const Publication *array, int size)
{
    container_clear(container);
    for (int i = 0; i < size; i++) {
        container_push_back(container, &array[i]);
    }
}

Publication *container_to_array(const Container *container, int *size)
{
    *size = container->size;
    if (container->size == 0) return NULL;

    Publication *array = malloc(sizeof(Publication) * container->size);
    if (!array) return NULL;

    Node *current = container->head;
    for (int i = 0; i < container->size; i++) {
        array[i] = current->data;
        current = current->next;
    }

    return array;
}

void container_clear(Container *container)
{
    Node *current = container->head;
    while (current) {
        Node *next = current->next;
        free(current);
        current = next;
    }
    container->head = NULL;
    container->tail = NULL;
    container->size = 0;
}