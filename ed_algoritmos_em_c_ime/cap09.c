#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void IntercalaR (int u[], int m, int v[], int n, int w[]) {
   if (m == 0) {
      for (int i = 0; i < n; i++) w[i] = v[i];
      return;
   }
   if (n == 0) {
      for (int i = 0; i < m; i++) w[i] = u[i];
      return;
   }
   if (u[0] <= v[0]) {
      w[0] = u[0];
      IntercalaR (u + 1, m - 1, v, n, w + 1);
   } else {
      w[0] = v[0];
      IntercalaR (u, m, v + 1, n - 1, w + 1);
   }
}

void IntercalaDecrescente (int p, int q, int r, int v[]) {
   int i, j, k, *w;
   w = malloc ((r - p) * sizeof (int));
   i = p; j = q; k = 0;
   while (i < q && j < r) {
      if (v[i] >= v[j]) w[k++] = v[i++];
      else w[k++] = v[j++];
   }
   while (i < q) w[k++] = v[i++];
   while (j < r) w[k++] = v[j++];
   for (i = p; i < r; i++) v[i] = w[i - p];
   free (w);
}

void MergesortDecrescente (int p, int r, int v[]) {
   if (p < r - 1) {
      int q = (p + r) / 2;
      MergesortDecrescente (p, q, v);
      MergesortDecrescente (q, r, v);
      IntercalaDecrescente (p, q, r, v);
   }
}

struct cel {
   int conteudo;
   struct cel *seg;
};
typedef struct cel celula;

celula *IntercalaListas (celula *a, celula *b) {
   celula cabeca, *fim = &cabeca;
   while (a != NULL && b != NULL) {
      if (a->conteudo <= b->conteudo) {
         fim->seg = a;
         a = a->seg;
      } else {
         fim->seg = b;
         b = b->seg;
      }
      fim = fim->seg;
   }
   fim->seg = (a != NULL) ? a : b;
   return cabeca.seg;
}

celula *MergesortListaR (celula *lst) {
   if (lst == NULL || lst->seg == NULL) return lst;
   celula *lento = lst, *rapido = lst->seg;
   while (rapido != NULL && rapido->seg != NULL) {
      lento = lento->seg;
      rapido = rapido->seg->seg;
   }
   celula *b = lento->seg;
   lento->seg = NULL;
   return IntercalaListas (MergesortListaR (lst), MergesortListaR (b));
}

celula *Corta (celula *lst, int k) {
   for (int i = 1; i < k && lst != NULL; i++)
      lst = lst->seg;
   if (lst == NULL) return NULL;
   celula *resto = lst->seg;
   lst->seg = NULL;
   return resto;
}

celula *MergesortListaI (celula *lst) {
   int n = 0;
   for (celula *p = lst; p != NULL; p = p->seg) n++;
   for (int tam = 1; tam < n; tam *= 2) {
      celula cabeca, *fim = &cabeca, *resto = lst;
      while (resto != NULL) {
         celula *a = resto;
         celula *b = Corta (a, tam);
         resto = Corta (b, tam);
         fim->seg = IntercalaListas (a, b);
         while (fim->seg != NULL) fim = fim->seg;
      }
      lst = cabeca.seg;
   }
   return lst;
}

celula *VetorParaLista (int v[], int n) {
   celula *lst = NULL;
   for (int i = n - 1; i >= 0; i--) {
      celula *nova = malloc (sizeof (celula));
      nova->conteudo = v[i];
      nova->seg = lst;
      lst = nova;
   }
   return lst;
}

void ImprimaLista (celula *lst) {
   for (; lst != NULL; lst = lst->seg) printf (" %d", lst->conteudo);
   printf ("\n");
}

void Libera (celula *lst) {
   while (lst != NULL) {
      celula *p = lst;
      lst = lst->seg;
      free (p);
   }
}

int main (void) {
   int u[] = {1, 4, 7, 10}, v[] = {2, 3, 8, 12, 15}, w[9];
   IntercalaR (u, 4, v, 5, w);
   printf ("9.1.7  intercalacao recursiva:");
   for (int i = 0; i < 9; i++) printf (" %d", w[i]);
   printf ("\n");

   int a[] = {33, 55, 33, 44, 33, 22, 11, 99, 22, 55, 77};
   int n = 11, b[11];
   memcpy (b, a, sizeof a);
   MergesortDecrescente (0, n, b);
   printf ("9.3.5  mergesort decrescente:");
   for (int i = 0; i < n; i++) printf (" %d", b[i]);
   printf ("\n");

   celula *lst = MergesortListaR (VetorParaLista (a, n));
   printf ("9.4.3  mergesort em lista, recursivo:");
   ImprimaLista (lst);
   Libera (lst);
   lst = MergesortListaI (VetorParaLista (a, n));
   printf ("       mergesort em lista, iterativo:");
   ImprimaLista (lst);
   Libera (lst);
   return 0;
}
