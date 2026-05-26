#include "graph.h"
#include "defs.h"
#include "utils.h"
#include "dijkstra.h"

/*************************************************************************
 *  Tipo de data: graph
 *
 *  Descrição: Estrutura com:
 *                  1) Inteiro V- número de vértices
 *                  2) Inteiro E- número de aréstas
 *					3) Lista de adjacências - Ponteiro para array do tipo
 *											  LinkedList
 *
 ************************************************************************/

struct graph
{
	int V;
	int E;
	LinkedList **adj;
};

/*************************************************************************
 *  Tipo de data: node
 *
 *  Descrição: Estrutura com:
 *                  1) Inteiro v- vértice
 *                  2) Inteiro weight- peso da aresta
 *
 ************************************************************************/

struct node
{
 	int v;
 	int weight;
};

/*************************************************************************
 *  Função: CreateGraph.
 *
 *  Descrição: Inicializa um grafo e liga todos os vértices necessários.
 *
 *  Argumentos: int V: Número de vértices;
 *				char **Table: Ponteiro duplo para a tabela de palavras;
 *				int max_weight: Restrição imposta para o problema
 *								no ficheiro .pal.
 *
 *  Variáveis: Graph *G: Ponteiro para o grafo.
 *
 *  Valor retornado: Ponteiro para o grafo.
 ************************************************************************/

Graph *CreateGraph(int V, char **Table, int max_weight)
{
	Graph *G=NULL;

	G = GRAPHinit(V);

	G = GRAPHinsert(G,Table, max_weight);

	return G;
}

/*************************************************************************
 *  Função: GRAPHinit.
 *
 *  Descrição: Inicializa um grafo.
 *
 *  Argumentos: int V: Número de vértices.
 *
 *  Variáveis: int i: Auxiliar contador;
 *			   Graph *G: Ponteiro para o grafo.
 *
 *  Valor retornado: Ponteiro para o grafo.
 ************************************************************************/

Graph *GRAPHinit(int V)
{
	int i;
	Graph *G = (Graph*) malloc(sizeof(Graph)); /* Aloca memória para o grafo */
	if(G==NULL)
    _Error();

	G->V = V; /* Define o número de vértices do grafo como V */
	G->E = 0; /* Inicializa o número de arestas do grafo a 0 */

	G->adj = (LinkedList **) malloc((G->V) * sizeof(LinkedList*)); /* Aloca memória para a lista de adjacências */
	if(G->adj==NULL)
    _Error();

	for (i = 0; i < (G->V); i++) /* Inicializa a lista de adjacências a NULL */
		G->adj[i] = NULL;

	return G;

}

/*************************************************************************
 *  Função: GRAPHinsert.
 *
 *  Descrição: Liga todos os vértices necessários.
 *
 *  Argumentos: Graph *G: Ponteiro para o grafo;
 *				char **Table: Ponteiro duplo para a tabela de palavras;
 *				int max_weight: Restrição imposta para o problema
 *								no ficheiro .pal.
 *
 *  Variáveis: int i: Auxiliar contador;
 *			   int j: Auxiliar contador;
 *			   int V: Número de vértices;
 *		       int cost: Peso de uma aresta;
 *			   Link *link: Ponteiro para Link a inserir na
 *						   lista de adjacências.
 *
 *  Valor retornado: Ponteiro para o grafo.
 ************************************************************************/

Graph *GRAPHinsert(Graph *G,char **Table, int max_weight)
{
	int i,j;
	int V;
	int cost=0;
	Link *link;
	V=G->V;

	/* Duplo ciclo for: Compara todos os vértices uns com os outros, não sendo repetidas comparações (caso 1 tenha sido comparado com o 3 não irá ser feita a comparação de 3 com o 1) */
	for(i=0;i<V;i++)
	{
		for(j=i+1;j<V;j++)
		{
		 	 cost = GetWeight(Table[i],Table[j],max_weight); /* Calcula o peso entre os vértices */
			 if(cost <= max_weight) /* Caso seja menor que o peso máximo admitido para o problema */
			 {
					link = LINK(j,cost); /* Cria estutura do tipo Link */
			 		G->adj[i]= insertUnsortedLinkedList(G->adj[i],link); /* Insere no inicio da lista de adjacências, na posição i do array */

			 		link = LINK(i,cost); /* Cria estutura do tipo Link */
			 		G->adj[j]= insertUnsortedLinkedList(G->adj[j],link); /* Insere no inicio da lista de adjacências, na posição j do array */

					G->E++; /* Incrementa o número de arestas */
			 }
		}
	}

	return G;
}

