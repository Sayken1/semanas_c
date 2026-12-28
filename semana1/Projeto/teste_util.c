#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "testes.h"
#include "util.h"

static Livro novo_livro(const char *titulo, float nota, const char *resenha) {
    Livro l;
    strcpy(l.titulo, titulo);
    l.nota = nota;
    strcpy(l.resenha, resenha);
    return l;
}

int main(void) {
    Livro *lista = NULL;
    int qtd = 0, cap = 0;

    /* adicionar_livro: passa da capacidade inicial */
    for (int i = 1; i <= 5; i++) {
        char nome[20];
        sprintf(nome, "Livro %d", i);
        adicionar_livro(&lista, &qtd, &cap, novo_livro(nome, (float)i, "ok"));
    }
    verifica_int(qtd, 5, "adicionar 5 livros");
    verifica_int(cap >= 5, 1, "capacidade cresceu");
    verifica_str(lista[0].titulo, "Livro 1", "primeiro livro");
    verifica_str(lista[4].titulo, "Livro 5", "ultimo livro");

    free(lista);
    return resumo();
}
