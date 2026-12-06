#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void InverteLetras (char s[]) {
   int n = strlen (s);
   char *pilha = malloc (n + 1);
   int t = 0, k = 0;
   for (int i = 0; i <= n; i++) {
      if (s[i] == ' ' || s[i] == '\0') {
         while (t > 0) s[k++] = pilha[--t];
         if (s[i] == ' ') s[k++] = ' ';
      } else {
         pilha[t++] = s[i];
      }
   }
   free (pilha);
}

int ValorPosfixa (char posf[], int val[], int *erro) {
   int n = strlen (posf);
   int *pilha = malloc (n * sizeof (int));
   int t = 0;
   *erro = 0;
   for (int i = 0; posf[i] != '\0'; i++) {
      char c = posf[i];
      if (c >= 'A' && c <= 'Z') {
         pilha[t++] = val[c - 'A'];
      } else {
         int b = pilha[--t];
         int a = pilha[--t];
         switch (c) {
            case '+': pilha[t++] = a + b; break;
            case '-': pilha[t++] = a - b; break;
            case '*': pilha[t++] = a * b; break;
            case '/':
               if (b == 0) {
                  *erro = 1;
                  free (pilha);
                  return 0;
               }
               pilha[t++] = a / b;
               break;
         }
      }
   }
   int x = pilha[0];
   free (pilha);
   return x;
}

struct cel {
   int valor;
   struct cel *seg;
};
typedef struct cel celula;

void Empilha (int y, celula **p) {
   celula *nova = malloc (sizeof (celula));
   nova->valor = y;
   nova->seg = *p;
   *p = nova;
}

int Desempilha (celula **p) {
   celula *q = *p;
   int x = q->valor;
   *p = q->seg;
   free (q);
   return x;
}

int PilhaVazia (celula *p) {
   return p == NULL;
}

int main (void) {
   char s[] = "AMU MEGASNEM ATERCES";
   InverteLetras (s);
   printf ("6.1.2  %s\n", s);

   int val[26] = {0}, erro, x;
   val['A' - 'A'] = 2; val['B' - 'A'] = 3; val['C' - 'A'] = 4; val['D' - 'A'] = 0;
   x = ValorPosfixa ("AB+C*", val, &erro);
   printf ("6.3.7  AB+C* com A=2 B=3 C=4 vale %d\n", x);
   x = ValorPosfixa ("AD/", val, &erro);
   printf ("       AD/ com D=0: %s\n", erro ? "erro, divisao por zero" : "ok");

   celula *p = NULL;
   for (int i = 1; i <= 4; i++) Empilha (i, &p);
   printf ("6.4.1  pilha sem cabeca:");
   while (!PilhaVazia (p)) printf (" %d", Desempilha (&p));
   printf ("\n");
   return 0;
}
