#include "a1.h"
#include "testes.h"

int main() {
    verifica_float(valor_parcela(120, 3), 40.00, "comum: 120 em 3x");
    verifica_float(valor_parcela(80, 1), 80.00, "a vista abaixo de 100");
    verifica_float(valor_parcela(100, 2), 50.00, "borda: exatamente 100 em 2x");
    verifica_float(valor_parcela(100, 3), 33.33, "borda: exatamente 100 em 3x");
    verifica_int((int)valor_parcela(99.99, 2), -1, "borda: 99,99 nao parcela");
    verifica_int((int)valor_parcela(80, 2), -1, "exemplo 2: 80 em 2x");
    verifica_int((int)valor_parcela(80, 3), -1, "80 em 3x");
    verifica_int((int)valor_parcela(120, 4), -1, "borda: 4 parcelas");
    verifica_int((int)valor_parcela(120, 0), -1, "invalido: 0 parcelas");
    verifica_int((int)valor_parcela(0, 1), -1, "invalido: total zero");

    return resumo();
}
