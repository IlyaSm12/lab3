#include "test.h"
#include "generation.h"
#include "container.h"
#include "csv.h"
#include "struct_publication.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static char *read_file(const char *filename)
{
    FILE *f = fopen(filename, "rb");
    if (!f) return NULL;

    fseek(f, 0, SEEK_END);
    long size = ftell(f);
    fseek(f, 0, SEEK_SET);

    char *buf = malloc(size + 1);
    if (!buf) {
        fclose(f);
        return NULL;
    }

    fread(buf, 1, size, f);
    buf[size] = '\0';
    fclose(f);
    return buf;
}

static int count_lines(const char *content)
{
    int count = 0;
    for (const char *p = content; *p; p++) {
        if (*p == '\n') count++;
    }
    return count;
}

TEST_BEGIN(generate_zero_count)
    const char *filename = "test_gen_zero.csv";

    FILE *out = fopen(filename, "w");
    generate_data(out, 0);
    fclose(out);

    char *content = read_file(filename);
    ASSERT(content != NULL);
    ASSERT_EQ(strlen(content), 0);

    free(content);
    remove(filename);
TEST_END

TEST_BEGIN(generate_single_record)
    const char *filename = "test_gen_single.csv";

    FILE *out = fopen(filename, "w");
    generate_data(out, 1);
    fclose(out);

    char *content = read_file(filename);
    ASSERT(content != NULL);
    ASSERT(count_lines(content) == 1);

    Container c;
    container_init(&c);

    FILE *in = fopen(filename, "r");
    read_csv(in, &c);
    fclose(in);

    ASSERT_EQ(c.methods.get_size(&c), 1);

    Publication p = c.methods.get(&c, 0);
    ASSERT(strlen(pub_get_title(&p)) > 0);
    ASSERT(strlen(pub_get_author_surname(&p)) > 0);
    ASSERT(strlen(pub_get_author_initials(&p)) > 0);
    ASSERT(strlen(pub_get_journal(&p)) > 0);

    c.methods.clear(&c);
    free(content);
    remove(filename);
TEST_END

TEST_BEGIN(generate_multiple_records)
    const char *filename = "test_gen_multi.csv";
    const int N = 10;

    FILE *out = fopen(filename, "w");
    generate_data(out, N);
    fclose(out);

    char *content = read_file(filename);
    ASSERT(content != NULL);
    ASSERT_EQ(count_lines(content), N);

    Container c;
    container_init(&c);

    FILE *in = fopen(filename, "r");
    read_csv(in, &c);
    fclose(in);

    ASSERT_EQ(c.methods.get_size(&c), N);

    c.methods.clear(&c);
    free(content);
    remove(filename);
TEST_END

TEST_BEGIN(generate_fields_not_empty)
    const char *filename = "test_gen_fields.csv";
    const int N = 20;

    FILE *out = fopen(filename, "w");
    generate_data(out, N);
    fclose(out);

    Container c;
    container_init(&c);

    FILE *in = fopen(filename, "r");
    read_csv(in, &c);
    fclose(in);

    ASSERT_EQ(c.methods.get_size(&c), N);

    for (int i = 0; i < N; i++) {
        Publication p = c.methods.get(&c, i);
        ASSERT(strlen(pub_get_title(&p)) > 0);
        ASSERT(strlen(pub_get_author_surname(&p)) > 0);
        ASSERT(strlen(pub_get_author_initials(&p)) > 0);
        ASSERT(strlen(pub_get_journal(&p)) > 0);
    }

    c.methods.clear(&c);
    remove(filename);
TEST_END

TEST_BEGIN(generate_year_in_range)
    const char *filename = "test_gen_year.csv";
    const int N = 50;

    FILE *out = fopen(filename, "w");
    generate_data(out, N);
    fclose(out);

    Container c;
    container_init(&c);

    FILE *in = fopen(filename, "r");
    read_csv(in, &c);
    fclose(in);

    for (int i = 0; i < N; i++) {
        Publication p = c.methods.get(&c, i);
        int year = pub_get_year(&p);
        ASSERT(year >= MIN_YEAR_GENERATE);
        ASSERT(year <= MAX_YEAR_GENERATE);
    }

    c.methods.clear(&c);
    remove(filename);
TEST_END

TEST_BEGIN(generate_volume_in_range)
    const char *filename = "test_gen_volume.csv";
    const int N = 50;

    FILE *out = fopen(filename, "w");
    generate_data(out, N);
    fclose(out);

    Container c;
    container_init(&c);

    FILE *in = fopen(filename, "r");
    read_csv(in, &c);
    fclose(in);

    for (int i = 0; i < N; i++) {
        Publication p = c.methods.get(&c, i);
        int volume = pub_get_volume(&p);
        ASSERT(volume >= 1);
        ASSERT(volume <= MAX_VOLUME_GENERATE);
    }

    c.methods.clear(&c);
    remove(filename);
