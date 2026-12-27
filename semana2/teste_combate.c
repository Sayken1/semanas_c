#include <stdio.h>
#include "combate.h"
#include "testes.h"

/*
 * VALIDO   = caso comum, entrada dentro das regras
 * BORDA    = valor no limite de uma regra
 * INVALIDO = entrada que a funcao deve rejeitar
 */

/* cria um arquivo so para o teste (nunca o horda.txt do jogo) */
static void escrever_arquivo(char *nome, char *conteudo) {
    FILE *f = fopen(nome, "w");
    if (f == NULL) return;
    fputs(conteudo, f);
    fclose(f);
}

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

    /* A2ex07 - usar_pocao: o esperado sai da regra (cura = d20 + 10, ate vida_max) */
    Personagem m1 = criar_heroi('M');          /* vida_max 80, ataque 20, defesa 3, 3 pocoes */
    m1.vida = 40;
    verifica_int(usar_pocao(&m1, 5), 1, "(5)mago vida 40: bebeu"); // VALIDO
    verifica_int(m1.vida, 55, "(55)cura 5+10 = 15"); // VALIDO
    verifica_int(m1.pocoes, 2, "(2)gastou uma pocao"); // VALIDO
    verifica_int(m1.vida_max, 80, "(80)vida_max nao muda"); // VALIDO
    verifica_int(m1.ataque, 20, "(20)ataque nao muda"); // VALIDO
    verifica_int(m1.defesa, 3, "(3)defesa nao muda"); // VALIDO

    Personagem m2 = criar_heroi('M');
    m2.vida = 75;
    verifica_int(usar_pocao(&m2, 20), 1, "(20)perto da maxima: bebeu"); // BORDA
    verifica_int(m2.vida, 80, "(80)cura nao passa da vida_max"); // BORDA

    Personagem m3 = criar_heroi('M');
    m3.vida = 40;
    verifica_int(usar_pocao(&m3, 1), 1, "(1)menor cura: bebeu"); // BORDA
    verifica_int(m3.vida, 51, "(51)cura minima 1+10 = 11"); // BORDA

    Personagem m4 = criar_heroi('M');
    m4.vida = 40;
    usar_pocao(&m4, 20);
    verifica_int(m4.vida, 70, "(70)cura maxima 20+10 = 30"); // BORDA

    Personagem m5 = criar_heroi('M');
    m5.vida = 60;
    usar_pocao(&m5, 10);
    verifica_int(m5.vida, 80, "(80)cura que chega exatamente na maxima"); // BORDA

    Personagem m6 = criar_heroi('M');          /* vida cheia */
    verifica_int(usar_pocao(&m6, 5), 1, "(5)vida cheia: ainda bebe"); // BORDA
    verifica_int(m6.vida, 80, "(80)vida cheia continua 80"); // BORDA
    verifica_int(m6.pocoes, 2, "(2)vida cheia gasta a pocao"); // BORDA

    Personagem m7 = criar_heroi('M');          /* ultima pocao */
    m7.vida = 40;
    m7.pocoes = 1;
    verifica_int(usar_pocao(&m7, 5), 1, "(5)ultima pocao: bebeu"); // BORDA
    verifica_int(m7.pocoes, 0, "(0)acabaram as pocoes"); // BORDA
    verifica_int(usar_pocao(&m7, 5), 0, "(5)sem pocao: devolve 0"); // INVALIDO
    verifica_int(m7.vida, 55, "(55)sem pocao: vida nao muda"); // INVALIDO
    verifica_int(m7.pocoes, 0, "(0)sem pocao: continua 0"); // INVALIDO

    Personagem m8 = criar_heroi('M');          /* caido */
    m8.vida = 0;
    verifica_int(usar_pocao(&m8, 5), -1, "(5)caido: -1"); // INVALIDO
    verifica_int(m8.vida, 0, "(0)caido: vida nao muda"); // INVALIDO
    verifica_int(m8.pocoes, 3, "(3)caido: pocoes nao mudam"); // INVALIDO

    Personagem m9 = criar_heroi('M');          /* dado invalido */
    m9.vida = 40;
    verifica_int(usar_pocao(&m9, 0), -1, "(0)dado invalido"); // INVALIDO
    verifica_int(usar_pocao(&m9, 21), -1, "(21)dado invalido"); // INVALIDO
    verifica_int(usar_pocao(&m9, -3), -1, "(-3)dado negativo"); // INVALIDO
    verifica_int(m9.vida, 40, "(40)dado invalido: vida nao muda"); // INVALIDO
    verifica_int(m9.pocoes, 3, "(3)dado invalido: pocoes nao mudam"); // INVALIDO

    Personagem m10 = criar_heroi('M');         /* caido e sem pocao: o invalido vence */
    m10.vida = 0;
    m10.pocoes = 0;
    verifica_int(usar_pocao(&m10, 5), -1, "(5)caido e sem pocao: -1"); // INVALIDO

    /* A2ex08 - rodada: o heroi age primeiro; o inimigo so ataca se continuar de pe */
    Personagem g1 = criar_heroi('G'); Personagem b1 = criar_inimigo(1);
    verifica_int(rodada(&g1, &b1, 'A', 15, 15), 2, "(A,15,15)os dois seguem de pe: 2"); // VALIDO
    verifica_int(b1.vida, 17, "(17)goblin 30 - 13"); // VALIDO
    verifica_int(g1.vida, 119, "(119)guerreiro 120 - 1"); // VALIDO

    Personagem g2 = criar_heroi('G'); Personagem b2 = criar_inimigo(1); b2.vida = 10;
    verifica_int(rodada(&g2, &b2, 'A', 15, 20), 1, "(A,15,20)goblin cai: 1"); // BORDA
    verifica_int(b2.vida, 0, "(0)goblin caido: vida 0"); // BORDA
    verifica_int(g2.vida, 120, "(120)goblin caido nao ataca"); // BORDA

    Personagem g3 = criar_heroi('G'); Personagem b3 = criar_inimigo(1);
    verifica_int(rodada(&g3, &b3, 'A', 5, 15), 2, "(A,5,15)heroi erra: 2"); // VALIDO
    verifica_int(b3.vida, 30, "(30)heroi errou: goblin intacto"); // VALIDO
    verifica_int(g3.vida, 119, "(119)heroi errou: goblin acerta 1"); // VALIDO

    Personagem g4 = criar_heroi('G'); Personagem b4 = criar_inimigo(1);
    rodada(&g4, &b4, 'A', 15, 5);
    verifica_int(g4.vida, 120, "(120)inimigo errou: heroi intacto"); // VALIDO

    Personagem g5 = criar_heroi('G'); Personagem b5 = criar_inimigo(1);
    rodada(&g5, &b5, 'A', 15, 20);
    verifica_int(g5.vida, 118, "(118)inimigo critico: 2 * 1"); // BORDA

    Personagem g6 = criar_heroi('G'); g6.vida = 1; Personagem b6 = criar_inimigo(1);
    verifica_int(rodada(&g6, &b6, 'A', 15, 15), 0, "(A,15,15)heroi cai: 0"); // BORDA
    verifica_int(g6.vida, 0, "(0)heroi caido: vida 0"); // BORDA
    verifica_int(b6.vida, 17, "(17)inimigo apanhou antes de atacar"); // BORDA

    Personagem mg = criar_heroi('M'); mg.vida = 40; Personagem b7 = criar_inimigo(1);
    verifica_int(rodada(&mg, &b7, 'P', 5, 15), 2, "(P,5,15)bebe pocao: 2"); // VALIDO
    verifica_int(mg.vida, 52, "(52)40 + 15 de cura - 3 do goblin"); // VALIDO
    verifica_int(mg.pocoes, 2, "(2)pocoes 3 -> 2"); // VALIDO
    verifica_int(b7.vida, 30, "(30)pocao: inimigo nao apanha"); // VALIDO

    Personagem ms = criar_heroi('M'); ms.vida = 40; ms.pocoes = 0; Personagem b8 = criar_inimigo(1);
    verifica_int(rodada(&ms, &b8, 'P', 5, 15), 2, "(P,5,15)sem pocao: perde a vez, 2"); // BORDA
    verifica_int(ms.vida, 37, "(37)sem pocao: nao cura, leva 3"); // BORDA
    verifica_int(ms.pocoes, 0, "(0)sem pocao: continua 0"); // BORDA

    Personagem g7 = criar_heroi('G'); Personagem b9 = criar_inimigo(1);
    verifica_int(rodada(&g7, &b9, 'X', 15, 15), -1, "(X)acao invalida: -1"); // INVALIDO
    verifica_int(rodada(&g7, &b9, 'a', 15, 15), -1, "(a)acao minuscula: -1"); // INVALIDO
    verifica_int(g7.vida, 120, "(120)acao invalida: heroi nao muda"); // INVALIDO
    verifica_int(b9.vida, 30, "(30)acao invalida: inimigo nao muda"); // INVALIDO
    verifica_int(g7.pocoes, 2, "(2)acao invalida: pocoes nao mudam"); // INVALIDO
    verifica_int(rodada(&g7, &b9, 'A', 0, 15), -1, "(A,0,15)dado do heroi invalido: -1"); // INVALIDO
    verifica_int(rodada(&g7, &b9, 'A', 15, 21), -1, "(A,15,21)dado do inimigo invalido: -1"); // INVALIDO
    verifica_int(b9.vida, 30, "(30)dado invalido: nada muda"); // INVALIDO
    verifica_int(g7.vida, 120, "(120)dado invalido: heroi nao muda"); // INVALIDO

    /* luta inteira com dados fixos, ate alguem cair */
    Personagem gl = criar_heroi('G'); Personagem bl = criar_inimigo(1);
    int res = 2, rodadas = 0;
    while (res == 2 && rodadas < 100) { res = rodada(&gl, &bl, 'A', 15, 15); rodadas++; }
    verifica_int(res, 1, "luta 1: heroi venceu"); // VALIDO
    verifica_int(rodadas, 3, "luta 1: 30 de vida / 13 por golpe = 3 rodadas"); // VALIDO
    verifica_int(bl.vida, 0, "luta 1: goblin com 0"); // VALIDO
    verifica_int(gl.vida, 118, "luta 1: heroi levou 1 em 2 rodadas"); // VALIDO

    Personagem mgl = criar_heroi('M'); Personagem dl = criar_inimigo(10);
    res = 2; rodadas = 0;
    while (res == 2 && rodadas < 100) { res = rodada(&mgl, &dl, 'A', 15, 15); rodadas++; }
    verifica_int(res, 0, "luta 2: mago caiu"); // VALIDO
    verifica_int(rodadas, 4, "luta 2: 80 de vida / 21 por golpe = 4 rodadas"); // VALIDO
    verifica_int(mgl.vida, 0, "luta 2: mago com 0"); // VALIDO
    verifica_int(dl.vida, 80, "luta 2: dragao 120 - 4 * 10 = 80"); // VALIDO

    /* A2ex09 - carregar_horda: prepara, executa, confere, limpa */
    int h1[10] = {0}, h2[10] = {0}, h3[10] = {0}, h4[10] = {0}, h5[10] = {0};
    int h6[4] = {0, 0, 0, -99};                /* o -99 avisa se a funcao passar do max */
    int h7[10] = {0}, h8[10] = {0}, h9[10] = {0};
    int n;

    escrever_arquivo("tmp_horda.txt", "1\n3\n5\n");
    n = carregar_horda("tmp_horda.txt", h1, 10);
    verifica_int(n, 3, "(1,3,5)carregou 3 niveis"); // VALIDO
    verifica_int(h1[0], 1, "(1,3,5)primeiro nivel 1"); // VALIDO
    verifica_int(h1[1], 3, "(1,3,5)segundo nivel 3"); // VALIDO
    verifica_int(h1[2], 5, "(1,3,5)terceiro nivel 5"); // VALIDO

    escrever_arquivo("tmp_horda.txt", "2\n0\n11\n4\n");
    n = carregar_horda("tmp_horda.txt", h2, 10);
    verifica_int(n, 2, "(2,0,11,4)pula os fora de 1 a 10"); // VALIDO
    verifica_int(h2[0], 2, "(2,0,11,4)primeiro nivel 2"); // VALIDO
    verifica_int(h2[1], 4, "(2,0,11,4)segundo nivel 4"); // VALIDO

    escrever_arquivo("tmp_horda.txt", "1\n10\n");
    n = carregar_horda("tmp_horda.txt", h3, 10);
    verifica_int(n, 2, "(1,10)bordas 1 e 10 valem"); // BORDA
    verifica_int(h3[1], 10, "(1,10)nivel 10 guardado"); // BORDA

    escrever_arquivo("tmp_horda.txt", "0\n11\n-3\n");
    verifica_int(carregar_horda("tmp_horda.txt", h4, 10), 0, "(0,11,-3)todos invalidos: 0"); // BORDA

    escrever_arquivo("tmp_horda.txt", "");
    verifica_int(carregar_horda("tmp_horda.txt", h5, 10), 0, "arquivo vazio: 0"); // BORDA

    escrever_arquivo("tmp_horda.txt", "1\n2\n3\n4\n5\n");
    n = carregar_horda("tmp_horda.txt", h6, 3);
    verifica_int(n, 3, "(5 niveis, max 3)carrega so 3"); // BORDA
    verifica_int(h6[2], 3, "(max 3)terceiro nivel 3"); // BORDA
    verifica_int(h6[3], -99, "(max 3)nao passou do vetor"); // BORDA

    escrever_arquivo("tmp_horda.txt", "0\n5\n6\n7\n");
    n = carregar_horda("tmp_horda.txt", h7, 2);
    verifica_int(n, 2, "(0,5,6,7 max 2)invalido nao conta no max"); // BORDA
    verifica_int(h7[0], 5, "(max 2)primeiro nivel 5"); // BORDA
    verifica_int(h7[1], 6, "(max 2)segundo nivel 6"); // BORDA

    escrever_arquivo("tmp_horda.txt", "1\n2\n");
    verifica_int(carregar_horda("tmp_horda.txt", h8, 0), 0, "(max 0)nao carrega nada"); // BORDA

    verifica_int(carregar_horda("nao_existe.txt", h9, 10), -1, "arquivo que nao existe: -1"); // INVALIDO

    remove("tmp_horda.txt");

    return resumo();
}