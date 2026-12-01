/* ArvoreBusca.c - implementacao da arvore binaria de busca
   (Aula 16). Busca, insercao e remocao percorrem um unico
   caminho da raiz para baixo: custo O(h). */
#include <stdio.h>
#include <stdlib.h>
#include "ArvoreBusca.h"

No* criarNo(int chave) {
    No *novo = (No *) malloc(sizeof(No));
    if (novo == NULL)
        return NULL;            /* sem memoria disponivel */
    novo->chave = chave;
    novo->esq = NULL;           /* todo no nasce folha */
    novo->dir = NULL;
    return novo;
}

void liberar(No *raiz) {
    if (raiz == NULL)
        return;
    liberar(raiz->esq);
    liberar(raiz->dir);
    free(raiz);                 /* o no e liberado por ultimo */
}

/* ---------------- busca ---------------- */

No* buscar(No *raiz, int chave) {
    No *p = raiz;
    while (p != NULL && p->chave != chave) {
        if (chave < p->chave)
            p = p->esq;         /* descarta a subarvore direita */
        else
            p = p->dir;         /* descarta a subarvore esquerda */
    }
    return p;                   /* NULL: chave ausente */
}

No* buscarRec(No *raiz, int chave) {
    if (raiz == NULL || raiz->chave == chave)
        return raiz;
    if (chave < raiz->chave)
        return buscarRec(raiz->esq, chave);
    return buscarRec(raiz->dir, chave);
}

No* minimo(No *raiz) {          /* raiz != NULL */
    while (raiz->esq != NULL)
        raiz = raiz->esq;
    return raiz;
}

No* maximo(No *raiz) {          /* raiz != NULL */
    while (raiz->dir != NULL)
        raiz = raiz->dir;
    return raiz;
}

/* ---------------- insercao ---------------- */

No* inserir(No *raiz, int chave) {
    if (raiz == NULL)
        return criarNo(chave);  /* posicao encontrada */
    if (chave < raiz->chave)
        raiz->esq = inserir(raiz->esq, chave);
    else if (chave > raiz->chave)
        raiz->dir = inserir(raiz->dir, chave);
    return raiz;                /* raiz da subarvore */
}

int inserir2(No **raiz, int chave) {
    if (*raiz == NULL) {
        *raiz = criarNo(chave);
        return *raiz != NULL;
    }
    if (chave < (*raiz)->chave)
        return inserir2(&(*raiz)->esq, chave);
    if (chave > (*raiz)->chave)
        return inserir2(&(*raiz)->dir, chave);
    return 0;                   /* chave repetida */
}

/* ---------------- remocao ---------------- */

/* Remove o proprio no recebido e devolve quem ocupa o seu
   lugar. Funcao auxiliar, visivel apenas neste arquivo. */
static No* removerRaiz(No *no) {
    No *filho, *suc;
    if (no->esq == NULL) {      /* folha ou so filho direito */
        filho = no->dir;
        free(no);
        return filho;
    }
    if (no->dir == NULL) {      /* so filho esquerdo */
        filho = no->esq;
        free(no);
        return filho;
    }
    suc = minimo(no->dir);      /* dois filhos: sucessor */
    no->chave = suc->chave;
    no->dir = remover(no->dir, suc->chave);
    return no;
}

No* remover(No *raiz, int chave) {
    if (raiz == NULL)
        return NULL;            /* chave ausente */
    if (chave < raiz->chave)
        raiz->esq = remover(raiz->esq, chave);
    else if (chave > raiz->chave)
        raiz->dir = remover(raiz->dir, chave);
    else
        raiz = removerRaiz(raiz);   /* chave encontrada */
    return raiz;
}

/* ---------------- percursos e medidas ---------------- */

void emOrdem(No *raiz) {
    if (raiz == NULL)
        return;
    emOrdem(raiz->esq);
    printf("%d ", raiz->chave);
    emOrdem(raiz->dir);
}

void preOrdem(No *raiz) {
    if (raiz == NULL)
        return;
    printf("%d ", raiz->chave);
    preOrdem(raiz->esq);
    preOrdem(raiz->dir);
}

int altura(No *raiz) {
    int he, hd;
    if (raiz == NULL)
        return -1;              /* arvore vazia */
    he = altura(raiz->esq);
    hd = altura(raiz->dir);
    if (he > hd)
        return he + 1;
    return hd + 1;
}
