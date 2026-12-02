#include "csv.h"
#include <string.h>
#include <stdlib.h>

void read_csv(FILE *in, Container *container)
{
    char line[MAX_STR_LENGTH];

    while (fgets(line, sizeof(line), in)) {
        line[strcspn(line, "\r\n")] = '\0';

        if (line[0] == '\0')
            continue;

        Publication p = {0};
        char *token = strtok(line, ",");

        if (token) { strncpy(p.title, token, BUFF_SIZE - 1); token = strtok(NULL, ","); }
        if (token) { strncpy(p.author_surname, token, BUFF_SIZE - 1); token = strtok(NULL, ","); }
        if (token) { strncpy(p.author_initials, token, BUFF_SIZE - 1); token = strtok(NULL, ","); }
        if (token) { strncpy(p.journal, token, BUFF_SIZE - 1); token = strtok(NULL, ","); }
        if (token) { p.year = atoi(token); token = strtok(NULL, ","); }
        if (token) { p.volume = atoi(token); token = strtok(NULL, ","); }
        if (token) {
            p.in_rinc = (strcmp(token, "YES") == 0 ||
                         strcmp(token, "true") == 0 ||
                         strcmp(token, "1") == 0);
            token = strtok(NULL, ",");
        }
        if (token) { p.pages = atoi(token); token = strtok(NULL, ","); }
        if (token) { p.citations = atoi(token); }

        container->stack.push(container, &p);
    }
}

void write_csv(FILE *out, const Container *container)
{
    Node *n = container->methods.begin(container);
    while (n) {
        const Publication *p = &n->data;
        char in_rinc_formated[4];
        if (p->in_rinc) strcpy(in_rinc_formated, "YES");
        else strcpy(in_rinc_formated, "NO");
        fprintf(out, "%s,%s,%s,%s,%d,%d,%s,%d,%d\n",
            p->title,
            p->author_surname,
            p->author_initials,
            p->journal,
            p->year,
            p->volume,
            in_rinc_formated,
            p->pages,
            p->citations);
        n = container->methods.next(n);
    }
}