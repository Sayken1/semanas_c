#include "a1.h"
#include "testes.h"

int main() {
    verifica_float(total_compra(4.00, 3), 12.00, "comum: 3 a R$ 4,00");
    verifica_float(total_compra(4.00, 1), 4.00, "1 unidade");
    verifica_float(total_compra(4.00, 4), 16.00, "borda: 4 unidades, preco normal");
    verifica_float(total_compra(4.00, 5), 18.00, "borda: 5 unidades, desconto");
    verifica_float(total_compra(4.00, 6), 21.60, "comum atacado: 6 a R$ 4,00");
    verifica_int((int)total_compra(4.00, 0), -1, "invalido: quantidade zero");
    verifica_int((int)total_compra(4.00, -2), -1, "invalido: quantidade negativa");
    verifica_int((int)total_compra(0, 3), -1, "invalido: preco zero");
    verifica_int((int)total_compra(-4.00, 3), -1, "invalido: preco negativo");

    return resumo();
}
