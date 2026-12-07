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

int main()
{
    printf("=== Comparators Tests ===\n\n");

    RUN_TEST(cmp_asc_equal);
    RUN_TEST(cmp_desc_equal);

    printf("\nResults: %d/%d passed, %d failed\n", tests_passed, tests_run, tests_failed);

    if (tests_failed > 0) {
        return 1;
    }
    return 0;
}