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

