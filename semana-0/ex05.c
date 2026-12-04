#include "a1.h"

/* Regra: promocao "leve 3, pague 2" - a cada 3 unidades, 1 sai de graca.
   Devolve o total a pagar. Preco ou quantidade <= 0: -1 */
float total_promocao(float preco, int qtd) {
    if (preco <= 0 || qtd <= 0) return -1;
    int gratis = qtd / 3;
    return (qtd - gratis) * preco;
}
