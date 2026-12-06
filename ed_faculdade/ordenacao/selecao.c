#include <stdio.h>

void selecao (int n, int v[]) {
   for (int i = 0; i < n-1; ++i) {
      int min = i;
      for (int j = i+1; j < n; ++j)
         if (v[j] < v[min])  min = j;
      int x = v[i]; v[i] = v[min]; v[min] = x;
   }
}

int main (void) {
   int v[] = {33, 55, 33, 44, 33, 22, 11, 99, 22, 55, 77};
   int n = sizeof v / sizeof v[0];
   selecao (n, v);
   for (int i = 0; i < n; ++i)  printf ("%d ", v[i]);
   printf ("\n");
   return 0;
}