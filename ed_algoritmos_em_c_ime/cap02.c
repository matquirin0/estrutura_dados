#include <stdio.h>

int MaximoI (int v[], int n) {
   int x = v[0];
   for (int j = 1; j < n; j++)
      if (v[j] > x) x = v[j];
   return x;
}

void MaxMinR (int v[], int n, int *max, int *min) {
   if (n == 1) {
      *max = *min = v[0];
      return;
   }
   MaxMinR (v, n - 1, max, min);
   if (v[n-1] > *max) *max = v[n-1];
   if (v[n-1] < *min) *min = v[n-1];
}

int DiferencaMaxMin (int v[], int n) {
   int max, min;
   MaxMinR (v, n, &max, &min);
   return max - min;
}

int SomaPositivos (int v[], int n) {
   if (n == 0) return 0;
   int s = SomaPositivos (v, n - 1);
   if (v[n-1] > 0) s += v[n-1];
   return s;
}

int SomaDigitos (int n) {
   if (n < 10) return n;
   return n % 10 + SomaDigitos (n / 10);
}

int PisoLog (int n) {
   if (n == 1) return 0;
   return 1 + PisoLog (n / 2);
}

long chamadas;

long FibR (int n) {
   chamadas++;
   if (n <= 1) return n;
   return FibR (n - 1) + FibR (n - 2);
}

long FibI (int n) {
   long ant = 0, atual = 1;
   if (n == 0) return 0;
   for (int i = 2; i <= n; i++) {
      long prox = ant + atual;
      ant = atual;
      atual = prox;
   }
   return atual;
}

int EuclidesR (int m, int n) {
   if (m % n == 0) return n;
   return EuclidesR (n, m % n);
}

int multiplicacoes;

long Potencia (long k, int n) {
   if (n == 0) return 1;
   long t = Potencia (k, n / 2);
   t = t * t;
   multiplicacoes++;
   if (n % 2 == 1) {
      t = t * k;
      multiplicacoes++;
   }
   return t;
}

int main (void) {
   int v[] = {7, -3, 12, 5, -8, 4};
   int n = 6;

   printf ("2.2.1  MaximoI = %d\n", MaximoI (v, n));
   printf ("2.3.2  max - min = %d\n", DiferencaMaxMin (v, n));
   printf ("2.3.3  soma dos positivos = %d (com n = 0 a soma vale %d)\n",
           SomaPositivos (v, n), SomaPositivos (v, 0));
   printf ("2.3.4  soma dos digitos de 132 = %d\n", SomaDigitos (132));
   printf ("2.3.5  piso de log2(1000) = %d\n", PisoLog (1000));

   chamadas = 0;
   long fr = FibR (30);
   printf ("2.3.6  F30 recursivo = %ld (%ld chamadas), iterativo = %ld (29 iteracoes)\n",
           fr, chamadas, FibI (30));
   printf ("       A recursiva recalcula os mesmos valores muitas vezes: tempo exponencial.\n");

   printf ("2.3.9  mdc(84, 36) = %d\n", EuclidesR (84, 36));

   multiplicacoes = 0;
   long p = Potencia (3, 20);
   printf ("2.3.10 3^20 = %ld com %d multiplicacoes (cerca de 2 log2 n)\n", p, multiplicacoes);
   return 0;
}
