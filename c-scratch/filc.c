#include <stdio.h>
#include <stdlib.h>

int main() {
  int arr[] = {1};
  int sizeOFArr = sizeof(arr);
  // int lenOfArr = sizeof(arr) / sizeof(arr[0]);
  //   for (int i = 0; i < lenOfArr; ++i) {
  //  printf("%d \n", arr[i]);
  // }

  int *p = (int *)malloc(sizeOFArr);
  free(p);
  // int *ppv = (p + 20);
  int *pp = p;
  printf("%d", *pp);
  return 0;
}
