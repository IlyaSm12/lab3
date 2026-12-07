#include "test.h"
#include "sortings.h"
#include "container.h"
#include "comparators.h"
#include "struct_publication.h"

#include <string.h>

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

static int is_sorted_asc(const Container *c)
{
    int size = c->methods.get_size(c);
    if (size <= 1) return 1;

    for (int i = 0; i < size - 1; i++) {
        Publication a = c->methods.get(c, i);
        Publication b = c->methods.get(c, i + 1);
        if (cmp_asc(&a, &b) > 0) return 0;
    }
    return 1;
}

static int is_sorted_desc(const Container *c)
{
    int size = c->methods.get_size(c);
    if (size <= 1) return 1;

    for (int i = 0; i < size - 1; i++) {
        Publication a = c->methods.get(c, i);
        Publication b = c->methods.get(c, i + 1);
        if (cmp_desc(&a, &b) > 0) return 0;
    }
    return 1;
}

TEST_BEGIN(cocktail_sort_empty)
    Container c;
    container_init(&c);

    cocktail_sort(&c, cmp_asc, sizeof(Publication));

    ASSERT_EQ(c.methods.get_size(&c), 0);
    ASSERT(c.stack.is_empty(&c));

    c.methods.clear(&c);
TEST_END

TEST_BEGIN(quick_sort_empty)
    Container c;
    container_init(&c);

    quick_sort(&c, cmp_asc, sizeof(Publication));

    ASSERT_EQ(c.methods.get_size(&c), 0);
    ASSERT(c.stack.is_empty(&c));

    c.methods.clear(&c);
TEST_END

TEST_BEGIN(cocktail_sort_single)
    Container c;
    container_init(&c);
    Publication p = make_pub("Only", "Smith", "I.I.", "Nature", 2020, 1, 1, 10, 5);
    c.stack.push(&c, &p);

    cocktail_sort(&c, cmp_asc, sizeof(Publication));

    ASSERT_EQ(c.methods.get_size(&c), 1);
    Publication got = c.methods.get(&c, 0);
    ASSERT_EQ(pub_get_year(&got), 2020);
    ASSERT_STR_EQ(pub_get_title(&got), "Only");

    c.methods.clear(&c);
TEST_END

TEST_BEGIN(quick_sort_single)
    Container c;
    container_init(&c);
    Publication p = make_pub("Only", "Smith", "I.I.", "Nature", 2020, 1, 1, 10, 5);
    c.stack.push(&c, &p);

    quick_sort(&c, cmp_asc, sizeof(Publication));

    ASSERT_EQ(c.methods.get_size(&c), 1);
    Publication got = c.methods.get(&c, 0);
    ASSERT_EQ(pub_get_year(&got), 2020);
    ASSERT_STR_EQ(pub_get_title(&got), "Only");

    c.methods.clear(&c);
TEST_END

TEST_BEGIN(cocktail_sort_two_elements_already_sorted)
    Container c;
    container_init(&c);
    Publication p1 = make_pub("First", "Ivanov", "I.I.", "Nature", 2020, 1, 1, 10, 5);
    Publication p2 = make_pub("Second", "Petrov", "P.P.", "Science", 2021, 2, 0, 20, 10);
    c.stack.push(&c, &p1);
    c.stack.push(&c, &p2);

    cocktail_sort(&c, cmp_asc, sizeof(Publication));

    ASSERT(is_sorted_asc(&c));
    Publication got0 = c.methods.get(&c, 0);
    Publication got1 = c.methods.get(&c, 1);
    ASSERT_EQ(pub_get_year(&got0), 2020);
    ASSERT_EQ(pub_get_year(&got1), 2021);

    c.methods.clear(&c);
TEST_END

