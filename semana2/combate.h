#ifndef COMBATE_H
#define COMBATE_H

#include "personagem.h"

int calcular_dano(int ataque, int defesa);
int resultado_ataque(int d20);
int aplicar_dano(Personagem *p, int dano);
int dano_do_turno(Personagem atacante, Personagem defensor, int d20);
int usar_pocao(Personagem *p, int d20);
int rodada(Personagem *heroi, Personagem *inimigo, char acao, int d20_heroi, int d20_inimigo);
int carregar_horda(char *arquivo, int niveis[], int max);
int rolar_dado(int lados);
        
#endif