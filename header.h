#ifndef _HEADER_H
#define _HEADER_H


#include<stdio.h>
#include<stdlib.h>
#include<string.h>

void remove_comments(FILE *,FILE *);
void header_include(FILE *,FILE *);
void macro_replacement(FILE *,FILE *);

typedef struct st
{
        char formal[20];
        char actual[20];
        struct st * next;
}arg;




#endif
