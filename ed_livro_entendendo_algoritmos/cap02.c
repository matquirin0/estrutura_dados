#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct gasto {
   char descricao[30];
   double valor;
   struct gasto *prox;
} gasto;

gasto *insere_gasto (gasto *lista, const char *descricao, double valor) {
   gasto *novo = malloc (sizeof (gasto));
   strcpy (novo->descricao, descricao);
   novo->valor = valor;
   novo->prox = lista;
   return novo;
}

void exercicio_2_1 (void) {
   gasto *lista = NULL;
   lista = insere_gasto (lista, "Mercado", 250.0);
   lista = insere_gasto (lista, "Gasolina", 180.0);
   lista = insere_gasto (lista, "Academia", 120.0);
   lista = insere_gasto (lista, "Cinema", 45.0);

   double total = 0;
   printf ("2.1) Muitas insercoes, uma leitura no fim do mes -> lista encadeada\n");
   for (gasto *p = lista; p != NULL; p = p->prox) {
      printf ("   %-10s R$ %.2f\n", p->descricao, p->valor);
      total += p->valor;
   }
   printf ("   Total: R$ %.2f\n\n", total);

   while (lista != NULL) {
      gasto *p = lista;
      lista = lista->prox;
      free (p);
   }
}

typedef struct pedido {
   char prato[30];
   struct pedido *prox;
} pedido;

typedef struct {
   pedido *ini;
   pedido *fim;
} fila;

void enfileira (fila *f, const char *prato) {
   pedido *novo = malloc (sizeof (pedido));
   strcpy (novo->prato, prato);
   novo->prox = NULL;
   if (f->fim == NULL) f->ini = novo;
   else f->fim->prox = novo;
   f->fim = novo;
}

int desenfileira (fila *f, char *prato) {
   if (f->ini == NULL) return 0;
   pedido *p = f->ini;
   strcpy (prato, p->prato);
   f->ini = p->prox;
   if (f->ini == NULL) f->fim = NULL;
   free (p);
   return 1;
}

void exercicio_2_2 (void) {
   fila f = {NULL, NULL};
   char prato[30];
   enfileira (&f, "Hamburguer");
   enfileira (&f, "Pizza");
   enfileira (&f, "Salada");

   printf ("2.2) Fila de pedidos: insere no fim, tira do inicio -> lista encadeada\n");
   while (desenfileira (&f, prato))
      printf ("   Chef preparando: %s\n", prato);
   printf ("\n");
}

int busca_usuario (char usuarios[][20], int n, const char *nome) {
   int ini = 0, fim = n - 1;
   while (ini <= fim) {
      int meio = (ini + fim) / 2;
      int c = strcmp (usuarios[meio], nome);
      if (c == 0) return meio;
      if (c < 0) ini = meio + 1;
      else fim = meio - 1;
   }
   return -1;
}

void exercicio_2_3 (void) {
   char usuarios[][20] = {"adit", "ana", "bia", "carlos", "leo", "maria", "zeca"};
   int n = sizeof usuarios / sizeof usuarios[0];
   printf ("2.3) Pesquisa binaria precisa de acesso aleatorio -> array ordenado\n");
   printf ("   'leo' esta na posicao %d\n", busca_usuario (usuarios, n, "leo"));
   printf ("   'joao' esta na posicao %d (nao existe)\n\n", busca_usuario (usuarios, n, "joao"));
}

int insere_ordenado (int v[], int *n, int x) {
   int i = *n - 1, deslocamentos = 0;
   while (i >= 0 && v[i] > x) {
      v[i + 1] = v[i];
      i--;
      deslocamentos++;
   }
   v[i + 1] = x;
   (*n)++;
   return deslocamentos;
}

void exercicio_2_4 (void) {
   int v[20] = {10, 20, 30, 40, 50, 60, 70, 80};
   int n = 8;
   int d = insere_ordenado (v, &n, 5);
   printf ("2.4) Inserir em array ordenado obriga a deslocar elementos -> O(n)\n");
   printf ("   Inserir 5 deslocou %d elementos:", d);
   for (int i = 0; i < n; i++) printf (" %d", v[i]);
   printf ("\n\n");
}

typedef struct usuario {
   char nome[20];
   struct usuario *prox;
} usuario;

void insere_hibrido (usuario *tabela[26], const char *nome) {
   int i = nome[0] - 'a';
   usuario *novo = malloc (sizeof (usuario));
   strcpy (novo->nome, nome);
   novo->prox = tabela[i];
   tabela[i] = novo;
}

int busca_hibrido (usuario *tabela[26], const char *nome, int *passos) {
   *passos = 1;
   for (usuario *p = tabela[nome[0] - 'a']; p != NULL; p = p->prox) {
      (*passos)++;
      if (strcmp (p->nome, nome) == 0) return 1;
   }
   return 0;
}

void exercicio_2_5 (void) {
   usuario *tabela[26] = {NULL};
   const char *nomes[] = {"adit", "ana", "alice", "bia", "bruno", "leo", "lara", "zeca"};
   for (int i = 0; i < 8; i++) insere_hibrido (tabela, nomes[i]);

   int passos;
   int achou = busca_hibrido (tabela, "alice", &passos);
   printf ("2.5) Array de 26 listas encadeadas (hibrido)\n");
   printf ("   Busca 'alice': %s em %d passos\n", achou ? "achou" : "nao achou", passos);
   printf ("   Busca: mais lenta que array, mais rapida que lista\n");
   printf ("   Insercao: mais rapida que array, igual a lista\n");

   for (int i = 0; i < 26; i++)
      while (tabela[i] != NULL) {
         usuario *p = tabela[i];
         tabela[i] = p->prox;
         free (p);
      }
}

int main (void) {
   exercicio_2_1 ();
   exercicio_2_2 ();
   exercicio_2_3 ();
   exercicio_2_4 ();
   exercicio_2_5 ();
   return 0;
}
