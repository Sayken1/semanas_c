#include "a1.h"

/* Regra: a vista (1 parcela) sempre pode. Em 2 ou 3 parcelas sem juros,
   so para compras a partir de R$ 100. Devolve o valor de cada parcela.
   Mais de 3 parcelas, menos de 1, total <= 0 ou parcelamento nao
   permitido: -1 */
float valor_parcela(float total, int parcelas) {
    if (total <= 0 || parcelas < 1 || parcelas > 3) return -1;
    if (parcelas > 1 && total < 100) return -1;
    if (parcelas == 1) return total;
    return total / parcelas;
}
