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

int nota_valida(float nota) {
    return nota >= 0.0f && nota <= 10.0f;
}

void tirar_enter(char *s) {
    int n = (int)strlen(s);
    while (n > 0 && (s[n - 1] == '\n' || s[n - 1] == '\r')) {
        s[n - 1] = '\0';
        n--;
    }
}

int texto_vazio(const char *s) {
    for (int i = 0; s[i] != '\0'; i++) {
        if (!isspace((unsigned char)s[i])) {
            return 0;
        }
    }
    return 1;
}

void copiar_texto(char *dest, const char *src, int tam) {
    int i;
    for (i = 0; i < tam - 1 && src[i] != '\0'; i++) {
        dest[i] = src[i];
    }
    dest[i] = '\0';
}

int parse_inteiro(const char *s, int *valor) {
    char *fim;
    long v = strtol(s, &fim, 10);
    if (fim == s) {
        return 0; /* nenhum digito */
    }
    while (isspace((unsigned char)*fim)) {
        fim++;
    }
    if (*fim != '\0' || v > INT_MAX || v < INT_MIN) {
        return 0;
    }
    *valor = (int)v;
    return 1;
}

int parse_nota(const char *s, float *nota) {
    char copia[32];
    char *fim;
    float v;

    if (strlen(s) >= sizeof(copia)) {
        return 0;
    }
    strcpy(copia, s);
    for (int i = 0; copia[i] != '\0'; i++) {
        if (copia[i] == ',') {
            copia[i] = '.';
        }
    }
    v = strtof(copia, &fim);
    if (fim == copia) {
        return 0;
    }
    while (isspace((unsigned char)*fim)) {
        fim++;
    }
    if (*fim != '\0' || !nota_valida(v)) {
        return 0;
    }
    *nota = v;
    return 1;
}
