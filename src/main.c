#include "header.h"

#include <stdio.h>
#include <stdlib.h>


int main(int argc, char *argv[])
{
    CliArgs args;
    

    

    ParseError err = parse_args(argc, argv, &args);
    if (err != PARSE_SUCCESS) {
        fprintf(stderr, "Ошибка: %s\n", error_message(err));
        return EXIT_FAILURE;
    }

    FILE *in;
    FILE *out;

    if (args.input_file) {
        in = fopen(args.input_file, "r");
    } else {
        in = stdin;
    }

    if (args.output_file) {
        out = fopen(args.output_file, "w");
    } else {
        out = stdout;
    }

    if (!in) {
        perror(args.input_file);
        return EXIT_FAILURE;
    }
    if (!out) {
        perror(args.output_file);
        return EXIT_FAILURE;
    }

    switch (args.mode) {
    case MODE_GENERATE:
        // generate_data();
        break;
    case MODE_SORT:
        // sort_data();
        break;
    case MODE_PRINT:
        // print_table();
        break;
    default:
        break;
    }

    if (args.input_file)  fclose(in);
    if (args.output_file) fclose(out);

    return EXIT_SUCCESS;
}
