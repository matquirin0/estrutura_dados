#include <stdio.h>
#include <stdlib.h>

struct cel {
   int valor;
   struct cel *seg;
};
typedef struct cel celula;

typedef struct {
   celula *cab;
   celula *fim;
} fila;

void CriaFila (fila *f) {
   f->cab = malloc (sizeof (celula));
   f->cab->seg = NULL;
   f->fim = f->cab;
}

int FilaVazia (fila *f) {
   return f->cab->seg == NULL;
}

void InsereNaFila (int y, fila *f) {
   celula *nova = malloc (sizeof (celula));
   nova->valor = y;
   nova->seg = NULL;
   f->fim->seg = nova;
   f->fim = nova;
}

int RemoveDaFila (fila *f) {
   celula *p = f->cab->seg;
   int x = p->valor;
   f->cab->seg = p->seg;
   if (f->fim == p) f->fim = f->cab;
   free (p);
   return x;
}

celula *CriaFilaCircular (void) {
   celula *ff = malloc (sizeof (celula));
   ff->seg = ff;
   return ff;
}

int FilaCircularVazia (celula *ff) {
   return ff->seg == ff;
}

celula *InsereNaFilaCircular (int y, celula *ff) {
   celula *nova = malloc (sizeof (celula));
   ff->valor = y;
   nova->seg = ff->seg;
   ff->seg = nova;
   return nova;
}

int RemoveDaFilaCircular (celula *ff) {
   celula *p = ff->seg;
   int x = p->valor;
   ff->seg = p->seg;
   free (p);
   return x;
}

int main (void) {
   fila f;
   CriaFila (&f);
   for (int i = 1; i <= 5; i++) InsereNaFila (i * 10, &f);
   printf ("5.4.1  fila com cabeca:");
   while (!FilaVazia (&f)) printf (" %d", RemoveDaFila (&f));
   printf ("\n");
   free (f.cab);

   celula *ff = CriaFilaCircular ();
   for (int i = 1; i <= 5; i++) ff = InsereNaFilaCircular (i, ff);
   printf ("5.4.2  fila circular com cabeca:");
   while (!FilaCircularVazia (ff)) printf (" %d", RemoveDaFilaCircular (ff));
   printf ("\n");
   free (ff);
   return 0;
}
