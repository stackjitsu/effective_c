#include <stdio.h>
#include <stdlib.h>

int main(void) {
  // so memAllocation heap for ints (4 bytes)
  int *memAlloc = (int *)malloc(100 * sizeof(int));
  // so what i did here i derefrenced the memaddr of memAlloc
  int peak = *memAlloc;

  // so what i did here move is a pointer to an int store the memaddr of
  // memAlloc then derefrence it
  int *move = *&memAlloc;
  // print statements of the above

  printf("%p \n", memAlloc);
  printf("%p \n", move);
  printf("%d \n", peak);
  free(memAlloc);

  return EXIT_SUCCESS;
}
