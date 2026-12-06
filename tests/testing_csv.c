#include "test.h"
#include "csv.h"
#include "container.h"
#include "struct_publication.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void write_file(const char *filename, const char *content)
{
    FILE *f = fopen(filename, "w");
    if (f) {
        fprintf(f, "%s", content);
        fclose(f);
    }
}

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

TEST_BEGIN(read_csv_single_record)
    const char *filename = "test_csv_single.csv";
    const char *csv = "MyTitle,Smith,J.D.,Nature,2020,5,YES,100,50\n";

    write_file(filename, csv);

    Container c;
    container_init(&c);

    FILE *in = fopen(filename, "r");
    read_csv(in, &c);
    fclose(in);

    ASSERT_EQ(c.methods.get_size(&c), 1);

    Publication p = c.methods.get(&c, 0);
    ASSERT_STR_EQ(pub_get_title(&p), "MyTitle");
    ASSERT_STR_EQ(pub_get_author_surname(&p), "Smith");
    ASSERT_STR_EQ(pub_get_author_initials(&p), "J.D.");
    ASSERT_STR_EQ(pub_get_journal(&p), "Nature");
    ASSERT_EQ(pub_get_year(&p), 2020);
    ASSERT_EQ(pub_get_volume(&p), 5);
    ASSERT_EQ(pub_get_in_rinc(&p), 1);
    ASSERT_EQ(pub_get_pages(&p), 100);
    ASSERT_EQ(pub_get_citations(&p), 50);

    c.methods.clear(&c);
    remove(filename);
TEST_END

TEST_BEGIN(read_csv_multiple_records)
    const char *filename = "test_csv_multi.csv";
    const char *csv =
        "Title1,A1,I1,J1,2020,1,YES,10,100\n"
        "Title2,A2,I2,J2,2021,2,NO,20,200\n"
        "Title3,A3,I3,J3,2022,3,YES,30,300\n";

    write_file(filename, csv);

    Container c;
    container_init(&c);

    FILE *in = fopen(filename, "r");
    read_csv(in, &c);
    fclose(in);

    ASSERT_EQ(c.methods.get_size(&c), 3);

    Publication p1 = c.methods.get(&c, 0);
    Publication p2 = c.methods.get(&c, 1);
    Publication p3 = c.methods.get(&c, 2);

    ASSERT_STR_EQ(pub_get_title(&p1), "Title1");
    ASSERT_STR_EQ(pub_get_title(&p2), "Title2");
    ASSERT_STR_EQ(pub_get_title(&p3), "Title3");

    ASSERT_EQ(pub_get_year(&p1), 2020);
    ASSERT_EQ(pub_get_year(&p2), 2021);
    ASSERT_EQ(pub_get_year(&p3), 2022);

    ASSERT_EQ(pub_get_citations(&p1), 100);
    ASSERT_EQ(pub_get_citations(&p2), 200);
    ASSERT_EQ(pub_get_citations(&p3), 300);

    c.methods.clear(&c);
    remove(filename);
TEST_END

TEST_BEGIN(read_csv_empty_file)
    const char *filename = "test_csv_empty.csv";

    write_file(filename, "");

    Container c;
    container_init(&c);

    FILE *in = fopen(filename, "r");
    read_csv(in, &c);
    fclose(in);

    ASSERT_EQ(c.methods.get_size(&c), 0);
    ASSERT(c.stack.is_empty(&c));

    c.methods.clear(&c);
    remove(filename);
TEST_END

TEST_BEGIN(read_csv_empty_lines)
    const char *filename = "test_csv_empty_lines.csv";
    const char *csv =
        "Title1,A1,I1,J1,2020,1,YES,10,100\n"
        "\n"
        "\n"
        "Title2,A2,I2,J2,2021,2,NO,20,200\n"
        "\n";

    write_file(filename, csv);

    Container c;
    container_init(&c);

    FILE *in = fopen(filename, "r");
    read_csv(in, &c);
    fclose(in);

    ASSERT_EQ(c.methods.get_size(&c), 2);

    c.methods.clear(&c);
    remove(filename);
TEST_END

TEST_BEGIN(read_csv_rinc_yes_variants)
    const char *filename = "test_csv_rinc_yes.csv";
    const char *csv =
        "T1,A1,I1,J1,2020,1,YES,10,100\n"
        "T3,A3,I3,J3,2022,3,1,30,300\n";

    write_file(filename, csv);

    Container c;
    container_init(&c);

    FILE *in = fopen(filename, "r");
    read_csv(in, &c);
    fclose(in);

    ASSERT_EQ(c.methods.get_size(&c), 2);

    Publication p1 = c.methods.get(&c, 0);
    Publication p2 = c.methods.get(&c, 1);

    ASSERT_EQ(pub_get_in_rinc(&p1), 1);
    ASSERT_EQ(pub_get_in_rinc(&p2), 1);

    c.methods.clear(&c);
    remove(filename);
TEST_END

TEST_BEGIN(read_csv_rinc_no_variants)
    const char *filename = "test_csv_rinc_no.csv";
    const char *csv =
        "T1,A1,I1,J1,2020,1,NO,10,100\n"
        "T3,A3,I3,J3,2022,3,0,30,300\n";

    write_file(filename, csv);

    Container c;
    container_init(&c);

    FILE *in = fopen(filename, "r");
    read_csv(in, &c);
    fclose(in);

    ASSERT_EQ(c.methods.get_size(&c), 2);

    Publication p1 = c.methods.get(&c, 0);
    Publication p2 = c.methods.get(&c, 1);

    ASSERT_EQ(pub_get_in_rinc(&p1), 0);
    ASSERT_EQ(pub_get_in_rinc(&p2), 0);

    c.methods.clear(&c);
    remove(filename);
