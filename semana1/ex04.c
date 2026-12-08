#include "a1.h"

/* Regra: troco = pago - total, arredondado PARA BAIXO de 5 em 5 centavos
   (o caixa nao tem moedas de 1 centavo).
   Pagou menos que o total: -1. Total zero ou negativo: -1 */
float troco(float pago, float total) {
    if (total <= 0) return -1;
    if (pago < total) return -1;
    int centavos = (int)((pago - total) * 100 + 0.5);
    centavos = centavos - centavos % 5;
    return centavos / 100.0;
}
