#include"header.h"
void main(int argc,char ** argv)
{
if(argc!=2)
{
printf("USAGE : ./a.out file_name.c");
return;
}
FILE *sf,*df1,*df2,*df3;
sf=fopen(argv[1],"r");


df1=fopen("temp1.txt","w");
remove_comments(sf,df1);
fclose(df1);

df1=fopen("temp1.txt","r");
df2=fopen("temp2.txt","w");
header_include(df1,df2);
fclose(df2);

df2=fopen("temp2.txt","r");
df3=fopen("abc.i","w");
macro_replacement(df2,df3);

fclose(df2);
fclose(df3);

remove("temp1.txt");
remove("temp2.txt");
}
