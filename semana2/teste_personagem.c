#include "personagem.h"
#include "testes.h"

int main() {
    /* ex01: criar_heroi */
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

    /* ex02: criar_inimigo */
    Personagem n1 = criar_inimigo(1);
    verifica_str(n1.nome, "Goblin", "nivel 1: nome");
    verifica_int(n1.vida, 30, "nivel 1: vida");
    verifica_int(n1.vida_max, 30, "nivel 1: vida_max");
    verifica_int(n1.ataque, 6, "nivel 1: ataque");
    verifica_int(n1.defesa, 1, "nivel 1: defesa");
    verifica_int(n1.pocoes, 0, "nivel 1: sem pocoes");

    verifica_str(criar_inimigo(3).nome, "Goblin", "borda 3: Goblin");
    verifica_str(criar_inimigo(4).nome, "Orc", "borda 4: Orc");
    verifica_str(criar_inimigo(6).nome, "Orc", "borda 6: Orc");
    verifica_str(criar_inimigo(7).nome, "Dragao", "borda 7: Dragao");
    verifica_int(criar_inimigo(7).vida, 90, "nivel 7: vida");
    verifica_int(criar_inimigo(7).ataque, 18, "nivel 7: ataque");
    verifica_int(criar_inimigo(7).defesa, 7, "nivel 7: defesa");
    verifica_int(criar_inimigo(10).vida, 120, "borda 10: vida");

    verifica_int(criar_inimigo(0).vida, -1, "nivel 0: invalido");
    verifica_int(criar_inimigo(11).vida, -1, "nivel 11: invalido");
    verifica_str(criar_inimigo(11).nome, "", "invalido: nome vazio");
    verifica_int(criar_inimigo(11).ataque, 0, "invalido: ataque 0");

    return resumo();
}
