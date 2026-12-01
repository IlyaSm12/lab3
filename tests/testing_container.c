#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "container.h"

static Publication make_pub(const char *title, int year, int citations)
{
    Publication p = {0};
    strncpy(p.title, title, BUFF_SIZE - 1);
    p.year = year;
    p.citations = citations;
    return p;
}

static void print_pub(const char *label, const Publication *p)
{
    printf("%s: %s (%d, %d цит.)\n", label, p->title, p->year, p->citations);
}

int main(void)
{
    Container c;
    container_init(&c);

    printf("=== Тест методов стека ===\n");
    
    Publication p1 = make_pub("Paper A", 2020, 10);
    Publication p2 = make_pub("Paper B", 2021, 20);
    Publication p3 = make_pub("Paper C", 2022, 30);

    printf("is_empty: %s\n", c.stack.is_empty(&c) ? "да" : "нет");

    c.stack.push(&c, &p1);
    c.stack.push(&c, &p2);
    c.stack.push(&c, &p3);

    printf("Размер после 3 push: %d\n", c.methods.get_size(&c));

    Publication top = c.stack.peek(&c);
    print_pub("Верхний элемент (peek)", &top);

    Publication popped = c.stack.pop(&c);
    print_pub("Извлечён (pop)", &popped);
    printf("Размер после pop: %d\n", c.methods.get_size(&c));

    printf("\n=== Тест общих методов ===\n");

    Publication p0 = c.methods.get(&c, 0);
    print_pub("Элемент по индексу 0", &p0);

    Publication p1_idx = c.methods.get(&c, 1);
    print_pub("Элемент по индексу 1", &p1_idx);

    printf("\n--- Итерация (begin -> end) ---\n");
    Node *n = c.methods.begin(&c);
    while (n) {
        print_pub("  ", &n->data);
        n = c.methods.next(n);
    }

    printf("\n--- Вставка в середину (индекс 1) ---\n");
    Publication p4 = make_pub("Paper X", 2023, 5);
    c.methods.insert(&c, 1, &p4);
    printf("Размер после insert: %d\n", c.methods.get_size(&c));

    n = c.methods.begin(&c);
    while (n) {
        print_pub("  ", &n->data);
        n = c.methods.next(n);
    }

    printf("\n--- Swap элементов 0 и 2 ---\n");
    c.methods.swap(&c, 0, 2);
    n = c.methods.begin(&c);
    while (n) {
        print_pub("  ", &n->data);
        n = c.methods.next(n);
    }

    printf("\n--- Erase элемента 1 ---\n");
    c.methods.erase(&c, 1);
    printf("Размер после erase: %d\n", c.methods.get_size(&c));
    n = c.methods.begin(&c);
    while (n) {
        print_pub("  ", &n->data);
        n = c.methods.next(n);
    }

    printf("\n--- Конвертация в массив ---\n");
    int size = 0;
    Publication *arr = c.methods.to_array(&c, &size);
    printf("Размер массива: %d\n", size);
    for (int i = 0; i < size; i++) {
        print_pub("  arr[i]", &arr[i]);
    }
    free(arr);

    printf("\n--- from_array ---\n");
    Publication new_arr[2] = {
        make_pub("New1", 2024, 100),
        make_pub("New2", 2025, 200)
    };
    c.methods.from_array(&c, new_arr, 2);
    printf("Размер после from_array: %d\n", c.methods.get_size(&c));
    n = c.methods.begin(&c);
    while (n) {
        print_pub("  ", &n->data);
        n = c.methods.next(n);
    }

    printf("\n--- Clear ---\n");
    c.methods.clear(&c);
    printf("Размер после clear: %d\n", c.methods.get_size(&c));
    printf("is_empty: %s\n", c.stack.is_empty(&c) ? "да" : "нет");

    return 0;
}