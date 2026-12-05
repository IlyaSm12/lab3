#include "print_table.h"
#include "csv.h"
#include "container.h"
#include "struct_publication.h"

#include <stdio.h>
#include <string.h>

static const char *headers[COLOUMNS_COUNT] = {
    "Название публикации",
    "Фамилия первого автора",
    "Инициалы первого автора",
    "Название журнала",
    "Год публикации",
    "Том журнала",
    "Входит в РИНЦ",
    "Количество страниц",
    "Цитирований"
};

static int utf8_strlen(const char *s)
{
    int len = 0;
    while (*s) {
        if ((*s & 0xC0) != 0x80)
            len++;
        s++;
    }
    return len;
}

static void compute_widths(const Container *c, int widths[COLOUMNS_COUNT])
{
    for (int i = 0; i < COLOUMNS_COUNT; i++)
        widths[i] = utf8_strlen(headers[i]);

    Node *n = c->methods.begin(c);
    while (n) {
        const Publication *p = &n->data;
        char buf[MAX_LENGTH_OF_NUMBER];
        int w;

        w = utf8_strlen(pub_get_title(p));
        if (w > widths[0]) widths[0] = w;
        w = utf8_strlen(pub_get_author_surname(p));
        if (w > widths[1]) widths[1] = w;
        w = utf8_strlen(pub_get_author_initials(p));
        if (w > widths[2]) widths[2] = w;
        w = utf8_strlen(pub_get_journal(p));
        if (w > widths[3]) widths[3] = w;
        w = snprintf(buf, sizeof(buf), "%d", pub_get_year(p));
        if (w > widths[4]) widths[4] = w;
        w = snprintf(buf, sizeof(buf), "%d", pub_get_volume(p));
        if (w > widths[5]) widths[5] = w;
        w = snprintf(buf, sizeof(buf), "%d", pub_get_pages(p));
        if (w > widths[7]) widths[7] = w;
        w = snprintf(buf, sizeof(buf), "%d", pub_get_citations(p));
        if (w > widths[8]) widths[8] = w;

        n = c->methods.next(n);
    }
}

static void print_separator(FILE *out, const int widths[COLOUMNS_COUNT])
{
    fputc('+', out);
    for (int i = 0; i < COLOUMNS_COUNT; i++) {
        for (int j = 0; j < widths[i] + 2; j++)
            fputc('-', out);
        fputc('+', out);
    }
    fputc('\n', out);
}

static void print_row(FILE *out, const int widths[COLOUMNS_COUNT],
                      const char *cells[COLOUMNS_COUNT])
{
    fputc('|', out);
    for (int i = 0; i < COLOUMNS_COUNT; i++) {
        int len = utf8_strlen(cells[i]);
        int pad = widths[i] - len;
        fprintf(out, " %s", cells[i]);
        for (int j = 0; j < pad; j++)
            fputc(' ', out);
        fprintf(out, " |");
    }
    fputc('\n', out);
}

void print_table(FILE *in, FILE *out)
{
    Container c;
    container_init(&c);

    read_csv(in, &c);

    if (c.methods.get_size(&c) == 0) {
        fprintf(out, "Данные отсутствуют.\n");
        c.methods.clear(&c);
        return;
    }

    int widths[COLOUMNS_COUNT];
    compute_widths(&c, widths);

    print_separator(out, widths);

    const char *hdr[COLOUMNS_COUNT];
    for (int i = 0; i < COLOUMNS_COUNT; i++)
        hdr[i] = headers[i];
    print_row(out, widths, hdr);

    print_separator(out, widths);

    Node *n = c.methods.begin(&c);
    while (n) {
        const Publication *p = &n->data;
        char buf[NUMBER_COUNT][MAX_LENGTH_OF_NUMBER];
        const char *cells[COLOUMNS_COUNT];

        cells[0] = pub_get_title(p);
        cells[1] = pub_get_author_surname(p);
        cells[2] = pub_get_author_initials(p);
        cells[3] = pub_get_journal(p);
        snprintf(buf[0], MAX_LENGTH_OF_NUMBER, "%d", pub_get_year(p));
        snprintf(buf[1], MAX_LENGTH_OF_NUMBER, "%d", pub_get_volume(p));
        if(pub_get_in_rinc(p)) cells[6] = "YES";
        else cells[6] = "NO";
        snprintf(buf[2], MAX_LENGTH_OF_NUMBER, "%d", pub_get_pages(p));
        snprintf(buf[3], MAX_LENGTH_OF_NUMBER, "%d", pub_get_citations(p));
        cells[4] = buf[0];
        cells[5] = buf[1];
        cells[7] = buf[2];
        cells[8] = buf[3];

        print_row(out, widths, cells);
        n = c.methods.next(n);
    }

    print_separator(out, widths);

    c.methods.clear(&c);
}