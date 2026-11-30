#include<stdio.h>
#include<string.h>
#include<stdlib.h>

void header_include(FILE *sf,FILE *df)
{
    char s[500],file[100],get[1000];
    char included[100][100];
    int i=0,k=0,count=0,j,flag;

    while(fgets(s,500,sf)!=NULL)
    {
        if(strncmp(s,"#include",8)==0)
        {
            i=8;
            k=0;

            while(s[i]==' ' || s[i]=='\t')
                i++;

            if(s[i]=='<')
            {
                strcpy(file,"/usr/include/");
                k=strlen(file);
                i++;
            }
            else if(s[i]=='"')
            {
                file[0]='\0';
                i++;
            }
            else
            {
                fputs(s,df);
                continue;
            }

            while(s[i]!='>' && s[i]!='"' && s[i]!='\0')
                file[k++]=s[i++];

            file[k]='\0';

            /* Check duplicate header */

            flag=0;

            for(j=0;j<count;j++)
            {
                if(strcmp(included[j],file)==0)
                {
                    flag=1;
                    break;
                }
            }

            if(flag)
                continue;

            strcpy(included[count++],file);

            FILE *f=fopen(file,"r");

            if(f==NULL)
            {
                printf("Header file is not present: %s\n",file);
                continue;
            }

            while(fgets(get,1000,f)!=NULL)
                fputs(get,df);

            fclose(f);
        }
        else
            fputs(s,df);
    }
}
