#include "a1.h"

/* Regra: venda no fiado com preco de atacado (10% a menos a partir de
   5 unidades) e limite de R$ 200 por cliente.
   Se a divida mais a compra couber no limite: libera (1) e soma a compra
   na divida. Se nao couber: recusa (0) e a divida nao muda.
   Preco ou quantidade <= 0, ou divida negativa: -1 */
int vender_fiado(float *divida, float preco, int qtd) {
    if (preco <= 0 || qtd <= 0 || *divida < 0) return -1;
    float total = preco * qtd;
    if (qtd >= 5) total = total * 0.90;
    if (*divida + total > 200) return 0;
    *divida = *divida + total;
    return 1;
}
