#include <string.h>
#include "personagem.h"

static Personagem montar(char *nome, int vida, int ataque, int defesa, int pocoes) {
    Personagem p;
    strcpy(p.nome, nome);
    p.vida = vida;
    p.vida_max = vida;
    p.ataque = ataque;
    p.defesa = defesa;
    p.pocoes = pocoes;
    return p;
}

static Personagem invalido(void) {
    Personagem p = {"", -1, 0, 0, 0, 0};
    return p;
}

Personagem criar_heroi(char classe) {
    if (classe == 'G') return montar("Guerreiro", 120, 14, 8, 2);
    if (classe == 'M') return montar("Mago", 80, 20, 3, 3);
    if (classe == 'A') return montar("Arqueiro", 100, 17, 5, 2);
    return invalido();
}

