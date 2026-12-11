#include "combate.h"
#include "testes.h"

/*
 * VALIDO   = caso comum, entrada dentro das regras
 * BORDA    = valor no limite de uma regra
 * INVALIDO = entrada que a funcao deve rejeitar
 */

int main() {

    verifica_int(calcular_dano(14, 1), 13, "dano comum"); // VALIDO
    verifica_int(calcular_dano(20, 7), 13, "dano comum 2"); // VALIDO
    verifica_int(calcular_dano(10, 10), 1, "ataque igual a defesa"); // BORDA
    verifica_int(calcular_dano(5, 8), 1, "defesa maior que ataque"); // VALIDO
    verifica_int(calcular_dano(11, 10), 1, "diferenca de 1"); // BORDA
    verifica_int(calcular_dano(14, 0), 14, "defesa zero"); // BORDA
    verifica_int(calcular_dano(0, 5), -1, "ataque zero"); // INVALIDO
    verifica_int(calcular_dano(-3, 5), -1, "ataque negativo"); // INVALIDO
    verifica_int(calcular_dano(10, -1), -1, "defesa negativa"); // INVALIDO

    verifica_int(resultado_ataque(5), 0, "d20 5: errou"); // VALIDO
    verifica_int(resultado_ataque(15), 1, "d20 15: acertou"); // VALIDO
    verifica_int(resultado_ataque(1), 0, "borda 1"); // BORDA
    verifica_int(resultado_ataque(10), 0, "borda 10"); // BORDA
    verifica_int(resultado_ataque(11), 1, "borda 11"); // BORDA
    verifica_int(resultado_ataque(19), 1, "borda 19"); // BORDA
    verifica_int(resultado_ataque(20), 2, "borda 20: critico"); // BORDA
    verifica_int(resultado_ataque(0), -1, "d20 0: invalido"); // INVALIDO
    verifica_int(resultado_ataque(21), -1, "d20 21: invalido"); // INVALIDO
    verifica_int(resultado_ataque(-4), -1, "d20 negativo"); // INVALIDO

    Personagem p = {"Teste", 30, 50, 10, 4, 2};
    verifica_int(aplicar_dano(&p, 13), 0, "comum: continua de pe"); // VALIDO
    verifica_int(p.vida, 17, "comum: vida 17"); // VALIDO
    verifica_int(aplicar_dano(&p, 0), 0, "dano zero: de pe"); // BORDA
    verifica_int(p.vida, 17, "dano zero: vida igual"); // BORDA
    verifica_int(aplicar_dano(&p, -5), -1, "dano negativo"); // INVALIDO
    verifica_int(p.vida, 17, "dano negativo: vida igual"); // INVALIDO
    verifica_int(aplicar_dano(&p, 17), 1, "dano exato: caiu"); // BORDA
    verifica_int(p.vida, 0, "dano exato: vida 0"); // BORDA

    Personagem q = {"Teste", 5, 50, 10, 4, 2};
    verifica_int(aplicar_dano(&q, 20), 1, "dano alem da vida: caiu"); // BORDA
    verifica_int(q.vida, 0, "vida nao fica negativa"); // BORDA
    verifica_str(q.nome, "Teste", "nome nao muda"); // VALIDO
    verifica_int(q.vida_max, 50, "vida_max nao muda"); // VALIDO
    verifica_int(q.ataque, 10, "ataque nao muda"); // VALIDO
    verifica_int(q.defesa, 4, "defesa nao muda"); // VALIDO
    verifica_int(q.pocoes, 2, "pocoes nao mudam"); // VALIDO

    return resumo();
}