TEST_END

TEST_BEGIN(generate_pages_in_range)
    const char *filename = "test_gen_pages.csv";
    const int N = 50;

    FILE *out = fopen(filename, "w");
    generate_data(out, N);
    fclose(out);

    Container c;
    container_init(&c);

    FILE *in = fopen(filename, "r");
    read_csv(in, &c);
    fclose(in);

    for (int i = 0; i < N; i++) {
        Publication p = c.methods.get(&c, i);
        int pages = pub_get_pages(&p);
        ASSERT(pages >= 1);
        ASSERT(pages <= MAX_PAGES_GENERATE);
    }

    c.methods.clear(&c);
    remove(filename);
TEST_END

TEST_BEGIN(generate_citations_in_range)
    const char *filename = "test_gen_citations.csv";
    const int N = 50;

    FILE *out = fopen(filename, "w");
    generate_data(out, N);
    fclose(out);

    Container c;
    container_init(&c);

    FILE *in = fopen(filename, "r");
    read_csv(in, &c);
    fclose(in);

    for (int i = 0; i < N; i++) {
        Publication p = c.methods.get(&c, i);
        int citations = pub_get_citations(&p);
        ASSERT(citations >= 0);
        ASSERT(citations < MAX_CITATIONS_GENERATE);
    }

    c.methods.clear(&c);
    remove(filename);
TEST_END

TEST_BEGIN(generate_in_rinc_binary)
    const char *filename = "test_gen_rinc.csv";
    const int N = 100;

    FILE *out = fopen(filename, "w");
    generate_data(out, N);
    fclose(out);

    Container c;
    container_init(&c);

    FILE *in = fopen(filename, "r");
    read_csv(in, &c);
    fclose(in);

    int has_yes = 0;
    int has_no = 0;

    for (int i = 0; i < N; i++) {
        Publication p = c.methods.get(&c, i);
        int rinc = pub_get_in_rinc(&p);
        ASSERT(rinc == 0 || rinc == 1);
        if (rinc) has_yes = 1;
        else has_no = 1;
    }

    ASSERT(has_yes == 1);
    ASSERT(has_no == 1);

    c.methods.clear(&c);
    remove(filename);
TEST_END

TEST_BEGIN(generate_valid_csv_format)
    const char *filename = "test_gen_format.csv";
    const int N = 10;

    FILE *out = fopen(filename, "w");
    generate_data(out, N);
    fclose(out);

    char *content = read_file(filename);
    ASSERT(content != NULL);

    char *line = strtok(content, "\n");
    while (line) {
        int commas = 0;
        for (const char *p = line; *p; p++) {
            if (*p == ',') commas++;
        }
        ASSERT_EQ(commas, 8);
        line = strtok(NULL, "\n");
    }

    free(content);
    remove(filename);
TEST_END








TEST_BEGIN(generate_to_container_zero_count)
    Container c;
    container_init(&c);

    generate_data_to_container(&c, 0);

    ASSERT_EQ(c.methods.get_size(&c), 0);
    ASSERT(c.stack.is_empty(&c));

    c.methods.clear(&c);
TEST_END

TEST_BEGIN(generate_to_container_single_record)
    Container c;
    container_init(&c);

    generate_data_to_container(&c, 1);

    ASSERT_EQ(c.methods.get_size(&c), 1);

    Publication p = c.methods.get(&c, 0);
    ASSERT(strlen(pub_get_title(&p)) > 0);
    ASSERT(strlen(pub_get_author_surname(&p)) > 0);
    ASSERT(strlen(pub_get_author_initials(&p)) > 0);
    ASSERT(strlen(pub_get_journal(&p)) > 0);

    c.methods.clear(&c);
TEST_END

TEST_BEGIN(generate_to_container_multiple_records)
    Container c;
    container_init(&c);
    const int N = 10;

    generate_data_to_container(&c, N);

    ASSERT_EQ(c.methods.get_size(&c), N);

    for (int i = 0; i < N; i++) {
        Publication p = c.methods.get(&c, i);
        ASSERT(strlen(pub_get_title(&p)) > 0);
        ASSERT(strlen(pub_get_author_surname(&p)) > 0);
        ASSERT(strlen(pub_get_author_initials(&p)) > 0);
        ASSERT(strlen(pub_get_journal(&p)) > 0);
    }

    c.methods.clear(&c);
TEST_END

TEST_BEGIN(generate_to_container_fields_not_empty)
    Container c;
    container_init(&c);
    const int N = 20;

    generate_data_to_container(&c, N);

    ASSERT_EQ(c.methods.get_size(&c), N);

    for (int i = 0; i < N; i++) {
        Publication p = c.methods.get(&c, i);
        ASSERT(strlen(pub_get_title(&p)) > 0);
        ASSERT(strlen(pub_get_author_surname(&p)) > 0);
        ASSERT(strlen(pub_get_author_initials(&p)) > 0);
        ASSERT(strlen(pub_get_journal(&p)) > 0);
    }

    c.methods.clear(&c);
