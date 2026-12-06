#include "test.h"
#include "command-line_arguments.h"

#include <stdlib.h>
#include <string.h>

TEST_BEGIN(parse_generate_mode)
    CliArgs args;
    char *argv[] = {"program", "-g", "10"};
    int argc = 3;

    ParseError err = parse_args(argc, argv, &args);

    ASSERT_EQ(err, PARSE_SUCCESS);
    ASSERT_EQ(args.mode, MODE_GENERATE);
    ASSERT_EQ(args.generate_count, 10);

    free(args.input_file);
    free(args.output_file);
TEST_END

TEST_BEGIN(parse_generate_mode_long)
    CliArgs args;
    char *argv[] = {"program", "--generate", "50"};
    int argc = 3;

    ParseError err = parse_args(argc, argv, &args);

    ASSERT_EQ(err, PARSE_SUCCESS);
    ASSERT_EQ(args.mode, MODE_GENERATE);
    ASSERT_EQ(args.generate_count, 50);

    free(args.input_file);
    free(args.output_file);
TEST_END

TEST_BEGIN(parse_sort_mode)
    CliArgs args;
    char *argv[] = {"program", "-s"};
    int argc = 2;

    ParseError err = parse_args(argc, argv, &args);

    ASSERT_EQ(err, PARSE_SUCCESS);
    ASSERT_EQ(args.mode, MODE_SORT);
    ASSERT_EQ(args.sort_type, SORT_ASC);

    free(args.input_file);
    free(args.output_file);
TEST_END

TEST_BEGIN(parse_sort_mode_long)
    CliArgs args;
    char *argv[] = {"program", "--sort"};
    int argc = 2;

    ParseError err = parse_args(argc, argv, &args);

    ASSERT_EQ(err, PARSE_SUCCESS);
    ASSERT_EQ(args.mode, MODE_SORT);

    free(args.input_file);
    free(args.output_file);
TEST_END

TEST_BEGIN(parse_print_mode)
    CliArgs args;
    char *argv[] = {"program", "-P"};
    int argc = 2;

    ParseError err = parse_args(argc, argv, &args);

    ASSERT_EQ(err, PARSE_SUCCESS);
    ASSERT_EQ(args.mode, MODE_PRINT);

    free(args.input_file);
    free(args.output_file);
TEST_END

TEST_BEGIN(parse_print_mode_long)
    CliArgs args;
    char *argv[] = {"program", "-print"};
    int argc = 2;

    ParseError err = parse_args(argc, argv, &args);

    ASSERT_EQ(err, PARSE_SUCCESS);
    ASSERT_EQ(args.mode, MODE_PRINT);

    free(args.input_file);
    free(args.output_file);
TEST_END

TEST_BEGIN(parse_input_file_short)
    CliArgs args;
    char *argv[] = {"program", "-s", "-i", "input.csv"};
    int argc = 4;

    ParseError err = parse_args(argc, argv, &args);

    ASSERT_EQ(err, PARSE_SUCCESS);
    ASSERT_STR_EQ(args.input_file, "input.csv");

    free(args.input_file);
    free(args.output_file);
TEST_END

TEST_BEGIN(parse_input_file_long)
    CliArgs args;
    char *argv[] = {"program", "-s", "--in=input.csv"};
    int argc = 3;

    ParseError err = parse_args(argc, argv, &args);

    ASSERT_EQ(err, PARSE_SUCCESS);
    ASSERT_STR_EQ(args.input_file, "input.csv");

    free(args.input_file);
    free(args.output_file);
TEST_END

TEST_BEGIN(parse_input_file_quoted)
    CliArgs args;
    char *argv[] = {"program", "-s", "-i", "\"my file.csv\""};
    int argc = 4;

    ParseError err = parse_args(argc, argv, &args);

    ASSERT_EQ(err, PARSE_SUCCESS);
    ASSERT_STR_EQ(args.input_file, "my file.csv");

    free(args.input_file);
    free(args.output_file);
TEST_END

