# Aula 16 · Árvore binária de busca

Árvore binária de busca (ABB): para todo nó `x`, toda chave da subárvore esquerda é menor
que `x->chave` e toda chave da subárvore direita é maior. A pasta traz busca (iterativa e
recursiva), mínimo, máximo, inserção (duas formas), remoção nos três casos, percursos e
altura.

Referências: CORMEN et al., *Algoritmos: teoria e prática*, capítulo 12; WEISS,
*Data Structures and Algorithm Analysis in C*, capítulo 4. O código segue os slides da
aula, que usam a forma clássica dos algoritmos, e não o código do capítulo 11 do Backes.

## Relação com a pasta 10

O nó é o mesmo da [árvore binária](../10-arvore-binaria) (`chave`, `esq`, `dir`) e o tipo
`No` continua visível. A diferença é que a ABB **não é montada à mão**: a posição de cada
chave é decidida por `inserir`, e só `inserir` e `remover` devem alterar a árvore. Uma
ligação feita diretamente nos campos pode quebrar a propriedade da ABB.

## Arquivos

| Arquivo | Conteúdo |
|---|---|
| `ArvoreBusca.h` | `struct no`, o tipo `No` e os protótipos |
| `ArvoreBusca.c` | Implementação das funções |
| `main.c` | Reproduz os exemplos da aula: construção, buscas, remoções e árvore degenerada |
| `Makefile` | Compilação separada dos módulos |

## ABB de exemplo

A mesma dos traces da aula, construída com as inserções `50 30 70 20 40 60 80 35 65`:

```
            50
         /      \
       30        70
      /  \      /  \
    20    40   60    80
         /       \
       35         65
```

## Funções

| Função | O que faz | Custo |
|---|---|---|
| `criarNo(chave)` | Aloca um nó folha; `NULL` se o `malloc` falhar | O(1) |
| `buscar(raiz, chave)` | Busca iterativa: devolve o nó ou `NULL` | O(h) |
| `buscarRec(raiz, chave)` | A mesma busca, recursiva | O(h) |
| `minimo(raiz)` / `maximo(raiz)` | Segue `esq` (ou `dir`) até `NULL`; exige `raiz != NULL` | O(h) |
| `inserir(raiz, chave)` | Insere como folha e devolve a raiz da subárvore | O(h) |
| `inserir2(&raiz, chave)` | A mesma inserção com ponteiro para ponteiro; devolve 1 ou 0 | O(h) |
| `remover(raiz, chave)` | Remove nos três casos e devolve a raiz da subárvore | O(h) |
| `emOrdem(raiz)` | Imprime as chaves em ordem crescente | O(n) |
| `preOrdem(raiz)` | Imprime a raiz antes das subárvores (mostra a forma) | O(n) |
| `altura(raiz)` | Arestas do caminho mais longo; vazia = -1, folha = 0 | O(n) |
| `liberar(raiz)` | Libera todos os nós em pós-ordem | O(n) |

`h` é a altura da árvore: `⌊log₂ n⌋` quando ela é balanceada e `n − 1` quando é
degenerada (chaves inseridas em ordem).

### Alteração da raiz: duas formas

```c
No *raiz = NULL;
raiz = inserir(raiz, 50);   /* retorno da nova raiz (forma dos slides) */
inserir2(&raiz, 30);        /* ponteiro para ponteiro (forma dos TADs das listas) */
```

Em `inserir` e `remover`, o pai é atualizado pela atribuição do retorno
(`raiz->esq = inserir(raiz->esq, chave)`); nos nós do caminho, a atribuição apenas regrava
o mesmo endereço.

### Remoção

| Caso | O que acontece |
|---|---|
| Folha | O ponteiro do pai passa a ser `NULL` e o nó é liberado |
| Um filho | O filho ocupa o lugar do nó e o nó é liberado |
| Dois filhos | Copia-se a chave do sucessor (mínimo da subárvore direita) e remove-se o sucessor, que tem no máximo um filho |

`remover` localiza a chave; a função auxiliar `removerRaiz`, `static` em `ArvoreBusca.c`,
trata os três casos.

## Erros comuns

- **Descartar o retorno**: `inserir(raiz, 50);` com `raiz == NULL` aloca o nó e o perde
  (vazamento), e a árvore continua vazia.
- **Descartar o retorno na remoção**: `remover(raiz->esq, chave);` libera o nó, mas
  `raiz->esq` continua com o endereço antigo (ponteiro pendente).
- **Comparar cada nó só com os filhos** para verificar se a árvore é uma ABB: a
  propriedade vale para todas as chaves da subárvore.
- **Chamar `minimo` ou `maximo` com a árvore vazia**: as duas funções acessam `raiz->esq`
  (ou `raiz->dir`) sem testar `NULL`.

## Compilação e execução

```bash
make
./teste
```

Saída esperada (as árvores aparecem deitadas: raiz na margem esquerda, subárvore direita
acima):

```

ABB apos inserir 50 30 70 20 40 60 80 35 65:
        80
    70
            65
        60
50
        40
            35
    30
        20
em-ordem:  20 30 35 40 50 60 65 70 80
pre-ordem: 50 30 20 40 35 70 60 65 80
altura = 3

inserir 40 de novo nao altera a arvore: em-ordem = 20 30 35 40 50 60 65 70 80

busca de 65: 50 -> 70 -> 60 -> 65 (encontrada, 4 comparacoes)

busca de 45: 50 -> 30 -> 40 -> NULL (ausente, 3 comparacoes)
buscarRec(35) encontrou o no
minimo = 20, maximo = 80
sucessor de 50 (minimo da subarvore direita) = 60

remover 20 (folha):
        80
    70
            65
        60
50
        40
            35
    30
em-ordem:  30 35 40 50 60 65 70 80
pre-ordem: 50 30 40 35 70 60 65 80
altura = 3

remover 40 (um filho: 35 sobe):
        80
    70
            65
        60
50
        35
    30
em-ordem:  30 35 50 60 65 70 80
pre-ordem: 50 30 35 70 60 65 80
altura = 3

remover 50 (dois filhos: sucessor 60 vai para a raiz):
        80
    70
        65
60
        35
    30
em-ordem:  30 35 60 65 70 80
pre-ordem: 60 30 35 70 65 80
altura = 2

insercao em ordem 10 20 30 40 50 (degenerada, com inserir2):
                50
            40
        30
    20
10
em-ordem:  10 20 30 40 50
pre-ordem: 10 20 30 40 50
altura = 4

busca de 50: 10 -> 20 -> 30 -> 40 -> 50 (encontrada, 5 comparacoes)
```

As remoções do `main` são feitas em sequência (20, depois 40, depois 50), e não cada uma a
partir da árvore original como nos slides; os três casos aparecem da mesma forma.

Verificação de memória:

```bash
valgrind --leak-check=full ./teste
```

O código compila sem nenhum aviso com `-Wall -Wextra` e o `valgrind` não acusa vazamento
nem erro de acesso.

## Convenções

- Nomes das funções iguais aos dos slides.
- Chaves distintas: inserir uma chave repetida não altera a árvore.
- Comentários sem acentuação nos arquivos `.c` e `.h`.
