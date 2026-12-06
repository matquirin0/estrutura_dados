#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

struct cel {
   int chave;
   int conteudo;
   struct cel *esq;
   struct cel *dir;
};
typedef struct cel no;
typedef no *arvore;

no *CriaNo (int chave) {
   no *novo = malloc (sizeof (no));
   novo->chave = novo->conteudo = chave;
   novo->esq = novo->dir = NULL;
   return novo;
}

int EhDeBuscaR (arvore r, long min, long max) {
   if (r == NULL) return 1;
   if (r->chave < min || r->chave > max) return 0;
   return EhDeBuscaR (r->esq, min, r->chave) && EhDeBuscaR (r->dir, r->chave, max);
}

int EhDeBusca (arvore r) {
   return EhDeBuscaR (r, LONG_MIN, LONG_MAX);
}

no *Minimo (arvore r) {
   while (r->esq != NULL) r = r->esq;
   return r;
}

no *Maximo (arvore r) {
   while (r->dir != NULL) r = r->dir;
   return r;
}

arvore VetorParaArvore (int v[], int e, int d) {
   if (e > d) return NULL;
   int m = (e + d) / 2;
   no *r = CriaNo (v[m]);
   r->esq = VetorParaArvore (v, e, m - 1);
   r->dir = VetorParaArvore (v, m + 1, d);
   return r;
}

void ArvoreParaVetor (arvore r, int v[], int *k) {
   if (r == NULL) return;
   ArvoreParaVetor (r->esq, v, k);
   v[(*k)++] = r->chave;
   ArvoreParaVetor (r->dir, v, k);
}

arvore InsereR (arvore r, no *novo) {
   if (r == NULL) return novo;
   if (r->chave > novo->chave) r->esq = InsereR (r->esq, novo);
   else r->dir = InsereR (r->dir, novo);
   return r;
}

arvore RemoveRaiz (arvore r) {
   no *p, *q;
   if (r->esq == NULL) {
      q = r->dir;
      free (r);
      return q;
   }
   p = r; q = r->esq;
   while (q->dir != NULL) {
      p = q; q = q->dir;
   }
   if (p != r) {
      p->dir = q->esq;
      q->esq = r->esq;
   }
   q->dir = r->dir;
   free (r);
   return q;
}

arvore RemoveMaxR (arvore r, no **max) {
   if (r->dir == NULL) {
      *max = r;
      return r->esq;
   }
   r->dir = RemoveMaxR (r->dir, max);
   return r;
}

arvore RemoveRaizR (arvore r) {
   no *q;
   if (r->esq == NULL) {
      q = r->dir;
      free (r);
      return q;
   }
   r->esq = RemoveMaxR (r->esq, &q);
   q->esq = r->esq;
   q->dir = r->dir;
   free (r);
   return q;
}

arvore Remove (arvore r, int k, arvore (*removeraiz) (arvore)) {
   if (r == NULL) return NULL;
   if (r->chave == k) return removeraiz (r);
   if (r->chave > k) r->esq = Remove (r->esq, k, removeraiz);
   else r->dir = Remove (r->dir, k, removeraiz);
   return r;
}

void Desenha (arvore r, int nivel) {
   if (r == NULL) return;
   Desenha (r->dir, nivel + 1);
   printf ("       ");
   for (int i = 0; i < nivel; i++) printf ("    ");
   printf ("%d\n", r->chave);
   Desenha (r->esq, nivel + 1);
}

void Erd (arvore r) {
   if (r != NULL) {
      Erd (r->esq);
      printf (" %d", r->chave);
      Erd (r->dir);
   }
}

void Libera (arvore r) {
   if (r != NULL) {
      Libera (r->esq);
      Libera (r->dir);
      free (r);
   }
}

int main (void) {
   int chaves[] = {50, 30, 70, 20, 40, 60, 80, 15, 25, 35, 45, 36};
   arvore r = NULL;
   for (int i = 0; i < 12; i++)
      r = InsereR (r, CriaNo (chaves[i]));

   printf ("15.3.2 arvore montada com InsereR, e-r-d:");
   Erd (r);
   printf ("\n15.1.1 e de busca? %s\n", EhDeBusca (r) ? "sim" : "nao");
   no *trapaca = r->esq->dir;
   int antiga = trapaca->chave;
   trapaca->chave = 99;
   printf ("       trocando 40 por 99, e de busca? %s\n", EhDeBusca (r) ? "sim" : "nao");
   trapaca->chave = antiga;

   printf ("15.2.1 chave minima = %d, maxima = %d\n", Minimo (r)->chave, Maximo (r)->chave);

   int v[20], k = 0;
   ArvoreParaVetor (r, v, &k);
   printf ("15.2.4 arvore para vetor crescente:");
   for (int i = 0; i < k; i++) printf (" %d", v[i]);
   printf ("\n");

   arvore b = VetorParaArvore (v, 0, k - 1);
   printf ("15.2.3 vetor para arvore balanceada:\n");
   Desenha (b, 0);
   Libera (b);

   printf ("15.4.1 arvore depois das 12 insercoes (raiz a esquerda, gire 90 graus):\n");
   Desenha (r, 0);
   r = Remove (r, 30, RemoveRaiz);
   printf ("       depois de remover 30 (o 25, predecessor, ocupa o lugar):\n");
   Desenha (r, 0);

   r = Remove (r, 50, RemoveRaizR);
   printf ("15.4.3 RemoveRaizR na raiz 50 (o 45 vira raiz), e-r-d:");
   Erd (r);
   printf ("\n       continua de busca? %s\n", EhDeBusca (r) ? "sim" : "nao");
   Libera (r);
   return 0;
}
