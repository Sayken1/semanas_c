#include "combate.h"
#include "testes.h"

/*
 * VALIDO   = caso comum, entrada dentro das regras
 * BORDA    = valor no limite de uma regra
 * INVALIDO = entrada que a funcao deve rejeitar
 */

int main() {

    verifica_int(calcular_dano(14, 1), 13, "(14,1)dano comum"); // VALIDO
    verifica_int(calcular_dano(20, 7), 13, "(20,7)dano comum 2"); // VALIDO
    verifica_int(calcular_dano(10, 10), 1, "(10,10)ataque igual a defesa"); // BORDA
    verifica_int(calcular_dano(5, 8), 1, "(5,8)defesa maior que ataque"); // VALIDO
    verifica_int(calcular_dano(11, 10), 1, "(11,10)diferenca de 1"); // BORDA
    verifica_int(calcular_dano(14, 0), 14, "(14,0)defesa zero"); // BORDA
    verifica_int(calcular_dano(0, 5), -1, "(0,5)ataque zero"); // INVALIDO
    verifica_int(calcular_dano(-3, 5), -1, "(-3,5)ataque negativo"); // INVALIDO
    verifica_int(calcular_dano(10, -1), -1, "(10,-1)defesa negativa"); // INVALIDO

    verifica_int(resultado_ataque(5), 0, "(5)d20 5: errou"); // VALIDO
    verifica_int(resultado_ataque(15), 1, "(15)d20 15: acertou"); // VALIDO
    verifica_int(resultado_ataque(1), 0, "(1)d20 1: errou"); // BORDA
    verifica_int(resultado_ataque(10), 0, "(10)d20 10: errou"); // BORDA
    verifica_int(resultado_ataque(11), 1, "(11)d20 11: acertou"); // BORDA
    verifica_int(resultado_ataque(19), 1, "(19)d20 19: acertou"); // BORDA
    verifica_int(resultado_ataque(20), 2, "(20)d20 20: critico"); // BORDA
    verifica_int(resultado_ataque(0), -1, "(0)d20 0: invalido"); // INVALIDO
    verifica_int(resultado_ataque(21), -1, "(21)d20 21: invalido"); // INVALIDO
    verifica_int(resultado_ataque(-4), -1, "(-4)d20 negativo"); // INVALIDO

    Personagem p = {"Teste", 30, 50, 10, 4, 2};
    verifica_int(aplicar_dano(&p, 13), 0, "(13)dano comum: continua de pe"); // VALIDO
    verifica_int(p.vida, 17, "(17)comum: vida 17"); // VALIDO
    verifica_int(aplicar_dano(&p, 0), 0, "(0)dano zero: de pe"); // BORDA
    verifica_int(p.vida, 17, "(17)dano zero: vida igual"); // BORDA
    verifica_int(aplicar_dano(&p, -5), -1, "(-5)dano negativo"); // INVALIDO
    verifica_int(p.vida, 17, "(17)dano negativo: vida igual"); // INVALIDO
    verifica_int(aplicar_dano(&p, 17), 1, "(17)dano exato: caiu"); // BORDA
    verifica_int(p.vida, 0, "(0)dano exato: vida 0"); // BORDA

    Personagem q = {"Teste", 5, 50, 10, 4, 2};
    verifica_int(aplicar_dano(&q, 20), 1, "(20)dano alem da vida: caiu"); // BORDA
    verifica_int(q.vida, 0, "(0)vida nao fica negativa"); // BORDA
    verifica_str(q.nome, "Teste", "(Teste)nome nao muda"); // VALIDO
    verifica_int(q.vida_max, 50, "(50)vida_max nao muda"); // VALIDO
    verifica_int(q.ataque, 10, "(10)ataque nao muda"); // VALIDO
    verifica_int(q.defesa, 4, "(4)defesa nao muda"); // VALIDO
    verifica_int(q.pocoes, 2, "(2)pocoes nao mudam"); // VALIDO

    /* A2ex06 - dano_do_turno: o esperado sai da regra (calcular_dano e resultado_ataque) */
    Personagem guerreiro = criar_heroi('G');   /* ataque 14, defesa 8 */
    Personagem goblin = criar_inimigo(1);      /* ataque 6, defesa 1, vida 30 */
    Personagem mago = criar_heroi('M');        /* ataque 20, defesa 3 */
    Personagem dragao = criar_inimigo(7);      /* ataque 18, defesa 7 */

    verifica_int(dano_do_turno(guerreiro, goblin, 15), 13, "(15)guerreiro x goblin: acerta 14-1"); // VALIDO
    verifica_int(dano_do_turno(guerreiro, goblin, 20), 26, "(20)guerreiro x goblin: critico dobra"); // VALIDO
    verifica_int(dano_do_turno(guerreiro, goblin, 5), 0, "(5)dado errou: dano 0"); // VALIDO
    verifica_int(dano_do_turno(mago, dragao, 12), 13, "(12)mago x dragao: 20-7"); // VALIDO
    verifica_int(dano_do_turno(dragao, mago, 20), 30, "(20)dragao x mago: critico 2*(18-3)"); // VALIDO
    verifica_int(dano_do_turno(goblin, guerreiro, 15), 1, "(15)dano minimo 1 (6 contra defesa 8)"); // BORDA
    verifica_int(dano_do_turno(goblin, guerreiro, 20), 2, "(20)critico do dano minimo: 2*1"); // BORDA
    verifica_int(dano_do_turno(guerreiro, goblin, 1), 0, "(1)borda: errou"); // BORDA
    verifica_int(dano_do_turno(guerreiro, goblin, 10), 0, "(10)borda: errou"); // BORDA
    verifica_int(dano_do_turno(guerreiro, goblin, 11), 13, "(11)borda: acertou"); // BORDA
    verifica_int(dano_do_turno(guerreiro, goblin, 19), 13, "(19)borda: acertou sem critico"); // BORDA
    verifica_int(dano_do_turno(guerreiro, goblin, 0), -1, "(0)dado invalido"); // INVALIDO
    verifica_int(dano_do_turno(guerreiro, goblin, 21), -1, "(21)dado invalido"); // INVALIDO
    verifica_int(dano_do_turno(guerreiro, goblin, -1), -1, "(-1)dado invalido"); // INVALIDO
    verifica_int(goblin.vida, 30, "a funcao so calcula: vida do defensor nao muda"); // VALIDO

    return resumo();
}