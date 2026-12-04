#include "a1.h"
#include "testes.h"

int main() {
    verifica_float(frete(2), 0, "comum: 2 km gratis");
    verifica_float(frete(5), 4.00, "comum: 5 km");
    verifica_float(frete(0), 0, "zero km");
    verifica_float(frete(3), 0, "borda: 3 km ainda gratis");
    verifica_float(frete(3.5), 1.00, "borda: logo acima de 3 km");
    verifica_float(frete(15), 24.00, "borda: 15 km ainda entrega");
    verifica_int((int)frete(15.5), -1, "borda: acima de 15 km");
    verifica_int((int)frete(-1), -1, "invalido: km negativo");

    return resumo();
}