TEST_BEGIN(parse_output_file_short)
    CliArgs args;
    char *argv[] = {"program", "-s", "-o", "output.csv"};
    int argc = 4;

    ParseError err = parse_args(argc, argv, &args);

    ASSERT_EQ(err, PARSE_SUCCESS);
    ASSERT_STR_EQ(args.output_file, "output.csv");

    free(args.input_file);
    free(args.output_file);
TEST_END

TEST_BEGIN(parse_output_file_long)
    CliArgs args;
    char *argv[] = {"program", "-s", "--out=output.csv"};
    int argc = 3;

    ParseError err = parse_args(argc, argv, &args);

    ASSERT_EQ(err, PARSE_SUCCESS);
    ASSERT_STR_EQ(args.output_file, "output.csv");

    free(args.input_file);
    free(args.output_file);
TEST_END

TEST_BEGIN(parse_sort_type_asc)
    CliArgs args;
    char *argv[] = {"program", "-s", "-t", "asc"};
    int argc = 4;

    ParseError err = parse_args(argc, argv, &args);

    ASSERT_EQ(err, PARSE_SUCCESS);
    ASSERT_EQ(args.sort_type, SORT_ASC);

    free(args.input_file);
    free(args.output_file);
TEST_END

TEST_BEGIN(parse_sort_type_desc)
    CliArgs args;
    char *argv[] = {"program", "-s", "-t", "desc"};
    int argc = 4;

    ParseError err = parse_args(argc, argv, &args);

    ASSERT_EQ(err, PARSE_SUCCESS);
    ASSERT_EQ(args.sort_type, SORT_DESC);

    free(args.input_file);
    free(args.output_file);
TEST_END

TEST_BEGIN(parse_sort_type_short_notation)
    CliArgs args;
    char *argv[] = {"program", "-s", "-t", "A"};
    int argc = 4;

    ParseError err = parse_args(argc, argv, &args);

    ASSERT_EQ(err, PARSE_SUCCESS);
    ASSERT_EQ(args.sort_type, SORT_ASC);

    free(args.input_file);
    free(args.output_file);
TEST_END

TEST_BEGIN(parse_sort_type_long)
    CliArgs args;
    char *argv[] = {"program", "-s", "--type=D"};
    int argc = 3;

    ParseError err = parse_args(argc, argv, &args);

    ASSERT_EQ(err, PARSE_SUCCESS);
    ASSERT_EQ(args.sort_type, SORT_DESC);

    free(args.input_file);
    free(args.output_file);
TEST_END

TEST_BEGIN(parse_all_options_together)
    CliArgs args;
    char *argv[] = {"program", "-g", "100", "-i", "in.csv", "-o", "out.csv"};
    int argc = 7;

    ParseError err = parse_args(argc, argv, &args);

    ASSERT_EQ(err, PARSE_SUCCESS);
    ASSERT_EQ(args.mode, MODE_GENERATE);
    ASSERT_EQ(args.generate_count, 100);
    ASSERT_STR_EQ(args.input_file, "in.csv");
    ASSERT_STR_EQ(args.output_file, "out.csv");

    free(args.input_file);
    free(args.output_file);
TEST_END

TEST_BEGIN(error_mode_already_set)
    CliArgs args;
    char *argv[] = {"program", "-s", "-g", "10"};
    int argc = 4;

    ParseError err = parse_args(argc, argv, &args);

    ASSERT_EQ(err, PARSE_ERR_MODE_SET);
TEST_END

TEST_BEGIN(error_missing_generate_count)
    CliArgs args;
    char *argv[] = {"program", "-g"};
    int argc = 2;

    ParseError err = parse_args(argc, argv, &args);

    ASSERT_EQ(err, PARSE_ERR_MISSING_ARG);
TEST_END

TEST_BEGIN(error_invalid_generate_count)
    CliArgs args;
    char *argv[] = {"program", "-g", "-5"};
    int argc = 3;

    ParseError err = parse_args(argc, argv, &args);

    ASSERT_EQ(err, PARSE_ERR_INVALID_VALUE);
TEST_END

