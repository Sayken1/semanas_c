#include "combate.h"
static int d20_valido(int d20) {
    return d20 >= 1 && d20 <= 20;
}
#define INVALIDO -1

/* resultado do dado (ex04) */
#define ERROU 0
#define ACERTOU 1
#define CRITICO 2

#define D20_MINIMO 1
#define D20_MAXIMO 20
#define D20_ULTIMO_QUE_ERRA 10
#define DANO_MINIMO 1
#define MULTIPLICADOR_CRITICO 2

/* ex03: quanto um golpe tira de vida */
int calcular_dano(int ataque, int defesa) {
    if (ataque <= 0 || defesa < 0) return INVALIDO;

    int dano = ataque - defesa;
    if (dano < DANO_MINIMO) dano = DANO_MINIMO;
    return dano;
}

/* ex04: o dado decide se o golpe errou, acertou ou foi critico */
int resultado_ataque(int d20) {
    if (d20 < D20_MINIMO || d20 > D20_MAXIMO) return INVALIDO;
    if (d20 <= D20_ULTIMO_QUE_ERRA) return ERROU;
    if (d20 < D20_MAXIMO) return ACERTOU;
    return CRITICO;
}

/* ex05: devolve 1 se o personagem caiu, 0 se continua de pe */
int aplicar_dano(Personagem *p, int dano) {
    if (dano < 0) return INVALIDO;

    p->vida = p->vida - dano;
    if (p->vida < 0) p->vida = 0;

    return p->vida == 0;
}

/* ex06: quanto de dano o golpe causa neste turno (nao mexe na vida de ninguem) */
int dano_do_turno(Personagem atacante, Personagem defensor, int d20) {
    int golpe = resultado_ataque(d20);
    if (golpe == INVALIDO) return INVALIDO;
    if (golpe == ERROU) return 0;

    int dano = calcular_dano(atacante.ataque, defensor.defesa);
    if (dano == INVALIDO) return INVALIDO;

    if (golpe == CRITICO) dano = dano * MULTIPLICADOR_CRITICO;
    return dano;
}

/* ex07: bebe uma pocao */
int usar_pocao(Personagem *p, int d20) {
    if (p->vida <= 0 || d20 < 1 || d20 > 20) return -1;
    if (p->pocoes <= 0) return 0;

    p->pocoes = p->pocoes - 1;
    p->vida = p->vida + d20 + 10;
    if (p->vida > p->vida_max) p->vida = p->vida_max;
    return 1;
}
/* ex08: A rodada */

int rodada(Personagem *heroi, Personagem *inimigo, char acao, int d20_heroi, int d20_inimigo) {
    if (acao != 'A' && acao != 'P') return -1;
    if (resultado_ataque(d20_heroi) == -1 || resultado_ataque(d20_inimigo) == -1) return -1;

    if (acao == 'A') {
        int dano_heroi = dano_do_turno(*heroi, *inimigo, d20_heroi);
        aplicar_dano(inimigo, dano_heroi);
    } else {
        if (usar_pocao(heroi, d20_heroi) == -1) return -1;
    }

    if (inimigo->vida == 0) return 1;

    int dano_inimigo = dano_do_turno(*inimigo, *heroi, d20_inimigo);
    if (aplicar_dano(heroi, dano_inimigo) == 1) return 0;
    return 2;
}