#ifndef UTIL_H
#define UTIL_H

#define TAM_TITULO 100
#define TAM_RESENHA 256
#define CAP_INICIAL 2

/* Registro de um livro (R1): texto, numero decimal e texto. */
typedef struct {
    char titulo[TAM_TITULO];
    float nota;                /* 0.0 a 10.0 */
    char resenha[TAM_RESENHA]; /* o que o leitor achou */
} Livro;

/* --- vetor dinamico de livros (R2) --- */
int adicionar_livro(Livro **livros, int *qtd, int *cap, Livro novo); /* 0 ok, -1 sem memoria */

/* --- validacao e texto --- */
int  nota_valida(float nota);                  /* 1 se esta entre 0 e 10, senao 0 */
void tirar_enter(char *s);                     /* remove \n e \r do fim */
int  texto_vazio(const char *s);               /* 1 se vazio ou so espacos */
void copiar_texto(char *dest, const char *src, int tam); /* copia sem estourar dest */
int  parse_inteiro(const char *s, int *valor); /* 1 se s e um inteiro valido */
int  parse_nota(const char *s, float *nota);   /* 1 se s e nota valida (aceita virgula) */

/* --- arquivo (R3 e R4) --- */
int salvar_livros(const char *arquivo, Livro livros[], int qtd);              /* quantos salvou, -1 se nao abriu */
int carregar_livros(const char *arquivo, Livro **livros, int *qtd, int *cap); /* quantos leu, -1 se nao abriu */

/* --- busca (R8) --- */
int buscar_titulo(Livro livros[], int qtd, const char *trecho, int achados[]); /* quantos, ou -1 se trecho vazio */

/* --- remocao (R9) --- */
int remover_livro(Livro livros[], int *qtd, int pos); /* pos 0-based; 0 ok, -1 invalida */

/* --- extra: media --- */
float media_notas(Livro livros[], int qtd); /* 0 se nao ha livros */

#endif
