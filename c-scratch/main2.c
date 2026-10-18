#include <stdio.h>

int main() {
  int rows = 5;
  // Outer loop controls the number of rows
  for (int i = 1; i <= rows; i++) {
    // Inner loop prints stars equal to the current row number
    for (int j = 1; j <= i; j++) {
      printf("*");
    }
    printf("\n");
  }
  return 0;
}
