/* ArvoreBinaria.c - implementacao da arvore binaria encadeada
   (Aula 15). Todas as funcoes, exceto criarNo, seguem o mesmo
   padrao recursivo: caso base na arvore vazia (NULL) e uma
   chamada para cada subarvore. */
#include <stdio.h>
#include <stdlib.h>
#include "ArvoreBinaria.h"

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
    liberar(raiz->esq);         /* libera a subarvore esquerda */
    liberar(raiz->dir);         /* libera a subarvore direita */
    free(raiz);                 /* o no e liberado por ultimo */
}

void preOrdem(No *raiz) {
    if (raiz == NULL)
        return;
    printf("%d ", raiz->chave); /* visita */
    preOrdem(raiz->esq);
    preOrdem(raiz->dir);
}

void emOrdem(No *raiz) {
    if (raiz == NULL)
        return;
    emOrdem(raiz->esq);
    printf("%d ", raiz->chave); /* visita */
    emOrdem(raiz->dir);
}

void posOrdem(No *raiz) {
    if (raiz == NULL)
        return;
    posOrdem(raiz->esq);
    posOrdem(raiz->dir);
    printf("%d ", raiz->chave); /* visita */
}

int contarNos(No *raiz) {
    if (raiz == NULL)
        return 0;
    return 1 + contarNos(raiz->esq)
             + contarNos(raiz->dir);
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
