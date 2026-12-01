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
