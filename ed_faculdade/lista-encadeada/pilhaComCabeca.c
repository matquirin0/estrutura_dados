#include <stdio.h>
#include <stdlib.h>

typedef struct cel {
    int valor;
    struct cel *seg;
} celula;

void Empilha (int y, celula *cabeca) {
    celula *nova = malloc (sizeof (celula));
    nova->valor = y;
    nova->seg = cabeca->seg;
    cabeca->seg = nova;
}

int Desempilha (celula *cabeca) {
    int x; celula *q;
    q = cabeca -> seg;
    x = q -> valor;
    cabeca -> seg = q -> seg;
    free (q);
    return x;
}

int main (void) {
    celula *cabeca = malloc(sizeof(celula));
    int n;

    cabeca -> seg = NULL;

    printf ("Digite um número natural: ");
    scanf ("%d", &n);

    do {
        Empilha (n % 2, cabeca);
        n = n / 2;
    } while (n > 0);

    while (cabeca -> seg != NULL) {
        printf("%d", Desempilha(cabeca));
    }
    printf ("\n");

    return 0;
}