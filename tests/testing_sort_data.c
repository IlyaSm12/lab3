#include "test.h"
#include "sortings.h"
#include "sort_data.h"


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
    FILE *f = fopen(filename, "r");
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

TEST_BEGIN(sort_data_asc)
    const char *in_file = "test_sd_asc_in.csv";
    const char *out_file = "test_sd_asc_out.csv";
    const char *input_csv =
        "Title2,Smith,I.I.,Nature,2021,2,NO,20,200\n"
        "Title1,Ivanov,A.A.,Alpha,2020,1,YES,10,100\n"
        "Title3,Petrov,P.P.,Beta,2022,3,YES,30,300\n";

    write_file(in_file, input_csv);

    FILE *in = fopen(in_file, "r");
    FILE *out = fopen(out_file, "w");
    sort_data(in, out, SORT_ASC);
    fclose(in);
    fclose(out);

    char *result = read_file(out_file);
    ASSERT(result != NULL);

    ASSERT(strstr(result, "Title1,Ivanov,A.A.,Alpha,2020,1,YES,10,100") != NULL);
    ASSERT(strstr(result, "Title2,Smith,I.I.,Nature,2021,2,NO,20,200") != NULL);
    ASSERT(strstr(result, "Title3,Petrov,P.P.,Beta,2022,3,YES,30,300") != NULL);

    free(result);
    remove(in_file);
    remove(out_file);
TEST_END

TEST_BEGIN(sort_data_desc)
    const char *in_file = "test_sd_desc_in.csv";
    const char *out_file = "test_sd_desc_out.csv";
    const char *input_csv =
        "Title1,Ivanov,A.A.,Alpha,2020,1,YES,10,100\n"
        "Title3,Petrov,P.P.,Beta,2022,3,YES,30,300\n"
        "Title2,Smith,I.I.,Nature,2021,2,NO,20,200\n";

    write_file(in_file, input_csv);

    FILE *in = fopen(in_file, "r");
    FILE *out = fopen(out_file, "w");
    sort_data(in, out, SORT_DESC);
    fclose(in);
    fclose(out);

    char *result = read_file(out_file);
    ASSERT(result != NULL);

    ASSERT(strstr(result, "Title3,Petrov,P.P.,Beta,2022,3,YES,30,300") != NULL);
    ASSERT(strstr(result, "Title2,Smith,I.I.,Nature,2021,2,NO,20,200") != NULL);
    ASSERT(strstr(result, "Title1,Ivanov,A.A.,Alpha,2020,1,YES,10,100") != NULL);

    free(result);
    remove(in_file);
    remove(out_file);
TEST_END

TEST_BEGIN(sort_data_single_record)
    const char *in_file = "test_sd_single_in.csv";
    const char *out_file = "test_sd_single_out.csv";
    const char *input_csv = "OnlyRecord,Smith,I.I.,Nature,2020,1,YES,10,100\n";

    write_file(in_file, input_csv);

    FILE *in = fopen(in_file, "r");
    FILE *out = fopen(out_file, "w");
    sort_data(in, out, SORT_ASC);
    fclose(in);
    fclose(out);

    char *result = read_file(out_file);
    ASSERT(result != NULL);
    ASSERT_STR_EQ(result, input_csv);

    free(result);
    remove(in_file);
    remove(out_file);
TEST_END

int main()
{
    printf("=== Sortings Tests ===\n\n");

    RUN_TEST(sort_data_asc);
    RUN_TEST(sort_data_desc);
    RUN_TEST(sort_data_single_record);

    printf("\nResults: %d/%d passed, %d failed\n", tests_passed, tests_run, tests_failed);

    if (tests_failed > 0) {
        return 1;
    }
    return 0;
}