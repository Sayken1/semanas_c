#include "a1.h"

/* Regra: codigo valido tem 4 digitos (1000 a 9999).
   Cadastrado: devolve o preco. Valido mas nao cadastrado: 0. Invalido: -1 */
float preco_do_produto(int codigo) {
    if (codigo < 1000 || codigo > 9999) return -1;
    switch (codigo) {
        case 1001: return 6.49;   /* Arroz 1 kg */
        case 1002: return 8.99;   /* Feijao 1 kg */
        case 2001: return 4.79;   /* Leite 1 L */
        case 3001: return 7.50;   /* Pao de forma */
        default: return 0;
    }
}
