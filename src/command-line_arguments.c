#include "command-line_arguments.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static char *strip_quotes(const char *s)
{
    size_t len = strlen(s);
    char  *out = malloc(len + 1);
    if (!out) return NULL;

    if (len >= 2 && s[0] == '"'  && s[len - 1] == '"')
    {
        memcpy(out, s + 1, len - 2);
        out[len - 2] = '\0';
    } else {
        strcpy(out, s);
    }
    return out;
}

static int parse_sort_type(const char *v, SortType *out)
{
    if (strcmp(v, "asc") == 0 || strcmp(v, "A") == 0) {
        *out = SORT_ASC;
        return 1;
    }
    if (strcmp(v, "desc") == 0 || strcmp(v, "D") == 0) {
        *out = SORT_DESC;
        return 1;
    }
    return 0;
}

ParseError parse_args(int argc, char *argv[], CliArgs *args)
{
    memset(args, 0, sizeof(*args));
    args->mode = MODE_UNDEFINED;
    args->sort_type = SORT_ASC;

    int mode_set = 0;

    for (int i = 1; i < argc; i++) {
        char *a = argv[i];

        if (strcmp(a, "--generate") == 0 || strcmp(a, "-g") == 0) {
            if (mode_set) return PARSE_ERR_MODE_SET;
            if (i + 1 >= argc) return PARSE_ERR_MISSING_ARG;
            args->mode = MODE_GENERATE;
            args->generate_count = atoi(argv[++i]);
            if (args->generate_count <= 0) return PARSE_ERR_INVALID_VALUE;
            mode_set = 1;
            continue;
        }

        if (strcmp(a, "--sort") == 0 || strcmp(a, "-s") == 0) {
            if (mode_set) return PARSE_ERR_MODE_SET;
            args->mode = MODE_SORT;
            mode_set = 1;
            continue;
        }

        if (strcmp(a, "-print") == 0 || strcmp(a, "-P") == 0) {
            if (mode_set) return PARSE_ERR_MODE_SET;
            args->mode = MODE_PRINT;
            mode_set = 1;
            continue;
        }

        if (strncmp(a, "--in=", LEN_IN_STR) == 0) {
            args->input_file = strip_quotes(a + LEN_IN_STR);
            continue;
        }
        if (strcmp(a, "--in") == 0 || strcmp(a, "-i") == 0) {
            if (i + 1 >= argc) return PARSE_ERR_MISSING_ARG;
            args->input_file = strip_quotes(argv[++i]);
            continue;
        }

        if (strncmp(a, "--out=", LEN_OUT_STR) == 0) {
            args->output_file = strip_quotes(a + LEN_OUT_STR);
            continue;
        }
        if (strcmp(a, "--out") == 0 || strcmp(a, "-o") == 0) {
            if (i + 1 >= argc) return PARSE_ERR_MISSING_ARG;
            args->output_file = strip_quotes(argv[++i]);
            continue;
        }

        if (strncmp(a, "--type=", LEN_TYPE_STR) == 0) {
            if (!parse_sort_type(a + LEN_TYPE_STR, &args->sort_type))
                return PARSE_ERR_INVALID_VALUE;
            continue;
        }
        if (strcmp(a, "--type") == 0 || strcmp(a, "-t") == 0) {
            if (i + 1 >= argc) return PARSE_ERR_MISSING_ARG;
            if (!parse_sort_type(argv[++i], &args->sort_type))
                return PARSE_ERR_INVALID_VALUE;
            continue;
        }
    }

    if (!mode_set) {
        return PARSE_ERR_NO_MODE;
    }

    return PARSE_SUCCESS;
    
}

const char *error_message(ParseError code)
{
    switch (code) {
    case PARSE_ERR_MODE_SET: return "режим работы уже задан";
    case PARSE_ERR_MISSING_ARG: return "отсутствует обязательный аргумент";
    case PARSE_ERR_INVALID_VALUE: return "недопустимое значение аргумента";
    case PARSE_ERR_NO_MODE: return "не указан режим работы";
    }
}
