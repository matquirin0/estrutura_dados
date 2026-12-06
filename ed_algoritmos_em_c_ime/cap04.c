#include <stdio.h>
#include <stdlib.h>

struct cel {
   int conteudo;
   struct cel *seg;
};
typedef struct cel celula;

celula *NovaCelula (int x, celula *seg) {
   celula *nova = malloc (sizeof (celula));
   nova->conteudo = x;
   nova->seg = seg;
   return nova;
}

void Imprima (celula *lst) {
   for (celula *p = lst; p != NULL; p = p->seg)
      printf (" %d", p->conteudo);
   printf ("\n");
}

void Remove (celula *p) {
   celula *lixo = p->seg;
   p->seg = lixo->seg;
   free (lixo);
}

celula *BuscaSC (int x, celula *lst) {
   celula *p = lst;
   while (p != NULL && p->conteudo != x)
      p = p->seg;
   return p;
}

celula *MinimoI (celula *lst) {
   celula *min = lst;
   for (celula *p = lst->seg; p != NULL; p = p->seg)
      if (p->conteudo < min->conteudo) min = p;
   return min;
}

celula *MinimoR (celula *lst) {
   if (lst->seg == NULL) return lst;
   celula *m = MinimoR (lst->seg);
   if (m->conteudo < lst->conteudo) return m;
   return lst;
}

celula *BuscaCrescenteCC (int x, celula *lst) {
   celula *p = lst->seg;
   while (p != NULL && p->conteudo < x)
      p = p->seg;
   if (p != NULL && p->conteudo == x) return p;
   return NULL;
}

celula *BuscaCrescenteCCR (int x, celula *lst) {
   if (lst->seg == NULL || lst->seg->conteudo > x) return NULL;
   if (lst->seg->conteudo == x) return lst->seg;
   return BuscaCrescenteCCR (x, lst->seg);
}

celula *BuscaCrescenteSC (int x, celula *lst) {
   celula *p = lst;
   while (p != NULL && p->conteudo < x)
      p = p->seg;
   if (p != NULL && p->conteudo == x) return p;
   return NULL;
}

celula *BuscaCrescenteSCR (int x, celula *lst) {
   if (lst == NULL || lst->conteudo > x) return NULL;
   if (lst->conteudo == x) return lst;
   return BuscaCrescenteSCR (x, lst->seg);
}

celula *RemoveSC (celula *lst, celula *p) {
   if (lst == p) {
      celula *s = p->seg;
      free (p);
      return s;
   }
   celula *q = lst;
   while (q->seg != p)
      q = q->seg;
   q->seg = p->seg;
   free (p);
   return lst;
}

celula *InsereSC (celula *lst, int k, int y) {
   if (k == 0 || lst == NULL)
      return NovaCelula (y, lst);
   celula *p = lst;
   for (int i = 1; i < k && p->seg != NULL; i++)
      p = p->seg;
   p->seg = NovaCelula (y, p->seg);
   return lst;
}

celula *RemoveTodosI (int x, celula *lst) {
   celula cabeca, *p;
   cabeca.seg = lst;
   p = &cabeca;
   while (p->seg != NULL) {
      if (p->seg->conteudo == x) Remove (p);
      else p = p->seg;
   }
   return cabeca.seg;
}

celula *RemoveTodosR (int x, celula *lst) {
   if (lst == NULL) return NULL;
   lst->seg = RemoveTodosR (x, lst->seg);
   if (lst->conteudo == x) {
      celula *s = lst->seg;
      free (lst);
      return s;
   }
   return lst;
}

celula *RemoveMinimoI (celula *lst) {
   celula cabeca, *p, *antmin;
   cabeca.seg = lst;
   antmin = &cabeca;
   for (p = &cabeca; p->seg != NULL; p = p->seg)
      if (p->seg->conteudo < antmin->seg->conteudo) antmin = p;
   Remove (antmin);
   return cabeca.seg;
}

celula *RemoveCelulaR (celula *lst, celula *alvo) {
   if (lst == alvo) {
      celula *s = lst->seg;
      free (lst);
      return s;
   }
   lst->seg = RemoveCelulaR (lst->seg, alvo);
   return lst;
}

