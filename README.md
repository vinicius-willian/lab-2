# Deque circular com SDL3

Trabalho 2 de Laboratório de Programação II.

Código no GitHub: <https://github.com/vinicius-willian/lab-2>.

O programa simula visualmente um deque circular (lista duplamente encadeada
com o último nó apontando para o primeiro). As operações de inserção e remoção
nas duas extremidades são feitas com ponteiros e animadas na tela.

## Estrutura do repositório

| Pasta/arquivo      | Conteúdo                                              |
|--------------------|-------------------------------------------------------|
| `src/deque.c`      | Implementação do deque com nós duplamente encadeados  |
| `src/deque.h`      | Tipos e funções da estrutura                          |
| `src/tela.c`       | Desenho dos nós, setas e animações                    |
| `src/tela.h`       | Tipos usados pela interface                           |
| `src/main.c`       | Janela, entrada de teclado e controle das operações   |
| `tests/deque_test.c` | Testes da estrutura contra um modelo simples        |
| `tools/capturas.c` | Gera as imagens usadas no relatório                   |
| `docs/`            | Relatório e imagens das execuções                     |

## Requisitos

- MinGW-w64 (64 bits) com `gcc` no PATH
- SDL3 3.2.20 para MinGW

## Como compilar

1. Baixe o pacote **SDL3-devel-3.2.20-mingw.tar.gz** na página de releases do
   SDL (<https://github.com/libsdl-org/SDL/releases>).
2. Extraia o pacote e renomeie a pasta para `SDL3` na raiz do projeto. O
   `build.bat` encontra `include`, `lib` e `bin` tanto na raiz quanto dentro de
   `x86_64-w64-mingw32`.
3. Abra a pasta do projeto no VS Code e aperte `Ctrl+Shift+B`, ou execute
   `build.bat` no terminal.

O executável é gerado em `build\deque.exe`, junto com a `SDL3.dll` que ele
precisa para abrir.

Se o SDL3 estiver em outro lugar, defina a variável `SDL3` antes de compilar:

```bat
set SDL3=C:\SDL3
build.bat
```

## Como executar

Abra `build\deque.exe`. A janela pode ser fechada com `Esc`.

## Controles

| Tecla       | Ação                          |
|-------------|-------------------------------|
| `A`         | Inserir no início             |
| `D`         | Inserir no fim                |
| `J`         | Remover do início             |
| `L`         | Remover do fim                |
| `R`         | Limpar o deque                |
| `Backspace` | Apagar o último dígito digitado |
| `Esc`       | Sair                          |

Digite o valor no campo antes de inserir. A tela aceita até 8 nós para manter
a visualização legível. Durante a animação as operações ficam bloqueadas.

## Testes

```bat
gcc -std=c11 -Wall -Wextra -pedantic src\deque.c tests\deque_test.c -o build\deque_test.exe
build\deque_test.exe
```

Os testes comparam o deque com um modelo simples depois de milhares de
operações e conferem os ponteiros de ida e volta e a circularidade.

## Relatório

O relatório com a explicação da estrutura, as dificuldades e as execuções
está em `docs/relatorio.pdf`.

O fonte editável está em `docs/relatorio.tex`. Para gerar o PDF com
[Tectonic](https://tectonic-typesetting.github.io/), execute na raiz do projeto:

```sh
tectonic docs/relatorio.tex
```

Também é possível compilar com `pdflatex`, duas vezes, dentro de `docs`.
As imagens da pasta `docs/capturas` precisam acompanhar o arquivo `.tex`.

**Validação:** os testes da estrutura foram executados no macOS e o executável
Windows foi gerado por compilação cruzada com MinGW-w64. A execução do programa
e do `build.bat` em um Windows real ainda precisa ser verificada.

As imagens são geradas pelo programa `tools/capturas.c`, que repete as
operações e salva a tela de cada uma:

```bat
gcc -std=c11 -Wall -Wextra -pedantic -Isrc -ISDL3\include ^
    tools\capturas.c src\deque.c src\tela.c -LSDL3\lib -lSDL3 -o build\capturas.exe
build\capturas.exe docs\capturas
```
## Licença

O código do trabalho é de uso acadêmico. O SDL3 é distribuído sob a licença
zlib, incluída no pacote oficial.
