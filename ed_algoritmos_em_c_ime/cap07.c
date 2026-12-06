#include <stdio.h>
#include <string.h>

int BuscaSequencialR (int x, int n, int v[]) {
   if (n == 0 || v[n-1] < x) return n;
   return BuscaSequencialR (x, n - 1, v);
}

int BuscaBinariaMenorIgual (int x, int n, int v[]) {
   int e = -1, d = n;
   while (e < d - 1) {
      int m = (e + d) / 2;
      if (v[m] <= x) e = m;
      else d = m;
   }
   return d;
}

int BuscaBinariaDecrescente (int x, int n, int v[]) {
   int e = -1, d = n;
   while (e < d - 1) {
      int m = (e + d) / 2;
      if (v[m] > x) e = m;
      else d = m;
   }
   return d;
}

int BuscaSimplesI (int x, int n, int v[]) {
   int e = 0, d = n - 1;
   while (e <= d) {
      int m = (e + d) / 2;
      if (v[m] == x) return m;
      if (v[m] < x) e = m + 1;
      else d = m - 1;
   }
   return -1;
}

int BuscaSimplesR (int x, int e, int d, int v[]) {
   if (e > d) return -1;
   int m = (e + d) / 2;
   if (v[m] == x) return m;
   if (v[m] < x) return BuscaSimplesR (x, m + 1, d, v);
   return BuscaSimplesR (x, e, m - 1, v);
}

int BuscaString (char *x, int n, char *v[]) {
   int e = 0, d = n - 1;
   while (e <= d) {
      int m = (e + d) / 2;
      int c = strcmp (v[m], x);
      if (c == 0) return m;
      if (c < 0) e = m + 1;
      else d = m - 1;
   }
   return -1;
}

int comparacoes;

int ProcuraVii (int n, int v[]) {
   int e = 0, d = n - 1;
   comparacoes = 0;
   while (e <= d) {
      int m = (e + d) / 2;
      comparacoes++;
      if (v[m] == m) return m;
      if (v[m] < m) e = m + 1;
      else d = m - 1;
   }
   return -1;
}

int main (void) {
   int v[] = {10, 20, 20, 30, 40, 50};
   int n = 6;
   int dec[] = {50, 40, 30, 30, 20, 10};
   char *nomes[] = {"ana", "bia", "carlos", "leo", "maria", "zeca"};
   int u[] = {-5, -1, 2, 3, 8, 11, 20};

   printf ("7.2.4  sequencial recursiva, x=25: j = %d\n", BuscaSequencialR (25, n, v));
   printf ("7.8.1  v[j-1] <= x < v[j], x=20: j = %d (j vai de 0 a n)\n",
           BuscaBinariaMenorIgual (20, n, v));
   printf ("7.8.2  vetor decrescente, x=30: j = %d\n", BuscaBinariaDecrescente (30, n, dec));
   printf ("7.8.3  busca 40: iterativa %d, recursiva %d; busca 35: %d\n",
           BuscaSimplesI (40, n, v), BuscaSimplesR (40, 0, n - 1, v), BuscaSimplesI (35, n, v));
   printf ("7.8.4  'leo' no vetor de strings: %d; 'joao': %d\n",
           BuscaString ("leo", 6, nomes), BuscaString ("joao", 6, nomes));
   int i = ProcuraVii (7, u);
   printf ("7.8.6  v[i] = i em i = %d (%d comparacoes de v[m] com m)\n", i, comparacoes);
   return 0;
}
