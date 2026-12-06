#include "test.h"
#include "container.h"
#include "struct_publication.h"

#include <string.h>
#include <stdio.h>

static Publication make_pub(const char *title, int year, int citations)
{
    Publication p = {0};
    pub_set_title(&p, title);
    pub_set_year(&p, year);
    pub_set_citations(&p, citations);
    return p;
}

static int pub_equal(const Publication *a, const Publication *b)
{
    return strcmp(pub_get_title(a), pub_get_title(b)) == 0 &&
           pub_get_year(a) == pub_get_year(b) &&
           pub_get_citations(a) == pub_get_citations(b);
}

TEST_BEGIN(push)
    Container c;
    container_init(&c);
    Publication p1 = make_pub("Pub1", 2020, 10);
    Publication p2 = make_pub("Pub2", 2021, 20);

    c.stack.push(&c, &p1);
    c.stack.push(&c, &p2);

    ASSERT_EQ(c.methods.get_size(&c), 2);
    ASSERT(!c.stack.is_empty(&c));

    Publication peeked;
    c.stack.peek(&c, &peeked);
    ASSERT(pub_equal(&peeked, &p2));

    c.methods.clear(&c);
TEST_END

TEST_BEGIN(pop)
    Container c;
    container_init(&c);
    Publication p1 = make_pub("Pub1", 2020, 10);
    Publication p2 = make_pub("Pub2", 2021, 20);
    c.stack.push(&c, &p1);
    c.stack.push(&c, &p2);

    Publication popped;
    c.stack.pop(&c, &popped);

    ASSERT(pub_equal(&popped, &p2));
    ASSERT_EQ(c.methods.get_size(&c), 1);

    c.stack.pop(&c, &popped);
    ASSERT(pub_equal(&popped, &p1));
    ASSERT(c.stack.is_empty(&c));

    c.stack.pop(&c, &popped);
    ASSERT(c.stack.is_empty(&c));

    c.methods.clear(&c);
TEST_END

TEST_BEGIN(peek)
    Container c;
    container_init(&c);
    Publication p1 = make_pub("Pub1", 2020, 10);
    Publication p2 = make_pub("Pub2", 2021, 20);
    c.stack.push(&c, &p1);
    c.stack.push(&c, &p2);

    Publication peeked;
    c.stack.peek(&c, &peeked);

    ASSERT(pub_equal(&peeked, &p2));
    ASSERT_EQ(c.methods.get_size(&c), 2);

    c.stack.peek(&c, &peeked);
    ASSERT(pub_equal(&peeked, &p2));

    Container empty;
    container_init(&empty);
    Publication empty_peeked = {0};
    pub_set_title(&empty_peeked, "ShouldNotAppear");
    empty.stack.peek(&empty, &empty_peeked);

    c.methods.clear(&c);
    empty.methods.clear(&empty);
TEST_END

TEST_BEGIN(is_empty)
    Container c;
    container_init(&c);

    ASSERT(c.stack.is_empty(&c));

    Publication p = make_pub("Pub", 2020, 10);
    c.stack.push(&c, &p);
    ASSERT(!c.stack.is_empty(&c));

    c.stack.pop(&c, &p);
    ASSERT(c.stack.is_empty(&c));

    c.methods.clear(&c);
TEST_END

TEST_BEGIN(get_size)
    Container c;
    container_init(&c);
    Publication p1 = make_pub("Pub1", 2020, 10);
    Publication p2 = make_pub("Pub2", 2021, 20);

    ASSERT_EQ(c.methods.get_size(&c), 0);

    c.stack.push(&c, &p1);
    ASSERT_EQ(c.methods.get_size(&c), 1);

    c.stack.push(&c, &p2);
    ASSERT_EQ(c.methods.get_size(&c), 2);

    c.stack.pop(&c, &p1);
    ASSERT_EQ(c.methods.get_size(&c), 1);

    c.methods.clear(&c);
TEST_END