/*************************************************************************
 *  Função: LINK.
 *
 *  Descrição: Cria um ponteiro que aponta para Link e define os seus
 			   valores.
 *
 *  Argumentos: int v: Vértice;
 *				int weight: Peso da aresta.
 *
 *  Variáveis: Link *l: Ponteiro para Link.
 *
 *  Valor retornado: Ponteiro para Link.
 ************************************************************************/

Link *LINK(int v, int weight)
{
	Link *l;

	l=(Link *)malloc(sizeof(Link)); /* Aloca memória para l */
	if(l==NULL)
    _Error();

	l->v=v; /* Define o vértice como v */
	l->weight=weight; /* Define o peso como weight */

	return l;
}

/*************************************************************************
 *  Função: GetWeight.
 *
 *  Descrição: Calcula o peso entre cada vértice.
 *
 *  Argumentos: char *Word1: Ponteiro para a primeira palavra;
 *			    char *Word2: Ponteiro para a segunda palavra;
 *			    int max_weight: Limite máximo para a diferença de
 *								caractéres entre palavras.
 *
 *  Variáveis: int i: Auxiliar contador;
 *			   int count: Número de caracteres diferentes entre palavras.
 *
 *  Valor retornado: maxWT: Caso exceda a diferença de caracteres imposta
 *							por max_weight;
 					 count: Peso da aresta.
 ************************************************************************/

int GetWeight(char *Word1, char *Word2, int max_weight)
{
	int i;
	int count=0;

	for(i=0;i<strlen(Word1);i++)
	{
		if(Word1[i]!=Word2[i]) /* Compara carater a carater as duas palavras */
		{
			count++; /* Caso sejam diferentes incrementa o peso */
			if(max_weight < count) /* Caso exceda a diferença de caracteres */
				return maxWT;
		}
	}
	count=count*count;

	return count;
}


/*************************************************************************
 *  Função: getV.
 *
 *  Descrição: Retorna o número de vértices do grafo.
 *
 *  Argumentos: Graph *G: Ponteiro para o grafo.
 *
 *  Variáveis: Sem variáveis.
 *
 *  Valor retornado: Número de vértices do grafo.
 ************************************************************************/

int getV(Graph *G)
{
  return G->V;
}

/*************************************************************************
 *  Função: getLV.
 *
 *  Descrição: Retorna o vértice.
 *
 *  Argumentos: Link *l: Nó do tipo Link.
 *
 *  Variáveis: Sem variáveis.
 *
 *  Valor retornado: Vértice.
 ************************************************************************/

int getLV(Link *l)
{
  return l->v;
}

/*************************************************************************
 *  Função: getLW.
 *
 *  Descrição: Retorna o peso da aresta.
 *
 *  Argumentos: Link *l: Nó do tipo Link.
 *
 *  Variáveis: Sem variáveis.
 *
 *  Valor retornado: Peso da aresta.
 ************************************************************************/

int getLW(Link *l)
{
  return l->weight;
}

/*************************************************************************
 *  Função: getAdj.
 *
 *  Descrição: Retorna o ponteiro para a lista de adjacências na posição i.
 *
 *  Argumentos: Graph *G: Ponteiro para o grafo;
 *				int i: Índice no array.
 *
 *  Variáveis: Sem variáveis.
 *
 *  Valor retornado: Ponteiro para a lista de adjacências na posição i.
 ************************************************************************/

Item getAdj(Graph *G, int i)
{
  return G->adj[i];
}

/*************************************************************************
 *  Função: FreeGraph.
 *
 *  Descrição: Liberta a memoria alocada para o grafo.
 *
 *  Argumentos: Graph *G: Ponteiro para o grafo.
 *
 *  Variáveis: int i: Auxiliar contador.
 *
 *  Valor retornado: Void.
 ************************************************************************/

void FreeGraph(Graph *G)
{
	int i;

	for(i=0;i<G->V;i++)
	{
		freeLinkedList(G->adj[i],freeLink); /* Liberta a memória alocada para a lista de adjacências */
	}

	free(G->adj); /* Liberta o ponteiro para o array da lista de adjacências */
	free(G); /* Liberta a memória alocada para o grafo */

	return;
}

/*************************************************************************
 *  Função: freeLink.
 *
 *  Descrição: Liberta a memoria alocada para um item.
 *
 *  Argumentos: Item this: Item a associar ao nó.
 *
 *  Variáveis: Sem variáveis.
 *
 *  Valor retornado: Void.
 ************************************************************************/

void freeLink(Item this)
{
	freeL((Link*)this); /* Liberta o nó*/

	return;
}

/*************************************************************************
 *  Função: freeL.
 *
 *  Descrição: Liberta o nó.
 *
 *  Argumentos: Link *a: Nó do tipo Link.
 *
 *  Variáveis: Sem variáveis.
 *
 *  Valor retornado: Void.
 ************************************************************************/

void freeL(Link *a)
{
	free(a);

	return;
}
