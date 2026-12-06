#include <stdio.h>

void shellsort (int n, int v[]) {
   int h = 1;
   while (h < n/3)  h = 3*h + 1;
   while (h >= 1) {
      for (int j = h; j < n; ++j) {
         int x = v[j];
         int i;
         for (i = j-h; i >= 0 && v[i] > x; i -= h)
            v[i+h] = v[i];
         v[i+h] = x;
      }
      h = h / 3;
   }
}

int main (void) {
   int v[] = {33, 55, 33, 44, 33, 22, 11, 99, 22, 55, 77};
   int n = sizeof v / sizeof v[0];
   shellsort (n, v);
   for (int i = 0; i < n; ++i)  printf ("%d ", v[i]);
   printf ("\n");
   return 0;
}