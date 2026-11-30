#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<ctype.h>

#define MAX 100
#define SIZE 200
#define PARAM 10

typedef struct
{
    char name[50];
    char body[SIZE];
    char par[PARAM][50];
    int n;
} MACRO;

void macro_replacement(FILE *sf,FILE *df)
{
    MACRO *m;
    char s[SIZE],*v,*p;
    char arg[PARAM][50];
    char temp[SIZE];
    int line=0,i,j,k,x,y,z,flag;
    int quote;

    //////////////////////////////////////////////////
    /* Count macro definitions */

    while(fgets(s,SIZE,sf)!=NULL)
    {
        if(strstr(s,"#define"))
            line++;
    }

    rewind(sf);

    m=malloc(sizeof(MACRO)*line);

    //////////////////////////////////////////////////
    /* Read macro definitions */

    i=0;

    while(fgets(s,SIZE,sf)!=NULL)
    {
        if(v=strstr(s,"#define"))
        {
            v+=7;

            while(isspace(*v))
                v++;

            j=0;

            while(isalnum(*v) || *v=='_')
                m[i].name[j++]=*v++;

            m[i].name[j]='\0';

            m[i].n=0;

            /* Function-like macro */

            if(*v=='(')
            {
                v++;

                while(*v && *v!=')')
                {
                    while(isspace(*v) || *v==',')
                        v++;

                    if(*v==')')
                        break;

                    j=0;

                    while(isalnum(*v) || *v=='_')
                        m[i].par[m[i].n][j++]=*v++;

                    m[i].par[m[i].n][j]='\0';

                    m[i].n++;
                }

                if(*v==')')
                    v++;
            }

            while(isspace(*v))
                v++;

            j=0;

            while(*v && *v!='\n')
                m[i].body[j++]=*v++;

            m[i].body[j]='\0';

            i++;
        }
    }

    //////////////////////////////////////////////////
    /* Macro replacement */

    rewind(sf);

    while(fgets(s,SIZE,sf)!=NULL)
    {
        if(strstr(s,"#define"))
            continue;

        v=s;

        while(*v)
        {
            /* Ignore double and single quotes */

            if(*v=='"' || *v=='\'')
            {
                quote=*v;

                fputc(*v++,df);

                while(*v)
                {
                    if(*v=='\\' && v[1])
                    {
                        fputc(*v++,df);
                        fputc(*v++,df);
                        continue;
                    }

                    fputc(*v,df);

                    if(*v++==quote)
                        break;
                }

                continue;
            }

            /* Check identifier */

            if(isalpha(*v) || *v=='_')
            {
                p=v;

                while(isalnum(*v) || *v=='_')
                    v++;

                strncpy(temp,p,v-p);
                temp[v-p]='\0';

                flag=0;

                for(i=0;i<line;i++)
                {
                    if(strcmp(temp,m[i].name)==0)
                    {
                        flag=1;

                        /* Function-like macro */

                        if(m[i].n>0)
                        {
                            x=0;

                            while(isspace(*v))
                                v++;

                            if(*v!='(')
                            {
                                flag=0;
                                break;
                            }

                            v++;

                            /* Read actual arguments */

                            y=0;
                            z=0;

                            while(*v && *v!=')')
                            {
                                if(*v=='(')
                                    z++;

                                if(*v==')')
                                    z--;

                                if(*v==',' && z==0)
                                {
                                    arg[x][y]='\0';
                                    x++;
                                    y=0;
                                    v++;
                                    continue;
                                }

                                if(y<SIZE-1)
                                    arg[x][y++]=*v;

                                v++;
                            }

                            arg[x][y]='\0';
                            x++;

                            if(*v==')')
                                v++;

                            if(x!=m[i].n)
                            {
                                fprintf(df,"%s(",m[i].name);
                                for(j=0;j<x;j++)
                                {
                                    if(j)
                                        fputc(',',df);

                                    fprintf(df,"%s",arg[j]);
                                }
                                fputc(')',df);
                                break;
                            }

                            /* Replace formal parameters */

                            p=m[i].body;

                            while(*p)
                            {
                                if(isalpha(*p) || *p=='_')
                                {
                                    k=0;

                                    while(isalnum(*p) || *p=='_')
                                        temp[k++]=*p++;

                                    temp[k]='\0';

                                    for(j=0;j<m[i].n;j++)
                                    {
                                        if(strcmp(temp,m[i].par[j])==0)
                                            break;
                                    }

                                    if(j<m[i].n)
                                        fprintf(df,"%s",arg[j]);
                                    else
                                        fprintf(df,"%s",temp);
                                }
                                else
                                    fputc(*p++,df);
                            }
                        }
                        else
                        {
                            /* Object-like macro */

                            fprintf(df,"%s",m[i].body);
                        }

                        break;
                    }
                }

                if(!flag)
                    fprintf(df,"%s",temp);

                continue;
            }

            fputc(*v++,df);
        }
    }

    free(m);
}
