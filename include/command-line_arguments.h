#pragma once


#define LEN_IN_STR    5
#define LEN_OUT_STR   6
#define LEN_TYPE_STR  7

typedef enum {
    MODE_UNDEFINED = -1,
    MODE_GENERATE,
    MODE_SORT,
    MODE_PRINT
} ProgramMode;

typedef enum {
    SORT_ASC,
    SORT_DESC
} SortType;

typedef enum {
    PARSE_SUCCESS = 0,
    PARSE_ERR_MODE_SET,
    PARSE_ERR_MISSING_ARG,
    PARSE_ERR_INVALID_VALUE,
    PARSE_ERR_UNKNOWN_ARG,
    PARSE_ERR_NO_MODE
} ParseError;

typedef struct {
    ProgramMode   mode;
    int           generate_count;
    char         *input_file;
    char         *output_file;
    SortType      sort_type;
} CliArgs;

ParseError parse_args(int argc, char *argv[], CliArgs *args);
const char *error_message(ParseError code);
