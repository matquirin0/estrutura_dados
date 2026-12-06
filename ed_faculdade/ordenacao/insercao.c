#include <stdio.h>

void insercao (int n, int v[]) {
   for (int j = 1; j < n; ++j) {
      int x = v[j];
      int i;
      for (i = j-1; i >= 0 && v[i] > x; --i)
         v[i+1] = v[i];
      v[i+1] = x;
   }
}

int main (void) {
   int v[] = {33, 55, 33, 44, 33, 22, 11, 99, 22, 55, 77};
   int n = sizeof v / sizeof v[0];
   insercao (n, v);
   for (int i = 0; i < n; ++i)  printf ("%d ", v[i]);
   printf ("\n");
   return 0;
}