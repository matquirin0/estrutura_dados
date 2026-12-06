#include <stdio.h>
#include <stdlib.h>

void SubconjuntosR (int s[], int k, int i, int n) {
   if (i > n) {
      printf ("{");
      for (int j = 0; j < k; j++) printf (" %d", s[j]);
      printf (" } ");
      return;
   }
   SubconjuntosR (s, k, i + 1, n);
   s[k] = i;
   SubconjuntosR (s, k + 1, i + 1, n);
}

void Subconjuntos (int n) {
   int *s = malloc ((n + 1) * sizeof (int));
   SubconjuntosR (s, 0, 1, n);
   printf ("\n");
   free (s);
}

void PermutacoesR (int p[], int usado[], int k, int n) {
   if (k == n) {
      printf ("(");
      for (int i = 0; i < n; i++) printf ("%d%s", p[i], i < n - 1 ? ", " : "");
      printf (") ");
      return;
   }
   for (int x = 1; x <= n; x++)
      if (!usado[x]) {
         usado[x] = 1;
         p[k] = x;
         PermutacoesR (p, usado, k + 1, n);
         usado[x] = 0;
      }
}

void Permutacoes (int n) {
   int *p = malloc (n * sizeof (int));
   int *usado = calloc (n + 1, sizeof (int));
   PermutacoesR (p, usado, 0, n);
   printf ("\n");
   free (p);
   free (usado);
}

int col[8], solucoes;

int Pode (int lin, int c) {
   for (int i = 0; i < lin; i++)
      if (col[i] == c || abs (col[i] - c) == lin - i) return 0;
   return 1;
}

void Rainhas (int lin) {
   if (lin == 8) {
      solucoes++;
      if (solucoes == 1) {
         for (int i = 0; i < 8; i++) {
            printf ("       ");
            for (int j = 0; j < 8; j++) printf ("%c ", col[i] == j ? 'R' : '.');
            printf ("\n");
         }
      }
      return;
   }
   for (int c = 0; c < 8; c++)
      if (Pode (lin, c)) {
         col[lin] = c;
         Rainhas (lin + 1);
      }
}

int main (void) {
   printf ("12.2.3 subconjuntos de {1, 2, 3}:\n       ");
   Subconjuntos (3);
   printf ("12.4.4 permutacoes de 1, 2, 3:\n       ");
   Permutacoes (3);
   printf ("12.4.7 sim, e possivel. Uma solucao:\n");
   Rainhas (0);
   printf ("       Total de solucoes: %d\n", solucoes);
   return 0;
}
