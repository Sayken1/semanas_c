#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "util.h"

int main(void) {
    Livro *livros = NULL;
    int qtd = 0;
    int cap = 0;

    /* 5 livros: passa da capacidade inicial (2), entao o vetor cresce */
    for (int i = 1; i <= 5; i++) {
        Livro l;
        sprintf(l.titulo, "Livro %d", i);
        l.nota = i * 1.5f;
        strcpy(l.resenha, "texto de teste");
        if (adicionar_livro(&livros, &qtd, &cap, l) != 0) {
            printf("Sem memoria.\n");
            free(livros);
            return 1;
        }
    }

    for (int i = 0; i < qtd; i++) {
        printf("%d. %s - nota %.1f\n", i + 1, livros[i].titulo, livros[i].nota);
    }
    printf("%d livros, capacidade %d\n", qtd, cap);

    free(livros);
    return 0;
}
