#include "container_VList.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

static VListBlock* vlist_create_block(int capacity, VListBlock *prev)
{
    VListBlock *block = malloc(sizeof(VListBlock));
    block->data = malloc(capacity * sizeof(Publication));
    block->size = 0;
    block->capacity = capacity;
    block->prev = prev;
    return block;
}

static void vlist_free_block(VListBlock *block)
{
    if (block) {
        free(block->data);
        free(block);
    }
}

static void vlist_find_index(const VList *vl, int index, 
                             VListBlock **out_block, int *out_offset)
{
    int num_blocks = 0;
    VListBlock *current = vl->head;
    while (current) {
        num_blocks++;
        current = current->prev;
    }
    
    VListBlock **blocks = malloc(num_blocks * sizeof(VListBlock*));
    current = vl->head;
    for (int i = num_blocks - 1; i >= 0; i--) {
        blocks[i] = current;
        current = current->prev;
    }
    
    int accumulated = 0;
    for (int i = 0; i < num_blocks; i++) {
        if (index < accumulated + blocks[i]->size) {
            *out_block = blocks[i];
            *out_offset = index - accumulated;
            free(blocks);
            return;
        }
        accumulated += blocks[i]->size;
    }
    
    free(blocks);
    *out_block = NULL;
    *out_offset = 0;
}









void vlist_init(VList *vl)
{
    vl->head = vlist_create_block(VLIST_INITIAL_BLOCK_SIZE, NULL);
    vl->total_size = 0;
}

void vlist_clear(VList *vl)
{
    VListBlock *current = vl->head;
    while (current) {
        VListBlock *prev = current->prev;
        vlist_free_block(current);
        current = prev;
    }
    vl->head = vlist_create_block(VLIST_INITIAL_BLOCK_SIZE, NULL);
    vl->total_size = 0;
}

void vlist_push(VList *vl, const Publication *pub)
{
    if (vl->head->size >= vl->head->capacity) {
        VListBlock *new_block = vlist_create_block(vl->head->capacity * 2, vl->head);
        vl->head = new_block;
    }
    
    vl->head->data[vl->head->size] = *pub;
    vl->head->size++;
    vl->total_size++;
}

void vlist_pop(VList *vl, Publication *pub)
{
    if (vl->total_size == 0) return;
    
    vl->head->size--;
    if (pub) {
        *pub = vl->head->data[vl->head->size];
    }
    vl->total_size--;
    
    if (vl->head->size == 0 && vl->head->prev) {
        VListBlock *old = vl->head;
        vl->head = vl->head->prev;
        vlist_free_block(old);
    }
}

void vlist_peek(const VList *vl, Publication *pub)
{
    if (vl->total_size == 0 || !pub) return;
    *pub = vl->head->data[vl->head->size - 1];
}

int vlist_is_empty(const VList *vl)
{
    return vl->total_size == 0;
}

int vlist_get_size(const VList *vl)
{
    return vl->total_size;
}

void vlist_get(const VList *vl, int index, Publication *pub)
{
    if (index < 0 || index >= vl->total_size || !pub) return;
    
    VListBlock *block;
    int offset;
    vlist_find_index(vl, index, &block, &offset);
    
    if (block) {
        *pub = block->data[offset];
    }
}

void vlist_set(VList *vl, int index, const Publication *pub)
{
    if (index < 0 || index >= vl->total_size || !pub) return;
    
    VListBlock *block;
    int offset;
    vlist_find_index(vl, index, &block, &offset);
    
    if (block) {
        block->data[offset] = *pub;
    }
}

void vlist_swap(VList *vl, int index1, int index2)
{
    if (index1 < 0 || index1 >= vl->total_size) return;
    if (index2 < 0 || index2 >= vl->total_size) return;
    if (index1 == index2) return;
    
    Publication pub1, pub2;
    vlist_get(vl, index1, &pub1);
    vlist_get(vl, index2, &pub2);
    
    vlist_set(vl, index1, &pub2);
    vlist_set(vl, index2, &pub1);
}

void vlist_insert(VList *vl, int index, const Publication *pub)
{
    if (index < 0 || index > vl->total_size) return;
    
    int old_size = vl->total_size;
    Publication *temp = malloc((old_size + 1) * sizeof(Publication));
    if (!temp) return;

    for (int i = 0; i < old_size; i++) {
        vlist_get(vl, i, &temp[i]);
    }

    for (int i = old_size; i > index; i--) {
        temp[i] = temp[i - 1];
    }
    temp[index] = *pub;

    vlist_clear(vl);
    for (int i = 0; i < old_size + 1; i++) {
        vlist_push(vl, &temp[i]);
    }
    
    free(temp);
}

void vlist_erase(VList *vl, int index)
{
    if (index < 0 || index >= vl->total_size) return;
    
    int old_size = vl->total_size;
    Publication *temp = malloc(old_size * sizeof(Publication));
    if (!temp) return;
    
    for (int i = 0; i < old_size; i++) {
        vlist_get(vl, i, &temp[i]);
    }

    for (int i = index; i < old_size - 1; i++) {
        temp[i] = temp[i + 1];
    }

    vlist_clear(vl);
    for (int i = 0; i < old_size - 1; i++) {
        vlist_push(vl, &temp[i]);
    }
    
    free(temp);
}

void vlist_from_array(VList *vl, const Publication *array, int size)
{
    vlist_clear(vl);
    for (int i = 0; i < size; i++) {
        vlist_push(vl, &array[i]);
    }
}

Publication* vlist_to_array(const VList *vl, int *size)
{
    if (!size) return NULL;
    
    *size = vl->total_size;
    if (vl->total_size == 0) return NULL;
    
    Publication *array = malloc(vl->total_size * sizeof(Publication));
    if (!array) return NULL;
    

    int pos = vl->total_size;
    
    VListBlock *current = vl->head;
    while (current) {
        pos -= current->size;

        memcpy(&array[pos], current->data, current->size * sizeof(Publication));
        current = current->prev;
    }
    
    return array;
}