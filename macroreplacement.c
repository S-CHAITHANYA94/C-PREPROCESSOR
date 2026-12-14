
#include<stdio.h>
#include<string.h>
#include "header.h"

char name[50][100];
char value[50][200];
int count=0;

void store_macro(char line[])
{
    int i=0,j=0;

    while(line[i]==' ' || line[i]=='\t')
        i++;

    i=i+7;

    while(line[i]==' ' || line[i]=='\t')
        i++;

    while(line[i]!=' ' && line[i]!='\t' &&
          line[i]!='\n' && line[i]!='\0')
        name[count][j++]=line[i++];

    name[count][j]='\0';

    while(line[i]==' ' || line[i]=='\t')
        i++;

    j=0;

    while(line[i]!='\n' && line[i]!='\0')
        value[count][j++]=line[i++];

    value[count][j]='\0';

    count++;
}

void replace_line(char line[],FILE *df)
{
    int i=0,j,k,a,b,found;
    char word[100];
    char argument[100];
    char parameter[50];
    char tempname[100];

    while(line[i]!='\0')
    {
        if((line[i]>='A' && line[i]<='Z') ||
           (line[i]>='a' && line[i]<='z') ||
           line[i]=='_')
        {
            j=0;

            while((line[i]>='A' && line[i]<='Z') ||
                  (line[i]>='a' && line[i]<='z') ||
                  (line[i]>='0' && line[i]<='9') ||
                  line[i]=='_')
                word[j++]=line[i++];

            word[j]='\0';
            found=0;

            for(k=0;k<count;k++)
            {
                j=0;

                while(name[k][j]!='(' && name[k][j]!='\0')
                {
                    tempname[j]=name[k][j];
                    j++;
                }

                tempname[j]='\0';

                if(strcmp(word,tempname)==0)
                {
                    if(name[k][j]=='\0')
                    {
                        fprintf(df,"%s",value[k]);
                        found=1;
                        break;
                    }

                    else if(line[i]=='(')
                    {
                        a=j+1;
                        b=0;

                        while(name[k][a]!=')' && name[k][a]!='\0')
                            parameter[b++]=name[k][a++];

                        parameter[b]='\0';

                        i++;
                        j=0;

                        while(line[i]!=')' && line[i]!='\0')
                            argument[j++]=line[i++];

                        argument[j]='\0';

                        if(line[i]==')')
                            i++;

                        a=0;

                        while(value[k][a]!='\0')
                        {
                            if((value[k][a]>='A' && value[k][a]<='Z') ||
                               (value[k][a]>='a' && value[k][a]<='z') ||
                               value[k][a]=='_')
                            {
                                b=0;

                                while((value[k][a]>='A' && value[k][a]<='Z') ||
                                      (value[k][a]>='a' && value[k][a]<='z') ||
                                      (value[k][a]>='0' && value[k][a]<='9') ||
                                      value[k][a]=='_')
                                    tempname[b++]=value[k][a++];

                                tempname[b]='\0';

                                if(strcmp(tempname,parameter)==0)
                                    fprintf(df,"%s",argument);
                                else
                                    fprintf(df,"%s",tempname);
                            }
                            else
                                fputc(value[k][a++],df);
                        }

                        found=1;
                        break;
                    }
                }
            }

            if(found==0)
                fprintf(df,"%s",word);
        }
        else
            fputc(line[i++],df);
    }
}

void replace_macros(FILE *fp,FILE *df)
{
    char line[1000];
    int i;

    count=0;

    while(fgets(line,sizeof(line),fp)!=NULL)
    {
        i=0;

        while(line[i]==' ' || line[i]=='\t')
            i++;

        if(strncmp(&line[i],"#define",7)==0)
            store_macro(line);
        else
            replace_line(line,df);
    }
}
