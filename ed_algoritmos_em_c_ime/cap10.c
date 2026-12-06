#include <stdio.h>
#include <string.h>

int EhMaxHeap (int m, int v[]) {
   for (int f = 2; f <= m; f++)
      if (v[f / 2] < v[f]) return 0;
   return 1;
}

void InsereEmHeap (int m, int v[]) {
   int f = m + 1;
   while (f > 1 && v[f / 2] < v[f]) {
      int t = v[f / 2]; v[f / 2] = v[f]; v[f] = t;
      f = f / 2;
   }
}

void SobeR (int f, int v[]) {
   if (f > 1 && v[f / 2] < v[f]) {
      int t = v[f / 2]; v[f / 2] = v[f]; v[f] = t;
      SobeR (f / 2, v);
   }
}

void InsereEmHeapR (int m, int v[]) {
   SobeR (m + 1, v);
}

void ConstroiMaxHeap (int n, int v[]) {
   for (int m = 1; m < n; m++)
      InsereEmHeap (m, v);
}

void DesceR (int i, int m, int v[]) {
   int f = 2 * i;
   if (f > m) return;
   if (f < m && v[f] < v[f + 1]) f++;
   if (v[i] >= v[f]) return;
   int t = v[i]; v[i] = v[f]; v[f] = t;
   DesceR (f, m, v);
}

void SacodeHeapR (int m, int v[]) {
   DesceR (1, m, v);
}

void InsereEmMinHeap (int m, int v[]) {
   int f = m + 1;
   while (f > 1 && v[f / 2] > v[f]) {
      int t = v[f / 2]; v[f / 2] = v[f]; v[f] = t;
      f = f / 2;
   }
}

void SacodeMinHeap (int m, int v[]) {
   int t, f = 2;
   while (f <= m) {
      if (f < m && v[f] > v[f + 1]) ++f;
      if (v[f / 2] <= v[f]) break;
      t = v[f / 2]; v[f / 2] = v[f]; v[f] = t;
      f *= 2;
   }
}

void HeapsortDecrescente (int n, int v[]) {
   int m;
   for (m = 1; m < n; m++)
      InsereEmMinHeap (m, v);
   for (m = n; m > 1; m--) {
      int t = v[1]; v[1] = v[m]; v[m] = t;
      SacodeMinHeap (m - 1, v);
   }
}

void Imprima (int n, int v[]) {
   for (int i = 1; i <= n; i++) printf (" %d", v[i]);
   printf ("\n");
}

int main (void) {
   int livro[] = {0, 161, 41, 101, 141, 71, 91, 31, 21, 81, 17, 16};
   printf ("10.1.3 o vetor do Exercicio 10.1.2 e max-heap? %s\n",
           EhMaxHeap (11, livro) ? "sim" : "nao");

   int h[] = {0, 50, 30, 40, 10, 20, 0};
   h[6] = 45;
   InsereEmHeapR (5, h);
   printf ("10.2.2 insere 45 (recursivo):");
   Imprima (6, h);
   printf ("       ainda e max-heap? %s\n", EhMaxHeap (6, h) ? "sim" : "nao");

   int a[] = {0, 33, 55, 33, 44, 33, 22, 11, 99, 22, 55, 77};
   int n = 11, v[12];
   memcpy (v, a, sizeof a);
   ConstroiMaxHeap (n, v);
   printf ("10.2.3 vetor transformado em max-heap:");
   Imprima (n, v);
   printf ("       e max-heap? %s\n", EhMaxHeap (n, v) ? "sim" : "nao");

   int t = v[1]; v[1] = v[n]; v[n] = t;
   SacodeHeapR (n - 1, v);
   printf ("10.3.4 depois de tirar a raiz e sacudir (recursivo), v[1..10] e max-heap? %s\n",
           EhMaxHeap (n - 1, v) ? "sim" : "nao");

   memcpy (v, a, sizeof a);
   HeapsortDecrescente (n, v);
   printf ("10.5.1 heapsort decrescente:");
   Imprima (n, v);
   return 0;
}
