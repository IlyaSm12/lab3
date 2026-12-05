#pragma once


#define BUFF_SIZE 128
#define YEAR_MIN 1000
#define YEAR_MAX 9999

typedef struct {
    char title[BUFF_SIZE];
    char author_surname[BUFF_SIZE];
    char author_initials[BUFF_SIZE];
    char journal[BUFF_SIZE];
    int year;
    int volume;
    bool in_rinc;
    int pages;
    int citations;
} Publication;


const char *pub_get_title(const Publication *p);
const char *pub_get_author_surname(const Publication *p);
const char *pub_get_author_initials(const Publication *p);
const char *pub_get_journal(const Publication *p);
int pub_get_year(const Publication *p);
int pub_get_volume(const Publication *p);
int pub_get_in_rinc(const Publication *p);
int pub_get_pages(const Publication *p);
int pub_get_citations(const Publication *p);

void pub_set_title(Publication *p, const char *title);
void pub_set_author_surname(Publication *p, const char *surname);
void pub_set_author_initials(Publication *p, const char *initials);
void pub_set_journal(Publication *p, const char *journal);
void pub_set_year(Publication *p, int year);
void pub_set_volume(Publication *p, int volume);
void pub_set_in_rinc(Publication *p, int in_rinc);
void pub_set_pages(Publication *p, int pages);
void pub_set_citations(Publication *p, int citations);

void pub_copy(Publication *dst, const Publication *src);
