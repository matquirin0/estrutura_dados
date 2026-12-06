#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define TAM 10

int f_um (int x) { (void) x; return 1; }
int f_aleatorio (int x) { (void) x; return rand (); }
int f_proximo_vazio (int x) { static int prox = 0; (void) x; return prox++; }
int f_tamanho (const char *s) { return (int) strlen (s); }

void testa_consistencia (const char *nome, int (*f) (int)) {
   int a = f (42), b = f (42);
   printf ("   %-20s f(42)=%d, f(42)=%d -> %s\n", nome, a, b,
           a == b ? "consistente" : "NAO consistente");
}

int hash_a (const char *s) { (void) s; return 1; }

int hash_b (const char *s) { return (int) strlen (s) % TAM; }

int hash_c (const char *s) { return (tolower (s[0]) - 'a') % TAM; }

int hash_d (const char *s) {
   static const int primos[26] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41,
                                  43, 47, 53, 59, 61, 67, 71, 73, 79, 83, 89, 97, 101};
   int soma = 0;
   for (int i = 0; s[i] != '\0'; i++)
      if (isalpha ((unsigned char) s[i]))
         soma += primos[tolower (s[i]) - 'a'];
   return soma % TAM;
}

void testa_distribuicao (const char *titulo, const char *chaves[], int n) {
   int (*funcoes[4]) (const char *) = {hash_a, hash_b, hash_c, hash_d};
   const char *nomes = "ABCD";
   printf ("%s\n", titulo);
   for (int f = 0; f < 4; f++) {
      int ocupado[TAM] = {0}, colisoes = 0;
      printf ("   funcao %c:", nomes[f]);
      for (int i = 0; i < n; i++) {
         int pos = funcoes[f] (chaves[i]);
         printf (" %s->%d", chaves[i], pos);
         if (ocupado[pos]) colisoes++;
         ocupado[pos] = 1;
      }
      printf ("  | colisoes: %d\n", colisoes);
   }
   printf ("\n");
}

int main (void) {
   srand ((unsigned) time (NULL));

   printf ("5.1 a 5.4) Uma funcao hash precisa devolver sempre o mesmo valor para a mesma entrada\n");
   testa_consistencia ("5.1 f(x) = 1", f_um);
   testa_consistencia ("5.2 f(x) = rand()", f_aleatorio);
   testa_consistencia ("5.3 proximo vazio", f_proximo_vazio);
   printf ("   %-20s f(\"abc\")=%d, f(\"abc\")=%d -> consistente\n\n", "5.4 f(x) = strlen",
           f_tamanho ("abc"), f_tamanho ("abc"));

   const char *agenda[] = {"Esther", "Ben", "Bob", "Dan"};
   const char *pilhas[] = {"A", "AA", "AAA", "AAAA"};
   const char *livros[] = {"Maus", "Fun Home", "Watchmen"};

   printf ("Funcoes: A = sempre 1 | B = tamanho | C = primeira letra | D = soma de primos por letra\n\n");
   testa_distribuicao ("5.5) Agenda telefonica", agenda, 4);
   testa_distribuicao ("5.6) Tamanhos de pilha", pilhas, 4);
   testa_distribuicao ("5.7) Livros", livros, 3);
   return 0;
}
