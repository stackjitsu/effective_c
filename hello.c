#include <stdio.h>
#include <stdlib.h>


void print_foo();
void print_fooo();
void print_bizz();

int main() {

  if (puts("Hello, world") == 1) {

    return EXIT_FAILURE;
  }
 print_foo();
 print_fooo();
 print_bizz();

  return EXIT_SUCCESS;
}


void print_foo(){ printf("foooo! \n");}
void print_fooo(){ printf("bazzzz \n");}
void print_bizz() { printf("bizzzz \n");}
