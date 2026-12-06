#include <stdio.h>

static int separa (int v[], int p, int r) {
   int c = v[r];
   int t, j = p;
   for (int k = p; k < r; ++k)
      if (v[k] <= c) {
         t = v[j], v[j] = v[k], v[k] = t;
         ++j;
      }
   t = v[j], v[j] = v[r], v[r] = t;
   return j;
}

void quicksort (int v[], int p, int r) {
   if (p < r) {
      int j = separa (v, p, r);
      quicksort (v, p, j-1);
      quicksort (v, j+1, r);
   }
}

int main (void) {
   int v[] = {33, 55, 33, 44, 33, 22, 11, 99, 22, 55, 77};
   int n = sizeof v / sizeof v[0];
   quicksort (v, 0, n-1);
   for (int i = 0; i < n; ++i)  printf ("%d ", v[i]);
   printf ("\n");
   return 0;
}