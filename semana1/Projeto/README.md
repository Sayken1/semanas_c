# Biblioteca de Livros

Programa de terminal, feito em C, para guardar os livros que você leu: o **título**, uma **nota de 0.0 a 10.0** e um texto com **o que você achou** do livro. Os dados são salvos em `livros.txt` ao sair e carregados de novo quando o programa abre.

## O que ele faz

| Opção | O que acontece |
|-------|----------------|
| 1 - Cadastrar | Pede título, nota (aceita `8.5` ou `8,5`) e a sua opinião sobre o livro |
| 2 - Listar | Mostra todos os livros, com nota e opinião, e a média das notas |
| 3 - Buscar | Procura por parte do título (não diferencia maiúscula de minúscula) |
| 4 - Remover | Remove o livro pelo número que aparece na listagem |
| 0 - Sair | Salva em `livros.txt` e fecha |

A tela é limpa a cada volta do menu, e depois de cada ação aparece "Pressione Enter para continuar..." para você ler o resultado.

Opção inexistente, texto no lugar de número ou nota fora de 0 a 10 mostram uma mensagem e o programa continua, sem travar.

## Como compilar

Precisa do `gcc`. Na pasta do projeto (Git Bash no Windows):

```bash
gcc -Wall -Wextra main.c util.c -o projeto
```

## Como rodar

```bash
./projeto
```

No Windows: `./projeto.exe`.

Exemplo:

```
1 livros carregados de livros.txt

=== Biblioteca de Livros ===
1 - Cadastrar
2 - Listar
3 - Buscar
4 - Remover
0 - Sair
Opcao: 1
Titulo: Dom Casmurro
Nota (0.0 a 10.0): 9,5
O que voce achou do livro: Final marcante
Livro cadastrado! (2 no total)
```

## Como rodar os testes

```bash
gcc -Wall -Wextra teste_util.c util.c testes.c -o teste_util
./teste_util
```

No Windows: `./teste_util.exe`. A última linha mostra `N testes, 0 falhas` quando tudo passa. Os testes cobrem as funções do `util.c` com o caso comum, a borda e o inválido, e o teste de arquivo usa um arquivo temporário que é apagado no fim.

## Arquivos

| Arquivo | Para que serve |
|---------|----------------|
| `main.c` | Menu, leitura do teclado e mensagens na tela |
| `util.h` / `util.c` | A struct `Livro` e as funções do programa (validação, vetor dinâmico, busca, média, salvar e carregar) |
| `testes.h` / `testes.c` | Biblioteca de testes: `verifica_int`, `verifica_str`, `verifica_float` e `resumo` |
| `teste_util.c` | Os testes das funções do `util` |
| `livros.txt` | Criado pelo programa ao sair (não precisa existir na primeira vez) |

## Como os dados ficam guardados

O vetor de livros é dinâmico (`malloc`/`realloc`/`free`): começa com espaço para 2 livros e dobra quando enche, então não há limite fixo. O arquivo `livros.txt` é de texto, com 3 linhas por livro: título, nota e opinião.
