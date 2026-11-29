/* Programa de teste da biblioteca: monta a arvore de exemplo da
   Aula 15, reproduz os traces dos tres percursos e da altura, e
   compara com uma arvore de um no por nivel. */
#include <stdio.h>
#include "ArvoreBinaria.h"

static void mostra(const char *rotulo, void (*percurso)(No *), No *raiz) {
    printf("%-11s", rotulo);
    percurso(raiz);
    printf("\n");
}

/* Desenha a arvore deitada: a subarvore direita fica em cima,
   a raiz na margem esquerda e cada nivel recua 4 colunas. */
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

int main(void) {
    No *raiz, *lista;

    /* arvore dos slides:      1
                             /   \
                            2     3
                           / \     \
                          4   5     6          */
    raiz = criarNo(1);
    if (raiz == NULL) {
        printf("falha na alocacao\n");
        return 1;
    }
    raiz->esq = criarNo(2);
    raiz->dir = criarNo(3);
    if (raiz->esq == NULL || raiz->dir == NULL) {
        printf("falha na alocacao\n");
        liberar(raiz);
        return 1;
    }
    raiz->esq->esq = criarNo(4);
    raiz->esq->dir = criarNo(5);
    raiz->dir->dir = criarNo(6);
    /* se um destes tres malloc falhar, o ponteiro fica NULL e a
       arvore apenas perde a folha: contarNos mostra a diferenca */

    printf("arvore de exemplo (deitada, raiz a esquerda):\n");
    desenha(raiz, 0);
    mostra("pre-ordem:", preOrdem, raiz);
    mostra("em-ordem:", emOrdem, raiz);
    mostra("pos-ordem:", posOrdem, raiz);
    printf("contarNos = %d\n", contarNos(raiz));
    printf("altura    = %d\n", altura(raiz));
    printf("altura da subarvore de raiz 3 = %d\n", altura(raiz->dir));
    printf("altura de uma folha (no 4)    = %d\n", altura(raiz->esq->esq));
    printf("altura da arvore vazia        = %d\n", altura(NULL));

    liberar(raiz);
    raiz = NULL;                /* evita ponteiro pendente */
    printf("apos liberar: contarNos = %d\n", contarNos(raiz));

    /* mesma quantidade de nos em cada nivel: altura maxima n - 1 */
    lista = criarNo(10);
    if (lista != NULL) {
        lista->dir = criarNo(20);
        if (lista->dir != NULL)
            lista->dir->dir = criarNo(30);
        printf("\num no por nivel (10, 20, 30):\n");
        desenha(lista, 0);
        printf("contarNos = %d, altura = %d\n", contarNos(lista), altura(lista));
        liberar(lista);
        lista = NULL;
    }
    return 0;
}
