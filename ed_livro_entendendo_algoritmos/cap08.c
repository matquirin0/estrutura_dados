#include <stdio.h>
#include <string.h>

#define MAX 10

int mochila (int n, int peso[], int valor[], int cap, int escolhido[]) {
   int tab[MAX + 1][32] = {{0}};
   for (int i = 1; i <= n; i++)
      for (int c = 0; c <= cap; c++) {
         tab[i][c] = tab[i - 1][c];
         if (peso[i - 1] <= c && tab[i - 1][c - peso[i - 1]] + valor[i - 1] > tab[i][c])
            tab[i][c] = tab[i - 1][c - peso[i - 1]] + valor[i - 1];
      }
   for (int i = n, c = cap; i > 0; i--) {
      escolhido[i - 1] = tab[i][c] != tab[i - 1][c];
      if (escolhido[i - 1]) c -= peso[i - 1];
   }
   return tab[n][cap];
}

int guloso (int n, int custo[], int valor[], int cap, int escolhido[]) {
   int usado[MAX] = {0}, total = 0, restante = cap;
   for (int k = 0; k < n; k++) {
      int melhor = -1;
      for (int i = 0; i < n; i++)
         if (!usado[i] && custo[i] <= restante && (melhor == -1 || valor[i] > valor[melhor]))
            melhor = i;
      if (melhor == -1) break;
      usado[melhor] = 1;
      restante -= custo[melhor];
      total += valor[melhor];
   }
   for (int i = 0; i < n; i++) escolhido[i] = usado[i];
   return total;
}

void mostra (const char *rotulo, int n, int v[], int escolhido[], int total) {
   printf ("   %s:", rotulo);
   for (int i = 0; i < n; i++)
      if (escolhido[i]) printf (" %d", v[i]);
   printf (" -> total %d\n", total);
}

void exercicio_8_1 (void) {
   int caixas[] = {6, 5, 5};
   int n = 3, cap = 10, esc[MAX];
   printf ("8.1) Caminhao de capacidade %d, caixas 6, 5 e 5 (pega sempre a maior que cabe)\n", cap);
   mostra ("guloso", n, caixas, esc, guloso (n, caixas, caixas, cap, esc));
   mostra ("otimo ", n, caixas, esc, mochila (n, caixas, caixas, cap, esc));
   printf ("   O guloso NAO garante a solucao otima.\n\n");
}

void exercicio_8_2 (void) {
   int dias[] = {5, 4, 3};
   int pontos[] = {10, 8, 7};
   int n = 3, cap = 7, esc[MAX];
   printf ("8.2) Viagem de %d dias: atracoes (5 dias, 10 pts), (4 dias, 8 pts), (3 dias, 7 pts)\n", cap);
   mostra ("guloso (pontos)", n, pontos, esc, guloso (n, dias, pontos, cap, esc));
   mostra ("otimo  (pontos)", n, pontos, esc, mochila (n, dias, pontos, cap, esc));
   printf ("   O guloso NAO garante a solucao otima.\n\n");
}

void exercicio_8_3_a_8_5 (void) {
   printf ("8.3) Quicksort e guloso? Nao: e divisao e conquista.\n");
   printf ("8.4) Pesquisa em largura e gulosa? Sim: sempre expande o vizinho mais proximo.\n");
   printf ("8.5) Dijkstra e guloso? Sim: sempre processa o no mais barato ainda nao processado.\n\n");
}

int dist[MAX][MAX], melhor_custo, melhor_rota[MAX], rota[MAX], usado[MAX], rotas_testadas;

void permuta (int n, int k, int custo) {
   if (custo >= melhor_custo) return;
   if (k == n) {
      rotas_testadas++;
      custo += dist[rota[n - 1]][rota[0]];
      if (custo < melhor_custo) {
         melhor_custo = custo;
         memcpy (melhor_rota, rota, sizeof rota);
      }
      return;
   }
   for (int c = 1; c < n; c++)
      if (!usado[c]) {
         usado[c] = 1;
         rota[k] = c;
         permuta (n, k + 1, custo + dist[rota[k - 1]][c]);
         usado[c] = 0;
      }
}

