#include "comparators.h"
#include "struct_publication.h"
#include <string.h>


static int cmp_int(int a, int b)
{
    if (a < b) return -1;
    if (a > b) return 1;
    return 0;
}

static int cmp_str(const char *a, const char *b)
{
    int r = strcmp(a, b);
    if (r < 0) return -1;
    if (r > 0) return 1;
    return 0;
}

static int compare_publications(const Publication *a, const Publication *b)
{
    int r;

    r = cmp_int(pub_get_year(a), pub_get_year(b));
    if (r != 0) return r;

    r = cmp_int(pub_get_citations(a), pub_get_citations(b));
    if (r != 0) return r;

    r = cmp_str(pub_get_author_surname(a), pub_get_author_surname(b));
    if (r != 0) return r;

    r = cmp_str(pub_get_title(a), pub_get_title(b));
    if (r != 0) return r;

    r = cmp_str(pub_get_author_initials(a), pub_get_author_initials(b));
    if (r != 0) return r;

    r = cmp_str(pub_get_journal(a), pub_get_journal(b));
    if (r != 0) return r;

    r = cmp_int(pub_get_volume(a), pub_get_volume(b));
    if (r != 0) return r;

    r = cmp_int(pub_get_pages(a), pub_get_pages(b));
    if (r != 0) return r;

    r = cmp_int(pub_get_in_rinc(a), pub_get_in_rinc(b));
    if (r != 0) return r;

    return 0;
}

int cmp_asc(const void *a, const void *b)
{
    return compare_publications((const Publication *)a, (const Publication *)b);
}

int cmp_desc(const void *a, const void *b)
{
    return compare_publications((const Publication *)b, (const Publication *)a);
}