TEST_END

TEST_BEGIN(write_csv_basic)
    const char *filename = "test_csv_write.csv";

    Container c;
    container_init(&c);

    Publication p1 = {0};
    pub_set_title(&p1, "Title1");
    pub_set_author_surname(&p1, "Smith");
    pub_set_author_initials(&p1, "J.D.");
    pub_set_journal(&p1, "Nature");
    pub_set_year(&p1, 2020);
    pub_set_volume(&p1, 5);
    pub_set_in_rinc(&p1, 1);
    pub_set_pages(&p1, 100);
    pub_set_citations(&p1, 50);

    Publication p2 = {0};
    pub_set_title(&p2, "Title2");
    pub_set_author_surname(&p2, "Johnson");
    pub_set_author_initials(&p2, "A.B.");
    pub_set_journal(&p2, "Science");
    pub_set_year(&p2, 2021);
    pub_set_volume(&p2, 6);
    pub_set_in_rinc(&p2, 0);
    pub_set_pages(&p2, 150);
    pub_set_citations(&p2, 75);

    c.stack.push(&c, &p1);
    c.stack.push(&c, &p2);

    FILE *out = fopen(filename, "w");
    write_csv(out, &c);
    fclose(out);

    char *content = read_file(filename);
    ASSERT(content != NULL);

    ASSERT(strstr(content, "Title1") != NULL);
    ASSERT(strstr(content, "Smith") != NULL);
    ASSERT(strstr(content, "J.D.") != NULL);
    ASSERT(strstr(content, "Nature") != NULL);
    ASSERT(strstr(content, "2020") != NULL);
    ASSERT(strstr(content, "YES") != NULL);
    ASSERT(strstr(content, "50") != NULL);

    ASSERT(strstr(content, "Title2") != NULL);
    ASSERT(strstr(content, "Johnson") != NULL);
    ASSERT(strstr(content, "NO") != NULL);
    ASSERT(strstr(content, "75") != NULL);

    free(content);
    c.methods.clear(&c);
    remove(filename);
TEST_END

TEST_BEGIN(write_csv_empty_container)
    const char *filename = "test_csv_write_empty.csv";

    Container c;
    container_init(&c);

    FILE *out = fopen(filename, "w");
    write_csv(out, &c);
    fclose(out);

    char *content = read_file(filename);
    ASSERT(content != NULL);

    ASSERT_EQ(strlen(content), 0);

    free(content);
    c.methods.clear(&c);
    remove(filename);
TEST_END

TEST_BEGIN(write_csv_format)
    const char *filename = "test_csv_format.csv";

    Container c;
    container_init(&c);

    Publication p = {0};
    pub_set_title(&p, "Test");
    pub_set_author_surname(&p, "Author");
    pub_set_author_initials(&p, "A.A.");
    pub_set_journal(&p, "Journal");
    pub_set_year(&p, 2023);
    pub_set_volume(&p, 7);
    pub_set_in_rinc(&p, 1);
    pub_set_pages(&p, 42);
    pub_set_citations(&p, 99);

    c.stack.push(&c, &p);

    FILE *out = fopen(filename, "w");
    write_csv(out, &c);
    fclose(out);

    char *content = read_file(filename);
    ASSERT(content != NULL);

    ASSERT(strstr(content, "Test,Author,A.A.,Journal,2023,7,YES,42,99") != NULL);

    free(content);
    c.methods.clear(&c);
    remove(filename);
TEST_END

TEST_BEGIN(read_csv_long_strings)
    const char *filename = "test_csv_long.csv";
    const char *csv = "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa,bbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbb,ccccccccccccccccccccccc,ddddddddddddddddddddddddddddddddddddddd,2020,1,YES,10,100\n";

    write_file(filename, csv);

    Container c;
    container_init(&c);

    FILE *in = fopen(filename, "r");
    read_csv(in, &c);
    fclose(in);

    ASSERT_EQ(c.methods.get_size(&c), 1);

    Publication p = c.methods.get(&c, 0);
    ASSERT(strlen(pub_get_title(&p)) > 0);
    ASSERT(strlen(pub_get_title(&p)) < BUFF_SIZE);
    ASSERT_EQ(pub_get_year(&p), 2020);

    c.methods.clear(&c);
    remove(filename);
TEST_END


int main(void)
{
    printf("=== CSV Tests ===\n\n");

    RUN_TEST(read_csv_single_record);
    RUN_TEST(read_csv_multiple_records);
    RUN_TEST(read_csv_empty_file);
    RUN_TEST(read_csv_empty_lines);
    RUN_TEST(read_csv_rinc_yes_variants);
    RUN_TEST(read_csv_rinc_no_variants);
    RUN_TEST(write_csv_basic);
    RUN_TEST(write_csv_empty_container);
    RUN_TEST(write_csv_format);
    RUN_TEST(read_csv_long_strings);
    

    printf("\nResults: %d/%d passed, %d failed\n", tests_passed, tests_run, tests_failed);

    if (tests_failed > 0) {
        return 1;
    }
    return 0;
}