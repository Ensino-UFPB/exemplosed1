/* Programa de teste da biblioteca: reproduz os exemplos da
   Aula 16 (construcao, buscas, tres casos de remocao e arvore
   degenerada). */
#include <stdio.h>
#include "ArvoreBusca.h"

/* Desenha a arvore deitada: subarvore direita em cima, raiz na
   margem esquerda, cada nivel recua 4 colunas. */
static void desenha(No *raiz, int nivel) {
    int i;
    if (raiz == NULL)
        return;
    desenha(raiz->dir, nivel + 1);
    for (i = 0; i < nivel; i++)
        printf("    ");
    printf("%d\n", raiz->chave);
    desenha(raiz->esq, nivel + 1);
}

static void mostra(const char *titulo, No *raiz) {
    printf("\n%s\n", titulo);
    desenha(raiz, 0);
    printf("em-ordem:  ");
    emOrdem(raiz);
    printf("\npre-ordem: ");
    preOrdem(raiz);
    printf("\naltura = %d\n", altura(raiz));
}

/* Repete o caminho da busca iterativa, imprimindo cada
   comparacao, como no trace dos slides. */
static void rastreiaBusca(No *raiz, int chave) {
    No *p = raiz;
    int comparacoes = 0;
    printf("\nbusca de %d: ", chave);
    while (p != NULL && p->chave != chave) {
        comparacoes++;
        printf("%d -> ", p->chave);
        if (chave < p->chave)
            p = p->esq;
        else
            p = p->dir;
    }
    if (p == NULL) {
        printf("NULL (ausente, %d comparacoes)\n", comparacoes);
    } else {
        comparacoes++;
        printf("%d (encontrada, %d comparacoes)\n", p->chave, comparacoes);
    }
}

int main(void) {
    int chaves[] = {50, 30, 70, 20, 40, 60, 80, 35, 65};
    int n = sizeof(chaves) / sizeof(chaves[0]);
    int i;
    No *raiz = NULL, *degenerada = NULL, *p;

    /* construcao: cada chave entra como folha */
    for (i = 0; i < n; i++)
        raiz = inserir(raiz, chaves[i]);
    mostra("ABB apos inserir 50 30 70 20 40 60 80 35 65:", raiz);

    raiz = inserir(raiz, 40);   /* repetida: nada muda */
    printf("\ninserir 40 de novo nao altera a arvore: em-ordem = ");
    emOrdem(raiz);
    printf("\n");

    rastreiaBusca(raiz, 65);
    rastreiaBusca(raiz, 45);
    p = buscarRec(raiz, 35);
    printf("buscarRec(35) %s\n", p != NULL ? "encontrou o no" : "devolveu NULL");
    printf("minimo = %d, maximo = %d\n", minimo(raiz)->chave, maximo(raiz)->chave);
    printf("sucessor de 50 (minimo da subarvore direita) = %d\n", minimo(raiz->dir)->chave);

    /* os tres casos da remocao */
    raiz = remover(raiz, 20);
    mostra("remover 20 (folha):", raiz);
    raiz = remover(raiz, 40);
    mostra("remover 40 (um filho: 35 sobe):", raiz);
    raiz = remover(raiz, 50);
    mostra("remover 50 (dois filhos: sucessor 60 vai para a raiz):", raiz);
    raiz = remover(raiz, 99);   /* ausente: nada muda */

    liberar(raiz);
    raiz = NULL;

    /* mesmas chaves em ordem crescente: arvore degenerada */
    for (i = 10; i <= 50; i += 10)
        if (!inserir2(&degenerada, i))
            printf("falha ao inserir %d\n", i);
    mostra("insercao em ordem 10 20 30 40 50 (degenerada, com inserir2):", degenerada);
    rastreiaBusca(degenerada, 50);
    liberar(degenerada);
    degenerada = NULL;

    return 0;
}
