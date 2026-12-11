#include "combate.h"
#include "testes.h"

int main() {

    verifica_int(calcular_dano(14, 1), 13, "dano comum");
    verifica_int(calcular_dano(20, 7), 13, "dano comum 2");
    verifica_int(calcular_dano(10, 10), 1, "ataque igual a defesa");
    verifica_int(calcular_dano(5, 8), 1, "defesa maior que ataque");
    verifica_int(calcular_dano(11, 10), 1, "diferenca de 1");
    verifica_int(calcular_dano(14, 0), 14, "defesa zero");
    verifica_int(calcular_dano(0, 5), -1, "ataque zero");
    verifica_int(calcular_dano(-3, 5), -1, "ataque negativo");
    verifica_int(calcular_dano(10, -1), -1, "defesa negativa");

    
    verifica_int(resultado_ataque(5), 0, "d20 5: errou");
    verifica_int(resultado_ataque(15), 1, "d20 15: acertou");
    verifica_int(resultado_ataque(1), 0, "borda 1");
    verifica_int(resultado_ataque(10), 0, "borda 10");
    verifica_int(resultado_ataque(11), 1, "borda 11");
    verifica_int(resultado_ataque(19), 1, "borda 19");
    verifica_int(resultado_ataque(20), 2, "borda 20: critico");
    verifica_int(resultado_ataque(0), -1, "d20 0: invalido");
    verifica_int(resultado_ataque(21), -1, "d20 21: invalido");
    verifica_int(resultado_ataque(-4), -1, "d20 negativo");

    
    Personagem p = {"Teste", 30, 50, 10, 4, 2};
    verifica_int(aplicar_dano(&p, 13), 0, "comum: continua de pe");
    verifica_int(p.vida, 17, "comum: vida 17");
    verifica_int(aplicar_dano(&p, 0), 0, "dano zero: de pe");
    verifica_int(p.vida, 17, "dano zero: vida igual");
    verifica_int(aplicar_dano(&p, -5), -1, "dano negativo");
    verifica_int(p.vida, 17, "dano negativo: vida igual");
    verifica_int(aplicar_dano(&p, 17), 1, "dano exato: caiu");
    verifica_int(p.vida, 0, "dano exato: vida 0");

    Personagem q = {"Teste", 5, 50, 10, 4, 2};
    verifica_int(aplicar_dano(&q, 20), 1, "dano alem da vida: caiu");
    verifica_int(q.vida, 0, "vida nao fica negativa");
    verifica_str(q.nome, "Teste", "nome nao muda");
    verifica_int(q.vida_max, 50, "vida_max nao muda");
    verifica_int(q.ataque, 10, "ataque nao muda");
    verifica_int(q.defesa, 4, "defesa nao muda");
    verifica_int(q.pocoes, 2, "pocoes nao mudam");

    return resumo();
}
