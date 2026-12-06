#include <stdio.h>
#include <limits.h>

#define MAX 8
#define INF INT_MAX
#define SEM 0x7fff

typedef struct {
   int n;
   const char *nomes[MAX];
   int peso[MAX][MAX];
} grafo;

void inicia (grafo *g) {
   for (int i = 0; i < MAX; i++)
      for (int j = 0; j < MAX; j++)
         g->peso[i][j] = SEM;
}

int tem_peso_negativo (grafo *g) {
   for (int i = 0; i < g->n; i++)
      for (int j = 0; j < g->n; j++)
         if (g->peso[i][j] != SEM && g->peso[i][j] < 0) return 1;
   return 0;
}

void imprime_caminho (grafo *g, int pai[], int v) {
   if (pai[v] != -1) {
      imprime_caminho (g, pai, pai[v]);
      printf (" -> ");
   }
   printf ("%s", g->nomes[v]);
}

void dijkstra (grafo *g, int origem, int destino) {
   int custo[MAX], pai[MAX], processado[MAX];
   for (int i = 0; i < g->n; i++) {
      custo[i] = INF;
      pai[i] = -1;
      processado[i] = 0;
   }
   custo[origem] = 0;
   for (int k = 0; k < g->n; k++) {
      int u = -1;
      for (int i = 0; i < g->n; i++)
         if (!processado[i] && custo[i] != INF && (u == -1 || custo[i] < custo[u]))
            u = i;
      if (u == -1) break;
      processado[u] = 1;
      for (int v = 0; v < g->n; v++)
         if (g->peso[u][v] != SEM && custo[u] + g->peso[u][v] < custo[v]) {
            custo[v] = custo[u] + g->peso[u][v];
            pai[v] = u;
         }
   }
   printf ("   custo %d: ", custo[destino]);
   imprime_caminho (g, pai, destino);
   printf ("\n");
}

void bellman_ford (grafo *g, int origem, int destino) {
   int custo[MAX], pai[MAX];
   for (int i = 0; i < g->n; i++) {
      custo[i] = INF;
      pai[i] = -1;
   }
   custo[origem] = 0;
   for (int k = 0; k < g->n - 1; k++)
      for (int u = 0; u < g->n; u++)
         for (int v = 0; v < g->n; v++)
            if (g->peso[u][v] != SEM && custo[u] != INF && custo[u] + g->peso[u][v] < custo[v]) {
               custo[v] = custo[u] + g->peso[u][v];
               pai[v] = u;
            }
   for (int u = 0; u < g->n; u++)
      for (int v = 0; v < g->n; v++)
         if (g->peso[u][v] != SEM && custo[u] != INF && custo[u] + g->peso[u][v] < custo[v]) {
            printf ("   ciclo de peso negativo: nao existe menor caminho\n");
            return;
         }
   printf ("   (Bellman-Ford) custo %d: ", custo[destino]);
   imprime_caminho (g, pai, destino);
   printf ("\n");
}

void resolve (const char *titulo, grafo *g) {
   printf ("%s\n", titulo);
   if (tem_peso_negativo (g)) {
      printf ("   tem aresta negativa: Dijkstra nao funciona aqui\n");
      bellman_ford (g, 0, g->n - 1);
   } else {
      dijkstra (g, 0, g->n - 1);
   }
}

int main (void) {
   grafo a = {6, {"inicio", "A", "B", "C", "D", "fim"}, {{0}}};
   inicia (&a);
   a.peso[0][1] = 5; a.peso[0][2] = 2;
   a.peso[1][3] = 4; a.peso[1][4] = 2;
   a.peso[2][1] = 8; a.peso[2][4] = 7;
   a.peso[3][4] = 6; a.peso[3][5] = 3;
   a.peso[4][5] = 1;

   grafo b = {5, {"inicio", "A", "B", "C", "fim"}, {{0}}};
   inicia (&b);
   b.peso[0][1] = 10;
   b.peso[1][3] = 20;
   b.peso[3][2] = 1;
   b.peso[2][1] = 1;
   b.peso[3][4] = 30;

   grafo c = {5, {"inicio", "A", "B", "C", "fim"}, {{0}}};
   inicia (&c);
   c.peso[0][1] = 2; c.peso[0][2] = 2;
   c.peso[1][3] = 2; c.peso[1][4] = 2;
   c.peso[2][1] = 2;
   c.peso[3][2] = -5;
   c.peso[3][4] = 2;

   printf ("7.1) Menor caminho com Dijkstra\n");
   resolve ("A)", &a);
   resolve ("B)", &b);
   resolve ("C)", &c);
   return 0;
}
