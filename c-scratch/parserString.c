#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
int main(int argc, char **argv) {

  if (argc < 2)
    fprintf(stderr, "less args my guy ");
  exit(1);

  // long long sizeOFfile = ;

  // char string[6] = "hello";
  // w  int size = sizeof(string) / sizeof(string[0]);

  struct stat st;
  long long sizeOfFile = -1;

  // 2. Fix stat usage: Pass the filename (argv[1]), NOT the FILE pointer.
  if (stat(argv[1], &st) == 0) {
    sizeOfFile = (long long)st.st_size;
    printf("File size: %lld bytes\n", sizeOfFile);
  } else {
    printf("Failed to get file size.\n");
    return 1;
  }

  for (int i = 0; i < sizeOfFile; ++i) {
    printf("%c \n", **argv);
  }

  return 0;
}
