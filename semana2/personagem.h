#ifndef PERSONAGEM_H
#define PERSONAGEM_H

typedef struct {
    char nome[20];
    int vida;      /* vida atual */
    int vida_max;
    int ataque;
    int defesa;
    int pocoes;
} Personagem;

Personagem criar_heroi(char classe);
Personagem criar_inimigo(int nivel);

#endif
