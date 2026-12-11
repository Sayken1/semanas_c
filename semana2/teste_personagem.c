#include "personagem.h"
#include "testes.h"

/*
 * VALIDO   = caso comum, entrada dentro das regras
 * BORDA    = valor no limite de uma regra
 * INVALIDO = entrada que a funcao deve rejeitar
 */

int main() {
    Personagem g = criar_heroi('G');
    verifica_str(g.nome, "Guerreiro", "G: nome"); // VALIDO
    verifica_int(g.vida, 120, "G: vida"); // VALIDO
    verifica_int(g.vida_max, 120, "G: vida_max"); // VALIDO
    verifica_int(g.ataque, 14, "G: ataque"); // VALIDO
    verifica_int(g.defesa, 8, "G: defesa"); // VALIDO
    verifica_int(g.pocoes, 2, "G: pocoes"); // VALIDO

    Personagem m = criar_heroi('M');
    verifica_str(m.nome, "Mago", "M: nome"); // VALIDO
    verifica_int(m.vida, 80, "M: vida"); // VALIDO
    verifica_int(m.ataque, 20, "M: ataque"); // VALIDO
    verifica_int(m.defesa, 3, "M: defesa"); // VALIDO
    verifica_int(m.pocoes, 3, "M: pocoes"); // VALIDO

    Personagem a = criar_heroi('A');
    verifica_str(a.nome, "Arqueiro", "A: nome"); // VALIDO
    verifica_int(a.vida, 100, "A: vida"); // VALIDO
    verifica_int(a.ataque, 17, "A: ataque"); // VALIDO
    verifica_int(a.defesa, 5, "A: defesa"); // VALIDO
    verifica_int(a.pocoes, 2, "A: pocoes"); // VALIDO

    Personagem x = criar_heroi('g');
    verifica_str(x.nome, "", "minuscula: nome vazio"); // INVALIDO
    verifica_int(x.vida, -1, "minuscula: vida -1"); // INVALIDO
    verifica_int(x.vida_max, 0, "minuscula: vida_max 0"); // INVALIDO
    verifica_int(x.ataque, 0, "minuscula: ataque 0"); // INVALIDO
    verifica_int(criar_heroi('Z').vida, -1, "letra desconhecida"); // INVALIDO

    Personagem n1 = criar_inimigo(1);
    verifica_str(n1.nome, "Goblin", "nivel 1: nome"); // BORDA
    verifica_int(n1.vida, 30, "nivel 1: vida"); // BORDA
    verifica_int(n1.vida_max, 30, "nivel 1: vida_max"); // BORDA
    verifica_int(n1.ataque, 6, "nivel 1: ataque"); // BORDA
    verifica_int(n1.defesa, 1, "nivel 1: defesa"); // BORDA
    verifica_int(n1.pocoes, 0, "nivel 1: sem pocoes"); // BORDA

    verifica_str(criar_inimigo(3).nome, "Goblin", "borda 3: Goblin"); // BORDA
    verifica_str(criar_inimigo(4).nome, "Orc", "borda 4: Orc"); // BORDA
    verifica_str(criar_inimigo(6).nome, "Orc", "borda 6: Orc"); // BORDA
    verifica_str(criar_inimigo(7).nome, "Dragao", "borda 7: Dragao"); // BORDA
    verifica_int(criar_inimigo(7).vida, 90, "nivel 7: vida"); // BORDA
    verifica_int(criar_inimigo(7).ataque, 18, "nivel 7: ataque"); // BORDA
    verifica_int(criar_inimigo(7).defesa, 7, "nivel 7: defesa"); // BORDA
    verifica_int(criar_inimigo(10).vida, 120, "borda 10: vida"); // BORDA

    verifica_int(criar_inimigo(0).vida, -1, "nivel 0: invalido"); // INVALIDO
    verifica_int(criar_inimigo(11).vida, -1, "nivel 11: invalido"); // INVALIDO
    verifica_str(criar_inimigo(11).nome, "", "invalido: nome vazio"); // INVALIDO
    verifica_int(criar_inimigo(11).ataque, 0, "invalido: ataque 0"); // INVALIDO

    return resumo();
}