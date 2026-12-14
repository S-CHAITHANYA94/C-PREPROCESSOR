
#include <stdio.h>
#include <string.h>
#include "header.h"

int main(int argc, char *argv[])
{
    FILE *fp, *df;
    char output[100];
    int i;

    if(argc != 2)
    {
        printf("Usage: ./my_preprocessor inputfile.c\n");
        return 1;
    }

    strcpy(output, argv[1]);

    for(i = strlen(output) - 1; i >= 0; i--)
    {
        if(output[i] == '.')
        {
            output[i] = '\0';
            break;
        }
    }

    strcat(output, ".i");

    fp = fopen(argv[1], "r");
    df = fopen("temp1.c", "w");

    if(fp == NULL || df == NULL)
    {
        printf("File opening error\n");
        return 1;
    }

    remove_comments(fp, df);

    fclose(fp);
    fclose(df);

    fp = fopen("temp1.c", "r");
    df = fopen("temp2.c", "w");

    if(fp == NULL || df == NULL)
    {
        printf("File opening error\n");
        return 1;
    }

    include_files(fp, df);

    fclose(fp);
    fclose(df);

    fp = fopen("temp2.c", "r");
    df = fopen(output, "w");

    if(fp == NULL || df == NULL)
    {
        printf("File opening error\n");
        return 1;
    }

    replace_macros(fp, df);

    fclose(fp);
    fclose(df);

    remove("temp1.c");
    remove("temp2.c");

    printf("Preprocessing completed: %s\n", output);

    return 0;
}
