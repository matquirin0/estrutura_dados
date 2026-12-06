#include <stdio.h>
#include <string.h>

char pilha[10][40];
int topo = 0;

void mostra_pilha (void) {
   printf ("   pilha: ");
   for (int i = topo - 1; i >= 0; i--)
      printf ("[%s] ", pilha[i]);
   printf ("\n");
}

void empilha (const char *chamada) {
   strcpy (pilha[topo++], chamada);
   mostra_pilha ();
}

void desempilha (void) {
   topo--;
   mostra_pilha ();
}

void saudacao2 (const char *nome) {
   char chamada[40];
   sprintf (chamada, "saudacao2(%s)", nome);
   empilha (chamada);
   printf ("   como vai, %s?\n", nome);
   desempilha ();
}

void tchau (void) {
   empilha ("tchau()");
   printf ("   ok, tchau!\n");
   desempilha ();
}

void saudacao (const char *nome) {
   char chamada[40];
   sprintf (chamada, "saudacao(%s)", nome);
   empilha (chamada);
   printf ("   ola, %s!\n", nome);
   saudacao2 (nome);
   printf ("   preparando para dizer tchau...\n");
   tchau ();
   desempilha ();
}

void exercicio_3_1 (void) {
   printf ("3.1) saudacao e chamada primeiro e fica pausada enquanto saudacao2 roda;\n");
   printf ("     quando saudacao2 termina, saudacao continua de onde parou.\n");
   saudacao ("maggie");
   printf ("\n");
}

volatile int continuar = 1;

void sem_fim (long nivel) {
   char espaco[1024];
   espaco[0] = (char) nivel;
   if (nivel % 1000 == 0) printf ("   nivel %ld (%d)\n", nivel, espaco[0]);
   if (continuar) sem_fim (nivel + 1);
}

void exercicio_3_2 (int executar) {
   printf ("3.2) Recursao sem caso-base: cada chamada empilha mais memoria\n");
   printf ("     ate a pilha acabar -> estouro de pilha (stack overflow).\n");
   if (executar) sem_fim (0);
   else printf ("     Rode './cap03 estourar' para ver acontecer.\n");
}

int main (int argc, char *argv[]) {
   exercicio_3_1 ();
   exercicio_3_2 (argc > 1 && strcmp (argv[1], "estourar") == 0);
   return 0;
}
