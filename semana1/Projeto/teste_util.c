#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "testes.h"
#include "util.h"

static Livro novo_livro(const char *titulo, float nota, const char *resenha) {
    Livro l;
    copiar_texto(l.titulo, titulo, TAM_TITULO);
    l.nota = nota;
    copiar_texto(l.resenha, resenha, TAM_RESENHA);
    return l;
}

int main(void) {
    Livro *lista = NULL;
    int qtd = 0, cap = 0;

    /* nota_valida */
    verifica_int(nota_valida(7.5f), 1, "nota comum 7.5");
    verifica_int(nota_valida(0.0f), 1, "nota borda 0.0");
    verifica_int(nota_valida(10.0f), 1, "nota borda 10.0");
    verifica_int(nota_valida(-0.1f), 0, "nota -0.1 invalida");
    verifica_int(nota_valida(10.1f), 0, "nota 10.1 invalida");

    /* tirar_enter */
    char s1[20] = "abc\n";
    char s2[20] = "abc";
    char s3[20] = "\n";
    tirar_enter(s1);
    tirar_enter(s2);
    tirar_enter(s3);
    verifica_str(s1, "abc", "tirar_enter remove o enter");
    verifica_str(s2, "abc", "tirar_enter sem enter nao muda");
    verifica_str(s3, "", "tirar_enter so enter vira vazio");

    /* texto_vazio e copiar_texto */
    verifica_int(texto_vazio(""), 1, "texto vazio");
    verifica_int(texto_vazio("   "), 1, "so espacos e vazio");
    verifica_int(texto_vazio("a"), 0, "uma letra nao e vazio");
    char curto[4];
    copiar_texto(curto, "abcdef", sizeof(curto));
    verifica_str(curto, "abc", "copiar_texto corta no tamanho");

    /* parse_inteiro */
    int v = 0;
    verifica_int(parse_inteiro("3", &v), 1, "parse_inteiro 3");
    verifica_int(v, 3, "valor lido 3");
    verifica_int(parse_inteiro("  12\n", &v), 1, "parse_inteiro com espacos");
    verifica_int(v, 12, "valor lido 12");
    verifica_int(parse_inteiro("abc", &v), 0, "parse_inteiro texto");
    verifica_int(parse_inteiro("", &v), 0, "parse_inteiro vazio");
    verifica_int(parse_inteiro("3x", &v), 0, "parse_inteiro 3x");

    /* parse_nota */
    float n = -1;
    verifica_int(parse_nota("8.5", &n), 1, "parse_nota 8.5");
    verifica_float(n, 8.5f, "nota lida 8.5");
    verifica_int(parse_nota("8,5", &n), 1, "parse_nota com virgula");
    verifica_float(n, 8.5f, "nota lida 8,5");
    verifica_int(parse_nota("0", &n), 1, "parse_nota borda 0");
    verifica_int(parse_nota("10", &n), 1, "parse_nota borda 10");
    verifica_int(parse_nota("10.5", &n), 0, "parse_nota 10.5 invalida");
    verifica_int(parse_nota("-1", &n), 0, "parse_nota -1 invalida");
    verifica_int(parse_nota("abc", &n), 0, "parse_nota texto");
    verifica_int(parse_nota("", &n), 0, "parse_nota vazio");

    /* adicionar_livro: passa da capacidade inicial */
    for (int i = 1; i <= 5; i++) {
        char nome[20];
        sprintf(nome, "Livro %d", i);
        adicionar_livro(&lista, &qtd, &cap, novo_livro(nome, (float)i, "ok"));
    }
    verifica_int(qtd, 5, "adicionar 5 livros");
    verifica_int(cap >= 5, 1, "capacidade cresceu");
    verifica_str(lista[0].titulo, "Livro 1", "primeiro livro");
    verifica_str(lista[4].titulo, "Livro 5", "ultimo livro");

    free(lista);
    return resumo();
}
