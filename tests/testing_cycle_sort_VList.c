#include "test.h"
#include "cycle_sort_VList.h"
#include "comparators.h"
#include "struct_publication.h"



static Publication make_pub(const char *title, const char *surname,
                            const char *initials, const char *journal,
                            int year, int volume, int in_rinc,
                            int pages, int citations)
{
    Publication p = {0};
    pub_set_title(&p, title);
    pub_set_author_surname(&p, surname);
    pub_set_author_initials(&p, initials);
    pub_set_journal(&p, journal);
    pub_set_year(&p, year);
    pub_set_volume(&p, volume);
    pub_set_in_rinc(&p, in_rinc);
    pub_set_pages(&p, pages);
    pub_set_citations(&p, citations);
    return p;
}

static int is_sorted_asc(VList *vl)
{
    int n = vlist_get_size(vl);
    if (n <= 1) return 1;

    for (int i = 0; i < n - 1; i++) {
        Publication a, b;
        vlist_get(vl, i, &a);
        vlist_get(vl, i + 1, &b);
        if (cmp_asc(&a, &b) > 0) return 0;
    }
    return 1;
}



TEST_BEGIN(cycle_sort_empty)
    VList vl;
    vlist_init(&vl);

    cycle_sort_vlist(&vl, cmp_asc);

    ASSERT_EQ(vlist_get_size(&vl), 0);
    ASSERT(vlist_is_empty(&vl));

    vlist_clear(&vl);
TEST_END

TEST_BEGIN(cycle_sort_single)
    VList vl;
    vlist_init(&vl);

    Publication p = make_pub("Only", "Smith", "I.I.", "Nature", 2020, 1, 1, 10, 10);
    vlist_push(&vl, &p);

    cycle_sort_vlist(&vl, cmp_asc);

    ASSERT_EQ(vlist_get_size(&vl), 1);
    Publication got;
    vlist_get(&vl, 0, &got);
    ASSERT_STR_EQ(pub_get_title(&got), "Only");

    vlist_clear(&vl);
TEST_END

TEST_BEGIN(cycle_sort_two_elements)
    VList vl;
    vlist_init(&vl);

    Publication p1 = make_pub("Second", "Petrov", "P.P.", "Science", 2021, 2, 0, 20, 20);
    Publication p2 = make_pub("First", "Ivanov", "I.I.", "Nature", 2020, 1, 1, 10, 10);
    vlist_push(&vl, &p1);
    vlist_push(&vl, &p2);

    cycle_sort_vlist(&vl, cmp_asc);

    ASSERT(is_sorted_asc(&vl));

    Publication got0, got1;
    vlist_get(&vl, 0, &got0);
    vlist_get(&vl, 1, &got1);
    ASSERT_EQ(pub_get_year(&got0), 2020);
    ASSERT_EQ(pub_get_year(&got1), 2021);

    vlist_clear(&vl);
TEST_END

TEST_BEGIN(cycle_sort_multiple_asc)
    VList vl;
    vlist_init(&vl);

    Publication p1 = make_pub("C", "Smith", "I.I.", "Nature", 2022, 3, 1, 30, 30);
    Publication p2 = make_pub("A", "Ivanov", "A.A.", "Alpha", 2020, 1, 1, 10, 10);
    Publication p3 = make_pub("B", "Petrov", "P.P.", "Beta", 2021, 2, 0, 20, 20);
    Publication p4 = make_pub("D", "Johnson", "J.J.", "Delta", 2023, 4, 0, 40, 40);
    vlist_push(&vl, &p1);
    vlist_push(&vl, &p2);
    vlist_push(&vl, &p3);
    vlist_push(&vl, &p4);

    cycle_sort_vlist(&vl, cmp_asc);

    ASSERT(is_sorted_asc(&vl));
    ASSERT_EQ(vlist_get_size(&vl), 4);

    Publication got0, got1, got2, got3;
    vlist_get(&vl, 0, &got0);
    vlist_get(&vl, 1, &got1);
    vlist_get(&vl, 2, &got2);
    vlist_get(&vl, 3, &got3);
    ASSERT_EQ(pub_get_year(&got0), 2020);
    ASSERT_EQ(pub_get_year(&got1), 2021);
    ASSERT_EQ(pub_get_year(&got2), 2022);
    ASSERT_EQ(pub_get_year(&got3), 2023);

    vlist_clear(&vl);
TEST_END

TEST_BEGIN(cycle_sort_multiple_desc)
    VList vl;
    vlist_init(&vl);

    Publication p1 = make_pub("A", "Ivanov", "A.A.", "Alpha", 2020, 1, 1, 10, 10);
    Publication p2 = make_pub("C", "Smith", "I.I.", "Nature", 2022, 3, 1, 30, 30);
    Publication p3 = make_pub("B", "Petrov", "P.P.", "Beta", 2021, 2, 0, 20, 20);
    Publication p4 = make_pub("D", "Johnson", "J.J.", "Delta", 2023, 4, 0, 40, 40);
    vlist_push(&vl, &p1);
    vlist_push(&vl, &p2);
    vlist_push(&vl, &p3);
    vlist_push(&vl, &p4);

    cycle_sort_vlist(&vl, cmp_desc);

    ASSERT_EQ(vlist_get_size(&vl), 4);

    Publication got0, got3;
    vlist_get(&vl, 0, &got0);
    vlist_get(&vl, 3, &got3);
    ASSERT_EQ(pub_get_year(&got0), 2023);
    ASSERT_EQ(pub_get_year(&got3), 2020);

    vlist_clear(&vl);
