#ifndef TESTES_H
#define TESTES_H

/* Compara inteiros (e char). */
void verifica_int(int obtido, int esperado, const char *descricao);

/* Compara textos com strcmp. */
void verifica_str(const char *obtido, const char *esperado, const char *descricao);

/* Compara numeros com virgula, aceitando ate 0,01 de diferenca. */
void verifica_float(float obtido, float esperado, const char *descricao);

/* Mostra o total e devolve o numero de falhas (0 = tudo passou). */
int resumo(void);

#endif


aaaaaaa