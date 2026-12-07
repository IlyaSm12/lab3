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

int main()
{
    printf("=== Comparators Tests ===\n\n");

    RUN_TEST(cmp_asc_equal);
    RUN_TEST(cmp_desc_equal);
    RUN_TEST(cmp_asc_desc_opposite);

    printf("\nResults: %d/%d passed, %d failed\n", tests_passed, tests_run, tests_failed);

    if (tests_failed > 0) {
        return 1;
    }
    return 0;
}