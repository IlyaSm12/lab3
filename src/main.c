#include "header.h"
#include "container.h"
#include "csv.h"
#include "print_table.h"
#include "command-line_arguments.h"
#include "sortings.h"
#include "generation.h"
#include "sort_data.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>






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

    if (args.mode == MODE_PRINT && !args.input_file) {
        char filename[BUFF_SIZE] = {0};
        if (fgets(filename, BUFF_SIZE, stdin) == NULL) {
            fprintf(stderr, "Ошибка: не удалось прочитать имя файла из stdin\n");
            return EXIT_FAILURE;
        }
        filename[strcspn(filename, "\r\n")] = '\0';
        in = fopen(filename, "r");
        if (!in) {
            perror(filename);
            return EXIT_FAILURE;
        }
    } else if (args.input_file) {
        in = fopen(args.input_file, "r");
        if (!in) {
            perror(args.input_file);
            return EXIT_FAILURE;
        }
    } else {
        in = stdin;
    }

    if (args.output_file) {
        out = fopen(args.output_file, "w");
        if (!out) {
            perror(args.output_file);
            if (in != stdin) fclose(in);
            return EXIT_FAILURE;
        }
    } else {
        out = stdout;
    }

    switch (args.mode) {
    case MODE_GENERATE:
        generate_data(out, args.generate_count);
        break;
    case MODE_SORT:
        sort_data(in, out, args.sort_type);
        break;
    case MODE_PRINT:
        print_table(in, out);
        break;
    default:
        break;
    }

    if (in != stdin) fclose(in);
    if (out != stdout) fclose(out);

    return EXIT_SUCCESS;
}