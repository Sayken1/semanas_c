#include "a1.h"
#include "testes.h"

int main() {
    verifica_float(preco_do_produto(1002), 8.99, "comum: feijao");
    verifica_float(preco_do_produto(1001), 6.49, "arroz");
    verifica_float(preco_do_produto(2001), 4.79, "leite");
    verifica_float(preco_do_produto(3001), 7.50, "pao de forma");
    verifica_int((int)preco_do_produto(7777), 0, "valido nao cadastrado");
    verifica_int((int)preco_do_produto(1000), 0, "borda: menor codigo valido");
    verifica_int((int)preco_do_produto(9999), 0, "borda: maior codigo valido");
    verifica_int((int)preco_do_produto(999), -1, "borda: abaixo da faixa");
    verifica_int((int)preco_do_produto(10000), -1, "borda: acima da faixa");
    verifica_int((int)preco_do_produto(-1001), -1, "invalido: negativo");

    return resumo();
}
