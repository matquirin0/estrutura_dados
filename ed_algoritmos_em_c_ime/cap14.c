#include <stdio.h>
#include <stdlib.h>

struct cel {
   int conteudo;
   struct cel *pai;
   struct cel *esq;
   struct cel *dir;
};
typedef struct cel no;
typedef no *arvore;

no *Novo (int x, no *esq, no *dir) {
   no *n = malloc (sizeof (no));
   n->conteudo = x;
   n->pai = NULL;
   n->esq = esq;
   n->dir = dir;
   return n;
}

no *BuscaNo (arvore r, int k) {
   if (r == NULL || r->conteudo == k) return r;
   no *e = BuscaNo (r->esq, k);
   if (e != NULL) return e;
   return BuscaNo (r->dir, k);
}

int ContaNos (arvore r) {
   if (r == NULL) return 0;
   return ContaNos (r->esq) + 1 + ContaNos (r->dir);
}

void ImprimeFolhas (arvore r) {
   if (r == NULL) return;
   ImprimeFolhas (r->esq);
   if (r->esq == NULL && r->dir == NULL) printf (" %d", r->conteudo);
   ImprimeFolhas (r->dir);
}

void Red (arvore r) {
   if (r != NULL) {
      printf (" %d", r->conteudo);
      Red (r->esq);
      Red (r->dir);
   }
}

void Edr (arvore r) {
   if (r != NULL) {
      Edr (r->esq);
      Edr (r->dir);
      printf (" %d", r->conteudo);
   }
}

no *PrimeiroI (arvore r) {
   while (r->esq != NULL) r = r->esq;
   return r;
}

no *PrimeiroR (arvore r) {
   if (r->esq == NULL) return r;
   return PrimeiroR (r->esq);
}

no *UltimoI (arvore r) {
   while (r->dir != NULL) r = r->dir;
   return r;
}

no *UltimoR (arvore r) {
   if (r->dir == NULL) return r;
   return UltimoR (r->dir);
}

int AlturaI (arvore r) {
   if (r == NULL) return -1;
   int n = ContaNos (r);
   no **fila = malloc (n * sizeof (no *));
   int ini = 0, fim = 0, h = -1;
   fila[fim++] = r;
   while (ini < fim) {
      int nivel = fim;
      h++;
      while (ini < nivel) {
         no *x = fila[ini++];
         if (x->esq != NULL) fila[fim++] = x->esq;
         if (x->dir != NULL) fila[fim++] = x->dir;
      }
   }
   free (fila);
   return h;
}

void PreenchePai (arvore r, no *pai) {
   if (r == NULL) return;
   r->pai = pai;
   PreenchePai (r->esq, r);
   PreenchePai (r->dir, r);
}

int Profundidade (no *x) {
   int p = 0;
   while (x->pai != NULL) {
      x = x->pai;
      p++;
   }
   return p;
}

no *Anterior (no *x) {
   if (x->esq != NULL) {
      no *y = x->esq;
      while (y->dir != NULL) y = y->dir;
      return y;
   }
   while (x->pai != NULL && x->pai->esq == x)
      x = x->pai;
   return x->pai;
}

void Libera (arvore r) {
   if (r != NULL) {
      Libera (r->esq);
      Libera (r->dir);
      free (r);
   }
}

int main (void) {
   arvore r = Novo (50,
                    Novo (30, Novo (20, NULL, NULL), Novo (40, Novo (35, NULL, NULL), NULL)),
                    Novo (70, Novo (60, NULL, NULL), Novo (80, NULL, Novo (90, NULL, NULL))));
   PreenchePai (r, NULL);

   no *x = BuscaNo (r, 35);
   printf ("14.2.1 no com conteudo 35: %s\n", x != NULL ? "encontrado" : "nao existe");
   printf ("14.2.2 numero de nos = %d\n", ContaNos (r));
   printf ("14.2.3 folhas em ordem e-r-d:");
   ImprimeFolhas (r);
   printf ("\n14.2.5 r-e-d:");
   Red (r);
   printf ("\n       e-d-r:");
   Edr (r);
   printf ("\n14.2.6 primeiro e-r-d: %d (iter) %d (rec); ultimo: %d (iter) %d (rec)\n",
           PrimeiroI (r)->conteudo, PrimeiroR (r)->conteudo,
           UltimoI (r)->conteudo, UltimoR (r)->conteudo);
   printf ("14.3.2 altura (iterativa) = %d\n", AlturaI (r));
   printf ("14.4.1 pai de 35 = %d\n", x->pai->conteudo);
   printf ("14.4.2 profundidade de 35 = %d\n", Profundidade (x));
   printf ("14.5.1 anterior a 50 = %d; anterior a 60 = %d\n",
           Anterior (r)->conteudo, Anterior (BuscaNo (r, 60))->conteudo);
   Libera (r);
   return 0;
}