TEST_END

TEST_BEGIN(generate_to_container_year_in_range)
    Container c;
    container_init(&c);
    const int N = 50;

    generate_data_to_container(&c, N);

    for (int i = 0; i < N; i++) {
        Publication p = c.methods.get(&c, i);
        int year = pub_get_year(&p);
        ASSERT(year >= MIN_YEAR_GENERATE);
        ASSERT(year <= MAX_YEAR_GENERATE);
    }

    c.methods.clear(&c);
TEST_END

TEST_BEGIN(generate_to_container_volume_in_range)
    Container c;
    container_init(&c);
    const int N = 50;

    generate_data_to_container(&c, N);

    for (int i = 0; i < N; i++) {
        Publication p = c.methods.get(&c, i);
        int volume = pub_get_volume(&p);
        ASSERT(volume >= 1);
        ASSERT(volume <= MAX_VOLUME_GENERATE);
    }

    c.methods.clear(&c);
TEST_END

TEST_BEGIN(generate_to_container_pages_in_range)
    Container c;
    container_init(&c);
    const int N = 50;

    generate_data_to_container(&c, N);

    for (int i = 0; i < N; i++) {
        Publication p = c.methods.get(&c, i);
        int pages = pub_get_pages(&p);
        ASSERT(pages >= 1);
        ASSERT(pages <= MAX_PAGES_GENERATE);
    }

    c.methods.clear(&c);
TEST_END

TEST_BEGIN(generate_to_container_citations_in_range)
    Container c;
    container_init(&c);
    const int N = 50;

    generate_data_to_container(&c, N);

    for (int i = 0; i < N; i++) {
        Publication p = c.methods.get(&c, i);
        int citations = pub_get_citations(&p);
        ASSERT(citations >= 0);
        ASSERT(citations < MAX_CITATIONS_GENERATE);
    }

    c.methods.clear(&c);
TEST_END

TEST_BEGIN(generate_to_container_in_rinc_binary)
    Container c;
    container_init(&c);
    const int N = 100;

    generate_data_to_container(&c, N);

    int has_yes = 0;
    int has_no = 0;

    for (int i = 0; i < N; i++) {
        Publication p = c.methods.get(&c, i);
        int rinc = pub_get_in_rinc(&p);
        ASSERT(rinc == 0 || rinc == 1);
        if (rinc) has_yes = 1;
        else has_no = 1;
    }

    ASSERT(has_yes == 1);
    ASSERT(has_no == 1);

    c.methods.clear(&c);
TEST_END

TEST_BEGIN(generate_to_container_multiple_calls)
    Container c1, c2, c3;
    container_init(&c1);
    container_init(&c2);
    container_init(&c3);

    generate_data_to_container(&c1, 10);
    generate_data_to_container(&c2, 20);
    generate_data_to_container(&c3, 30);

    ASSERT_EQ(c1.methods.get_size(&c1), 10);
    ASSERT_EQ(c2.methods.get_size(&c2), 20);
    ASSERT_EQ(c3.methods.get_size(&c3), 30);

    c1.methods.clear(&c1);
    c2.methods.clear(&c2);
    c3.methods.clear(&c3);
TEST_END


int main()
{
    printf("=== Generation Tests ===\n\n");

    RUN_TEST(generate_zero_count);
    RUN_TEST(generate_single_record);
    RUN_TEST(generate_multiple_records);
    RUN_TEST(generate_fields_not_empty);
    RUN_TEST(generate_year_in_range);
    RUN_TEST(generate_volume_in_range);
    RUN_TEST(generate_pages_in_range);
    RUN_TEST(generate_citations_in_range);
    RUN_TEST(generate_in_rinc_binary);
    RUN_TEST(generate_valid_csv_format);

    RUN_TEST(generate_to_container_zero_count);
    RUN_TEST(generate_to_container_single_record);
    RUN_TEST(generate_to_container_multiple_records);
    RUN_TEST(generate_to_container_fields_not_empty);
    RUN_TEST(generate_to_container_year_in_range);
    RUN_TEST(generate_to_container_volume_in_range);
    RUN_TEST(generate_to_container_pages_in_range);
    RUN_TEST(generate_to_container_citations_in_range);
    RUN_TEST(generate_to_container_in_rinc_binary);
    RUN_TEST(generate_to_container_multiple_calls);

    printf("\nResults: %d/%d passed, %d failed\n", tests_passed, tests_run, tests_failed);

    if (tests_failed > 0) {
        return 1;
    }
    return 0;
}