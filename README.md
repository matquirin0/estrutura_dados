# Estrutura de Dados

Aqui ficam os códigos da matéria de Estrutura de Dados da Fatec São José dos Campos e os exercícios de dois livros de algoritmos que resolvi em C.
Pra compilar qualquer arquivo:

```
gcc -std=c99 arquivo.c -o arquivo
```

## ed_faculdade

A prova foi uma validação oral sobre três assuntos:
- lista encadeada, com fila sem cabeça e pilha com cabeça
- ordenação
- árvore binária (inserir, percorrer e remover a raiz)

Na pasta `lista-encadeada` estão a fila (`filaSemCabeca.c`), que guarda um ponteiro pro início e outro pro fim, e a pilha (`pilhaComCabeca.c`). Pra pilha usei o exemplo de converter um número pra binário: vai empilhando o resto da divisão por 2 e no final desempilha tudo.
Em `ordenacao` tem seleção, inserção, shellsort, mergesort e quicksort, um por arquivo. Uma coisa que vale lembrar é que o mergesort trabalha com o intervalo v[p..r-1] e o quicksort com v[p..r], então a chamada inicial muda de um pro outro. O merge divide no meio e deixa o trabalho pesado pra intercalação. No quick é ao contrário, a separação vem antes da recursão.
A `arvore.c` faz a inserção, o percurso em ordem (e-r-d) e a remoção da raiz. Quando a raiz tem filho esquerdo, quem ocupa o lugar dela é o maior nó da subárvore esquerda.
## ed_algoritmos_em_c_ime

A referência bibliográfica para a matéria é o livro Algoritmos em linguagem C, do Paulo Feofiloff (IME-USP).
São 306 exercícios nos capítulos e mais 56 nos apêndices, então não fiz todos. Escolhi os que pedem código nos assuntos da matéria (recursão, listas, filas, pilhas, busca binária, ordenação, heap, enumeração e árvores) e deu 79. Ficaram de fora os de "critique o código" e "mostre que", e também o capítulo de busca de palavras.

## ed_livro_entendendo_algoritmos

Entendendo Algoritmos, do Aditya Bhargava, explica os algoritmos com bastante desenho e os códigos dele são em Python. Usei como treino: pegar os exercícios e fazer em C.
A 1ª edição tem 48 exercícios, do capítulo 1 ao 10 (o 11 não tem nenhum). Muitos são teóricos, do tipo "qual o Big O disso". Nesses fiz um programa que mostra a resposta na prática, contando os passos ou comparando com a solução ótima.