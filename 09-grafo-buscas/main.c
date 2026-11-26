/* Programa de teste da biblioteca: reproduz os traces da Aula 13
   (DFS e BFS a partir do vertice 0 no grafo de exemplo dos slides)
   e mostra o que acontece com um vertice inalcancavel. */
#include <stdio.h>
#include "Grafo.h"

#define NV 6

static void mostraOrdem(const char *rotulo, int *ordem, int n) {
    int i;
    printf("%-34s", rotulo);
    for (i = 0; i < n; i++)
        printf(" %d", ordem[i]);
    printf("   (%d vertices)\n", n);
}

static void mostraVetor(const char *rotulo, int *v, int n) {
    int i;
    printf("%-6s", rotulo);
    for (i = 0; i < n; i++)
        printf(" %3d", v[i]);
    printf("\n");
}

int main(void) {
    Grafo *gr, *g2;
    int ordem[NV], dist[NV], ant[NV], n;

    /* grafo dos slides: arestas inseridas nesta ordem para que cada
       linha fique com os vizinhos em ordem crescente */
    gr = cria_Grafo(NV, 3, 0);
    if (gr == NULL) {
        printf("falha na alocacao\n");
        return 1;
    }
    insereAresta(gr, 0, 1, 0, 0);
    insereAresta(gr, 0, 2, 0, 0);
    insereAresta(gr, 1, 3, 0, 0);
    insereAresta(gr, 1, 4, 0, 0);
    insereAresta(gr, 2, 4, 0, 0);
    insereAresta(gr, 3, 5, 0, 0);
    insereAresta(gr, 4, 5, 0, 0);
    printf("lista de adjacencia:\n");
    imprime_Grafo(gr);

    n = buscaProfundidade_Grafo(gr, 0, ordem);
    mostraOrdem("DFS recursiva a partir de 0:", ordem, n);

    n = buscaProfundidadeIterativa_Grafo(gr, 0, ordem);
    mostraOrdem("DFS com pilha a partir de 0:", ordem, n);

    n = buscaLargura_Grafo(gr, 0, ordem, dist, ant);
    mostraOrdem("BFS a partir de 0:", ordem, n);
    {
        int idx[NV] = {0, 1, 2, 3, 4, 5};
        mostraVetor("v:", idx, NV);
    }
    mostraVetor("dist:", dist, NV);
    mostraVetor("ant:", ant, NV);
    printf("caminho de 0 ate 5: ");
    imprimeCaminho(ant, 5);
    printf("   (%d arestas)\n", dist[5]);

    printf("busca com vertice invalido = %d\n", buscaLargura_Grafo(gr, 9, ordem, dist, ant));
    libera_Grafo(gr);

    /* grafo desconexo: o vertice 3 nao e alcancavel a partir de 0 */
    g2 = cria_Grafo(4, 2, 0);
    if (g2 == NULL) {
        printf("falha na alocacao\n");
        return 1;
    }
    insereAresta(g2, 0, 1, 0, 0);
    insereAresta(g2, 1, 2, 0, 0);
    n = buscaLargura_Grafo(g2, 0, ordem, dist, ant);
    mostraOrdem("grafo desconexo, BFS a partir de 0:", ordem, n);
    printf("dist[3] = %d (inalcancavel)\n", dist[3]);
    libera_Grafo(g2);
    return 0;
}
