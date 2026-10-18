#include<stdio.h>

int main (){
char cba[]="cba";
char *p = cba;
printf("%c \n", ++*p);

char xyz[]="xyz";
char *q ="xyz";
printf("%c", *q++);


return 0;
}
