#include <stdio.h>
#include <string.h>
#include "testes.h"

static int total = 0;
static int falhas = 0;

void verifica_int(int obtido, int esperado, const char *descricao) {
    total++;
    if (obtido == esperado) {
        printf("[OK]    %s\n", descricao);
    } else {
        falhas++;
        printf("[FALHA] %s (esperado %d, obtido %d)\n", descricao, esperado, obtido);
    }
}

void verifica_str(const char *obtido, const char *esperado, const char *descricao) {
    total++;
    if (strcmp(obtido, esperado) == 0) {
        printf("[OK]    %s\n", descricao);
    } else {
        falhas++;
        printf("[FALHA] %s (esperado \"%s\", obtido \"%s\")\n", descricao, esperado, obtido);
    }
}

void verifica_float(float obtido, float esperado, const char *descricao) {
    float diferenca = obtido - esperado;
    if (diferenca < 0) {
        diferenca = -diferenca;
    }
    total++;
    if (diferenca <= 0.01) {
        printf("[OK]    %s\n", descricao);
    } else {
        falhas++;
        printf("[FALHA] %s (esperado %.2f, obtido %.2f)\n", descricao, esperado, obtido);
    }
}

int resumo(void) {
    printf("\n%d testes, %d falhas\n", total, falhas);
    return falhas;
}


