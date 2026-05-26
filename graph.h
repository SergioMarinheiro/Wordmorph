#ifndef _GRAPH_H
#define _GRAPH_H

#include <stdio.h>
#include <stdlib.h>

#include "defs.h"
#include "LinkedList.h"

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

typedef struct graph Graph;

/*************************************************************************
 *  Tipo de data: node
 *
 *  Descrição: Estrutura com:
 *                  1) Inteiro v- vértice
 *                  2) Inteiro weight- peso da aresta
 *
 ************************************************************************/

typedef struct node Link;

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

Graph *CreateGraph(int V, char **Table, int max_weight);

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

Graph *GRAPHinit(int V);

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

Graph *GRAPHinsert(Graph *G,char **Table, int max_weight);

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

Link *LINK(int v, int weight);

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

int GetWeight(char *Word1, char *Word2, int max_weight);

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

int getV(Graph *G);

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

int getLV(Link *l);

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

int getLW(Link *l);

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

Item getAdj(Graph *G, int i);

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

void FreeGraph(Graph *G);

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

void freeLink(Item this);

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

void freeL(Link *a);

#endif