void exercicio_8_6 (void) {
   int d[5][5] = {
      {0, 2, 9, 10, 7}, {2, 0, 6, 4, 3}, {9, 6, 0, 8, 5}, {10, 4, 8, 0, 6}, {7, 3, 5, 6, 0}
   };
   int n = 5;
   for (int i = 0; i < n; i++)
      for (int j = 0; j < n; j++) dist[i][j] = d[i][j];
   melhor_custo = 1 << 30;
   memset (usado, 0, sizeof usado);
   rota[0] = 0;
   usado[0] = 1;
   permuta (n, 1, 0);
   printf ("8.6) Carteiro entregando em varias casas = caixeiro viajante -> NP-completo\n");
   printf ("   Com %d casas: melhor rota", n);
   for (int i = 0; i < n; i++) printf (" %d", melhor_rota[i]);
   printf (" 0, custo %d\n", melhor_custo);
   long fat = 1;
   for (int i = 2; i <= 20; i++) fat *= i;
   printf ("   Com 20 casas a forca bruta teria ate 20! = %ld rotas\n\n", fat);
}

void exercicio_8_7 (void) {
   int n = 6;
   int adj[6][6] = {
      {0, 1, 1, 1, 0, 0}, {1, 0, 1, 1, 0, 0}, {1, 1, 0, 1, 1, 0},
      {1, 1, 1, 0, 0, 1}, {0, 0, 1, 0, 0, 1}, {0, 0, 0, 1, 1, 0}
   };
   int melhor = 0, tam_melhor = 0;
   for (int m = 1; m < (1 << n); m++) {
      int ok = 1, tam = 0;
      for (int i = 0; i < n && ok; i++) {
         if (!(m & (1 << i))) continue;
         tam++;
         for (int j = i + 1; j < n; j++)
            if ((m & (1 << j)) && !adj[i][j]) { ok = 0; break; }
      }
      if (ok && tam > tam_melhor) { tam_melhor = tam; melhor = m; }
   }
   printf ("8.7) Maior grupo onde todos se conhecem (clique maximo) -> NP-completo\n");
   printf ("   Testando os 2^%d subconjuntos: clique de tamanho %d = {", n, tam_melhor);
   for (int i = 0; i < n; i++)
      if (melhor & (1 << i)) printf (" %d", i);
   printf (" }\n\n");
}

int colore (int adj[][7], int n, int cor[], int k, int v) {
   if (v == n) return 1;
   for (int c = 0; c < k; c++) {
      int ok = 1;
      for (int u = 0; u < v; u++)
         if (adj[v][u] && cor[u] == c) { ok = 0; break; }
      if (ok) {
         cor[v] = c;
         if (colore (adj, n, cor, k, v + 1)) return 1;
      }
   }
   return 0;
}

void exercicio_8_8 (void) {
   const char *estados[] = {"SP", "RJ", "MG", "ES", "PR", "SC", "RS"};
   int n = 7, adj[7][7] = {{0}}, cor[7];
   int pares[][2] = {{0, 1}, {0, 2}, {0, 4}, {1, 2}, {1, 3}, {2, 3}, {4, 5}, {5, 6}};
   for (int i = 0; i < 8; i++)
      adj[pares[i][0]][pares[i][1]] = adj[pares[i][1]][pares[i][0]] = 1;
   int k = 1;
   while (!colore (adj, n, cor, k, 0)) k++;
   printf ("8.8) Colorir um mapa com o menor numero de cores -> NP-completo\n");
   printf ("   Sudeste + Sul precisa de %d cores:", k);
   for (int i = 0; i < n; i++) printf (" %s=%d", estados[i], cor[i]);
   printf ("\n");
}

int main (void) {
   exercicio_8_1 ();
   exercicio_8_2 ();
   exercicio_8_3_a_8_5 ();
   exercicio_8_6 ();
   exercicio_8_7 ();
   exercicio_8_8 ();
   return 0;
}
