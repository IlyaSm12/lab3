#include "struct_publication.h"
#include <string.h>



const char *pub_get_title(const Publication *p) { return p->title; }
const char *pub_get_author_surname(const Publication *p) { return p->author_surname; }
const char *pub_get_author_initials(const Publication *p) { return p->author_initials; }
const char *pub_get_journal(const Publication *p) { return p->journal; }
int pub_get_year(const Publication *p) { return p->year; }
int pub_get_volume(const Publication *p) { return p->volume; }
int pub_get_in_rinc(const Publication *p) { return p->in_rinc; }
int pub_get_pages(const Publication *p) { return p->pages; }
int pub_get_citations(const Publication *p) { return p->citations; }



void pub_set_title(Publication *p, const char *title) {
    strncpy(p->title, title, BUFF_SIZE - 1);
    p->title[BUFF_SIZE - 1] = '\0';
}

void pub_set_author_surname(Publication *p, const char *surname) {
    strncpy(p->author_surname, surname, BUFF_SIZE - 1);
    p->author_surname[BUFF_SIZE - 1] = '\0';
}

void pub_set_author_initials(Publication *p, const char *initials) {
    strncpy(p->author_initials, initials, BUFF_SIZE - 1);
    p->author_initials[BUFF_SIZE - 1] = '\0';
}

void pub_set_journal(Publication *p, const char *journal) {
    strncpy(p->journal, journal, BUFF_SIZE - 1);
    p->journal[BUFF_SIZE - 1] = '\0';
}

void pub_set_year(Publication *p, int year)             { p->year = year; }
void pub_set_volume(Publication *p, int volume)         { p->volume = volume; }
void pub_set_in_rinc(Publication *p, int in_rinc)       { p->in_rinc = in_rinc; }
void pub_set_pages(Publication *p, int pages)           { p->pages = pages; }
void pub_set_citations(Publication *p, int citations)   { p->citations = citations; }



void pub_copy(Publication *dst, const Publication *src)
{
    *dst = *src;
}