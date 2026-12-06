#include <stdio.h>
#include <string.h>

#define MAX 10

void mochila (const char *nomes[], int peso[], int valor[], int n, int cap) {
   int tab[MAX + 1][MAX + 1] = {{0}};
   for (int i = 1; i <= n; i++)
      for (int c = 1; c <= cap; c++) {
         tab[i][c] = tab[i - 1][c];
         if (peso[i - 1] <= c && valor[i - 1] + tab[i - 1][c - peso[i - 1]] > tab[i][c])
            tab[i][c] = valor[i - 1] + tab[i - 1][c - peso[i - 1]];
      }

   printf ("   %-10s", "");
   for (int c = 1; c <= cap; c++) printf ("%6d", c);
   printf ("\n");
   for (int i = 1; i <= n; i++) {
      printf ("   %-10s", nomes[i - 1]);
      for (int c = 1; c <= cap; c++) printf ("%6d", tab[i][c]);
      printf ("\n");
   }

   printf ("   Levar:");
   for (int i = n, c = cap; i > 0; i--)
      if (tab[i][c] != tab[i - 1][c]) {
         printf (" %s", nomes[i - 1]);
         c -= peso[i - 1];
      }
   printf (" -> valor %d\n\n", tab[n][cap]);
}

void maior_substring_comum (const char *a, const char *b) {
   int la = strlen (a), lb = strlen (b);
   int tab[MAX + 1][MAX + 1] = {{0}}, maior = 0, fim = 0;
   for (int i = 1; i <= la; i++)
      for (int j = 1; j <= lb; j++)
         if (a[i - 1] == b[j - 1]) {
            tab[i][j] = tab[i - 1][j - 1] + 1;
            if (tab[i][j] > maior) { maior = tab[i][j]; fim = i; }
         }

   printf ("   %3s", "");
   for (int j = 0; j < lb; j++) printf ("%3c", b[j]);
   printf ("\n");
   for (int i = 1; i <= la; i++) {
      printf ("   %3c", a[i - 1]);
      for (int j = 1; j <= lb; j++) printf ("%3d", tab[i][j]);
      printf ("\n");
   }
   printf ("   Maior substring comum: \"%.*s\" (tamanho %d)\n", maior, a + fim - maior, maior);
}

int main (void) {
   const char *itens1[] = {"guitarra", "radio", "notebook", "iphone", "mp3"};
   int peso1[] = {1, 4, 3, 1, 1};
   int valor1[] = {1500, 3000, 2000, 2000, 1000};
   printf ("9.1) Mochila de 4 kg com o MP3 (1 kg, $1000) adicionado:\n");
   mochila (itens1, peso1, valor1, 5, 4);

   const char *itens2[] = {"agua", "livro", "comida", "casaco", "camera"};
   int peso2[] = {3, 1, 2, 2, 1};
   int valor2[] = {10, 3, 9, 5, 6};
   printf ("9.2) Acampamento, mochila de 6 kg:\n");
   mochila (itens2, peso2, valor2, 5, 6);

   printf ("9.3) Grade da maior substring comum entre \"blue\" e \"clues\":\n");
   maior_substring_comum ("blue", "clues");
   return 0;
}
