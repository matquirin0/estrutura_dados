#include <stdio.h>
#include <stdlib.h>

int soma (int v[], int n) {
   if (n == 0) return 0;
   return v[0] + soma (v + 1, n - 1);
}

typedef struct cel {
   int valor;
   struct cel *prox;
} cel;

int conta (cel *lista) {
   if (lista == NULL) return 0;
   return 1 + conta (lista->prox);
}

int maximo (int v[], int n) {
   if (n == 1) return v[0];
   int m = maximo (v + 1, n - 1);
   return v[0] > m ? v[0] : m;
}

int busca_binaria (int v[], int ini, int fim, int x) {
   if (ini > fim) return -1;
   int meio = (ini + fim) / 2;
   if (v[meio] == x) return meio;
   if (v[meio] < x) return busca_binaria (v, meio + 1, fim, x);
   return busca_binaria (v, ini, meio - 1, x);
}

int imprime_todos (int v[], int n) {
   int ops = 0;
   for (int i = 0; i < n; i++) {
      printf (" %d", v[i]);
      ops++;
   }
   printf ("\n");
   return ops;
}

int dobra_todos (int v[], int n) {
   int ops = 0;
   for (int i = 0; i < n; i++) {
      v[i] *= 2;
      ops++;
   }
   return ops;
}

int dobra_primeiro (int v[], int n) {
   if (n > 0) v[0] *= 2;
   return 1;
}

int tabuada (int v[], int n) {
   int ops = 0;
   for (int i = 0; i < n; i++) {
      for (int j = 0; j < n; j++) {
         printf ("%4d", v[i] * v[j]);
         ops++;
      }
      printf ("\n");
   }
   return ops;
}

int main (void) {
   int v[] = {2, 4, 6};
   int w[] = {1, 3, 5, 7, 9, 11, 13};
   int n = 3;

   printf ("4.1) soma recursiva de {2, 4, 6} = %d\n", soma (v, n));

   cel c3 = {6, NULL}, c2 = {4, &c3}, c1 = {2, &c2};
   printf ("4.2) conta recursiva da lista 2 -> 4 -> 6 = %d itens\n", conta (&c1));

   printf ("4.3) maximo recursivo de {2, 4, 6} = %d\n", maximo (v, n));

   printf ("4.4) pesquisa binaria recursiva de 9 em {1..13 impares}: posicao %d\n",
           busca_binaria (w, 0, 6, 9));
   printf ("     caso-base: intervalo vazio (nao achou) ou v[meio] == x\n");
   printf ("     caso recursivo: buscar na metade esquerda ou direita\n\n");

   int a[] = {2, 3, 7, 8, 10};
   int m = 5;
   printf ("4.5) imprimir cada elemento:");
   printf ("   %d operacoes -> O(n)\n", imprime_todos (a, m));
   printf ("4.6) dobrar cada elemento: %d operacoes -> O(n)\n", dobra_todos (a, m));
   printf ("4.7) dobrar so o primeiro: %d operacao -> O(1)\n", dobra_primeiro (a, m));

   int t[] = {2, 3, 7, 8, 10};
   printf ("4.8) tabuada com todos os elementos:\n");
   printf ("   %d operacoes -> O(n^2)\n", tabuada (t, m));
   return 0;
}
