#include "a1.h"
#include "testes.h"

int main() {
    float d;

    d = 30;
    verifica_int(vender_fiado(&d, 15, 2), 1, "exemplo 1: liberada");
    verifica_float(d, 60.00, "exemplo 1: divida vira 60");

    d = 170;
    verifica_int(vender_fiado(&d, 10, 4), 0, "exemplo 2: recusada");
    verifica_float(d, 170.00, "recusada: divida nao muda");

    d = 0;
    verifica_int(vender_fiado(&d, 10, 5), 1, "borda: 5 unidades com desconto");
    verifica_float(d, 45.00, "5 unidades: 50 - 10% = 45");

    d = 0;
    verifica_int(vender_fiado(&d, 10, 4), 1, "borda: 4 unidades sem desconto");
    verifica_float(d, 40.00, "4 unidades: 40");

    d = 150;
    verifica_int(vender_fiado(&d, 10, 5), 1, "borda: fecha exatamente em 195");
    verifica_float(d, 195.00, "divida 195");

    d = 150;
    verifica_int(vender_fiado(&d, 10, 6), 0, "recusada: 150 + 54 > 200");
    verifica_float(d, 150.00, "recusada: continua 150");

    d = 140;
    verifica_int(vender_fiado(&d, 10, 6), 1, "borda: fecha exatamente em 200");
    verifica_float(d, 194.00, "140 + 54 = 194");

    d = 100;
    verifica_int(vender_fiado(&d, 10, 10), 1, "borda: 100 + 90 = 190");
    d = 200;
    verifica_int(vender_fiado(&d, 5, 4), 0, "divida ja no limite, compra nova recusada");
    verifica_float(d, 200.00, "divida segue 200");

    d = 50;
    verifica_int(vender_fiado(&d, 10, 0), -1, "invalido: quantidade zero");
    verifica_int(vender_fiado(&d, 0, 3), -1, "invalido: preco zero");
    d = -5;
    verifica_int(vender_fiado(&d, 10, 3), -1, "invalido: divida negativa");
    verifica_float(d, -5.00, "invalido: divida nao muda");

    return resumo();
}
