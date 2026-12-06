#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

int Separa (int p, int r, int v[]) {
   int c, j, k, t;
   c = v[r]; j = p;
   for (k = p; k < r; k++)
      if (v[k] <= c) {
         t = v[j], v[j] = v[k], v[k] = t;
         j++;
      }
   v[r] = v[j], v[j] = c;
   return j;
}

int SeparaR (int p, int r, int v[]) {
   if (p == r) return p;
   if (v[p] <= v[r]) return SeparaR (p + 1, r, v);
   int t = v[p];
   v[p] = v[r - 1];
   v[r - 1] = v[r];
   v[r] = t;
   return SeparaR (p, r - 1, v);
}

void QuicksortI (int p, int r, int v[]) {
   int *pilha = malloc (2 * (r - p + 2) * sizeof (int));
   int t = 0;
   pilha[t++] = p;
   pilha[t++] = r;
   while (t > 0) {
      r = pilha[--t];
      p = pilha[--t];
      if (p < r) {
         int j = Separa (p, r, v);
         pilha[t++] = p;
         pilha[t++] = j - 1;
         pilha[t++] = j + 1;
         pilha[t++] = r;
      }
   }
   free (pilha);
}

struct cel {
   int conteudo;
   struct cel *seg;
};
typedef struct cel celula;

celula *QuicksortLista (celula *lst) {
   if (lst == NULL || lst->seg == NULL) return lst;
   celula *pivo = lst, *menores = NULL, *maiores = NULL, *p = lst->seg;
   while (p != NULL) {
      celula *prox = p->seg;
      if (p->conteudo <= pivo->conteudo) {
         p->seg = menores;
         menores = p;
      } else {
         p->seg = maiores;
         maiores = p;
      }
      p = prox;
   }
   menores = QuicksortLista (menores);
   maiores = QuicksortLista (maiores);
   pivo->seg = maiores;
   if (menores == NULL) return pivo;
   for (p = menores; p->seg != NULL; p = p->seg) ;
   p->seg = pivo;
   return menores;
}

int InteiroAleatorio (int a, int b) {
   double r, x, R = RAND_MAX;
   int i;
   r = rand ();
   x = r / (R + 1);
   i = x * (b - a + 1);
   return a + i;
}

int SeparaAleatorizado (int p, int r, int v[]) {
   int i, t;
   i = InteiroAleatorio (p, r);
   t = v[r], v[r] = v[i], v[i] = t;
   return Separa (p, r, v);
}

void QuicksortAleatorizado (int p, int r, int v[]) {
   if (p < r) {
      int j = SeparaAleatorizado (p, r, v);
      QuicksortAleatorizado (p, j - 1, v);
      QuicksortAleatorizado (j + 1, r, v);
   }
}

void Imprima (int n, int v[]) {
   for (int i = 0; i < n; i++) printf (" %d", v[i]);
   printf ("\n");
}

int main (void) {
   int a[] = {33, 55, 33, 44, 33, 22, 11, 99, 22, 55, 77};
   int n = 11, v[11];
   srand ((unsigned) time (NULL));

   memcpy (v, a, sizeof a);
   int j = SeparaR (0, n - 1, v);
   printf ("11.2.8 separacao recursiva (pivo 77): j = %d ->", j);
   Imprima (n, v);

   memcpy (v, a, sizeof a);
   QuicksortI (0, n - 1, v);
   printf ("11.3.11 quicksort iterativo:   ");
   Imprima (n, v);

   celula *lst = NULL;
   for (int i = n - 1; i >= 0; i--) {
      celula *nova = malloc (sizeof (celula));
      nova->conteudo = a[i];
      nova->seg = lst;
      lst = nova;
   }
   lst = QuicksortLista (lst);
   printf ("11.4.3 quicksort em lista:     ");
   while (lst != NULL) {
      celula *p = lst;
      printf (" %d", p->conteudo);
      lst = lst->seg;
      free (p);
   }
   printf ("\n");

   memcpy (v, a, sizeof a);
   QuicksortAleatorizado (0, n - 1, v);
   printf ("11.5.3 quicksort aleatorizado: ");
   Imprima (n, v);
   return 0;
}
