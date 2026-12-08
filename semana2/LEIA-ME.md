# Lista A2 — A Masmorra (Testes em C, Parte 2)

Entrega: **sexta, 11/12, até 18:29**, no repositório `materia-1-c`, pasta `a2/`. Vale o horário do push.

## O que tem neste .zip

| Arquivo | Para que serve |
|---|---|
| `exercicios_A2.pdf` | O enunciado dos 10 exercícios |
| `Testes em C — Parte 2.pdf` | Os slides da aula de 07/12 (TDD, sorteios, arquivos, módulos) |
| `testes.c` / `testes.h` | As funções `verifica_int`, `verifica_str`, `verifica_float` e `resumo`. Se você já tem as suas da A1, pode usar as suas |
| `caderno_duvidas.md` | Um modelo do caderno de dúvidas, se você ainda não tem o seu |

Nenhum código do jogo vem pronto: a struct, os `.h`, os `.c` e os testes são seus.

## Instalação (só na primeira vez)

Você precisa do **Git Bash** e do **gcc**, os mesmos da A1. Abra o Git Bash e confira:

    gcc --version
    git --version

Se os dois mostram uma versão, está tudo pronto. Se algum der `command not found`, me chame no WhatsApp antes de começar.

## Preparar o repositório

Se você ainda não tem o repositório `materia-1-c`, crie no GitHub e clone:

    git clone https://github.com/SEU_USUARIO/materia-1-c.git
    cd materia-1-c
    mkdir a2

Copie para a pasta `a2/` os arquivos deste .zip. O `caderno_duvidas.md` vai na raiz do repositório, não na pasta `a2/`.

## Compilar e rodar

    gcc -Wall -Wextra teste_personagem.c personagem.c testes.c -o tp
    ./tp.exe

    gcc -Wall -Wextra teste_combate.c combate.c personagem.c testes.c -o tc
    ./tc.exe

    gcc -Wall -Wextra jogo.c combate.c personagem.c -o jogo
    ./jogo.exe

## Commits de cada exercício

    git add .
    git commit -m "[A2-ex01] inicio"
    ...
    git commit -m "[A2-ex01] fim"
    git push

Opcionais no meio: `[A2-ex01] ia: sua pergunta` e `[A2-ex01] parcial: o que já funciona`.
Exercício sem o commit `fim` não conta como entregue.

## Travou?

Anote a dúvida no `caderno_duvidas.md` e passe para o próximo exercício. Dúvidas podem ir no WhatsApp a qualquer momento.

Na sexta: 10 slides, um por exercício, com os testes ou a dúvida.
