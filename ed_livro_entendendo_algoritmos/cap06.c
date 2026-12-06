#include <stdio.h>
#include <string.h>

#define MAX 12

int bfs (int adj[MAX][MAX], int n, int origem, int destino, int anterior[MAX]) {
   int dist[MAX], fila[MAX], ini = 0, fim = 0;
   for (int i = 0; i < n; i++) {
      dist[i] = -1;
      anterior[i] = -1;
   }
   dist[origem] = 0;
   fila[fim++] = origem;
   while (ini < fim) {
      int u = fila[ini++];
      if (u == destino) return dist[u];
      for (int v = 0; v < n; v++)
         if (adj[u][v] && dist[v] == -1) {
            dist[v] = dist[u] + 1;
            anterior[v] = u;
            fila[fim++] = v;
         }
   }
   return -1;
}

void imprime_caminho (const char *nomes[], int anterior[], int v) {
   if (anterior[v] != -1) {
      imprime_caminho (nomes, anterior, anterior[v]);
      printf (" -> ");
   }
   printf ("%s", nomes[v]);
}

void exercicio_6_1 (void) {
   const char *nomes[] = {"inicio", "A", "B", "C", "D", "fim"};
   int adj[MAX][MAX] = {{0}};
   int anterior[MAX];
   adj[0][1] = adj[0][2] = 1;
   adj[1][3] = adj[1][5] = 1;
   adj[2][4] = 1;
   adj[3][5] = adj[4][5] = 1;
   int d = bfs (adj, 6, 0, 5, anterior);
   printf ("6.1) Menor caminho de inicio ate fim: %d arestas (", d);
   imprime_caminho (nomes, anterior, 5);
   printf (")\n\n");
}

int difere_uma_letra (const char *a, const char *b) {
   int dif = 0;
   for (int i = 0; a[i] != '\0'; i++)
      if (a[i] != b[i]) dif++;
   return dif == 1;
}

void exercicio_6_2 (void) {
   const char *palavras[] = {"cab", "car", "cat", "mat", "bar", "bat"};
   int n = 6, adj[MAX][MAX] = {{0}}, anterior[MAX];
   for (int i = 0; i < n; i++)
      for (int j = 0; j < n; j++)
         adj[i][j] = difere_uma_letra (palavras[i], palavras[j]);
   int d = bfs (adj, n, 0, 5, anterior);
   printf ("6.2) De cab ate bat: %d passos (", d);
   imprime_caminho (palavras, anterior, 5);
   printf (")\n\n");
}

int lista_valida (int adj[MAX][MAX], int n, int ordem[], int tam) {
   int pos[MAX];
   for (int i = 0; i < tam; i++) pos[ordem[i]] = i;
   for (int u = 0; u < n; u++)
      for (int v = 0; v < n; v++)
         if (adj[u][v] && pos[u] > pos[v]) return 0;
   return 1;
}

void exercicio_6_3 (void) {
   const char *nomes[] = {"acordar", "tomar banho", "escovar dentes", "tomar cafe"};
   int adj[MAX][MAX] = {{0}};
   adj[0][1] = adj[0][2] = 1;
   adj[2][3] = 1;
   int listas[3][4] = {{0, 1, 3, 2}, {0, 2, 1, 3}, {1, 0, 2, 3}};
   printf ("6.3) Quais listas respeitam as dependencias?\n");
   for (int k = 0; k < 3; k++) {
      printf ("   %c:", 'A' + k);
      for (int i = 0; i < 4; i++) printf (" %s%s", nomes[listas[k][i]], i < 3 ? "," : "");
      printf (" -> %s\n", lista_valida (adj, 4, listas[k], 4) ? "valida" : "invalida");
   }
   printf ("\n");
}

int ordenacao_topologica (int adj[MAX][MAX], int n, int ordem[]) {
   int grau[MAX] = {0}, fila[MAX], ini = 0, fim = 0, k = 0;
   for (int u = 0; u < n; u++)
      for (int v = 0; v < n; v++)
         if (adj[u][v]) grau[v]++;
   for (int v = 0; v < n; v++)
      if (grau[v] == 0) fila[fim++] = v;
   while (ini < fim) {
      int u = fila[ini++];
      ordem[k++] = u;
      for (int v = 0; v < n; v++)
         if (adj[u][v] && --grau[v] == 0) fila[fim++] = v;
   }
   return k == n;
}

void exercicio_6_4 (void) {
   const char *nomes[] = {"acordar", "exercitar", "tomar banho", "vestir",
                          "escovar dentes", "tomar cafe", "preparar marmita"};
   int adj[MAX][MAX] = {{0}}, ordem[MAX];
   adj[0][1] = adj[1][2] = adj[2][3] = 1;
   adj[0][4] = adj[4][5] = 1;
   adj[0][6] = 1;
   ordenacao_topologica (adj, 7, ordem);
   printf ("6.4) Uma lista valida (ordenacao topologica):\n   ");
   for (int i = 0; i < 7; i++) printf ("%s%s", nomes[ordem[i]], i < 6 ? " -> " : "\n\n");
}

int eh_arvore (int adj[MAX][MAX], int n) {
   int grau[MAX] = {0}, raizes = 0, raiz = -1;
   for (int u = 0; u < n; u++)
      for (int v = 0; v < n; v++)
         if (adj[u][v]) grau[v]++;
   for (int v = 0; v < n; v++) {
      if (grau[v] == 0) { raizes++; raiz = v; }
      else if (grau[v] > 1) return 0;
   }
   if (raizes != 1) return 0;
   int visitado[MAX] = {0}, fila[MAX], ini = 0, fim = 0, cont = 0;
   fila[fim++] = raiz;
   visitado[raiz] = 1;
   while (ini < fim) {
      int u = fila[ini++];
      cont++;
      for (int v = 0; v < n; v++)
         if (adj[u][v] && !visitado[v]) {
            visitado[v] = 1;
            fila[fim++] = v;
         }
   }
   return cont == n;
}

void exercicio_6_5 (void) {
   int a[MAX][MAX] = {{0}}, b[MAX][MAX] = {{0}}, c[MAX][MAX] = {{0}};
   a[0][1] = a[0][2] = a[1][3] = a[1][4] = a[2][5] = 1;
   b[0][1] = b[0][2] = b[1][3] = b[2][3] = b[3][4] = 1;
   c[0][1] = c[1][2] = c[2][3] = c[3][4] = 1;
   printf ("6.5) Quais grafos sao arvores? (um pai por no, uma raiz, todos alcancaveis)\n");
   printf ("   A: %s\n", eh_arvore (a, 6) ? "arvore" : "nao e arvore");
   printf ("   B: %s\n", eh_arvore (b, 5) ? "arvore" : "nao e arvore");
   printf ("   C: %s\n", eh_arvore (c, 5) ? "arvore" : "nao e arvore");
}

int main (void) {
   exercicio_6_1 ();
   exercicio_6_2 ();
   exercicio_6_3 ();
   exercicio_6_4 ();
   exercicio_6_5 ();
   return 0;
}