TEST_BEGIN(error_missing_input_file)
    CliArgs args;
    char *argv[] = {"program", "-s", "-i"};
    int argc = 3;

    ParseError err = parse_args(argc, argv, &args);

    ASSERT_EQ(err, PARSE_ERR_MISSING_ARG);
TEST_END

TEST_BEGIN(error_missing_output_file)
    CliArgs args;
    char *argv[] = {"program", "-s", "-o"};
    int argc = 3;

    ParseError err = parse_args(argc, argv, &args);

    ASSERT_EQ(err, PARSE_ERR_MISSING_ARG);
TEST_END

TEST_BEGIN(error_missing_sort_type)
    CliArgs args;
    char *argv[] = {"program", "-s", "-t"};
    int argc = 3;

    ParseError err = parse_args(argc, argv, &args);

    ASSERT_EQ(err, PARSE_ERR_MISSING_ARG);
TEST_END

TEST_BEGIN(error_invalid_sort_type)
    CliArgs args;
    char *argv[] = {"program", "-s", "-t", "invalid"};
    int argc = 4;

    ParseError err = parse_args(argc, argv, &args);

    ASSERT_EQ(err, PARSE_ERR_INVALID_VALUE);
TEST_END

TEST_BEGIN(error_no_mode)
    CliArgs args;
    char *argv[] = {"program", "-i", "input.csv"};
    int argc = 3;

    ParseError err = parse_args(argc, argv, &args);

    ASSERT_EQ(err, PARSE_ERR_NO_MODE);
TEST_END

TEST_BEGIN(error_message_function)
    ASSERT_STR_EQ(error_message(PARSE_ERR_MODE_SET), "режим работы уже задан");
    ASSERT_STR_EQ(error_message(PARSE_ERR_MISSING_ARG), "отсутствует обязательный аргумент");
    ASSERT_STR_EQ(error_message(PARSE_ERR_INVALID_VALUE), "недопустимое значение аргумента");
    ASSERT_STR_EQ(error_message(PARSE_ERR_NO_MODE), "не указан режим работы");
TEST_END

TEST_BEGIN(default_values)
    CliArgs args;
    char *argv[] = {"program", "-s"};
    int argc = 2;

    ParseError err = parse_args(argc, argv, &args);

    ASSERT_EQ(err, PARSE_SUCCESS);
    ASSERT(args.input_file == NULL);
    ASSERT(args.output_file == NULL);
    ASSERT_EQ(args.sort_type, SORT_ASC);

    free(args.input_file);
    free(args.output_file);
TEST_END

int main(void)
{
    printf("=== Command Line Arguments Tests ===\n\n");

    RUN_TEST(parse_generate_mode);
    RUN_TEST(parse_generate_mode_long);
    RUN_TEST(parse_sort_mode);
    RUN_TEST(parse_sort_mode_long);
    RUN_TEST(parse_print_mode);
    RUN_TEST(parse_print_mode_long);
    RUN_TEST(parse_input_file_short);
    RUN_TEST(parse_input_file_long);
    RUN_TEST(parse_input_file_quoted);
    RUN_TEST(parse_output_file_short);
    RUN_TEST(parse_output_file_long);
    RUN_TEST(parse_sort_type_asc);
    RUN_TEST(parse_sort_type_desc);
    RUN_TEST(parse_sort_type_short_notation);
    RUN_TEST(parse_sort_type_long);
    RUN_TEST(parse_all_options_together);
    RUN_TEST(error_mode_already_set);
    RUN_TEST(error_missing_generate_count);
    RUN_TEST(error_invalid_generate_count);
    RUN_TEST(error_missing_input_file);
    RUN_TEST(error_missing_output_file);
    RUN_TEST(error_missing_sort_type);
    RUN_TEST(error_invalid_sort_type);
    RUN_TEST(error_no_mode);
    RUN_TEST(error_message_function);
    RUN_TEST(default_values);

    printf("\nResults: %d/%d passed, %d failed\n", tests_passed, tests_run, tests_failed);

    if (tests_failed > 0) {
        return 1;
    }
    return 0;
}