TEST_BEGIN(quick_sort_two_elements_already_sorted)
    Container c;
    container_init(&c);
    Publication p1 = make_pub("First", "Ivanov", "I.I.", "Nature", 2020, 1, 1, 10, 5);
    Publication p2 = make_pub("Second", "Petrov", "P.P.", "Science", 2021, 2, 0, 20, 10);
    c.stack.push(&c, &p1);
    c.stack.push(&c, &p2);

    quick_sort(&c, cmp_asc, sizeof(Publication));

    ASSERT(is_sorted_asc(&c));
    Publication got0 = c.methods.get(&c, 0);
    Publication got1 = c.methods.get(&c, 1);
    ASSERT_EQ(pub_get_year(&got0), 2020);
    ASSERT_EQ(pub_get_year(&got1), 2021);

    c.methods.clear(&c);
TEST_END

TEST_BEGIN(cocktail_sort_two_elements_need_swap)
    Container c;
    container_init(&c);
    Publication p1 = make_pub("Second", "Petrov", "P.P.", "Science", 2021, 2, 0, 20, 10);
    Publication p2 = make_pub("First", "Ivanov", "I.I.", "Nature", 2020, 1, 1, 10, 5);
    c.stack.push(&c, &p1);
    c.stack.push(&c, &p2);

    cocktail_sort(&c, cmp_asc, sizeof(Publication));

    ASSERT(is_sorted_asc(&c));
    Publication got0 = c.methods.get(&c, 0);
    Publication got1 = c.methods.get(&c, 1);
    ASSERT_EQ(pub_get_year(&got0), 2020);
    ASSERT_EQ(pub_get_year(&got1), 2021);

    c.methods.clear(&c);
TEST_END

TEST_BEGIN(quick_sort_two_elements_need_swap)
    Container c;
    container_init(&c);
    Publication p1 = make_pub("Second", "Petrov", "P.P.", "Science", 2021, 2, 0, 20, 10);
    Publication p2 = make_pub("First", "Ivanov", "I.I.", "Nature", 2020, 1, 1, 10, 5);
    c.stack.push(&c, &p1);
    c.stack.push(&c, &p2);

    quick_sort(&c, cmp_asc, sizeof(Publication));

    ASSERT(is_sorted_asc(&c));
    Publication got0 = c.methods.get(&c, 0);
    Publication got1 = c.methods.get(&c, 1);
    ASSERT_EQ(pub_get_year(&got0), 2020);
    ASSERT_EQ(pub_get_year(&got1), 2021);

    c.methods.clear(&c);
TEST_END

TEST_BEGIN(cocktail_sort_multiple_asc)
    Container c;
    container_init(&c);
    Publication p1 = make_pub("C", "Smith", "I.I.", "Nature", 2022, 3, 1, 30, 30);
    Publication p2 = make_pub("A", "Ivanov", "A.A.", "Alpha", 2020, 1, 1, 10, 10);
    Publication p3 = make_pub("B", "Petrov", "P.P.", "Beta", 2021, 2, 0, 20, 20);
    Publication p4 = make_pub("D", "Johnson", "J.J.", "Delta", 2023, 4, 0, 40, 40);
    c.stack.push(&c, &p1);
    c.stack.push(&c, &p2);
    c.stack.push(&c, &p3);
    c.stack.push(&c, &p4);

    cocktail_sort(&c, cmp_asc, sizeof(Publication));

    ASSERT(is_sorted_asc(&c));
    ASSERT_EQ(c.methods.get_size(&c), 4);

    Publication got0 = c.methods.get(&c, 0);
    Publication got1 = c.methods.get(&c, 1);
    Publication got2 = c.methods.get(&c, 2);
    Publication got3 = c.methods.get(&c, 3);
    ASSERT_EQ(pub_get_year(&got0), 2020);
    ASSERT_EQ(pub_get_year(&got1), 2021);
    ASSERT_EQ(pub_get_year(&got2), 2022);
    ASSERT_EQ(pub_get_year(&got3), 2023);

    c.methods.clear(&c);
TEST_END