celula *RemoveMinimoR (celula *lst) {
   return RemoveCelulaR (lst, MinimoR (lst));
}

celula *VetorParaLista (int v[], int n) {
   celula *lst = NULL;
   for (int i = n - 1; i >= 0; i--)
      lst = NovaCelula (v[i], lst);
   return lst;
}

int ListaParaVetor (celula *lst, int v[]) {
   int n = 0;
   for (celula *p = lst; p != NULL; p = p->seg)
      v[n++] = p->conteudo;
   return n;
}

celula *Copia (celula *lst) {
   if (lst == NULL) return NULL;
   return NovaCelula (lst->conteudo, Copia (lst->seg));
}

int Iguais (celula *a, celula *b) {
   if (a == NULL || b == NULL) return a == b;
   if (a->conteudo != b->conteudo) return 0;
   return Iguais (a->seg, b->seg);
}

celula *Concatena (celula *a, celula *b) {
   if (a == NULL) return b;
   celula *p = a;
   while (p->seg != NULL)
      p = p->seg;
   p->seg = b;
   return a;
}

int Conta (celula *lst) {
   if (lst == NULL) return 0;
   return 1 + Conta (lst->seg);
}

celula *PontoMedio (celula *lst) {
   celula *lento = lst, *rapido = lst;
   while (rapido != NULL && rapido->seg != NULL) {
      lento = lento->seg;
      rapido = rapido->seg->seg;
   }
   return lento;
}

celula *RemoveK (celula *lst, int k) {
   celula cabeca, *p;
   cabeca.seg = lst;
   p = &cabeca;
   for (int i = 1; i < k && p->seg != NULL; i++)
      p = p->seg;
   if (p->seg != NULL) Remove (p);
   return cabeca.seg;
}

celula *InsereK (celula *lst, int k, int x) {
   celula cabeca, *p;
   cabeca.seg = lst;
   p = &cabeca;
   for (int i = 0; i < k && p->seg != NULL; i++)
      p = p->seg;
   p->seg = NovaCelula (x, p->seg);
   return cabeca.seg;
}

void Libera (celula *lst) {
   while (lst != NULL) {
      celula *p = lst;
      lst = lst->seg;
      free (p);
   }
}

celula *Inverte (celula *lst) {
   celula *ant = NULL;
   while (lst != NULL) {
      celula *prox = lst->seg;
      lst->seg = ant;
      ant = lst;
      lst = prox;
   }
   return ant;
}

struct dcel {
   int conteudo;
   struct dcel *ant;
   struct dcel *seg;
};
typedef struct dcel dcelula;

dcelula *RemoveD (dcelula *lst, dcelula *p) {
   if (p->ant != NULL) p->ant->seg = p->seg;
   else lst = p->seg;
   if (p->seg != NULL) p->seg->ant = p->ant;
   free (p);
   return lst;
}

void InsereDepoisD (int y, dcelula *p) {
   dcelula *nova = malloc (sizeof (dcelula));
   nova->conteudo = y;
   nova->ant = p;
   nova->seg = p->seg;
   if (p->seg != NULL) p->seg->ant = nova;
   p->seg = nova;
}

void ImprimaD (dcelula *lst) {
   for (dcelula *p = lst; p != NULL; p = p->seg)
      printf (" %d", p->conteudo);
   printf ("\n");
}

int Josephus (int n, int m) {
   celula *prim = NovaCelula (1, NULL), *ult = prim;
   for (int i = 2; i <= n; i++) {
      ult->seg = NovaCelula (i, NULL);
      ult = ult->seg;
   }
   ult->seg = prim;
   celula *ant = ult;
   while (ant->seg != ant) {
      for (int i = 1; i < m; i++)
         ant = ant->seg;
      Remove (ant);
   }
   int sobrevivente = ant->conteudo;
   free (ant);
   return sobrevivente;
}

