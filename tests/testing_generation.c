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


int main()
{
    printf("=== Generation Tests ===\n\n");

    RUN_TEST(generate_zero_count);
    RUN_TEST(generate_single_record);
    RUN_TEST(generate_multiple_records);

    printf("\nResults: %d/%d passed, %d failed\n", tests_passed, tests_run, tests_failed);

    if (tests_failed > 0) {
        return 1;
    }
    return 0;
}