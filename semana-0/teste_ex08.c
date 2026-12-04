#include "a1.h"
#include "testes.h"

int main() {
    int a[] = {10, 2, 7, 1};
    int b[] = {15, 9, 4};
    int c[] = {5, 5, 5};
    int d[] = {4};
    int e[] = {5};
    int f[] = {6};
    verifica_int(itens_em_falta(a, 4, 5), 2, "exemplo 1: minimo 5");
    verifica_int(itens_em_falta(b, 3, 10), 2, "exemplo 2: minimo 10");
    verifica_int(itens_em_falta(c, 3, 5), 0, "borda: todos exatamente no minimo");
    verifica_int(itens_em_falta(d, 1, 5), 1, "borda: 1 abaixo do minimo");
    verifica_int(itens_em_falta(e, 1, 5), 0, "borda: 1 no minimo");
    verifica_int(itens_em_falta(f, 1, 5), 0, "borda: 1 acima do minimo");
    verifica_int(itens_em_falta(a, 0, 5), 0, "invalido: lista vazia");

    return resumo();
}
