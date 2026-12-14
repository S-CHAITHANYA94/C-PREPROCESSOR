
#include <stdio.h>
#include <string.h>
#include "header.h"

void include_files(FILE *fp, FILE *df)
{
    char line[1000];
    char filename[200];
    char path[300];
    FILE *hf;
    int i, j, ch;

    while(fgets(line, sizeof(line), fp) != NULL)
    {
        i = 0;

        while(line[i] == ' ' || line[i] == '\t')
            i++;

        if(strncmp(&line[i], "#include", 8) == 0)
        {
            i = i + 8;

            while(line[i] == ' ' || line[i] == '\t')
                i++;

            if(line[i] == '"' || line[i] == '<')
            {
                i++;
                j = 0;

                while(line[i] != '"' && line[i] != '>' &&
                      line[i] != '\0' && j < 198)
                    filename[j++] = line[i++];

                filename[j] = '\0';

                hf = fopen(filename, "r");

                if(hf == NULL)
                {
                    strcpy(path, "/usr/include/");
                    strcat(path, filename);
                    hf = fopen(path, "r");
                }

                if(hf == NULL)
                {
                    strcpy(path, "/usr/include/x86_64-linux-gnu/");
                    strcat(path, filename);
                    hf = fopen(path, "r");
                }

                if(hf != NULL)
                {
                    while((ch = fgetc(hf)) != EOF)
                        fputc(ch, df);

                    fclose(hf);
                    fputc('\n', df);
                }
                else
                {
                    printf("Header file not found: %s\n", filename);
                    fputs(line, df);
                }
            }
            else
                fputs(line, df);
        }
        else
            fputs(line, df);
    }
}
