#include "a1.h"

/* Regra: ate 3 km gratis; de 3 a 15 km, R$ 2 por km acima de 3;
   acima de 15 km nao entrega (-1). Km negativo: -1 */
float frete(float km) {
    if (km < 0) return -1;
    if (km <= 3) return 0;
    if (km <= 15) return (km - 3) * 2;
    return -1;
}
