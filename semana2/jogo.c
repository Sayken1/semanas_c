#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "combate.h"

#define ARQUIVO_HORDA "horda.txt"
#define MAX_SALAS 20
#define LADOS_DO_DADO 20

/* o que a rodada (ex08) e o resultado_ataque (ex04) devolvem */
#define HEROI_CAIU 0
#define INIMIGO_CAIU 1
#define INVALIDO -1
#define CRITICO 2

#define ACAO_ATACAR 'A'

/* resultado de lutar_na_sala */
#define ENTRADA_ACABOU -1
#define HEROI_PERDEU 0
#define HEROI_VENCEU 1

/* mostra a vida dos dois e as pocoes */
static void mostrar_status(Personagem heroi, Personagem inimigo) {
    printf("\n%s: vida %d/%d | pocoes %d\n", heroi.nome, heroi.vida, heroi.vida_max, heroi.pocoes);
    printf("%s: vida %d/%d\n", inimigo.nome, inimigo.vida, inimigo.vida_max);
}

/* conta o que o golpe fez, a partir do dado e do dano que a regra calculou */
static void contar_golpe(char *quem, int d20, int dano) {
    printf("%s rolou %d: ", quem, d20);
    if (dano == 0) {
        printf("errou!\n");
    } else if (resultado_ataque(d20) == CRITICO) {
        printf("CRITICO! %d de dano\n", dano);
    } else {
        printf("acertou, %d de dano\n", dano);
    }
}

/* pergunta a classe ate ela ser valida. Devolve 0 se a entrada acabou. */
static int escolher_heroi(Personagem *heroi) {
    char classe;

    while (1) {
        printf("Escolha sua classe: Guerreiro (G), Mago (M) ou Arqueiro (A): ");
        if (scanf(" %c", &classe) != 1) return 0;

        *heroi = criar_heroi(classe);
        if (heroi->vida != INVALIDO) return 1;
        printf("Classe invalida. Use G, M ou A (maiusculas).\n");
    }
}

/* luta rodada a rodada ate alguem cair */
static int lutar_na_sala(Personagem *heroi, Personagem *inimigo) {
    char acao;

    while (1) {
        mostrar_status(*heroi, *inimigo);
        printf("Atacar (A) ou beber pocao (P)? ");
        if (scanf(" %c", &acao) != 1) return ENTRADA_ACABOU;

        int d20_heroi = rolar_dado(LADOS_DO_DADO);
        int d20_inimigo = rolar_dado(LADOS_DO_DADO);
        int dano_heroi = dano_do_turno(*heroi, *inimigo, d20_heroi);
        int dano_inimigo = dano_do_turno(*inimigo, *heroi, d20_inimigo);
        int tinha_pocao = heroi->pocoes;

        int resultado = rodada(heroi, inimigo, acao, d20_heroi, d20_inimigo);
        if (resultado == INVALIDO) {
            printf("Acao invalida. Use A ou P.\n");
            continue;
        }

        if (acao == ACAO_ATACAR) {
            contar_golpe("Voce", d20_heroi, dano_heroi);
        } else if (tinha_pocao == 0) {
            printf("Voce rolou %d, mas esta sem pocao e perdeu a vez.\n", d20_heroi);
        } else {
            printf("Voce rolou %d e bebeu uma pocao.\n", d20_heroi);
        }

        if (resultado == INIMIGO_CAIU) {
            printf("%s caiu!\n", inimigo->nome);
            return HEROI_VENCEU;
        }

        contar_golpe(inimigo->nome, d20_inimigo, dano_inimigo);
        if (resultado == HEROI_CAIU) return HEROI_PERDEU;
    }
}

int main() {
    int niveis[MAX_SALAS];
    Personagem heroi;

    srand(time(NULL));   /* uma vez so, aqui na main */

    int salas = carregar_horda(ARQUIVO_HORDA, niveis, MAX_SALAS);
    if (salas <= 0) {
        printf("Nao consegui carregar as salas de %s.\n", ARQUIVO_HORDA);
        return 1;
    }

    printf("=== A Masmorra ===\n");
    if (!escolher_heroi(&heroi)) return 1;

    for (int sala = 1; sala <= salas; sala++) {
        Personagem inimigo = criar_inimigo(niveis[sala - 1]);
        printf("\n--- Sala %d: um %s apareceu! ---\n", sala, inimigo.nome);

        int resultado = lutar_na_sala(&heroi, &inimigo);
        if (resultado == ENTRADA_ACABOU) return 1;
        if (resultado == HEROI_PERDEU) {
            printf("\nVoce caiu na sala %d\n", sala);
            return 0;
        }

        heroi.pocoes++;
        printf("Vitoria! Voce ganhou +1 pocao.\n");
    }

    printf("\nVoce venceu a masmorra!\n");
    return 0;
}