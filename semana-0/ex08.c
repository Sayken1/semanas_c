#include "a1.h"

/* Regra: conta quantos produtos estao ABAIXO do estoque minimo.
   Estoque igual ao minimo ainda nao esta em falta. Lista vazia: 0 */
int itens_em_falta(int estoque[], int n, int minimo) {
    int falta = 0;
    for (int i = 0; i < n; i++) {
        if (estoque[i] < minimo) falta++;
    }
    return falta;
}
