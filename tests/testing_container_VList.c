#include "test.h"
#include "container_VList.h"
#include "struct_publication.h"

#include <stdio.h>
#include <string.h>

static Publication make_pub(const char *title, int year, int citations)
{
    Publication p = {0};
    pub_set_title(&p, title);
    pub_set_year(&p, year);
    pub_set_citations(&p, citations);
    return p;
}

TEST_BEGIN(vlist_init_empty)
    VList vl;
    vlist_init(&vl);
    
    ASSERT_EQ(vlist_get_size(&vl), 0);
    ASSERT(vlist_is_empty(&vl));
    
    vlist_clear(&vl);
TEST_END

TEST_BEGIN(vlist_push_and_get)
    VList vl;
    vlist_init(&vl);
    
    Publication p = make_pub("Test", 2020, 10);
    vlist_push(&vl, &p);
    
    ASSERT_EQ(vlist_get_size(&vl), 1);
    
    Publication got;
    vlist_get(&vl, 0, &got);
    ASSERT_STR_EQ(pub_get_title(&got), "Test");
    ASSERT_EQ(pub_get_year(&got), 2020);
    
    vlist_clear(&vl);
TEST_END

TEST_BEGIN(vlist_push_multiple)
    VList vl;
    vlist_init(&vl);
    
    for (int i = 0; i < 10; i++) {
        char title[32];
        snprintf(title, sizeof(title), "Pub%d", i);
        Publication p = make_pub(title, 2020 + i, i * 10);
        vlist_push(&vl, &p);
    }
    
    ASSERT_EQ(vlist_get_size(&vl), 10);
    
    for (int i = 0; i < 10; i++) {
        Publication got;
        vlist_get(&vl, i, &got);
        ASSERT_EQ(pub_get_year(&got), 2020 + i);
    }
    
    vlist_clear(&vl);
TEST_END

TEST_BEGIN(vlist_pop)
    VList vl;
    vlist_init(&vl);
    
    Publication p1 = make_pub("First", 2020, 10);
    Publication p2 = make_pub("Second", 2021, 20);
    vlist_push(&vl, &p1);
    vlist_push(&vl, &p2);
    
    Publication popped;
    vlist_pop(&vl, &popped);
    
    ASSERT_EQ(vlist_get_size(&vl), 1);
    ASSERT_STR_EQ(pub_get_title(&popped), "Second");
    
    vlist_clear(&vl);
TEST_END

TEST_BEGIN(vlist_peek)
    VList vl;
    vlist_init(&vl);
    
    Publication p = make_pub("Test", 2020, 10);
    vlist_push(&vl, &p);
    
    Publication peeked;
    vlist_peek(&vl, &peeked);
    ASSERT_STR_EQ(pub_get_title(&peeked), "Test");
    ASSERT_EQ(vlist_get_size(&vl), 1);  // peek не удаляет
    
    vlist_clear(&vl);
TEST_END

TEST_BEGIN(vlist_block_growth)
    VList vl;
    vlist_init(&vl);
    
    for (int i = 0; i < 100; i++) {
        Publication p = make_pub("Test", 2020, i);
        vlist_push(&vl, &p);
    }
    
    ASSERT_EQ(vlist_get_size(&vl), 100);
    
    for (int i = 0; i < 100; i++) {
        Publication got;
        vlist_get(&vl, i, &got);
        ASSERT_EQ(pub_get_citations(&got), i);
    }
    
    vlist_clear(&vl);
TEST_END

TEST_BEGIN(vlist_set)
    VList vl;
    vlist_init(&vl);
    
    Publication p1 = make_pub("Original", 2020, 10);
    vlist_push(&vl, &p1);
    
    Publication p2 = make_pub("Modified", 2021, 20);
    vlist_set(&vl, 0, &p2);
    
    Publication got;
    vlist_get(&vl, 0, &got);
    ASSERT_STR_EQ(pub_get_title(&got), "Modified");
    ASSERT_EQ(pub_get_year(&got), 2021);
    
    vlist_clear(&vl);