TEST_BEGIN(get)
    Container c;
    container_init(&c);
    Publication p1 = make_pub("Pub1", 2020, 10);
    Publication p2 = make_pub("Pub2", 2021, 20);
    Publication p3 = make_pub("Pub3", 2022, 30);
    c.stack.push(&c, &p1);
    c.stack.push(&c, &p2);
    c.stack.push(&c, &p3);

    Publication got = c.methods.get(&c, 0);
    ASSERT(pub_equal(&got, &p1));

    got = c.methods.get(&c, 1);
    ASSERT(pub_equal(&got, &p2));

    got = c.methods.get(&c, 2);
    ASSERT(pub_equal(&got, &p3));

    got = c.methods.get(&c, 5);
    ASSERT_EQ(pub_get_year(&got), 0);

    got = c.methods.get(&c, -1);
    ASSERT_EQ(pub_get_year(&got), 0);

    c.methods.clear(&c);
TEST_END

TEST_BEGIN(get_ptr)
    Container c;
    container_init(&c);
    Publication p1 = make_pub("Pub1", 2020, 10);
    Publication p2 = make_pub("Pub2", 2021, 20);
    c.stack.push(&c, &p1);
    c.stack.push(&c, &p2);

    void *ptr0 = c.methods.get_ptr(&c, 0);
    void *ptr1 = c.methods.get_ptr(&c, 1);
    void *ptr_bad = c.methods.get_ptr(&c, 10);
    void *ptr_neg = c.methods.get_ptr(&c, -1);

    ASSERT(ptr0 != NULL);
    ASSERT(ptr1 != NULL);
    ASSERT(ptr_bad == NULL);
    ASSERT(ptr_neg == NULL);

    ASSERT_STR_EQ(pub_get_title((Publication *)ptr0), "Pub1");
    ASSERT_STR_EQ(pub_get_title((Publication *)ptr1), "Pub2");

    pub_set_year((Publication *)ptr0, 9999);
    Publication got = c.methods.get(&c, 0);
    ASSERT_EQ(pub_get_year(&got), 9999);

    c.methods.clear(&c);
TEST_END

TEST_BEGIN(set)
    Container c;
    container_init(&c);
    Publication p1 = make_pub("Pub1", 2020, 10);
    Publication p2 = make_pub("Pub2", 2021, 20);
    Publication p3 = make_pub("Pub3", 2022, 30);
    Publication replacement = make_pub("Replaced", 2023, 99);
    c.stack.push(&c, &p1);
    c.stack.push(&c, &p2);
    c.stack.push(&c, &p3);

    c.methods.set(&c, 1, &replacement);

    Publication got = c.methods.get(&c, 1);
    ASSERT(pub_equal(&got, &replacement));

    got = c.methods.get(&c, 0);
    ASSERT(pub_equal(&got, &p1));

    got = c.methods.get(&c, 2);
    ASSERT(pub_equal(&got, &p3));

    c.methods.set(&c, 10, &replacement);
    ASSERT_EQ(c.methods.get_size(&c), 3);

    c.methods.set(&c, -1, &replacement);
    ASSERT_EQ(c.methods.get_size(&c), 3);

    c.methods.clear(&c);
TEST_END

TEST_BEGIN(iterators)
    Container c;
    container_init(&c);
    Publication p1 = make_pub("Pub1", 2020, 10);
    Publication p2 = make_pub("Pub2", 2021, 20);
    Publication p3 = make_pub("Pub3", 2022, 30);
    c.stack.push(&c, &p1);
    c.stack.push(&c, &p2);
    c.stack.push(&c, &p3);

    Node *begin = c.methods.begin(&c);
    Node *end = c.methods.end(&c);

    ASSERT(begin != NULL);
    ASSERT(end != NULL);
    ASSERT(pub_equal(&begin->data, &p1));
    ASSERT(pub_equal(&end->data, &p3));

    Node *next = c.methods.next(begin);
    ASSERT(next != NULL);
    ASSERT(pub_equal(&next->data, &p2));

    Node *prev = c.methods.prev(end);
    ASSERT(prev != NULL);
    ASSERT(pub_equal(&prev->data, &p2));

    ASSERT(c.methods.next(end) == NULL);
    ASSERT(c.methods.prev(begin) == NULL);
    ASSERT(c.methods.next(NULL) == NULL);
    ASSERT(c.methods.prev(NULL) == NULL);

    int count = 0;
    Node *cur = c.methods.begin(&c);
    while (cur) {
        count++;
        cur = c.methods.next(cur);
    }
    ASSERT_EQ(count, 3);

    c.methods.clear(&c);
