#include <stddef.h>
#include <unistd.h>
int main() {
  write(1, "HELLO,WORLD", 12);
  return 0;
}
