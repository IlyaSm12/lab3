#include "test.h"
#include "csv.h"
#include "print_table.h"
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

TEST_BEGIN(print_table_single_record)
    const char *input_file = "test_pt_single.csv";
    const char *output_file = "test_pt_single.txt";
    const char *csv = "MyTitle,Smith,J.D.,Nature,2020,5,YES,100,50\n";

    write_file(input_file, csv);

    FILE *in = fopen(input_file, "r");
    FILE *out = fopen(output_file, "w");
    print_table(in, out);
    fclose(in);
    fclose(out);

    char *result = read_file(output_file);
    ASSERT(result != NULL);

    ASSERT(strstr(result, "MyTitle") != NULL);
    ASSERT(strstr(result, "Smith") != NULL);
    ASSERT(strstr(result, "J.D.") != NULL);
    ASSERT(strstr(result, "Nature") != NULL);
    ASSERT(strstr(result, "2020") != NULL);
    ASSERT(strstr(result, "5") != NULL);
    ASSERT(strstr(result, "YES") != NULL);
    ASSERT(strstr(result, "100") != NULL);
    ASSERT(strstr(result, "50") != NULL);

    free(result);
    remove(input_file);
    remove(output_file);
TEST_END

TEST_BEGIN(print_table_multiple_records)
    const char *input_file = "test_pt_multi.csv";
    const char *output_file = "test_pt_multi.txt";
    const char *csv =
        "Title1,A1,I1,J1,2020,1,YES,10,100\n"
        "Title2,A2,I2,J2,2021,2,NO,20,200\n"
        "Title3,A3,I3,J3,2022,3,YES,30,300\n";

    write_file(input_file, csv);

    FILE *in = fopen(input_file, "r");
    FILE *out = fopen(output_file, "w");
    print_table(in, out);
    fclose(in);
    fclose(out);

    char *result = read_file(output_file);
    ASSERT(result != NULL);

    ASSERT(strstr(result, "Title1") != NULL);
    ASSERT(strstr(result, "Title2") != NULL);
    ASSERT(strstr(result, "Title3") != NULL);
    ASSERT(strstr(result, "A1") != NULL);
    ASSERT(strstr(result, "A2") != NULL);
    ASSERT(strstr(result, "A3") != NULL);
    ASSERT(strstr(result, "100") != NULL);
    ASSERT(strstr(result, "200") != NULL);
    ASSERT(strstr(result, "300") != NULL);

    free(result);
    remove(input_file);
    remove(output_file);
TEST_END

TEST_BEGIN(print_table_empty_input)
    const char *input_file = "test_pt_empty.csv";
    const char *output_file = "test_pt_empty.txt";

    write_file(input_file, "");

    FILE *in = fopen(input_file, "r");
    FILE *out = fopen(output_file, "w");
    print_table(in, out);
    fclose(in);
    fclose(out);

    char *result = read_file(output_file);
    ASSERT(result != NULL);

    ASSERT(strstr(result, "Данные отсутствуют.") != NULL);

    free(result);
    remove(input_file);
    remove(output_file);
TEST_END

TEST_BEGIN(print_table_has_headers)
    const char *input_file = "test_pt_headers.csv";
    const char *output_file = "test_pt_headers.txt";
    const char *csv = "TestTitle,Author,I.I.,Journal,2020,1,YES,10,5\n";

    write_file(input_file, csv);

    FILE *in = fopen(input_file, "r");
    FILE *out = fopen(output_file, "w");
    print_table(in, out);
    fclose(in);
    fclose(out);

    char *result = read_file(output_file);
    ASSERT(result != NULL);

    ASSERT(strstr(result, "Название публикации") != NULL);
    ASSERT(strstr(result, "Фамилия первого автора") != NULL);
    ASSERT(strstr(result, "Инициалы первого автора") != NULL);
    ASSERT(strstr(result, "Название журнала") != NULL);
    ASSERT(strstr(result, "Год публикации") != NULL);
    ASSERT(strstr(result, "Том журнала") != NULL);
    ASSERT(strstr(result, "Входит в РИНЦ") != NULL);
    ASSERT(strstr(result, "Количество страниц") != NULL);
    ASSERT(strstr(result, "Цитирований") != NULL);

    free(result);
    remove(input_file);
    remove(output_file);
TEST_END

TEST_BEGIN(print_table_rinc_yes_no)
    const char *input_file = "test_pt_rinc.csv";
    const char *output_file = "test_pt_rinc.txt";
    const char *csv =
        "Pub1,A,A.,J1,2020,1,YES,10,5\n"
        "Pub2,B,B.,J2,2021,2,NO,20,10\n";

    write_file(input_file, csv);

    FILE *in = fopen(input_file, "r");
    FILE *out = fopen(output_file, "w");
    print_table(in, out);
    fclose(in);
    fclose(out);

    char *result = read_file(output_file);
    ASSERT(result != NULL);

    ASSERT(strstr(result, "YES") != NULL);
    ASSERT(strstr(result, "NO") != NULL);

    free(result);
    remove(input_file);
    remove(output_file);
TEST_END

TEST_BEGIN(print_table_separator_count)
    const char *input_file = "test_pt_sep.csv";
    const char *output_file = "test_pt_sep.txt";
    const char *csv =
        "Pub1,A1,I1,J1,2020,1,YES,10,100\n"
        "Pub2,A2,I2,J2,2021,2,NO,20,200\n";

    write_file(input_file, csv);

    FILE *in = fopen(input_file, "r");
    FILE *out = fopen(output_file, "w");
    print_table(in, out);
    fclose(in);
    fclose(out);

    char *result = read_file(output_file);
    ASSERT(result != NULL);

    int sep_count = 0;
    for (const char *p = result; *p; p++) {
        if (*p == '+') sep_count++;
    }
    ASSERT(sep_count > 0);

    int pipe_count = 0;
    for (const char *p = result; *p; p++) {
        if (*p == '|') pipe_count++;
    }
    ASSERT(pipe_count > 0);

    free(result);
    remove(input_file);
    remove(output_file);
TEST_END

int main()
{
    printf("=== Print Table Tests ===\n\n");

    RUN_TEST(print_table_single_record);
    RUN_TEST(print_table_multiple_records);
    RUN_TEST(print_table_empty_input);
    RUN_TEST(print_table_has_headers);
    RUN_TEST(print_table_rinc_yes_no);
    RUN_TEST(print_table_separator_count);
    

    printf("\nResults: %d/%d passed, %d failed\n", tests_passed, tests_run, tests_failed);

    if (tests_failed > 0) {
        return 1;
    }
    return 0;
}