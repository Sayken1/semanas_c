#include "a1.h"

/* Regra: limite de R$ 200 no fiado. Pode comprar (1) se a divida mais
   a compra nao passar do limite; senao, nao pode (0).
   Compra <= 0 ou divida negativa: -1 */
int pode_comprar_fiado(float divida, float compra) {
    if (compra <= 0 || divida < 0) return -1;
    if (divida + compra <= 200) return 1;
    return 0;
}
