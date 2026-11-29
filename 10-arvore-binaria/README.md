# Aula 15 · Árvore binária

Árvore binária por encadeamento: cada nó guarda uma chave e dois ponteiros, `esq` e `dir`,
para as raízes das subárvores. A pasta traz a criação de nós, os três percursos em
profundidade, a contagem de nós, a altura e a liberação da árvore.

Referências: CORMEN et al., *Algoritmos: teoria e prática*, seção 10.4; WEISS,
*Data Structures and Algorithm Analysis in C*, capítulo 4. O código segue os slides da
aula, que usam a forma clássica dos algoritmos, e não o código do capítulo 11 do Backes.

## O que muda em relação às pastas anteriores

O tipo `No` **não é opaco**: a `struct` está no `.h`. Uma árvore binária sem regra de
organização é montada à mão (`raiz->esq = criarNo(2)`), como no slide de montagem da aula,
e isso exige acesso aos campos. Na árvore binária de busca, a inserção passa a organizar
os nós.

Também não há função `cria`: a árvore é o próprio ponteiro `No *raiz`, e a árvore vazia é
`raiz == NULL`.

## Arquivos

| Arquivo | Conteúdo |
|---|---|
| `ArvoreBinaria.h` | `struct no` (`chave`, `esq`, `dir`), o tipo `No` e os protótipos |
| `ArvoreBinaria.c` | Implementação das funções |
| `main.c` | Monta a árvore dos slides e reproduz os traces da aula |
| `Makefile` | Compilação separada dos módulos |

## Árvore de exemplo

A mesma dos traces da aula:

```
        1
      /   \
     2     3
    / \     \
   4   5     6
```

Montagem, como no slide da aula:

```c
No *raiz = criarNo(1);
raiz->esq = criarNo(2);
raiz->dir = criarNo(3);
raiz->esq->esq = criarNo(4);
raiz->esq->dir = criarNo(5);
raiz->dir->dir = criarNo(6);
```

No `main.c`, a montagem verifica o retorno de `criarNo` antes de acessar
`raiz->esq->esq`.

## Funções

| Função | O que faz | Resultado na árvore de exemplo |
|---|---|---|
| `criarNo(chave)` | Aloca um nó folha (`esq = dir = NULL`); `NULL` se o `malloc` falhar | — |
| `preOrdem(raiz)` | Raiz, subárvore esquerda, subárvore direita | `1 2 4 5 3 6` |
| `emOrdem(raiz)` | Subárvore esquerda, raiz, subárvore direita | `4 2 5 1 3 6` |
| `posOrdem(raiz)` | Subárvore esquerda, subárvore direita, raiz | `4 5 2 6 3 1` |
| `contarNos(raiz)` | Número de nós; árvore vazia: 0 | `6` |
| `altura(raiz)` | Arestas do caminho mais longo até uma folha | `2` |
| `liberar(raiz)` | Libera todos os nós em pós-ordem | — |

Todas as funções, exceto `criarNo`, seguem o mesmo padrão: caso base na árvore vazia
(`NULL`) e uma chamada para cada subárvore. Os três percursos diferem apenas no momento
da visita em relação às duas chamadas recursivas.

### Convenção de altura

| Árvore | Altura |
|---|---|
| vazia (`NULL`) | -1 |
| um só nó (folha) | 0 |
| exemplo da aula | 2 |

Com a árvore vazia valendo -1, uma folha resulta em `max(-1, -1) + 1 = 0`, sem caso
especial no código.

## Custos

| Função | Custo | Memória auxiliar |
|---|---|---|
| `criarNo` | O(1) | — |
| `preOrdem`, `emOrdem`, `posOrdem` | O(n) | pilha de execução O(h) |
| `contarNos`, `altura` | O(n) | pilha de execução O(h) |
| `liberar` | O(n) | pilha de execução O(h) |

Cada nó é visitado uma única vez. A pilha de execução guarda as chamadas de um caminho
raiz-folha: `h` vai de `⌊log₂ n⌋` (árvore completa) a `n − 1` (um nó por nível).

## Erros comuns

- **Liberar a raiz antes das subárvores** (`free(raiz)` e depois `liberar(raiz->esq)`):
  lê memória já liberada. Compila sem aviso e pode até funcionar no teste.
- **Liberar só a raiz**: as subárvores ficam inacessíveis, um vazamento de `n − 1` nós.
- **Não fazer `raiz = NULL` depois de `liberar(raiz)`**: o ponteiro continua com o
  endereço antigo (ponteiro pendente).
- **Acessar `raiz->esq->esq` sem verificar `criarNo`**: se o `malloc` falhar,
  `raiz->esq` é `NULL` e o acesso derruba o programa.

## Compilação e execução

```bash
make
./teste
```

Saída esperada:

```
arvore de exemplo (deitada, raiz a esquerda):
        6
    3
1
        5
    2
        4
pre-ordem: 1 2 4 5 3 6
em-ordem:  4 2 5 1 3 6
pos-ordem: 4 5 2 6 3 1
contarNos = 6
altura    = 2
altura da subarvore de raiz 3 = 1
altura de uma folha (no 4)    = 0
altura da arvore vazia        = -1
apos liberar: contarNos = 0

um no por nivel (10, 20, 30):
        30
    20
10
contarNos = 3, altura = 2
```

A árvore aparece deitada: a raiz fica na margem esquerda e a subárvore direita, acima.

Verificação de memória:

```bash
valgrind --leak-check=full ./teste
```

O código compila sem nenhum aviso com `-Wall -Wextra` e o `valgrind` não acusa vazamento
nem erro de acesso.

## Convenções

- Nomes das funções iguais aos dos slides (`criarNo`, `preOrdem`, `emOrdem`, `posOrdem`,
  `contarNos`, `altura`, `liberar`).
- Comentários sem acentuação nos arquivos `.c` e `.h`.