TEST_END

TEST_BEGIN(swap)
    Container c;
    container_init(&c);
    Publication p1 = make_pub("Pub1", 2020, 10);
    Publication p2 = make_pub("Pub2", 2021, 20);
    Publication p3 = make_pub("Pub3", 2022, 30);
    c.stack.push(&c, &p1);
    c.stack.push(&c, &p2);
    c.stack.push(&c, &p3);

    c.methods.swap(&c, 0, 2);

    Publication got0 = c.methods.get(&c, 0);
    Publication got1 = c.methods.get(&c, 1);
    Publication got2 = c.methods.get(&c, 2);
    ASSERT(pub_equal(&got0, &p3));
    ASSERT(pub_equal(&got1, &p2));
    ASSERT(pub_equal(&got2, &p1));

    c.methods.swap(&c, 1, 1);
    got1 = c.methods.get(&c, 1);
    ASSERT(pub_equal(&got1, &p2));

    c.methods.swap(&c, 0, 10);
    c.methods.swap(&c, -1, 0);
    c.methods.swap(&c, 0, 0);

    c.methods.clear(&c);
TEST_END

TEST_BEGIN(from_array_to_array)
    Container c;
    container_init(&c);
    Publication arr_in[3] = {
        make_pub("A", 2020, 10),
        make_pub("B", 2021, 20),
        make_pub("C", 2022, 30)
    };

    c.methods.from_array(&c, arr_in, 3);

    ASSERT_EQ(c.methods.get_size(&c), 3);
    Publication got0 = c.methods.get(&c, 0);
    Publication got1 = c.methods.get(&c, 1);
    Publication got2 = c.methods.get(&c, 2);
    ASSERT(pub_equal(&got0, &arr_in[0]));
    ASSERT(pub_equal(&got1, &arr_in[1]));
    ASSERT(pub_equal(&got2, &arr_in[2]));

    int out_size = 0;
    Publication *arr_out = c.methods.to_array(&c, &out_size);

    ASSERT(arr_out != NULL);
    ASSERT_EQ(out_size, 3);
    ASSERT(pub_equal(&arr_out[0], &arr_in[0]));
    ASSERT(pub_equal(&arr_out[1], &arr_in[1]));
    ASSERT(pub_equal(&arr_out[2], &arr_in[2]));

    free(arr_out);

    c.methods.clear(&c);
    arr_out = c.methods.to_array(&c, &out_size);
    ASSERT(arr_out == NULL);
    ASSERT_EQ(out_size, 0);

    c.methods.clear(&c);
TEST_END

TEST_BEGIN(insert)
    Container c;
    container_init(&c);
    Publication p1 = make_pub("Pub1", 2020, 10);
    Publication p2 = make_pub("Pub2", 2021, 20);
    Publication p3 = make_pub("Pub3", 2022, 30);
    Publication p4 = make_pub("Pub4", 2023, 40);

    c.stack.push(&c, &p1);
    c.stack.push(&c, &p3);

    c.methods.insert(&c, 1, &p2);

    ASSERT_EQ(c.methods.get_size(&c), 3);
    Publication got0 = c.methods.get(&c, 0);
    Publication got1 = c.methods.get(&c, 1);
    Publication got2 = c.methods.get(&c, 2);
    ASSERT(pub_equal(&got0, &p1));
    ASSERT(pub_equal(&got1, &p2));
    ASSERT(pub_equal(&got2, &p3));

    c.methods.insert(&c, 0, &p4);
    ASSERT_EQ(c.methods.get_size(&c), 4);
    got0 = c.methods.get(&c, 0);
    got1 = c.methods.get(&c, 1);
    ASSERT(pub_equal(&got0, &p4));
    ASSERT(pub_equal(&got1, &p1));

    Publication p5 = make_pub("Pub5", 2024, 50);
    c.methods.insert(&c, 4, &p5);
    ASSERT_EQ(c.methods.get_size(&c), 5);
    Publication got4 = c.methods.get(&c, 4);
    ASSERT(pub_equal(&got4, &p5));

    c.methods.insert(&c, 100, &p5);
    ASSERT_EQ(c.methods.get_size(&c), 5);

    c.methods.insert(&c, -1, &p5);
    ASSERT_EQ(c.methods.get_size(&c), 5);

    c.methods.clear(&c);
