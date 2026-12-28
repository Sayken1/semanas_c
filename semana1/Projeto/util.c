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

/* Formato do arquivo: 3 linhas por livro (titulo, nota, resenha). */
int salvar_livros(const char *arquivo, Livro livros[], int qtd) {
    FILE *f = fopen(arquivo, "w");
    if (f == NULL) {
        return -1;
    }
    for (int i = 0; i < qtd; i++) {
        fprintf(f, "%s\n%.2f\n%s\n", livros[i].titulo, livros[i].nota, livros[i].resenha);
    }
    fclose(f);
    return qtd;
}

int carregar_livros(const char *arquivo, Livro **livros, int *qtd, int *cap) {
    FILE *f = fopen(arquivo, "r");
    char t[512], n[512], r[512];
    int carregados = 0;

    if (f == NULL) {
        return -1;
    }
    while (fgets(t, sizeof(t), f) != NULL && fgets(n, sizeof(n), f) != NULL) {
        Livro l;
        float nota;
        if (fgets(r, sizeof(r), f) == NULL) {
            r[0] = '\0';
        }
        tirar_enter(t);
        tirar_enter(n);
        tirar_enter(r);
        if (texto_vazio(t) || !parse_nota(n, &nota)) {
            continue; /* registro estragado: pula */
        }
        copiar_texto(l.titulo, t, TAM_TITULO);
        l.nota = nota;
        copiar_texto(l.resenha, r, TAM_RESENHA);
        if (adicionar_livro(livros, qtd, cap, l) != 0) {
            fclose(f);
            return -1;
        }
        carregados++;
    }
    fclose(f);
    return carregados;
}

static void minusculas(char *dest, const char *src, int tam) {
    int i;
    for (i = 0; i < tam - 1 && src[i] != '\0'; i++) {
        dest[i] = (char)tolower((unsigned char)src[i]);
    }
    dest[i] = '\0';
}

int buscar_titulo(Livro livros[], int qtd, const char *trecho, int achados[]) {
    char busca[512];
    char titulo[TAM_TITULO];
    int n = 0;

    if (texto_vazio(trecho)) {
        return -1;
    }
    minusculas(busca, trecho, sizeof(busca));
    for (int i = 0; i < qtd; i++) {
        minusculas(titulo, livros[i].titulo, sizeof(titulo));
        if (strstr(titulo, busca) != NULL) {
            achados[n] = i;
            n++;
        }
    }
    return n;
}

int remover_livro(Livro livros[], int *qtd, int pos) {
    if (pos < 0 || pos >= *qtd) {
        return -1;
    }
    for (int i = pos; i < *qtd - 1; i++) {
        livros[i] = livros[i + 1];
    }
    (*qtd)--;
    return 0;
}

float media_notas(Livro livros[], int qtd) {
    float soma = 0;
    if (qtd <= 0) {
        return 0;
    }
    for (int i = 0; i < qtd; i++) {
        soma += livros[i].nota;
    }
    return soma / qtd;
}