TEST_END

TEST_BEGIN(cycle_sort_with_duplicates)
    VList vl;
    vlist_init(&vl);

    Publication p1 = make_pub("A", "Ivanov", "A.A.", "Alpha", 2020, 1, 1, 10, 10);
    Publication p2 = make_pub("A", "Ivanov", "A.A.", "Alpha", 2020, 1, 1, 10, 10);
    Publication p3 = make_pub("B", "Petrov", "P.P.", "Beta", 2021, 2, 0, 20, 20);
    Publication p4 = make_pub("A", "Ivanov", "A.A.", "Alpha", 2020, 1, 1, 10, 10);
    vlist_push(&vl, &p1);
    vlist_push(&vl, &p2);
    vlist_push(&vl, &p3);
    vlist_push(&vl, &p4);

    cycle_sort_vlist(&vl, cmp_asc);

    ASSERT(is_sorted_asc(&vl));
    ASSERT_EQ(vlist_get_size(&vl), 4);

    vlist_clear(&vl);
TEST_END

TEST_BEGIN(cycle_sort_already_sorted)
    VList vl;
    vlist_init(&vl);

    Publication p1 = make_pub("A", "Ivanov", "A.A.", "Alpha", 2020, 1, 1, 10, 10);
    Publication p2 = make_pub("B", "Petrov", "P.P.", "Beta", 2021, 2, 0, 20, 20);
    Publication p3 = make_pub("C", "Smith", "I.I.", "Nature", 2022, 3, 1, 30, 30);
    Publication p4 = make_pub("D", "Johnson", "J.J.", "Delta", 2023, 4, 0, 40, 40);
    vlist_push(&vl, &p1);
    vlist_push(&vl, &p2);
    vlist_push(&vl, &p3);
    vlist_push(&vl, &p4);

    cycle_sort_vlist(&vl, cmp_asc);

    ASSERT(is_sorted_asc(&vl));

    vlist_clear(&vl);
TEST_END

TEST_BEGIN(cycle_sort_reverse_sorted)
    VList vl;
    vlist_init(&vl);

    Publication p1 = make_pub("D", "Johnson", "J.J.", "Delta", 2023, 4, 0, 40, 40);
    Publication p2 = make_pub("C", "Smith", "I.I.", "Nature", 2022, 3, 1, 30, 30);
    Publication p3 = make_pub("B", "Petrov", "P.P.", "Beta", 2021, 2, 0, 20, 20);
    Publication p4 = make_pub("A", "Ivanov", "A.A.", "Alpha", 2020, 1, 1, 10, 10);
    vlist_push(&vl, &p1);
    vlist_push(&vl, &p2);
    vlist_push(&vl, &p3);
    vlist_push(&vl, &p4);

    cycle_sort_vlist(&vl, cmp_asc);

    ASSERT(is_sorted_asc(&vl));

    Publication got0, got3;
    vlist_get(&vl, 0, &got0);
    vlist_get(&vl, 3, &got3);
    ASSERT_EQ(pub_get_year(&got0), 2020);
    ASSERT_EQ(pub_get_year(&got3), 2023);

    vlist_clear(&vl);
TEST_END

TEST_BEGIN(cycle_sort_by_citations)
    VList vl;
    vlist_init(&vl);

    Publication p1 = make_pub("A", "Smith", "I.I.", "Nature", 2020, 1, 1, 10, 100);
    Publication p2 = make_pub("B", "Smith", "I.I.", "Nature", 2020, 1, 1, 10, 10);
    Publication p3 = make_pub("C", "Smith", "I.I.", "Nature", 2020, 1, 1, 10, 50);
    vlist_push(&vl, &p1);
    vlist_push(&vl, &p2);
    vlist_push(&vl, &p3);

    cycle_sort_vlist(&vl, cmp_asc);

    ASSERT(is_sorted_asc(&vl));

    Publication got0, got1, got2;
    vlist_get(&vl, 0, &got0);
    vlist_get(&vl, 1, &got1);
    vlist_get(&vl, 2, &got2);
    ASSERT_EQ(pub_get_citations(&got0), 10);
    ASSERT_EQ(pub_get_citations(&got1), 50);
    ASSERT_EQ(pub_get_citations(&got2), 100);

    vlist_clear(&vl);
TEST_END





int main()
{
    printf("=== Cycle Sort VList Tests ===\n\n");

    RUN_TEST(cycle_sort_empty);
    RUN_TEST(cycle_sort_single);
    RUN_TEST(cycle_sort_two_elements);
    RUN_TEST(cycle_sort_multiple_asc);
    RUN_TEST(cycle_sort_multiple_desc);
    RUN_TEST(cycle_sort_with_duplicates);
    RUN_TEST(cycle_sort_already_sorted);
    RUN_TEST(cycle_sort_reverse_sorted);
    RUN_TEST(cycle_sort_by_citations);

    printf("\nResults: %d/%d passed, %d failed\n", tests_passed, tests_run, tests_failed);

    if (tests_failed > 0) {
        return 1;
    }
    return 0;
}