TEST_END

TEST_BEGIN(vlist_insert)
    VList vl;
    vlist_init(&vl);
    
    Publication p1 = make_pub("A", 2020, 10);
    Publication p2 = make_pub("C", 2022, 30);
    Publication p3 = make_pub("B", 2021, 20);
    
    vlist_push(&vl, &p1);
    vlist_push(&vl, &p2);
    vlist_insert(&vl, 1, &p3);
    
    ASSERT_EQ(vlist_get_size(&vl), 3);
    
    Publication got;
    vlist_get(&vl, 0, &got); ASSERT_STR_EQ(pub_get_title(&got), "A");
    vlist_get(&vl, 1, &got); ASSERT_STR_EQ(pub_get_title(&got), "B");
    vlist_get(&vl, 2, &got); ASSERT_STR_EQ(pub_get_title(&got), "C");
    
    vlist_clear(&vl);
TEST_END

TEST_BEGIN(vlist_erase)
    VList vl;
    vlist_init(&vl);
    
    Publication p1 = make_pub("A", 2020, 10);
    Publication p2 = make_pub("B", 2021, 20);
    Publication p3 = make_pub("C", 2022, 30);
    
    vlist_push(&vl, &p1);
    vlist_push(&vl, &p2);
    vlist_push(&vl, &p3);
    
    vlist_erase(&vl, 1);
    
    ASSERT_EQ(vlist_get_size(&vl), 2);
    
    Publication got;
    vlist_get(&vl, 0, &got); ASSERT_STR_EQ(pub_get_title(&got), "A");
    vlist_get(&vl, 1, &got); ASSERT_STR_EQ(pub_get_title(&got), "C");
    
    vlist_clear(&vl);
TEST_END

TEST_BEGIN(vlist_swap)
    VList vl;
    vlist_init(&vl);
    
    Publication p1 = make_pub("A", 2020, 10);
    Publication p2 = make_pub("B", 2021, 20);
    
    vlist_push(&vl, &p1);
    vlist_push(&vl, &p2);
    
    vlist_swap(&vl, 0, 1);
    
    Publication got;
    vlist_get(&vl, 0, &got); ASSERT_STR_EQ(pub_get_title(&got), "B");
    vlist_get(&vl, 1, &got); ASSERT_STR_EQ(pub_get_title(&got), "A");
    
    vlist_clear(&vl);
TEST_END

TEST_BEGIN(vlist_from_to_array)
    VList vl;
    vlist_init(&vl);
    
    Publication arr[3] = {
        make_pub("A", 2020, 10),
        make_pub("B", 2021, 20),
        make_pub("C", 2022, 30)
    };
    
    vlist_from_array(&vl, arr, 3);
    ASSERT_EQ(vlist_get_size(&vl), 3);
    
    int size;
    Publication *result = vlist_to_array(&vl, &size);
    ASSERT_EQ(size, 3);
    ASSERT_STR_EQ(pub_get_title(&result[0]), "A");
    ASSERT_STR_EQ(pub_get_title(&result[1]), "B");
    ASSERT_STR_EQ(pub_get_title(&result[2]), "C");
    
    free(result);
    vlist_clear(&vl);
TEST_END



int main(void)
{
    printf("=== VList Tests ===\n\n");

    RUN_TEST(vlist_init_empty);
    RUN_TEST(vlist_push_and_get);
    RUN_TEST(vlist_push_multiple);
    RUN_TEST(vlist_pop);
    RUN_TEST(vlist_peek);
    RUN_TEST(vlist_block_growth);
    RUN_TEST(vlist_set);
    RUN_TEST(vlist_insert);
    RUN_TEST(vlist_erase);
    RUN_TEST(vlist_swap);
    RUN_TEST(vlist_from_to_array);

    printf("\nResults: %d/%d passed, %d failed\n", tests_passed, tests_run, tests_failed);

    if (tests_failed > 0) {
        return 1;
    }
    return 0;
}