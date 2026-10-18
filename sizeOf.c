#include<stdio.h>
#include<limits.h>
int main(){ 


    int i; 

    size_t i_size = sizeof i;
    size_t int_size = sizeof(int); 
    int noBits= CHAR_BIT * sizeof(i);

    printf("%d \n", i_size);
    printf("%d", int_size);
    
    printf("%d", noBits);
    return 0;}
