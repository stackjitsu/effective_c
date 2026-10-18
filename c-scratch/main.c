#include <stdio.h>
#include <stdlib.h>
int main(int argc, char **argv) {
  if (argc == 1) {
    printf("less args passed \n");
    printf("this %s program works like \n", argv[0]);
    printf("./sayHello {name}");
    printf("\n");
    printf("\n");

    exit(1);
  }

  printf("Hello, [ %s ]! this is your file requst \n", argv[1]);

  const char *path = argv[2];

  FILE *file = fopen(path, "r");
  if (!file) {
    printf("could not open file ");
    exit(1);
  }

  char buffer[256];
  while (fgets(buffer, sizeof(buffer), file) != NULL) {
    printf("%s", buffer);
  }
  fclose(file);
  return 0;
}
