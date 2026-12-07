#include "test.h"
#include "comparators.h"
#include "struct_publication.h"

#include <string.h>

static Publication make_full_pub(const char *title, const char *surname,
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

TEST_BEGIN(cmp_asc_equal)
    Publication a = make_full_pub("T", "S", "I.I.", "J", 2020, 1, 1, 10, 5);
    Publication b = make_full_pub("T", "S", "I.I.", "J", 2020, 1, 1, 10, 5);

    ASSERT_EQ(cmp_asc(&a, &b), 0);
    ASSERT_EQ(cmp_asc(&b, &a), 0);
TEST_END

TEST_BEGIN(cmp_desc_equal)
    Publication a = make_full_pub("T", "S", "I.I.", "J", 2020, 1, 1, 10, 5);
    Publication b = make_full_pub("T", "S", "I.I.", "J", 2020, 1, 1, 10, 5);

    ASSERT_EQ(cmp_desc(&a, &b), 0);
    ASSERT_EQ(cmp_desc(&b, &a), 0);
TEST_END

TEST_BEGIN(cmp_asc_desc_opposite)
    Publication a = make_full_pub("A", "Smith", "I.I.", "Nature", 2020, 1, 1, 10, 5);
    Publication b = make_full_pub("B", "Johnson", "A.A.", "Science", 2021, 2, 0, 20, 10);

    int asc_ab = cmp_asc(&a, &b);
    int asc_ba = cmp_asc(&b, &a);
    int desc_ab = cmp_desc(&a, &b);
    int desc_ba = cmp_desc(&b, &a);

    ASSERT_EQ(asc_ab, -asc_ba);
    ASSERT_EQ(desc_ab, -desc_ba);
    ASSERT_EQ(asc_ab, -desc_ab);
    ASSERT_EQ(asc_ba, -desc_ba);
TEST_END

TEST_BEGIN(cmp_by_year)
    Publication a = make_full_pub("T", "S", "I.I.", "J", 2020, 1, 1, 10, 5);
    Publication b = make_full_pub("T", "S", "I.I.", "J", 2021, 1, 1, 10, 5);

    ASSERT_EQ(cmp_asc(&a, &b), -1);
    ASSERT_EQ(cmp_asc(&b, &a), 1);
    ASSERT_EQ(cmp_desc(&a, &b), 1);
    ASSERT_EQ(cmp_desc(&b, &a), -1);
TEST_END

TEST_BEGIN(cmp_by_citations)
    Publication a = make_full_pub("T", "S", "I.I.", "J", 2020, 1, 1, 10, 5);
    Publication b = make_full_pub("T", "S", "I.I.", "J", 2020, 1, 1, 10, 10);

    ASSERT_EQ(cmp_asc(&a, &b), -1);
    ASSERT_EQ(cmp_asc(&b, &a), 1);
TEST_END

TEST_BEGIN(cmp_by_author_surname)
    Publication a = make_full_pub("T", "Ivanov", "I.I.", "J", 2020, 1, 1, 10, 5);
    Publication b = make_full_pub("T", "Petrov", "I.I.", "J", 2020, 1, 1, 10, 5);

    ASSERT_EQ(cmp_asc(&a, &b), -1);
    ASSERT_EQ(cmp_asc(&b, &a), 1);
TEST_END

TEST_BEGIN(cmp_by_title)
    Publication a = make_full_pub("Alpha", "S", "I.I.", "J", 2020, 1, 1, 10, 5);
    Publication b = make_full_pub("Beta", "S", "I.I.", "J", 2020, 1, 1, 10, 5);

    ASSERT_EQ(cmp_asc(&a, &b), -1);
    ASSERT_EQ(cmp_asc(&b, &a), 1);
TEST_END

TEST_BEGIN(cmp_by_author_initials)
    Publication a = make_full_pub("T", "S", "A.A.", "J", 2020, 1, 1, 10, 5);
    Publication b = make_full_pub("T", "S", "B.B.", "J", 2020, 1, 1, 10, 5);

    ASSERT_EQ(cmp_asc(&a, &b), -1);
    ASSERT_EQ(cmp_asc(&b, &a), 1);
TEST_END

TEST_BEGIN(cmp_by_journal)
    Publication a = make_full_pub("T", "S", "I.I.", "Alpha", 2020, 1, 1, 10, 5);
    Publication b = make_full_pub("T", "S", "I.I.", "Beta", 2020, 1, 1, 10, 5);

    ASSERT_EQ(cmp_asc(&a, &b), -1);
    ASSERT_EQ(cmp_asc(&b, &a), 1);
TEST_END

TEST_BEGIN(cmp_by_volume)
    Publication a = make_full_pub("T", "S", "I.I.", "J", 2020, 1, 1, 10, 5);
    Publication b = make_full_pub("T", "S", "I.I.", "J", 2020, 5, 1, 10, 5);

    ASSERT_EQ(cmp_asc(&a, &b), -1);
    ASSERT_EQ(cmp_asc(&b, &a), 1);
TEST_END

TEST_BEGIN(cmp_by_pages)
    Publication a = make_full_pub("T", "S", "I.I.", "J", 2020, 1, 1, 10, 5);
    Publication b = make_full_pub("T", "S", "I.I.", "J", 2020, 1, 1, 20, 5);

    ASSERT_EQ(cmp_asc(&a, &b), -1);
    ASSERT_EQ(cmp_asc(&b, &a), 1);
TEST_END

TEST_BEGIN(cmp_by_in_rinc)
    Publication a = make_full_pub("T", "S", "I.I.", "J", 2020, 1, 0, 10, 5);
    Publication b = make_full_pub("T", "S", "I.I.", "J", 2020, 1, 1, 10, 5);

    ASSERT_EQ(cmp_asc(&a, &b), -1);
    ASSERT_EQ(cmp_asc(&b, &a), 1);
TEST_END

TEST_BEGIN(cmp_priority_year_over_citations)
    Publication a = make_full_pub("T", "S", "I.I.", "J", 2020, 1, 1, 10, 100);
    Publication b = make_full_pub("T", "S", "I.I.", "J", 2021, 1, 1, 10, 1);

    ASSERT_EQ(cmp_asc(&a, &b), -1);
    ASSERT_EQ(cmp_desc(&a, &b), 1);
TEST_END

TEST_BEGIN(cmp_priority_citations_over_surname)
    Publication a = make_full_pub("T", "Zzz", "I.I.", "J", 2020, 1, 1, 10, 100);
    Publication b = make_full_pub("T", "Aaa", "I.I.", "J", 2020, 1, 1, 10, 1);

    ASSERT_EQ(cmp_asc(&a, &b), 1);
    ASSERT_EQ(cmp_asc(&b, &a), -1);
TEST_END

TEST_BEGIN(cmp_priority_surname_over_title)
    Publication a = make_full_pub("Zzz", "Aaa", "I.I.", "J", 2020, 1, 1, 10, 5);
    Publication b = make_full_pub("Aaa", "Zzz", "I.I.", "J", 2020, 1, 1, 10, 5);

    ASSERT_EQ(cmp_asc(&a, &b), -1);
    ASSERT_EQ(cmp_asc(&b, &a), 1);
TEST_END

TEST_BEGIN(cmp_priority_title_over_initials)
    Publication a = make_full_pub("Aaa", "S", "Z.Z.", "J", 2020, 1, 1, 10, 5);
    Publication b = make_full_pub("Zzz", "S", "A.A.", "J", 2020, 1, 1, 10, 5);

    ASSERT_EQ(cmp_asc(&a, &b), -1);
    ASSERT_EQ(cmp_asc(&b, &a), 1);
TEST_END

TEST_BEGIN(cmp_priority_initials_over_journal)
    Publication a = make_full_pub("T", "S", "A.A.", "Zzz", 2020, 1, 1, 10, 5);
    Publication b = make_full_pub("T", "S", "Z.Z.", "Aaa", 2020, 1, 1, 10, 5);

    ASSERT_EQ(cmp_asc(&a, &b), -1);
    ASSERT_EQ(cmp_asc(&b, &a), 1);
TEST_END

TEST_BEGIN(cmp_priority_journal_over_volume)
    Publication a = make_full_pub("T", "S", "I.I.", "Aaa", 2020, 99, 1, 10, 5);
    Publication b = make_full_pub("T", "S", "I.I.", "Zzz", 2020, 1, 1, 10, 5);

    ASSERT_EQ(cmp_asc(&a, &b), -1);
    ASSERT_EQ(cmp_asc(&b, &a), 1);
TEST_END

TEST_BEGIN(cmp_priority_volume_over_pages)
    Publication a = make_full_pub("T", "S", "I.I.", "J", 2020, 1, 1, 999, 5);
    Publication b = make_full_pub("T", "S", "I.I.", "J", 2020, 99, 1, 1, 5);

    ASSERT_EQ(cmp_asc(&a, &b), -1);
    ASSERT_EQ(cmp_asc(&b, &a), 1);
TEST_END

TEST_BEGIN(cmp_priority_pages_over_in_rinc)
    Publication a = make_full_pub("T", "S", "I.I.", "J", 2020, 1, 1, 10, 5);
    Publication b = make_full_pub("T", "S", "I.I.", "J", 2020, 1, 0, 99, 5);

    ASSERT_EQ(cmp_asc(&a, &b), -1);
    ASSERT_EQ(cmp_asc(&b, &a), 1);
TEST_END

int main()
{
    printf("=== Comparators Tests ===\n\n");

    RUN_TEST(cmp_asc_equal);
    RUN_TEST(cmp_desc_equal);
    RUN_TEST(cmp_asc_desc_opposite);
    RUN_TEST(cmp_by_year);
    RUN_TEST(cmp_by_citations);
    RUN_TEST(cmp_by_author_surname);
    RUN_TEST(cmp_by_title);
    RUN_TEST(cmp_by_author_initials);
    RUN_TEST(cmp_by_journal);
    RUN_TEST(cmp_by_volume);
    RUN_TEST(cmp_by_pages);
    RUN_TEST(cmp_by_in_rinc);
    RUN_TEST(cmp_priority_year_over_citations);
    RUN_TEST(cmp_priority_citations_over_surname);
    RUN_TEST(cmp_priority_surname_over_title);
    RUN_TEST(cmp_priority_title_over_initials);
    RUN_TEST(cmp_priority_initials_over_journal);
    RUN_TEST(cmp_priority_journal_over_volume);
    RUN_TEST(cmp_priority_volume_over_pages);
    RUN_TEST(cmp_priority_pages_over_in_rinc);

    printf("\nResults: %d/%d passed, %d failed\n", tests_passed, tests_run, tests_failed);

    if (tests_failed > 0) {
        return 1;
    }
    return 0;
}