int main (void) {
   int v[] = {8, 3, 5, 3, 9, 1, 3, 7};
   int n = 8, w[20];
   celula *lst, *c;

   lst = VetorParaLista (v, n);
   printf ("4.7.1  vetor para lista:");
   Imprima (lst);

   c = BuscaSC (9, lst);
   printf ("4.3.3  busca 9 (sem cabeca): %s\n", c != NULL ? "achou" : "nao achou");
   printf ("4.3.4  minimo iterativo = %d, recursivo = %d\n",
           MinimoI (lst)->conteudo, MinimoR (lst)->conteudo);

   int cr[] = {1, 3, 5, 7, 9};
   celula *crsc = VetorParaLista (cr, 5);
   celula cabcr;
   cabcr.seg = crsc;
   printf ("4.3.5  busca 7 em lista crescente: CC=%s CCR=%s SC=%s SCR=%s; busca 4: %s\n",
           BuscaCrescenteCC (7, &cabcr) ? "sim" : "nao",
           BuscaCrescenteCCR (7, &cabcr) ? "sim" : "nao",
           BuscaCrescenteSC (7, crsc) ? "sim" : "nao",
           BuscaCrescenteSCR (7, crsc) ? "sim" : "nao",
           BuscaCrescenteSC (4, crsc) ? "sim" : "nao");
   Libera (crsc);

   lst = RemoveSC (lst, BuscaSC (9, lst));
   printf ("4.4.2  remove a celula com 9:");
   Imprima (lst);

   lst = InsereSC (lst, 2, 100);
   printf ("4.5.3  insere 100 na posicao 2:");
   Imprima (lst);

   celula *copia = Copia (lst);
   lst = RemoveTodosI (3, lst);
   printf ("4.6.3  remove todos os 3 (iterativo):");
   Imprima (lst);
   copia = RemoveTodosR (3, copia);
   printf ("       remove todos os 3 (recursivo):");
   Imprima (copia);

   lst = RemoveMinimoI (lst);
   printf ("4.6.4  remove o minimo (iterativo):");
   Imprima (lst);
   copia = RemoveMinimoR (copia);
   printf ("       remove o minimo (recursivo):");
   Imprima (copia);

   int k = ListaParaVetor (lst, w);
   printf ("4.7.2  lista para vetor (%d elementos):", k);
   for (int i = 0; i < k; i++) printf (" %d", w[i]);
   printf ("\n");

   Libera (copia);
   copia = Copia (lst);
   printf ("4.7.3  copia:");
   Imprima (copia);
   printf ("4.7.4  lista e copia iguais? %s\n", Iguais (lst, copia) ? "sim" : "nao");

   int extra[] = {20, 30};
   lst = Concatena (lst, VetorParaLista (extra, 2));
   printf ("4.7.5  concatena com 20 30:");
   Imprima (lst);
   printf ("4.7.6  numero de celulas = %d\n", Conta (lst));
   printf ("4.7.7  ponto medio = %d\n", PontoMedio (lst)->conteudo);

   lst = RemoveK (lst, 3);
   printf ("4.7.8  remove a 3a celula:");
   Imprima (lst);
   lst = InsereK (lst, 2, 55);
   printf ("4.7.9  insere 55 entre a 2a e a 3a:");
   Imprima (lst);

   lst = Inverte (lst);
   printf ("4.7.11 inversao:");
   Imprima (lst);

   Libera (lst);
   Libera (copia);
   printf ("4.7.10 listas liberadas com Libera\n");

   dcelula *d = malloc (sizeof (dcelula));
   d->conteudo = 1;
   d->ant = d->seg = NULL;
   InsereDepoisD (3, d);
   InsereDepoisD (2, d);
   printf ("4.8.1  struct dcel { int conteudo; struct dcel *ant; struct dcel *seg; }\n");
   printf ("4.8.3  insere 3 e depois 2 apos o 1:");
   ImprimaD (d);
   d = RemoveD (d, d->seg);
   printf ("4.8.2  remove a celula do meio:");
   ImprimaD (d);
   while (d != NULL) d = RemoveD (d, d);

   printf ("4.8.4  Josephus(n=41, m=3): sobrevivente %d\n", Josephus (41, 3));
   return 0;
}
