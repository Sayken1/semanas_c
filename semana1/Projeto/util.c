#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include "util.h"

int adicionar_livro(Livro **livros, int *qtd, int *cap, Livro novo) {
    if (*qtd >= *cap) {
        int nova_cap = (*cap == 0) ? CAP_INICIAL : *cap * 2;
        Livro *p = realloc(*livros, nova_cap * sizeof(Livro));
        if (p == NULL) {
            return -1;
        }
        *livros = p;
        *cap = nova_cap;
    }
    (*livros)[*qtd] = novo;
    (*qtd)++;
    return 0;
}
