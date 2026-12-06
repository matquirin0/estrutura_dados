#include <stdio.h>
#include <stdlib.h>

struct cel {
   int chave;
   struct cel *esq;
   struct cel *dir;
};
typedef struct cel no;

no *CriaNo (int valor) {
   no *novo;
   novo = malloc (sizeof (no));
   novo->chave = valor;
   novo->esq = novo->dir = NULL;
   return novo;
}

no *Insere (no *raiz, no *novo) {
   if (raiz == NULL) return novo;
   if (raiz->chave > novo->chave) raiz->esq = Insere (raiz->esq, novo);
   else raiz->dir = Insere (raiz->dir, novo);
   return raiz;
}

no *RemoveRaiz (no *raiz) {
   no *p, *q;
   if (raiz->esq == NULL) {
      q = raiz->dir;
      free (raiz);
      return q;
   }
   p = raiz; q = raiz->esq;
   while (q->dir != NULL) {
      p = q; q = q->dir;
   }
   if (p != raiz) {
      p->dir = q->esq;
      q->esq = raiz->esq;
   }
   q->dir = raiz->dir;
   free (raiz);
   return q;
}

void Erd (no *raiz) {
   if (raiz != NULL) {
      Erd (raiz->esq);
      printf ("%d\n", raiz->chave);
      Erd (raiz->dir);
   }
}

int main (void) {
   no *raiz = NULL;
   raiz = Insere (raiz, CriaNo (50));
   raiz = Insere (raiz, CriaNo (30));
   raiz = Insere (raiz, CriaNo (70));
   raiz = Insere (raiz, CriaNo (20));
   raiz = Insere (raiz, CriaNo (40));
   raiz = Insere (raiz, CriaNo (60));
   raiz = Insere (raiz, CriaNo (80));
   Erd (raiz);
   printf ("\n");
   raiz = RemoveRaiz (raiz);
   Erd (raiz);
   return 0;
}