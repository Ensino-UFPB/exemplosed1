/* ============================================================
   ArvoreBinaria.h
   Estrutura de Dados I - UFPB - Aula 15
   Arvore binaria por encadeamento: cada no guarda uma chave e
   dois ponteiros, esq e dir, para as raizes das subarvores.

   Referencias: CORMEN et al., secao 10.4; WEISS, capitulo 4.
   O codigo segue os slides da aula, que usam a forma classica
   dos algoritmos, e nao o codigo do livro do Backes.

   Convencoes:
   - a arvore e acessada por um ponteiro No *raiz;
   - arvore vazia equivale a raiz == NULL;
   - altura de uma folha = 0; altura da arvore vazia = -1.

   Diferenca em relacao as pastas anteriores: o tipo No NAO e
   opaco. Uma arvore binaria sem regra de organizacao e montada
   a mao (raiz->esq = criarNo(2)), como no slide de montagem da
   aula, e isso exige acesso aos campos. Na arvore binaria de
   busca a insercao passa a organizar os nos.
   ============================================================ */

#ifndef ARVORE_BINARIA_H
#define ARVORE_BINARIA_H

typedef struct no {
    int chave;
    struct no *esq;     /* raiz da subarvore esquerda */
    struct no *dir;     /* raiz da subarvore direita */
} No;

/* --- criacao e destruicao ---------------------------------- */

/* Aloca um no com a chave dada e esq = dir = NULL (todo no
   nasce folha). Devolve NULL se o malloc falhar. Custo O(1). */
No* criarNo(int chave);

/* Libera todos os nos em pos-ordem: as duas subarvores antes do
   proprio no, porque os ponteiros esq e dir estao dentro dele.
   Depois da chamada, quem chamou deve fazer raiz = NULL.
   Custo O(n). */
void liberar(No *raiz);

/* --- percursos em profundidade ------------------------------
   Imprimem as chaves na ordem de visita, separadas por espaco.
   Custo O(n); pilha de execucao O(h). ------------------------ */

/* raiz, subarvore esquerda, subarvore direita */
void preOrdem(No *raiz);

/* subarvore esquerda, raiz, subarvore direita */
void emOrdem(No *raiz);

/* subarvore esquerda, subarvore direita, raiz */
void posOrdem(No *raiz);

/* --- consultas que combinam os resultados das subarvores ----
   Seguem o padrao: caso base na arvore vazia e combinacao apos
   as duas chamadas (pos-ordem). Custo O(n). ------------------ */

/* Numero de nos. Arvore vazia: 0. */
int contarNos(No *raiz);

/* Numero de arestas do caminho mais longo ate uma folha.
   Arvore vazia: -1; folha: 0. */
int altura(No *raiz);

#endif
