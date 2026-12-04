#ifndef A1_H
#define A1_H
float total_compra(float preco, int qtd);
float preco_do_produto(int codigo);
float frete(float km);
float troco(float pago, float total);
float total_promocao(float preco, int qtd);
int pode_comprar_fiado(float divida, float compra);
float valor_pagamento(float total, int forma);
int itens_em_falta(int estoque[], int n, int minimo);
float valor_parcela(float total, int parcelas);
int vender_fiado(float *divida, float preco, int qtd);
#endif
