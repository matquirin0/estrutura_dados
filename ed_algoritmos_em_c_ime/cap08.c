#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int Crescente (int n, int v[]) {
   for (int i = 1; i < n; i++)
      if (v[i-1] > v[i]) return 0;
   return 1;
}

void InsercaoDecrescente (int n, int v[]) {
   int i, j, x;
   for (j = 1; j < n; j++) {
      x = v[j];
      for (i = j - 1; i >= 0 && v[i] < x; i--)
         v[i+1] = v[i];
      v[i+1] = x;
   }
}

void InsercaoR (int n, int v[]) {
   int i, x;
   if (n <= 1) return;
   InsercaoR (n - 1, v);
   x = v[n-1];
   for (i = n - 2; i >= 0 && v[i] > x; i--)
      v[i+1] = v[i];
   v[i+1] = x;
}

void SelecaoDecrescente (int n, int v[]) {
   int i, j, max, x;
   for (i = 0; i < n - 1; i++) {
      max = i;
      for (j = i + 1; j < n; j++)
         if (v[j] > v[max]) max = j;
      x = v[i]; v[i] = v[max]; v[max] = x;
   }
}

void SelecaoR (int n, int v[]) {
   int j, min = 0, x;
   if (n <= 1) return;
   for (j = 1; j < n; j++)
      if (v[j] < v[min]) min = j;
   x = v[0]; v[0] = v[min]; v[min] = x;
   SelecaoR (n - 1, v + 1);
}

void InsercaoStrings (int n, char *v[]) {
   int i, j;
   char *x;
   for (j = 1; j < n; j++) {
      x = v[j];
      for (i = j - 1; i >= 0 && strcmp (v[i], x) > 0; i--)
         v[i+1] = v[i];
      v[i+1] = x;
   }
}

void SelecaoStrings (int n, char *v[]) {
   int i, j, min;
   char *x;
   for (i = 0; i < n - 1; i++) {
      min = i;
      for (j = i + 1; j < n; j++)
         if (strcmp (v[j], v[min]) < 0) min = j;
      x = v[i]; v[i] = v[min]; v[min] = x;
   }
}

struct cel {
   int conteudo;
   struct cel *seg;
};
typedef struct cel celula;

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

void InsercaoListaCC (celula *lst) {
   celula *resto = lst->seg;
   lst->seg = NULL;
   while (resto != NULL) {
      celula *x = resto, *p = lst;
      resto = resto->seg;
      while (p->seg != NULL && p->seg->conteudo <= x->conteudo)
         p = p->seg;
      x->seg = p->seg;
      p->seg = x;
   }
}

celula *InsercaoListaSC (celula *lst) {
   celula cabeca;
   cabeca.seg = lst;
   InsercaoListaCC (&cabeca);
   return cabeca.seg;
}

void SelecaoListaCC (celula *lst) {
   celula *fim = lst;
   while (fim->seg != NULL) {
      celula *antmin = fim;
      for (celula *p = fim->seg; p->seg != NULL; p = p->seg)
         if (p->seg->conteudo < antmin->seg->conteudo) antmin = p;
      celula *min = antmin->seg;
      antmin->seg = min->seg;
      min->seg = fim->seg;
      fim->seg = min;
      fim = min;
   }
}

celula *SelecaoListaSC (celula *lst) {
   celula cabeca;
   cabeca.seg = lst;
   SelecaoListaCC (&cabeca);
   return cabeca.seg;
}

void Imprima (int n, int v[]) {
   for (int i = 0; i < n; i++) printf (" %d", v[i]);
   printf ("\n");
}

int main (void) {
   int a[] = {33, 55, 33, 44, 33, 22, 11, 99, 22, 55, 77};
   int n = 11, v[11];

   printf ("8.1.1  vetor crescente? %s\n", Crescente (n, a) ? "sim" : "nao");

   memcpy (v, a, sizeof a); InsercaoDecrescente (n, v);
   printf ("8.2.8  insercao decrescente:"); Imprima (n, v);
   memcpy (v, a, sizeof a); InsercaoR (n, v);
   printf ("8.2.9  insercao recursiva:  "); Imprima (n, v);
   memcpy (v, a, sizeof a); SelecaoDecrescente (n, v);
   printf ("8.3.3  selecao decrescente: "); Imprima (n, v);
   memcpy (v, a, sizeof a); SelecaoR (n, v);
   printf ("8.3.4  selecao recursiva:   "); Imprima (n, v);

   char *s1[] = {"maria", "ana", "zeca", "leo", "bia"};
   char *s2[] = {"maria", "ana", "zeca", "leo", "bia"};
   InsercaoStrings (5, s1);
   SelecaoStrings (5, s2);
   printf ("8.4.1  strings (insercao):");
   for (int i = 0; i < 5; i++) printf (" %s", s1[i]);
   printf ("\n       strings (selecao): ");
   for (int i = 0; i < 5; i++) printf (" %s", s2[i]);
   printf ("\n");

   celula cab;
   cab.seg = VetorParaLista (a, n);
   InsercaoListaCC (&cab);
   printf ("8.4.4  lista, insercao com cabeca:"); ImprimaLista (cab.seg);
   Libera (cab.seg);
   celula *lst = InsercaoListaSC (VetorParaLista (a, n));
   printf ("       lista, insercao sem cabeca:"); ImprimaLista (lst);
   Libera (lst);
   cab.seg = VetorParaLista (a, n);
   SelecaoListaCC (&cab);
   printf ("       lista, selecao com cabeca: "); ImprimaLista (cab.seg);
   Libera (cab.seg);
   lst = SelecaoListaSC (VetorParaLista (a, n));
   printf ("       lista, selecao sem cabeca: "); ImprimaLista (lst);
   Libera (lst);
   printf ("       A versao sem cabeca precisa devolver a lista, pois a primeira celula pode mudar.\n");
   return 0;
}