TEST_BEGIN(quick_sort_multiple_asc)
    Container c;
    container_init(&c);
    Publication p1 = make_pub("C", "Smith", "I.I.", "Nature", 2022, 3, 1, 30, 30);
    Publication p2 = make_pub("A", "Ivanov", "A.A.", "Alpha", 2020, 1, 1, 10, 10);
    Publication p3 = make_pub("B", "Petrov", "P.P.", "Beta", 2021, 2, 0, 20, 20);
    Publication p4 = make_pub("D", "Johnson", "J.J.", "Delta", 2023, 4, 0, 40, 40);
    c.stack.push(&c, &p1);
    c.stack.push(&c, &p2);
    c.stack.push(&c, &p3);
    c.stack.push(&c, &p4);

    quick_sort(&c, cmp_asc, sizeof(Publication));

    ASSERT(is_sorted_asc(&c));
    ASSERT_EQ(c.methods.get_size(&c), 4);

    Publication got0 = c.methods.get(&c, 0);
    Publication got1 = c.methods.get(&c, 1);
    Publication got2 = c.methods.get(&c, 2);
    Publication got3 = c.methods.get(&c, 3);
    ASSERT_EQ(pub_get_year(&got0), 2020);
    ASSERT_EQ(pub_get_year(&got1), 2021);
    ASSERT_EQ(pub_get_year(&got2), 2022);
    ASSERT_EQ(pub_get_year(&got3), 2023);

    c.methods.clear(&c);
TEST_END

TEST_BEGIN(cocktail_sort_multiple_desc)
    Container c;
    container_init(&c);
    Publication p1 = make_pub("A", "Ivanov", "A.A.", "Alpha", 2020, 1, 1, 10, 10);
    Publication p2 = make_pub("C", "Smith", "I.I.", "Nature", 2022, 3, 1, 30, 30);
    Publication p3 = make_pub("B", "Petrov", "P.P.", "Beta", 2021, 2, 0, 20, 20);
    Publication p4 = make_pub("D", "Johnson", "J.J.", "Delta", 2023, 4, 0, 40, 40);
    c.stack.push(&c, &p1);
    c.stack.push(&c, &p2);
    c.stack.push(&c, &p3);
    c.stack.push(&c, &p4);

    cocktail_sort(&c, cmp_desc, sizeof(Publication));

    ASSERT(is_sorted_desc(&c));
    ASSERT_EQ(c.methods.get_size(&c), 4);

    Publication got0 = c.methods.get(&c, 0);
    Publication got1 = c.methods.get(&c, 1);
    Publication got2 = c.methods.get(&c, 2);
    Publication got3 = c.methods.get(&c, 3);
    ASSERT_EQ(pub_get_year(&got0), 2023);
    ASSERT_EQ(pub_get_year(&got1), 2022);
    ASSERT_EQ(pub_get_year(&got2), 2021);
    ASSERT_EQ(pub_get_year(&got3), 2020);

    c.methods.clear(&c);
TEST_END

TEST_BEGIN(quick_sort_multiple_desc)
    Container c;
    container_init(&c);
    Publication p1 = make_pub("A", "Ivanov", "A.A.", "Alpha", 2020, 1, 1, 10, 10);
    Publication p2 = make_pub("C", "Smith", "I.I.", "Nature", 2022, 3, 1, 30, 30);
    Publication p3 = make_pub("B", "Petrov", "P.P.", "Beta", 2021, 2, 0, 20, 20);
    Publication p4 = make_pub("D", "Johnson", "J.J.", "Delta", 2023, 4, 0, 40, 40);
    c.stack.push(&c, &p1);
    c.stack.push(&c, &p2);
    c.stack.push(&c, &p3);
    c.stack.push(&c, &p4);

    quick_sort(&c, cmp_desc, sizeof(Publication));

    ASSERT(is_sorted_desc(&c));
    ASSERT_EQ(c.methods.get_size(&c), 4);

    Publication got0 = c.methods.get(&c, 0);
    Publication got1 = c.methods.get(&c, 1);
    Publication got2 = c.methods.get(&c, 2);
    Publication got3 = c.methods.get(&c, 3);
    ASSERT_EQ(pub_get_year(&got0), 2023);
    ASSERT_EQ(pub_get_year(&got1), 2022);
    ASSERT_EQ(pub_get_year(&got2), 2021);
    ASSERT_EQ(pub_get_year(&got3), 2020);

    c.methods.clear(&c);
