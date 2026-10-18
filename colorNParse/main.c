#include "libcolor/include/color.h"

#include <regex.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
int main(int argc, char **argv) {

  if (argc < 2) {

    cfprintf(stderr, MAGENTA, NORMAL, BOLD, "%s \n",
             "less args passed <USAGE> color <arg(file.txt)>");
  }

  regex_t regex;
  int ret;

  const char *articles = "\\b(a|the|an)\\b";
  ret = regcomp(&regex, articles, REG_EXTENDED | REG_ICASE);
  if (ret) {
    cfprintf(stderr, MAGENTA, NORMAL, BOLD, "%s", "could not compile regex");
    return 1;
  }

  FILE *filecontent;

  filecontent = fopen(argv[1], "r");

  if (filecontent == NULL) {
    perror("some error occured");
    exit(1);
  }
  char ch;

  while ((ch = fgetc(filecontent)) != EOF) {
    cfprintf(stdout, RED, NORMAL, NOBOLD, "%c", ch);
  }

  fclose(filecontent);

  return 0;
}
