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

#endif