TEST_END

TEST_BEGIN(cocktail_sort_with_duplicates)
    Container c;
    container_init(&c);
    Publication p1 = make_pub("A", "Ivanov", "A.A.", "Alpha", 2020, 1, 1, 10, 10);
    Publication p2 = make_pub("A", "Ivanov", "A.A.", "Alpha", 2020, 1, 1, 10, 10);
    Publication p3 = make_pub("B", "Petrov", "P.P.", "Beta", 2021, 2, 0, 20, 20);
    Publication p4 = make_pub("A", "Ivanov", "A.A.", "Alpha", 2020, 1, 1, 10, 10);
    c.stack.push(&c, &p1);
    c.stack.push(&c, &p2);
    c.stack.push(&c, &p3);
    c.stack.push(&c, &p4);

    cocktail_sort(&c, cmp_asc, sizeof(Publication));

    ASSERT(is_sorted_asc(&c));
    ASSERT_EQ(c.methods.get_size(&c), 4);

    Publication got0 = c.methods.get(&c, 0);
    Publication got1 = c.methods.get(&c, 1);
    Publication got2 = c.methods.get(&c, 2);
    Publication got3 = c.methods.get(&c, 3);
    ASSERT_EQ(pub_get_year(&got0), 2020);
    ASSERT_EQ(pub_get_year(&got1), 2020);
    ASSERT_EQ(pub_get_year(&got2), 2020);
    ASSERT_EQ(pub_get_year(&got3), 2021);

    c.methods.clear(&c);
TEST_END

TEST_BEGIN(quick_sort_with_duplicates)
    Container c;
    container_init(&c);
    Publication p1 = make_pub("A", "Ivanov", "A.A.", "Alpha", 2020, 1, 1, 10, 10);
    Publication p2 = make_pub("A", "Ivanov", "A.A.", "Alpha", 2020, 1, 1, 10, 10);
    Publication p3 = make_pub("B", "Petrov", "P.P.", "Beta", 2021, 2, 0, 20, 20);
    Publication p4 = make_pub("A", "Ivanov", "A.A.", "Alpha", 2020, 1, 1, 10, 10);
    c.stack.push(&c, &p1);
    c.stack.push(&c, &p2);
    c.stack.push(&c, &p3);
    c.stack.push(&c, &p4);

    quick_sort(&c, cmp_asc, sizeof(Publication));

    ASSERT(is_sorted_asc(&c));
    ASSERT_EQ(c.methods.get_size(&c), 4);

    Publication got0 = c.methods.get(&c, 0);
    Publication got1 = c.methods.get(&c, 1);
    Publication got2 = c.methods.get(&c, 2);
    Publication got3 = c.methods.get(&c, 3);
    ASSERT_EQ(pub_get_year(&got0), 2020);
    ASSERT_EQ(pub_get_year(&got1), 2020);
    ASSERT_EQ(pub_get_year(&got2), 2020);
    ASSERT_EQ(pub_get_year(&got3), 2021);

    c.methods.clear(&c);
TEST_END

