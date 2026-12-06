#include <stdio.h>
#include <stdlib.h>

typedef struct cel {
    int valor;
    struct cel *seg;
} celula;

void Insere (int y, celula **inicio, celula **fim) {
    celula *nova = malloc (sizeof (celula));
    nova->valor = y;
    nova->seg = NULL;

    if (*fim == NULL)
        *inicio = nova;
    else
        (*fim)->seg = nova;

    *fim = nova;
}

void Remove (celula **inicio, celula **fim) {
    celula *p = *inicio;
    *inicio = p->seg;

    if (*inicio == NULL)
        *fim = NULL;

    free (p);
}

void Imprime (celula *inicio) {
    celula *p;
    for (p = inicio; p != NULL; p = p->seg)
        printf ("%d ", p->valor);
    printf ("\n");
}

int main (void) {
    celula *inicio = NULL;
    celula *fim = NULL;

    Insere (10, &inicio, &fim);
    Insere (20, &inicio, &fim);
    Insere (30, &inicio, &fim);
    Imprime (inicio);

    Remove (&inicio, &fim);
    Imprime (inicio);

    while (inicio != NULL)
        Remove (&inicio, &fim);

    return 0;
}