# Aula 13 · Busca em profundidade e em largura

Buscas sobre o TAD grafo da Aula 12 (pasta `08-grafo-lista-adjacencia`): a busca em
profundidade nas versões recursiva e com pilha explícita, e a busca em largura com os
vetores `dist` e `ant`, que resolvem o menor caminho em número de arestas.

Referência: BACKES, A. R. *Algoritmos e estruturas de dados em linguagem C*, capítulo 10,
seções 10.5.1 e 10.5.2. O código segue o pseudocódigo dos slides, que usa a forma clássica
dos algoritmos.

## O que muda em relação ao livro

- As funções devolvem a **ordem de visita** em `ordem[]` e a quantidade de vértices
  visitados. Na busca em profundidade do livro, o vetor `visitado` recebe um contador
  passado por valor a cada chamada, o que registra a profundidade da recursão, e não a
  ordem de visita.
- A busca em largura também preenche `dist[]` e `ant[]`, como nos slides.
- Foi acrescentada a busca em profundidade com **pilha explícita**, que não está no livro.

O TAD (`cria_Grafo`, `libera_Grafo`, `insereAresta`, `removeAresta`, `imprime_Grafo`)
é o mesmo da pasta 08, com o teste de linha cheia em `insereAresta`.

## Arquivos

| Arquivo | Conteúdo |
|---|---|
| `Grafo.h` | Tipo opaco `Grafo` e protótipos do TAD e das buscas |
| `Grafo.c` | `struct grafo`, o TAD e as três buscas |
| `main.c` | Demonstração com o grafo dos slides e um grafo desconexo |
| `Makefile` | Compilação separada dos módulos |

## Grafo de exemplo

O mesmo dos traces da aula: 6 vértices, 7 arestas, vizinhos em ordem crescente.

```
      1 ───── 3
    ╱   ╲       ╲
  0       ╲       5
    ╲       ╲   ╱
      2 ───── 4
```

| Vértice | Vizinhos |
|---|---|
| 0 | 1, 2 |
| 1 | 0, 3, 4 |
| 2 | 0, 4 |
| 3 | 1, 5 |
| 4 | 1, 2, 5 |
| 5 | 3, 4 |

As arestas são inseridas na ordem {0,1}, {0,2}, {1,3}, {1,4}, {2,4}, {3,5}, {4,5}; com
essa ordem, cada linha de `arestas` fica com os vizinhos em ordem crescente. Outra ordem
de inserção muda a ordem de visita, e o resultado continua correto.

## As três buscas

| Função | Estrutura auxiliar | Ordem a partir de 0 |
|---|---|---|
| `buscaProfundidade_Grafo` | pilha de chamadas (recursão) | 0, 1, 3, 5, 4, 2 |
| `buscaProfundidadeIterativa_Grafo` | pilha explícita (vetor) | 0, 1, 3, 5, 4, 2 |
| `buscaLargura_Grafo` | fila (vetor) | 0, 1, 2, 3, 4, 5 |

- **Recursiva:** a função auxiliar `visita` marca o vértice **ao entrar** na chamada e
  chama a si mesma para cada vizinho ainda não visitado. O retrocesso é o retorno da
  chamada.
- **Com pilha explícita:** um vértice pode ser empilhado mais de uma vez; ao ser
  desempilhado já visitado, é descartado. Os vizinhos são empilhados em **ordem inversa**,
  para que o primeiro da linha saia primeiro e a ordem coincida com a da recursiva. A pilha
  é um vetor de `nro_vert * grau_max + 1` posições, limite do total de empilhamentos.
- **Busca em largura:** o vértice é marcado **ao ser enfileirado**, e não ao sair da fila,
  para que nenhum vértice entre duas vezes. A fila é um vetor de `nro_vert` posições,
  porque cada vértice entra nela uma única vez.

