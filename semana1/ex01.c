#include "a1.h"

/* Regra: preco normal ate 4 unidades; a partir de 5 unidades,
   cada unidade sai 10% mais barata. Preco ou quantidade <= 0: -1 */
float total_compra(float preco, int qtd) {
    if (preco <= 0 || qtd <= 0) return -1;
    if (qtd >= 5) return preco * 0.90 * qtd;
    return preco * qtd;
}
