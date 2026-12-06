#include <stdio.h>

#define FILMES 5

double media (double v[], int n) {
   double s = 0;
   for (int i = 0; i < n; i++) s += v[i];
   return s / n;
}

double distancia (double a[], double b[], int n) {
   double s = 0;
   for (int i = 0; i < n; i++) s += (a[i] - b[i]) * (a[i] - b[i]);
   double x = s > 1 ? s / 2 : 1;
   for (int k = 0; k < 50; k++) x = (x + s / x) / 2;
   return s == 0 ? 0 : x;
}

void normaliza (double v[], double out[], int n) {
   double m = media (v, n);
   for (int i = 0; i < n; i++) out[i] = v[i] - m;
}

void exercicio_10_1 (void) {
   double joao[FILMES] = {5, 5, 5, 4, 5};
   double maria[FILMES] = {4, 4, 4, 3, 4};
   double nj[FILMES], nm[FILMES];
   normaliza (joao, nj, FILMES);
   normaliza (maria, nm, FILMES);
   printf ("10.1) Joao e generoso, Maria e exigente (sempre 1 ponto a menos). Mesmo gosto, escalas diferentes.\n");
   printf ("   Distancia sem normalizar: %.2f\n", distancia (joao, maria, FILMES));
   printf ("   Distancia normalizada (nota - media do usuario): %.2f\n", distancia (nj, nm, FILMES));
   printf ("   Solucao: normalizacao.\n\n");
}

void exercicio_10_2 (void) {
   double notas[] = {5, 4, 3, 2, 3};
   double pesos[] = {3, 1, 1, 1, 1};
   const char *vizinhos[] = {"influenciador", "ana", "bia", "caio", "davi"};
   double soma = 0, soma_pesos = 0;
   printf ("10.2) Influenciadores contam mais: media ponderada das notas dos vizinhos\n");
   for (int i = 0; i < 5; i++) {
      printf ("   %-14s nota %.0f peso %.0f\n", vizinhos[i], notas[i], pesos[i]);
      soma += notas[i] * pesos[i];
      soma_pesos += pesos[i];
   }
   printf ("   Media simples: %.2f | Media ponderada: %.2f\n\n", media (notas, 5), soma / soma_pesos);
}

long raiz_inteira (long n) {
   long r = 0;
   while ((r + 1) * (r + 1) <= n) r++;
   return r;
}

void exercicio_10_3 (void) {
   long usuarios = 100000000;
   printf ("10.3) Usar 5 vizinhos com milhoes de usuarios e pouco.\n");
   printf ("   Regra pratica: k = raiz(N). Com N = %ld, k = %ld vizinhos.\n",
           usuarios, raiz_inteira (usuarios));
}

int main (void) {
   exercicio_10_1 ();
   exercicio_10_2 ();
   exercicio_10_3 ();
   return 0;
}
