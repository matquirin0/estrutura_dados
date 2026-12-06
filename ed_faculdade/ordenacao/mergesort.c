#include <stdio.h>
#include <stdlib.h>

static void intercala (int p, int q, int r, int v[]) {
   int *w = malloc ((r-p) * sizeof (int));
   int i = p, j = q;
   int k = 0;
   while (i < q && j < r) {
      if (v[i] <= v[j])  w[k++] = v[i++];
      else               w[k++] = v[j++];
   }
   while (i < q)  w[k++] = v[i++];
   while (j < r)  w[k++] = v[j++];
   for (i = p; i < r; ++i)  v[i] = w[i-p];
   free (w);
}

void mergesort_ (int p, int r, int v[]) {
   if (p < r-1) {
      int q = (p + r) / 2;
      mergesort_ (p, q, v);
      mergesort_ (q, r, v);
      intercala (p, q, r, v);
   }
}

int main (void) {
   int v[] = {33, 55, 33, 44, 33, 22, 11, 99, 22, 55, 77};
   int n = sizeof v / sizeof v[0];
   mergesort_ (0, n, v);
   for (int i = 0; i < n; ++i)  printf ("%d ", v[i]);
   printf ("\n");
   return 0;
}