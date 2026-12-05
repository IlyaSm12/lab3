#include "csv.h"
#include <string.h>
#include <stdlib.h>

void read_csv(FILE *in, Container *container)
{
    char line[MAX_STR_LENGTH];

    while (fgets(line, sizeof(line), in)) {
        line[strcspn(line, "\r\n")] = '\0';
        if (line[0] == '\0') continue;

        Publication p = {0};
        char *token = strtok(line, ",");

        if (token) { pub_set_title(&p, token); token = strtok(NULL, ","); }
        if (token) { pub_set_author_surname(&p, token); token = strtok(NULL, ","); }
        if (token) { pub_set_author_initials(&p, token); token = strtok(NULL, ","); }
        if (token) { pub_set_journal(&p, token); token = strtok(NULL, ","); }
        if (token) { pub_set_year(&p, atoi(token)); token = strtok(NULL, ","); }
        if (token) { pub_set_volume(&p, atoi(token)); token = strtok(NULL, ","); }
        if (token) {
            pub_set_in_rinc(&p, strcmp(token, "YES") == 0 || strcmp(token, "1") == 0);
            token = strtok(NULL, ",");
        }
        if (token) { pub_set_pages(&p, atoi(token)); token = strtok(NULL, ","); }
        if (token) { pub_set_citations(&p, atoi(token)); }

        container->stack.push(container, &p);
    }
}

void write_csv(FILE *out, const Container *container)
{
    Node *n = container->methods.begin(container);
    while (n) {
        const Publication *p = &n->data;
        char in_rinc_formated[4];
        if (pub_get_in_rinc(p)) strcpy(in_rinc_formated, "YES");
        else strcpy(in_rinc_formated, "NO");
        fprintf(out, "%s,%s,%s,%s,%d,%d,%s,%d,%d\n",
            pub_get_title(p),
            pub_get_author_surname(p),
            pub_get_author_initials(p),
            pub_get_journal(p),
            pub_get_year(p),
            pub_get_volume(p),
            in_rinc_formated,
            pub_get_pages(p),
            pub_get_citations(p));
        n = container->methods.next(n);
    }
}