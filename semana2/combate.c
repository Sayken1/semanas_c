#include "combate.h"

int calcular_dano(int ataque, int defesa) {
    if (ataque <= 0 || defesa < 0) return -1;

    int dano = ataque - defesa;
    if (dano < 1) dano = 1;
    return dano;
}

int resultado_ataque(int d20) {
    if (d20 < 1 || d20 > 20) return -1;
    if (d20 <= 10) return 0;
    if (d20 <= 19) return 1;
    return 2;
}

int aplicar_dano(Personagem *p, int dano) {
    if (dano < 0) return -1;

    p->vida = p->vida - dano;
    if (p->vida < 0) p->vida = 0;

    return p->vida == 0;
}

int dano_do_turno(Personagem atacante, Personagem defensor, int d20) {
    int resultado = resultado_ataque(d20);
    if (resultado == -1) return -1;

    if (resultado == 0) return 0;

    int dano = calcular_dano(atacante.ataque, defensor.defesa);
    if (dano == -1) return -1;

    if (resultado == 2) dano *= 2;

    return aplicar_dano(&defensor, dano);
}