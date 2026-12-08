#include "a1.h"
#include "testes.h"

int main() {
    verifica_float(valor_pagamento(40, 1), 38.00, "comum: Pix 5% off");
    verifica_float(valor_pagamento(60, 2), 60.00, "comum: debito");
    verifica_float(valor_pagamento(100, 3), 103.00, "credito 3% a mais");
    verifica_float(valor_pagamento(40, 3), 41.20, "credito: 40 vira 41,20");
    verifica_int((int)valor_pagamento(40, 0), -1, "borda: forma 0");
    verifica_int((int)valor_pagamento(40, 4), -1, "borda: forma 4");
    verifica_int((int)valor_pagamento(40, -1), -1, "invalido: forma negativa");
    verifica_int((int)valor_pagamento(0, 1), -1, "invalido: total zero");
    verifica_int((int)valor_pagamento(-50, 2), -1, "invalido: total negativo");

    return resumo();
}