TEST_BEGIN(cocktail_sort_already_sorted)
    Container c;
    container_init(&c);
    Publication p1 = make_pub("A", "Ivanov", "A.A.", "Alpha", 2020, 1, 1, 10, 10);
    Publication p2 = make_pub("B", "Petrov", "P.P.", "Beta", 2021, 2, 0, 20, 20);
    Publication p3 = make_pub("C", "Smith", "I.I.", "Nature", 2022, 3, 1, 30, 30);
    Publication p4 = make_pub("D", "Johnson", "J.J.", "Delta", 2023, 4, 0, 40, 40);
    c.stack.push(&c, &p1);
    c.stack.push(&c, &p2);
    c.stack.push(&c, &p3);
    c.stack.push(&c, &p4);

    cocktail_sort(&c, cmp_asc, sizeof(Publication));

    ASSERT(is_sorted_asc(&c));

    Publication got0 = c.methods.get(&c, 0);
    Publication got3 = c.methods.get(&c, 3);
    ASSERT_EQ(pub_get_year(&got0), 2020);
    ASSERT_EQ(pub_get_year(&got3), 2023);

    c.methods.clear(&c);
TEST_END

TEST_BEGIN(quick_sort_already_sorted)
    Container c;
    container_init(&c);
    Publication p1 = make_pub("A", "Ivanov", "A.A.", "Alpha", 2020, 1, 1, 10, 10);
    Publication p2 = make_pub("B", "Petrov", "P.P.", "Beta", 2021, 2, 0, 20, 20);
    Publication p3 = make_pub("C", "Smith", "I.I.", "Nature", 2022, 3, 1, 30, 30);
    Publication p4 = make_pub("D", "Johnson", "J.J.", "Delta", 2023, 4, 0, 40, 40);
    c.stack.push(&c, &p1);
    c.stack.push(&c, &p2);
    c.stack.push(&c, &p3);
    c.stack.push(&c, &p4);

    quick_sort(&c, cmp_asc, sizeof(Publication));

    ASSERT(is_sorted_asc(&c));

    Publication got0 = c.methods.get(&c, 0);
    Publication got3 = c.methods.get(&c, 3);
    ASSERT_EQ(pub_get_year(&got0), 2020);
    ASSERT_EQ(pub_get_year(&got3), 2023);

    c.methods.clear(&c);
TEST_END

TEST_BEGIN(cocktail_sort_reverse_sorted)
    Container c;
    container_init(&c);
    Publication p1 = make_pub("D", "Johnson", "J.J.", "Delta", 2023, 4, 0, 40, 40);
    Publication p2 = make_pub("C", "Smith", "I.I.", "Nature", 2022, 3, 1, 30, 30);
    Publication p3 = make_pub("B", "Petrov", "P.P.", "Beta", 2021, 2, 0, 20, 20);
    Publication p4 = make_pub("A", "Ivanov", "A.A.", "Alpha", 2020, 1, 1, 10, 10);
    c.stack.push(&c, &p1);
    c.stack.push(&c, &p2);
    c.stack.push(&c, &p3);
    c.stack.push(&c, &p4);

    cocktail_sort(&c, cmp_asc, sizeof(Publication));

    ASSERT(is_sorted_asc(&c));

    Publication got0 = c.methods.get(&c, 0);
    Publication got3 = c.methods.get(&c, 3);
    ASSERT_EQ(pub_get_year(&got0), 2020);
    ASSERT_EQ(pub_get_year(&got3), 2023);

    c.methods.clear(&c);
TEST_END

TEST_BEGIN(quick_sort_reverse_sorted)
    Container c;
    container_init(&c);
    Publication p1 = make_pub("D", "Johnson", "J.J.", "Delta", 2023, 4, 0, 40, 40);
    Publication p2 = make_pub("C", "Smith", "I.I.", "Nature", 2022, 3, 1, 30, 30);
    Publication p3 = make_pub("B", "Petrov", "P.P.", "Beta", 2021, 2, 0, 20, 20);
    Publication p4 = make_pub("A", "Ivanov", "A.A.", "Alpha", 2020, 1, 1, 10, 10);
    c.stack.push(&c, &p1);
    c.stack.push(&c, &p2);
    c.stack.push(&c, &p3);
    c.stack.push(&c, &p4);

    quick_sort(&c, cmp_asc, sizeof(Publication));

    ASSERT(is_sorted_asc(&c));

    Publication got0 = c.methods.get(&c, 0);
    Publication got3 = c.methods.get(&c, 3);
    ASSERT_EQ(pub_get_year(&got0), 2020);
    ASSERT_EQ(pub_get_year(&got3), 2023);

    c.methods.clear(&c);