TEST_END

TEST_BEGIN(erase)
    Container c;
    container_init(&c);
    Publication p1 = make_pub("Pub1", 2020, 10);
    Publication p2 = make_pub("Pub2", 2021, 20);
    Publication p3 = make_pub("Pub3", 2022, 30);
    c.stack.push(&c, &p1);
    c.stack.push(&c, &p2);
    c.stack.push(&c, &p3);

    c.methods.erase(&c, 1);

    ASSERT_EQ(c.methods.get_size(&c), 2);
    Publication got0 = c.methods.get(&c, 0);
    Publication got1 = c.methods.get(&c, 1);
    ASSERT(pub_equal(&got0, &p1));
    ASSERT(pub_equal(&got1, &p3));

    c.methods.erase(&c, 0);
    ASSERT_EQ(c.methods.get_size(&c), 1);
    got0 = c.methods.get(&c, 0);
    ASSERT(pub_equal(&got0, &p3));

    c.methods.erase(&c, 0);
    ASSERT_EQ(c.methods.get_size(&c), 0);
    ASSERT(c.stack.is_empty(&c));

    c.methods.erase(&c, 5);
    ASSERT_EQ(c.methods.get_size(&c), 0);

    c.methods.erase(&c, -1);
    ASSERT_EQ(c.methods.get_size(&c), 0);

    c.methods.clear(&c);
TEST_END

TEST_BEGIN(clear)
    Container c;
    container_init(&c);
    Publication p1 = make_pub("Pub1", 2020, 10);
    Publication p2 = make_pub("Pub2", 2021, 20);
    c.stack.push(&c, &p1);
    c.stack.push(&c, &p2);

    c.methods.clear(&c);

    ASSERT_EQ(c.methods.get_size(&c), 0);
    ASSERT(c.stack.is_empty(&c));
    ASSERT(c.methods.begin(&c) == NULL);
    ASSERT(c.methods.end(&c) == NULL);

    c.methods.clear(&c);
    ASSERT_EQ(c.methods.get_size(&c), 0);

    c.stack.push(&c, &p1);
    ASSERT_EQ(c.methods.get_size(&c), 1);

    c.methods.clear(&c);
TEST_END

TEST_BEGIN(empty_container_operations)
    Container c;
    container_init(&c);

    ASSERT(c.stack.is_empty(&c));
    ASSERT_EQ(c.methods.get_size(&c), 0);
    ASSERT(c.methods.begin(&c) == NULL);
    ASSERT(c.methods.end(&c) == NULL);

    Publication p;
    c.stack.pop(&c, &p);
    c.stack.peek(&c, &p);

    c.methods.get(&c, 0);
    c.methods.get_ptr(&c, 0);
    c.methods.set(&c, 0, &p);
    c.methods.erase(&c, 0);
    c.methods.swap(&c, 0, 1);

    int size = 0;
    Publication *arr = c.methods.to_array(&c, &size);
    ASSERT(arr == NULL);
    ASSERT_EQ(size, 0);

    c.methods.clear(&c);
TEST_END


int main()
{
    printf("=== Container Tests ===\n\n");

    RUN_TEST(push);
    RUN_TEST(pop);
    RUN_TEST(peek);
    RUN_TEST(is_empty);
    RUN_TEST(get_size);
    RUN_TEST(get);
    RUN_TEST(get_ptr);
    RUN_TEST(set);
    RUN_TEST(iterators);
    RUN_TEST(insert);
    RUN_TEST(erase);
    RUN_TEST(swap);
    RUN_TEST(from_array_to_array);
    RUN_TEST(clear);
    RUN_TEST(empty_container_operations);

    printf("\nResults: %d/%d passed, %d failed\n", tests_passed, tests_run, tests_failed);
    if (tests_failed > 0) {
        return 1;
    }
    return 0;
}