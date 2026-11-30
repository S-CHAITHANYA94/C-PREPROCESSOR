#include<stdio.h>
void remove_comments(FILE *fp,FILE *df)
{
//      FILE *fp,*df;
//      fp=fopen("main.c","r");
//      df=fopen("result.c","w");
        char ch1,ch2,ch3;
        while((ch1=fgetc(fp))!=EOF)
        {
                if(ch1=='/')
                {
                        ch2=fgetc(fp);
                        if(ch2=='/')
                        {
                                //fgets(s,100,fp);  //uses more memory
                                while((ch1=fgetc(fp))!=EOF && ch1!='\n');
                                fputc('\n',df);
                        }
                        else if(ch2=='*')
                        {
                                while((ch1=fgetc(fp))!=EOF)
                                {
                                        if(ch1=='\n')
                                        fputc('\n',df);
                                                if(ch1=='*' && (ch3=fgetc(fp))=='/')
                                                        break;
                                }
                        }
                        else
                        {
                                fputc(ch1,df);
                                fputc(ch2,df);
                        }
                }
                else
                {
                        fputc(ch1,df);
                }
        }
}
