#include "personagem.h"
#include "testes.h"

int main() {
    /*ex01 criar_heroi*/
    Personagem g = criar_heroi('G');
    verifica_str(g.nome, "Guerreiro", "G: nome");
    verifica_int(g.vida, 120, "G: vida");
    verifica_int(g.vida_max, 120, "G: vida_max");
    verifica_int(g.ataque, 14, "G: ataque");
    verifica_int(g.defesa, 8, "G: defesa");
    verifica_int(g.pocoes, 2, "G: pocoes");

    Personagem m = criar_heroi('M');
    verifica_str(m.nome, "Mago", "M: nome");
    verifica_int(m.vida, 80, "M: vida");
    verifica_int(m.ataque, 20, "M: ataque");
    verifica_int(m.defesa, 3, "M: defesa");
    verifica_int(m.pocoes, 3, "M: pocoes");

    Personagem a = criar_heroi('A');
    verifica_str(a.nome, "Arqueiro", "A: nome");
    verifica_int(a.vida, 100, "A: vida");
    verifica_int(a.ataque, 17, "A: ataque");
    verifica_int(a.defesa, 5, "A: defesa");
    verifica_int(a.pocoes, 2, "A: pocoes");

    Personagem x = criar_heroi('g');
    verifica_str(x.nome, "", "minuscula: nome vazio");
    verifica_int(x.vida, -1, "minuscula: vida -1");
    verifica_int(x.vida_max, 0, "minuscula: vida_max 0");
    verifica_int(x.ataque, 0, "minuscula: ataque 0");
    verifica_int(criar_heroi('Z').vida, -1, "letra desconhecida");

    return resumo();
}
