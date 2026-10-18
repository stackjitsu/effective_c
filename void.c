#include <stdio.h>

void helloworld() { printf("hello from void"); }

int hello(void) { puts("hello from no args"); }

int main() {

  hello();
  helloworld();

  return 0;
}
