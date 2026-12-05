#include "sortings.h"
#include "container.h"
#include <stdlib.h>
#include <string.h>

void container_init(Container *container);

static void move_stack_preserve_order(Container *src, Container *dst, size_t elem_size)
{
    Container tmp;
    container_init(&tmp);
    void *buf = malloc(elem_size);

    while (!src->stack.is_empty(src)) {
        src->stack.pop(src, buf);
        tmp.stack.push(&tmp, buf);
    }
    while (!tmp.stack.is_empty(&tmp)) {
        tmp.stack.pop(&tmp, buf);
        dst->stack.push(dst, buf);
    }

    free(buf);
    tmp.methods.clear(&tmp);
}


void cocktail_sort(Container *c, Comparator cmp, size_t elem_size)
{
    if (c->stack.is_empty(c)) return;

    Container t1, t2, t3;
    container_init(&t1);
    container_init(&t2);
    container_init(&t3);

    void *curr = malloc(elem_size);
    void *next = malloc(elem_size);
    void *buf  = malloc(elem_size);
    int swapped;

    do {
        swapped = 0;
        while (!c->stack.is_empty(c)) {
            c->stack.pop(c, buf);
            t1.stack.push(&t1, buf);
        }
        t1.stack.pop(&t1, curr);
        while (!t1.stack.is_empty(&t1)) {
            t1.stack.pop(&t1, next);
            if (cmp(curr, next) > 0) {
                t2.stack.push(&t2, next);
                swapped = 1;
            } else {
                t2.stack.push(&t2, curr);
                memcpy(curr, next, elem_size);
            }
        }
        t2.stack.push(&t2, curr);
        while (!t2.stack.is_empty(&t2)) {
            t2.stack.pop(&t2, buf);
            t3.stack.push(&t3, buf);
        }
        while (!t3.stack.is_empty(&t3)) {
            t3.stack.pop(&t3, buf);
            c->stack.push(c, buf);
        }


        c->stack.pop(c, curr);
        while (!c->stack.is_empty(c)) {
            c->stack.pop(c, next);
            if (cmp(curr, next) < 0) {
                t1.stack.push(&t1, next);
                swapped = 1;
            } else {
                t1.stack.push(&t1, curr);
                memcpy(curr, next, elem_size);
            }
        }
        t1.stack.push(&t1, curr);
        while (!t1.stack.is_empty(&t1)) {
            t1.stack.pop(&t1, buf);
            c->stack.push(c, buf);
        }

    } while (swapped);

    free(curr);
    free(next);
    free(buf);
    t1.methods.clear(&t1);
    t2.methods.clear(&t2);
    t3.methods.clear(&t3);
}


static void quick_sort_impl(Container *c, Comparator cmp, size_t elem_size)
{
    if (c->stack.is_empty(c)) return;

    void *pivot = malloc(elem_size);
    c->stack.peek(c, pivot);
    c->stack.pop(c, pivot);

    if (c->stack.is_empty(c)) {
        c->stack.push(c, pivot);
        free(pivot);
        return;
    }

    Container left, right, equal;
    container_init(&left);
    container_init(&right);
    container_init(&equal);

    c->stack.push(&equal, pivot);

    void *curr = malloc(elem_size);
    while (!c->stack.is_empty(c)) {
        c->stack.pop(c, curr);
        int r = cmp(curr, pivot);
        
        if (r < 0) c->stack.push(&left, curr);
        else if (r > 0) c->stack.push(&right, curr);
        else c->stack.push(&equal, curr);
    }

    quick_sort_impl(&left, cmp, elem_size);
    quick_sort_impl(&right, cmp, elem_size);
    
    move_stack_preserve_order(&left, c, elem_size);
    move_stack_preserve_order(&equal, c, elem_size);
    move_stack_preserve_order(&right, c, elem_size);

    free(pivot);
    free(curr);
    
    left.methods.clear(&left);
    right.methods.clear(&right);
    equal.methods.clear(&equal);
}

void quick_sort(Container *c, Comparator cmp, size_t elem_size)
{
    quick_sort_impl(c, cmp, elem_size);
}