TEST_END

TEST_BEGIN(cocktail_sort_by_citations)
    Container c;
    container_init(&c);
    Publication p1 = make_pub("A", "Smith", "I.I.", "Nature", 2020, 1, 1, 10, 100);
    Publication p2 = make_pub("B", "Smith", "I.I.", "Nature", 2020, 1, 1, 10, 10);
    Publication p3 = make_pub("C", "Smith", "I.I.", "Nature", 2020, 1, 1, 10, 50);
    c.stack.push(&c, &p1);
    c.stack.push(&c, &p2);
    c.stack.push(&c, &p3);

    cocktail_sort(&c, cmp_asc, sizeof(Publication));

    ASSERT(is_sorted_asc(&c));

    Publication got0 = c.methods.get(&c, 0);
    Publication got1 = c.methods.get(&c, 1);
    Publication got2 = c.methods.get(&c, 2);
    ASSERT_EQ(pub_get_citations(&got0), 10);
    ASSERT_EQ(pub_get_citations(&got1), 50);
    ASSERT_EQ(pub_get_citations(&got2), 100);

    c.methods.clear(&c);
TEST_END

TEST_BEGIN(quick_sort_by_citations)
    Container c;
    container_init(&c);
    Publication p1 = make_pub("A", "Smith", "I.I.", "Nature", 2020, 1, 1, 10, 100);
    Publication p2 = make_pub("B", "Smith", "I.I.", "Nature", 2020, 1, 1, 10, 10);
    Publication p3 = make_pub("C", "Smith", "I.I.", "Nature", 2020, 1, 1, 10, 50);
    c.stack.push(&c, &p1);
    c.stack.push(&c, &p2);
    c.stack.push(&c, &p3);

    quick_sort(&c, cmp_asc, sizeof(Publication));

    ASSERT(is_sorted_asc(&c));

    Publication got0 = c.methods.get(&c, 0);
    Publication got1 = c.methods.get(&c, 1);
    Publication got2 = c.methods.get(&c, 2);
    ASSERT_EQ(pub_get_citations(&got0), 10);
    ASSERT_EQ(pub_get_citations(&got1), 50);
    ASSERT_EQ(pub_get_citations(&got2), 100);

    c.methods.clear(&c);
TEST_END


int main()
{
    printf("=== Sortings Tests ===\n\n");

    RUN_TEST(cocktail_sort_empty);
    RUN_TEST(quick_sort_empty);
    RUN_TEST(cocktail_sort_single);
    RUN_TEST(quick_sort_single);
    RUN_TEST(cocktail_sort_two_elements_already_sorted);
    RUN_TEST(quick_sort_two_elements_already_sorted);
    RUN_TEST(cocktail_sort_two_elements_need_swap);
    RUN_TEST(quick_sort_two_elements_need_swap);
    RUN_TEST(cocktail_sort_multiple_asc);
    RUN_TEST(quick_sort_multiple_asc);
    RUN_TEST(cocktail_sort_multiple_desc);
    RUN_TEST(quick_sort_multiple_desc);
    RUN_TEST(cocktail_sort_with_duplicates);
    RUN_TEST(quick_sort_with_duplicates);
    RUN_TEST(cocktail_sort_already_sorted);
    RUN_TEST(quick_sort_already_sorted);
    RUN_TEST(cocktail_sort_reverse_sorted);
    RUN_TEST(quick_sort_reverse_sorted);
    RUN_TEST(cocktail_sort_by_citations);
    RUN_TEST(quick_sort_by_citations);

    printf("\nResults: %d/%d passed, %d failed\n", tests_passed, tests_run, tests_failed);

    if (tests_failed > 0) {
        return 1;
    }
    return 0;
}