#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "util.h"

#define ARQUIVO "livros.txt"
#define TAM_LINHA 512

/* Le uma linha do teclado. Devolve 0 se acabou a entrada. */
static int ler_linha(char *buf, int tam) {
    if (fgets(buf, tam, stdin) == NULL) {
        return 0;
    }
    if (strchr(buf, '\n') == NULL) { /* linha maior que o buffer: descarta o resto */
        int c;
        while ((c = getchar()) != '\n' && c != EOF) {
        }
    }
    tirar_enter(buf);
    return 1;
}

/* Limpa a tela do terminal (cls no Windows, clear nos outros). */
static void limpar_tela(void) {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

/* Espera o Enter para o usuario conseguir ler o resultado antes do menu voltar. */
static void pausar(void) {
    char lixo[TAM_LINHA];
    printf("\nPressione Enter para continuar...");
    ler_linha(lixo, sizeof(lixo));
}

static void mostrar_livro(int numero, Livro l) {
    printf("%d. %s - nota %.1f\n", numero, l.titulo, l.nota);
    if (!texto_vazio(l.resenha)) {
        printf("   Resenha: %s\n", l.resenha);
    }
}

static void cadastrar(Livro **livros, int *qtd, int *cap) {
    char linha[TAM_LINHA];
    Livro novo;

    printf("Titulo: ");
    if (!ler_linha(linha, sizeof(linha))) {
        return;
    }
    if (texto_vazio(linha)) {
        printf("Titulo vazio, livro nao cadastrado.\n");
        return;
    }
    copiar_texto(novo.titulo, linha, TAM_TITULO);

    while (1) {
        printf("Nota (0.0 a 10.0): ");
        if (!ler_linha(linha, sizeof(linha))) {
            return;
        }
        if (parse_nota(linha, &novo.nota)) {
            break;
        }
        printf("Nota invalida, digite um numero de 0.0 a 10.0.\n");
    }

    printf("O que voce achou do livro: ");
    if (ler_linha(linha, sizeof(linha))) {
        copiar_texto(novo.resenha, linha, TAM_RESENHA);
    } else {
        novo.resenha[0] = '\0';
    }

    if (adicionar_livro(livros, qtd, cap, novo) != 0) {
        printf("Sem memoria para cadastrar.\n");
        return;
    }
    printf("Livro cadastrado! (%d no total)\n", *qtd);
}

static void listar(Livro livros[], int qtd) {
    if (qtd == 0) {
        printf("Nenhum livro cadastrado.\n");
        return;
    }
    for (int i = 0; i < qtd; i++) {
        mostrar_livro(i + 1, livros[i]);
    }
    printf("Media das notas: %.1f (%d livros)\n", media_notas(livros, qtd), qtd);
}

static void buscar(Livro livros[], int qtd) {
    char linha[TAM_LINHA];
    int *achados;
    int n;

    printf("Parte do titulo: ");
    if (!ler_linha(linha, sizeof(linha))) {
        return;
    }
    if (qtd == 0) {
        printf("Nenhum livro cadastrado.\n");
        return;
    }
    achados = malloc(qtd * sizeof(int));
    if (achados == NULL) {
        printf("Sem memoria para buscar.\n");
        return;
    }
    n = buscar_titulo(livros, qtd, linha, achados);
    if (n < 0) {
        printf("Digite pelo menos uma letra para buscar.\n");
    } else if (n == 0) {
        printf("Nenhum livro encontrado.\n");
    } else {
        for (int i = 0; i < n; i++) {
            mostrar_livro(achados[i] + 1, livros[achados[i]]);
        }
    }
    free(achados);
}

static void remover(Livro livros[], int *qtd) {
    char linha[TAM_LINHA];
    int numero;

    printf("Numero do livro: ");
    if (!ler_linha(linha, sizeof(linha))) {
        return;
    }
    if (!parse_inteiro(linha, &numero) || remover_livro(livros, qtd, numero - 1) != 0) {
        printf("Numero invalido.\n");
        return;
    }
    printf("Livro removido! (%d no total)\n", *qtd);
}

int main(void) {
    Livro *livros = NULL;
    int qtd = 0;
    int cap = 0;
    int opcao = -1;
    char linha[TAM_LINHA];
    char aviso[120] = "";
    int lidos = carregar_livros(ARQUIVO, &livros, &qtd, &cap);

    if (lidos >= 0) {
        snprintf(aviso, sizeof(aviso), "%d livros carregados de %s", lidos, ARQUIVO);
    } else {
        copiar_texto(aviso, "Nenhum arquivo salvo ainda, comecando com a biblioteca vazia.", sizeof(aviso));
    }

    while (opcao != 0) {
        limpar_tela();
        if (aviso[0] != '\0') {
            printf("%s\n\n", aviso);
            aviso[0] = '\0';
        }
        printf("=== Biblioteca de Livros ===\n");
        printf("1 - Cadastrar\n");
        printf("2 - Listar\n");
        printf("3 - Buscar\n");
        printf("4 - Remover\n");
        printf("0 - Sair\n");
        printf("Opcao: ");

        if (!ler_linha(linha, sizeof(linha))) {
            opcao = 0; /* fim da entrada: sai */
        } else if (!parse_inteiro(linha, &opcao)) {
            printf("Opcao invalida, tente de novo.\n");
            pausar();
            opcao = -1;
            continue;
        }

        switch (opcao) {
            case 1: cadastrar(&livros, &qtd, &cap); break;
            case 2: listar(livros, qtd); break;
            case 3: buscar(livros, qtd); break;
            case 4: remover(livros, &qtd); break;
            case 0: break;
            default: printf("Opcao invalida, tente de novo.\n");
        }
        if (opcao != 0) {
            pausar();
        }
    }

    if (salvar_livros(ARQUIVO, livros, qtd) < 0) {
        printf("Erro ao salvar em %s!\n", ARQUIVO);
    } else {
        printf("Dados salvos em %s. Ate mais!\n", ARQUIVO);
    }
    free(livros);
    return 0;
}
