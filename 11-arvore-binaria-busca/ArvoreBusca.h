/* ============================================================
   ArvoreBusca.h
   Estrutura de Dados I - UFPB - Aula 16
   Arvore binaria de busca (ABB): para todo no x, toda chave da
   subarvore esquerda e menor que x->chave e toda chave da
   subarvore direita e maior.

   Referencias: CORMEN et al., capitulo 12; WEISS, capitulo 4.
   O codigo segue os slides da aula (forma classica dos
   algoritmos), e nao o codigo do livro do Backes.

   Convencoes:
   - a arvore e acessada por um ponteiro No *raiz;
   - arvore vazia equivale a raiz == NULL;
   - chaves distintas: inserir uma chave repetida nao altera
     a arvore;
   - funcoes que podem mudar a raiz devolvem a nova raiz da
     subarvore, e o chamador reatribui o ponteiro:
         raiz = inserir(raiz, 50);
         raiz = remover(raiz, 50);
   - altura de uma folha = 0; altura da arvore vazia = -1.

   O tipo No continua visivel, como na pasta 10, porque os
   slides e os exercicios percorrem a arvore pelos campos.
   Aqui, porem, a arvore so deve ser alterada pelas funcoes
   inserir e remover: uma ligacao feita a mao pode quebrar a
   propriedade da ABB.
   ============================================================ */

#ifndef ARVORE_BUSCA_H
#define ARVORE_BUSCA_H

typedef struct no {
    int chave;
    struct no *esq;     /* chaves menores */
    struct no *dir;     /* chaves maiores */
} No;

/* --- criacao e destruicao ---------------------------------- */

/* Aloca um no folha com a chave dada; NULL se o malloc falhar. */
No* criarNo(int chave);

/* Libera todos os nos em pos-ordem. Depois da chamada, quem
   chamou deve fazer raiz = NULL. Custo O(n). */
void liberar(No *raiz);

/* --- consulta: custo O(h), um no por nivel ------------------- */

/* Devolve o no com a chave, ou NULL se ela nao estiver na
   arvore. Versao iterativa (sem pilha de execucao). */
No* buscar(No *raiz, int chave);

/* Mesma busca, na forma recursiva. */
No* buscarRec(No *raiz, int chave);

/* No com a menor / maior chave. Exigem raiz != NULL. */
No* minimo(No *raiz);
No* maximo(No *raiz);

/* --- alteracao: custo O(h) ---------------------------------- */

/* Insere a chave como uma nova folha e devolve a raiz da
   subarvore. Se o malloc falhar, a arvore fica inalterada.
   Uso: raiz = inserir(raiz, chave); */
No* inserir(No *raiz, int chave);

/* Mesma insercao com ponteiro para ponteiro, a forma usada nos
   TADs das listas. Devolve 1 se inseriu, 0 se a chave ja
   existia ou se faltou memoria. Uso: inserir2(&raiz, chave); */
int inserir2(No **raiz, int chave);

/* Remove a chave (se existir) e devolve a raiz da subarvore.
   Tres casos: folha, um filho, dois filhos (copia o sucessor,
   o minimo da subarvore direita, e remove o sucessor).
   Uso: raiz = remover(raiz, chave); */
No* remover(No *raiz, int chave);

/* --- percursos e medidas: custo O(n) ------------------------ */

/* Em-ordem: imprime as chaves em ordem crescente. */
void emOrdem(No *raiz);

/* Pre-ordem: a raiz antes das subarvores; mostra a forma. */
void preOrdem(No *raiz);

/* Arestas do caminho mais longo ate uma folha. */
int altura(No *raiz);

#endif
