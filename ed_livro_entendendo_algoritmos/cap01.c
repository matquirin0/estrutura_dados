#include <stdio.h>
#include <string.h>

typedef struct {
   char nome[20];
   char numero[12];
} contato;

int passos_max (int n) {
   int passos = 0;
   while (n > 1) {
      n /= 2;
      passos++;
   }
   return passos;
}

int busca_por_nome (contato agenda[], int n, const char *nome, int *passos) {
   int ini = 0, fim = n - 1;
   *passos = 0;
   while (ini <= fim) {
      int meio = (ini + fim) / 2;
      int c = strcmp (agenda[meio].nome, nome);
      (*passos)++;
      if (c == 0) return meio;
      if (c < 0) ini = meio + 1;
      else fim = meio - 1;
   }
   return -1;
}

int busca_por_numero (contato agenda[], int n, const char *numero, int *passos) {
   *passos = 0;
   for (int i = 0; i < n; i++) {
      (*passos)++;
      if (strcmp (agenda[i].numero, numero) == 0) return i;
   }
   return -1;
}

int ler_todos (contato agenda[], int n) {
   int lidos = 0;
   for (int i = 0; i < n; i++) {
      printf ("   %s: %s\n", agenda[i].nome, agenda[i].numero);
      lidos++;
   }
   return lidos;
}

int ler_letra_a (contato agenda[], int n) {
   int visitados = 0;
   for (int i = 0; i < n; i++) {
      visitados++;
      if (agenda[i].nome[0] == 'A')
         printf ("   %s: %s\n", agenda[i].nome, agenda[i].numero);
   }
   return visitados;
}

int main (void) {
   contato agenda[] = {
      {"Adit", "1111-0001"}, {"Alice", "1111-0002"}, {"Ana", "1111-0003"},
      {"Bob", "1111-0004"}, {"Carla", "1111-0005"}, {"Davi", "1111-0006"},
      {"Eva", "1111-0007"}, {"Leo", "1111-0008"}
   };
   int n = sizeof agenda / sizeof agenda[0];
   int passos, pos;

   printf ("1.1) Lista com 128 nomes: maximo de %d passos\n", passos_max (128));
   printf ("1.2) Lista com 256 nomes: maximo de %d passos\n\n", passos_max (256));

   pos = busca_por_nome (agenda, n, "Davi", &passos);
   printf ("1.3) Busca por nome (pesquisa binaria): achou %s em %d passos -> O(log n)\n",
           agenda[pos].numero, passos);

   pos = busca_por_numero (agenda, n, "1111-0008", &passos);
   printf ("1.4) Busca por numero (pesquisa simples): achou %s em %d passos -> O(n)\n\n",
           agenda[pos].nome, passos);

   printf ("1.5) Ler o numero de todos:\n");
   printf ("   %d leituras -> O(n)\n\n", ler_todos (agenda, n));

   printf ("1.6) Ler so os nomes com A:\n");
   printf ("   %d nomes visitados -> O(n) (n/26 ainda e O(n), constantes sao ignoradas)\n",
           ler_letra_a (agenda, n));
   return 0;
}