A pilha e a fila são vetores internos às funções, e não os TADs das aulas 09 e 10, porque
aqueles armazenam `struct aluno`. A lógica é a mesma: `topo` em `pilha[topo - 1]`, e
`inicio` e `final` na fila.

## Menor caminho em número de arestas

Depois da busca em largura, `dist[v]` é o menor número de arestas de `ini` até `v`, e
`ant[v]` é o vértice a partir do qual `v` foi descoberto. Um vértice inalcançável fica
com `dist[v] = -1`, valor que representa o ∞ do pseudocódigo.

| v | 0 | 1 | 2 | 3 | 4 | 5 |
|---|---|---|---|---|---|---|
| `dist` | 0 | 1 | 1 | 2 | 2 | 3 |
| `ant` | -1 | 0 | 0 | 1 | 1 | 3 |

`imprimeCaminho(ant, 5)` segue `ant` de trás para frente, 5 ← 3 ← 1 ← 0, e a recursão
inverte a ordem: `0 -> 1 -> 3 -> 5`.

## Custos

| Função | Custo | Memória auxiliar |
|---|---|---|
| `buscaProfundidade_Grafo` | O(\|V\| + \|A\|) | `visitado` e até \|V\| chamadas na pilha de execução |
| `buscaProfundidadeIterativa_Grafo` | O(\|V\| + \|A\|) | `visitado` e a pilha, O(\|A\|) no pior caso |
| `buscaLargura_Grafo` | O(\|V\| + \|A\|) | `visitado` e a fila, O(\|V\|) |
| `imprimeCaminho` | O(comprimento do caminho) | pilha de execução |

Cada vértice é visitado uma vez e cada linha de `arestas` é percorrida uma vez: no
exemplo, 2 · 7 = 14 testes de `visitado[w]`.

## Erros comuns

- **Não marcar o vértice antes da chamada recursiva:** em grafo não dirigido, `visita(0)`
  chama `visita(1)`, que chama `visita(0)` de novo, até estourar a pilha de execução
  (stack overflow).
- **Marcar visitado só ao desenfileirar:** o vértice 4 entra duas vezes na fila (a partir
  de 1 e de 2) e a fila de `nro_vert` posições pode estourar.
- **Esquecer os `free` de `visitado`, da pilha ou da fila:** cada busca vaza memória
  (o `valgrind` acusa).

## Compilação e execução

```bash
make
./teste
```

Saída esperada:

```
lista de adjacencia:
  0 (grau 2): 1 2
  1 (grau 3): 0 3 4
  2 (grau 2): 0 4
  3 (grau 2): 1 5
  4 (grau 3): 1 2 5
  5 (grau 2): 3 4
DFS recursiva a partir de 0:       0 1 3 5 4 2   (6 vertices)
DFS com pilha a partir de 0:       0 1 3 5 4 2   (6 vertices)
BFS a partir de 0:                 0 1 2 3 4 5   (6 vertices)
v:       0   1   2   3   4   5
dist:    0   1   1   2   2   3
ant:    -1   0   0   1   1   3
caminho de 0 ate 5: 0 -> 1 -> 3 -> 5   (3 arestas)
busca com vertice invalido = -1
grafo desconexo, BFS a partir de 0: 0 1 2   (3 vertices)
dist[3] = -1 (inalcancavel)
```

Verificação de memória:

```bash
valgrind --leak-check=full ./teste
```

O código compila sem nenhum aviso com `-Wall -Wextra` e o `valgrind` não acusa vazamento
nem erro de acesso.

## Convenções

- Nomes das buscas no padrão do livro (`buscaProfundidade_Grafo`, `buscaLargura_Grafo`).
- As buscas devolvem a quantidade de vértices visitados, ou `-1` se `gr` for `NULL` ou
  `ini` for inválido.
- Os vetores `ordem`, `dist` e `ant` são alocados por quem chama, com `nro_vert` posições.
- Comentários sem acentuação nos arquivos `.c` e `.h`.
