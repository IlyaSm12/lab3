#include "test.h"
#include "struct_publication.h"

#include <string.h>

TEST_BEGIN(string_setters_and_getters)
    Publication p = {0};
    const char *long_str = "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa";

    pub_set_title(&p, "Test Title");
    pub_set_author_surname(&p, "Ivanov");
    pub_set_author_initials(&p, "I.I.");
    pub_set_journal(&p, "Nature");

    ASSERT_STR_EQ(pub_get_title(&p), "Test Title");
    ASSERT_STR_EQ(pub_get_author_surname(&p), "Ivanov");
    ASSERT_STR_EQ(pub_get_author_initials(&p), "I.I.");
    ASSERT_STR_EQ(pub_get_journal(&p), "Nature");

    pub_set_title(&p, long_str);
    ASSERT_EQ(strlen(pub_get_title(&p)), BUFF_SIZE - 1);
    ASSERT(pub_get_title(&p)[BUFF_SIZE - 1] == '\0');
TEST_END

TEST_BEGIN(integer_setters_and_getters)
    Publication p = {0};

    pub_set_year(&p, 2023);
    pub_set_volume(&p, 15);
    pub_set_in_rinc(&p, 1);
    pub_set_pages(&p, 42);
    pub_set_citations(&p, 100);

    ASSERT_EQ(pub_get_year(&p), 2023);
    ASSERT_EQ(pub_get_volume(&p), 15);
    ASSERT_EQ(pub_get_in_rinc(&p), 1);
    ASSERT_EQ(pub_get_pages(&p), 42);
    ASSERT_EQ(pub_get_citations(&p), 100);

    pub_set_in_rinc(&p, 0);
    ASSERT_EQ(pub_get_in_rinc(&p), 0);

    pub_set_year(&p, -1);
    ASSERT_EQ(pub_get_year(&p), -1);
TEST_END

TEST_BEGIN(copy_function)
    Publication src = {0};
    Publication dst = {0};

    pub_set_title(&src, "Source Title");
    pub_set_author_surname(&src, "Petrov");
    pub_set_author_initials(&src, "P.P.");
    pub_set_journal(&src, "Science");
    pub_set_year(&src, 2020);
    pub_set_volume(&src, 5);
    pub_set_in_rinc(&src, 1);
    pub_set_pages(&src, 10);
    pub_set_citations(&src, 50);

    pub_copy(&dst, &src);

    ASSERT_STR_EQ(pub_get_title(&dst), "Source Title");
    ASSERT_STR_EQ(pub_get_author_surname(&dst), "Petrov");
    ASSERT_STR_EQ(pub_get_author_initials(&dst), "P.P.");
    ASSERT_STR_EQ(pub_get_journal(&dst), "Science");
    ASSERT_EQ(pub_get_year(&dst), 2020);
    ASSERT_EQ(pub_get_volume(&dst), 5);
    ASSERT_EQ(pub_get_in_rinc(&dst), 1);
    ASSERT_EQ(pub_get_pages(&dst), 10);
    ASSERT_EQ(pub_get_citations(&dst), 50);

    pub_set_title(&src, "Modified Source");
    ASSERT_STR_EQ(pub_get_title(&dst), "Source Title");
TEST_END


int main()
{
    printf("=== Publication Tests ===\n\n");

    RUN_TEST(string_setters_and_getters);
    RUN_TEST(integer_setters_and_getters);
    RUN_TEST(copy_function);

    printf("\nResults: %d/%d passed, %d failed\n", tests_passed, tests_run, tests_failed);
    if (tests_failed > 0) {
        return 1;
    }
    return 0;
}