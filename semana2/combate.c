#include <stdio.h>
#include <stdlib.h>
#include "combate.h"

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

/* pocao (ex07) */
#define SEM_POCAO 0
#define BEBEU 1
#define CURA_BASE 10

/* acoes do heroi e o que a rodada devolve (ex08) */
#define ACAO_ATACAR 'A'
#define ACAO_POCAO 'P'
#define HEROI_CAIU 0
#define INIMIGO_CAIU 1
#define LUTA_CONTINUA 2
#define CAIU 1   /* aplicar_dano devolve 1 quando a vida chega a 0 */

/* niveis de sala (ex09) */
#define NIVEL_MINIMO 1
#define NIVEL_MAXIMO 10

/* dado (ex10) */
#define PRIMEIRA_FACE 1

/* 1 se o dado esta entre 1 e 20 */
static int d20_valido(int d20) {
    return d20 >= D20_MINIMO && d20 <= D20_MAXIMO;
}

/* 1 se o nivel da sala esta entre 1 e 10 */
static int nivel_valido(int nivel) {
    return nivel >= NIVEL_MINIMO && nivel <= NIVEL_MAXIMO;
}

/* ex03: quanto um golpe tira de vida */
int calcular_dano(int ataque, int defesa) {
    if (ataque <= 0 || defesa < 0) return INVALIDO;

    int dano = ataque - defesa;
    if (dano < DANO_MINIMO) dano = DANO_MINIMO;
    return dano;
}

/* ex04: o dado decide se o golpe errou, acertou ou foi critico */
int resultado_ataque(int d20) {
    if (!d20_valido(d20)) return INVALIDO;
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

/* ex07: gasta uma pocao e cura d20 + 10, sem passar da vida_max */
int usar_pocao(Personagem *p, int d20) {
    if (p->vida <= 0 || !d20_valido(d20)) return INVALIDO;
    if (p->pocoes <= 0) return SEM_POCAO;

    int cura = d20 + CURA_BASE;

    p->pocoes = p->pocoes - 1;
    p->vida = p->vida + cura;
    if (p->vida > p->vida_max) p->vida = p->vida_max;

    return BEBEU;
}

/* um golpe completo: calcula o dano do turno e aplica no defensor */
static int atacar(Personagem *atacante, Personagem *defensor, int d20) {
    return aplicar_dano(defensor, dano_do_turno(*atacante, *defensor, d20));
}

/* ex08: o heroi age primeiro; o inimigo so ataca se continuar de pe */
int rodada(Personagem *heroi, Personagem *inimigo, char acao, int d20_heroi, int d20_inimigo) {
    if (acao != ACAO_ATACAR && acao != ACAO_POCAO) return INVALIDO;
    if (!d20_valido(d20_heroi) || !d20_valido(d20_inimigo)) return INVALIDO;

    if (acao == ACAO_ATACAR) {
        atacar(heroi, inimigo, d20_heroi);
    } else if (usar_pocao(heroi, d20_heroi) == INVALIDO) {
        return INVALIDO;
    }

    if (inimigo->vida == 0) return INIMIGO_CAIU;
    if (atacar(inimigo, heroi, d20_inimigo) == CAIU) return HEROI_CAIU;
    return LUTA_CONTINUA;
}

/* ex09: le um nivel por linha e guarda no vetor, no maximo max.
   Devolve quantos guardou, ou -1 se o arquivo nao abriu. */
int carregar_horda(char *arquivo, int niveis[], int max) {
    FILE *f = fopen(arquivo, "r");
    if (f == NULL) return INVALIDO;

    int carregados = 0;
    int nivel;
    while (carregados < max && fscanf(f, "%d", &nivel) == 1) {
        if (nivel_valido(nivel)) {
            niveis[carregados] = nivel;
            carregados++;
        }
    }

    fclose(f);
    return carregados;
}

/* ex10: sorteia de 1 ate lados. Quem chama srand e a main, nunca esta funcao. */
int rolar_dado(int lados) {
    if (lados < PRIMEIRA_FACE) return INVALIDO;
    return rand() % lados + PRIMEIRA_FACE;
}