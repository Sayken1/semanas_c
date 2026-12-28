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

    /* remover_livro */
    verifica_int(remover_livro(lista, &qtd, 2), 0, "remover do meio");
    verifica_int(qtd, 4, "sobraram 4");
    verifica_str(lista[2].titulo, "Livro 4", "o seguinte subiu");
    verifica_str(lista[0].titulo, "Livro 1", "o primeiro continua");
    verifica_int(remover_livro(lista, &qtd, 4), -1, "posicao alem do fim");
    verifica_int(remover_livro(lista, &qtd, -1), -1, "posicao negativa");
    verifica_int(remover_livro(lista, &qtd, 0), 0, "remover o primeiro");
    verifica_str(lista[0].titulo, "Livro 2", "novo primeiro");

    /* buscar_titulo */
    Livro b[3];
    int achados[3];
    b[0] = novo_livro("Dom Casmurro", 9.0f, "");
    b[1] = novo_livro("Dune", 8.0f, "");
    b[2] = novo_livro("Duna Azul", 7.0f, "");
    verifica_int(buscar_titulo(b, 3, "Du", achados), 2, "busca Du acha 2");
    verifica_int(achados[0], 1, "primeiro achado e o indice 1");
    verifica_int(buscar_titulo(b, 3, "DUNE", achados), 1, "busca ignora maiuscula");
    verifica_int(buscar_titulo(b, 3, "xyz", achados), 0, "busca sem resultado");
    verifica_int(buscar_titulo(b, 3, "", achados), -1, "busca vazia");
    verifica_int(buscar_titulo(b, 0, "Du", achados), 0, "busca em biblioteca vazia");

    /* media_notas */
    verifica_float(media_notas(b, 0), 0.0f, "media sem livros");
    verifica_float(media_notas(b, 3), 8.0f, "media de 9, 8 e 7");

    /* salvar e carregar: ida e volta com arquivo so do teste */
    Livro orig[2];
    orig[0] = novo_livro("Dom Casmurro", 9.5f, "Final marcante, adorei");
    orig[1] = novo_livro("Dune", 8.0f, "");
    verifica_int(salvar_livros("tmp_teste.txt", orig, 2), 2, "salvou 2");
    Livro *lido = NULL;
    int qlido = 0, clido = 0;
    verifica_int(carregar_livros("tmp_teste.txt", &lido, &qlido, &clido), 2, "carregou 2");
    verifica_str(lido[0].titulo, "Dom Casmurro", "titulo do primeiro");
    verifica_float(lido[0].nota, 9.5f, "nota do primeiro");
    verifica_str(lido[0].resenha, "Final marcante, adorei", "resenha do primeiro");
    verifica_str(lido[1].titulo, "Dune", "titulo do segundo");
    verifica_str(lido[1].resenha, "", "resenha vazia continua vazia");
    free(lido);

    /* arquivo vazio e arquivo que nao existe */
    salvar_livros("tmp_teste.txt", orig, 0);
    lido = NULL;
    qlido = 0;
    clido = 0;
    verifica_int(carregar_livros("tmp_teste.txt", &lido, &qlido, &clido), 0, "arquivo vazio carrega 0");
    remove("tmp_teste.txt");
    verifica_int(carregar_livros("nao_existe.txt", &lido, &qlido, &clido), -1, "arquivo inexistente");

    free(lista);
    return resumo();
}
