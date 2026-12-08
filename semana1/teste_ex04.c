#include "a1.h"
#include "testes.h"

int main() {
    verifica_float(troco(20.00, 13.42), 6.55, "comum: 6,58 vira 6,55");
    verifica_float(troco(10.00, 7.00), 3.00, "troco exato");
    verifica_float(troco(10.00, 10.00), 0, "borda: pagou exato");
    verifica_float(troco(10.00, 9.99), 0, "borda: 1 centavo some");
    verifica_float(troco(10.00, 9.95), 0.05, "borda: 5 centavos");
    verifica_float(troco(10.00, 9.96), 0, "borda: 4 centavos some");
    verifica_float(troco(10.00, 9.94), 0.05, "6 centavos vira 5");
    verifica_int((int)troco(10.00, 12.00), -1, "invalido: pagou menos");
    verifica_int((int)troco(10.00, 0), -1, "invalido: total zero");
    verifica_int((int)troco(10.00, -5.00), -1, "invalido: total negativo");

    return resumo();
}
