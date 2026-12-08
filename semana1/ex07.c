#include "a1.h"

/* Regra: forma 1 = Pix (5% de desconto), 2 = debito (valor normal),
   3 = credito (3% a mais). Devolve o valor a pagar.
   Forma que nao existe ou total <= 0: -1 */
float valor_pagamento(float total, int forma) {
    if (total <= 0) return -1;
    switch (forma) {
        case 1: return total * 0.95;
        case 2: return total;
        case 3: return total * 1.03;
        default: return -1;
    }
}
