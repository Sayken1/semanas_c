#include <stdio.h>
#include <string.h>
#include "testes.h"

int total_testes = 0;
int total_falhas = 0;

void verifica_int(int obtido, int esperado, char *descricao) {
    total_testes++;
    if (obtido == esperado) {
        printf("[OK]    %s\n", descricao);
    } else {
        printf("[FALHA] %s (esperado %d, obtido %d)\n", descricao, esperado, obtido);
        total_falhas++;
    }
}

void verifica_str(char *obtido, char *esperado, char *descricao) {
    total_testes++;
    if (strcmp(obtido, esperado) == 0) {
        printf("[OK]    %s\n", descricao);
    } else {
        printf("[FALHA] %s (esperado \"%s\", obtido \"%s\")\n", descricao, esperado, obtido);
        total_falhas++;
    }
}

/* compara numeros com virgula aceitando diferenca de ate 0.01 */
void verifica_float(float obtido, float esperado, char *descricao) {
    float diferenca = obtido - esperado;
    if (diferenca < 0) {
        diferenca = -diferenca;
    }
    total_testes++;
    if (diferenca <= 0.01) {
        printf("[OK]    %s\n", descricao);
    } else {
        printf("[FALHA] %s (esperado %.2f, obtido %.2f)\n", descricao, esperado, obtido);
        total_falhas++;
    }
}

int resumo() {
    printf("\n%d testes, %d falhas\n", total_testes, total_falhas);
    return total_falhas;
}
