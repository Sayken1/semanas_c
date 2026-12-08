#include "a1.h"
#include "testes.h"

int main() {
    verifica_int(pode_comprar_fiado(40, 100), 1, "comum: deve 40, compra 100");
    verifica_int(pode_comprar_fiado(180, 30), 0, "comum: estoura o limite");
    verifica_int(pode_comprar_fiado(0, 200), 1, "borda: exatamente 200");
    verifica_int(pode_comprar_fiado(100, 100), 1, "borda: divida+compra = 200");
    verifica_int(pode_comprar_fiado(199.99, 0.01), 1, "borda: fecha em 200");
    verifica_int(pode_comprar_fiado(100, 100.01), 0, "borda: 1 centavo acima");
    verifica_int(pode_comprar_fiado(0, 200.01), 0, "borda: compra acima do limite");
    verifica_int(pode_comprar_fiado(50, 0), -1, "invalido: compra zero");
    verifica_int(pode_comprar_fiado(50, -10), -1, "invalido: compra negativa");
    verifica_int(pode_comprar_fiado(-10, 50), -1, "invalido: divida negativa");

    return resumo();
}
