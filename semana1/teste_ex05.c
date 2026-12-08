#include "a1.h"
#include "testes.h"

int main() {
    verifica_float(total_promocao(3.00, 5), 12.00, "comum: 5 a R$ 3,00");
    verifica_float(total_promocao(3.00, 9), 18.00, "9 unidades");
    verifica_float(total_promocao(3.00, 1), 3.00, "1 unidade");
    verifica_float(total_promocao(3.00, 2), 6.00, "borda: 2 unidades, normal");
    verifica_float(total_promocao(3.00, 3), 6.00, "borda: 3 unidades, paga 2");
    verifica_float(total_promocao(3.00, 4), 9.00, "4 unidades");
    verifica_int((int)total_promocao(3.00, 0), -1, "invalido: quantidade zero");
    verifica_int((int)total_promocao(3.00, -3), -1, "invalido: quantidade negativa");
    verifica_int((int)total_promocao(0, 3), -1, "invalido: preco zero");

    return resumo();
}
