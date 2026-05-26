/* Previne inclusões multiplas */
#ifndef _DIJKSTRA_H
#define _DIJKSTRA_H

#include <stdio.h>
#include <stdlib.h>

#include "defs.h"


/*************************************************************************
 *  Tipo de data: Heap
 *
 *  Descrição: Estrutura com:
 *					1) Inteiro com o tamanho atual da Heap
 *					2) Inteiro com o tamanho inicial da Heap
 *                  3) Array de inteiros que indica a posição de um vértice
 *					   na Heap
 *                  4) Array de estruturas HeapNode
 *
 ************************************************************************/

typedef struct Heap Heap;

/*************************************************************************
 *  Tipo de data: HeapNode
 *
 *  Descrição: Estrutura com:
 *					1) Inteiro que indica o vértice
 *					2) Inteiro que indica o peso do caminho até ao vértice
 *
 ************************************************************************/

typedef struct HeapNode HeapNode;

/*************************************************************************
 *  Tipo de data: Solution
 *
 *  Descrição: Estrutura com:
 *          1) Inteiro que indica o vértice de origem do caminho
 *          2) Inteiro que indica o vértice de destino do caminho
 *          3) Inteiro que indica o índice a aceder no ArrayTables
 *          4) Inteiro que indica o número de vértices no grafo
 *          5) Array que guarda os caminhos mais curtos até
 *             aos vértices do grafo
 *          6) Array que guarda os pesos dos caminhos até aos
 *             vértices do grafo
 *
 ************************************************************************/

typedef struct Solution Solution;


/*************************************************************************
 *  Função: dijkstra.
 *
 *  Descrição: Soluciona o problema do caminho mais curto(barato) entre
 *			       dois nós de um grafo não direccionado.
 *
 *
 *  Argumentos: FILE *f: Ficheiro de saída .path;
 *				      int src: Vértice de origem;
 *				      int destination: Vértice para o qual queremos encontrar
 *								               caminho;
 *				      int Restristion: Restrição imposta pelo problema;
 *				      char **Table: Ponteiro duplo para a tabela de palavras do
 *							              tamanho do problema;
 *              int index: Inteiro que indica o índice a aceder no 
 *                         ArrayTables. 
 *
 *
 *  Variáveis: int v: Variável para fins de contagem;
 *             int u: Variável auxiliar;
 *             int R: Peso máximo permitido no caminho entre dois nós;
 *             int V: Número de vértices do grafo;
 *				     int* wt: Array que guarda pesos dos caminhos até aos
 *						          vértices do grafo;
 *				     int* st: Array que guarda os caminhos mais curtos até
 *						          aos vértices do grafo;
 *				     LinkedList *aux: Variável auxiliara para percorrer as
 *								              listas de adjacências;
 *				     Link *N: Variável auxiliar para guardar nós da lista de
 *						          adjacências;
 *				     Heap *Heap: Heap com todos os vértices do grafo;
 *				     HeapNode* HeapNode: Variável auxiliar para guardar nós
 *						                     da Heap;
 *             Solution *S: Guarda a solução do problema. 
 *
 *  Valor retornado: S.
 ************************************************************************/

Solution *dijkstra(Graph *graph, int src, int destination, int Restriction, char **Table, int index);

/*************************************************************************
 *  Função: newHeapNode.
 *
 *  Descrição: Cria e inicializa o HeapNode.
 *
 *  Argumentos: int v: vértice correspondente ao nó;
 *				int dist: peso associado ao caminho até ao vértice v.
 *
 *	Variáveis: HeapNode *heapNode: estrutura onde será guardada a
 								   informação.
 *
 *  Valor retornado: heapNode.
 ************************************************************************/

HeapNode* newHeapNode(int v, int dist);

/*************************************************************************
 *  Função: swapHeapNode.
 *
 *  Descrição: Troca a posição de dois elementos da Heap.
 *
 *  Argumentos: HeapNode** a: elemento a trocar;
 *				HeapNode** b: elemento a trocar.
 *
 *	Variáveis: HeapNode *t: elemento auxiliar à troca.
 *
 *  Valor retornado: Void.
 ************************************************************************/

void swapHeapNode(struct HeapNode** a, struct HeapNode** b);


/*************************************************************************
 *  Função: Heapify.
 *
 *  Descrição: Compara o elemento idx da Heap com os seus filhos e procede a
 *			   alterações, se necessário, de modo a cumprir as propriedades
 *			   da estrutura de dados min Heap (o valor dos pais tem de ser
 *			   menor ou igual que o valor dos filhos);
 *			   Atualiza o array pos, de acordo com as alterações feitas.
 *
 *  Argumentos: Heap* Heap: Heap com todos os vértices do grafo;
 *       		int idx: primeiro elemento a ser comparado.
 *
 *	Variáveis: int smallest: Variável para fins de comparação;
 *			   int left: Variável para fins de comparação;
 *			   int right: Variável para fins de comparação;
 *			   HeapNode *smallestNode: HeapNode que guarda o Node com menor
 *									   dist, se este existir;
 *			   HeapNode *idx: HeapNode a ser comparado.
 *
 *  Valor retornado: Void.
 ************************************************************************/

void Heapify(Heap* Heap, int idx);

/*************************************************************************
 *  Função: isEmpty.
 *
 *  Descrição: Verifica se ainda existem elementos na Heap, através da
 *			   variável size.
 *
 *  Argumentos: Heap* Heap: Heap com todos os vértices do grafo.
 *
 *	Variáveis:
 *
 *  Valor retornado: 0, se Heap->size for 0.
 ************************************************************************/
 
 int isEmpty(Heap* Heap);

/*************************************************************************
 *  Função: createHeap.
 *
 *  Descrição: Cria a Heap com o tamanho igual ao número de vértices do
 			   grafo.
 *
 *  Argumentos: int capacity: número de vértices do grafo correspondente
 							  ao problema.
 *
 *	Variáveis: int i: variável para fins de contagem.
 *
 *  Valor retornado: Heap* heap.
 ************************************************************************/
 
 Heap* createHeap(int capacity);

/*************************************************************************
 *  Função: extractMin.
 *
 *  Descrição: Retira e elemento root da Heap.
 *
 *  Argumentos: Heap* Heap: Heap com todos os vértices do grafo..
 *
 *	Variáveis: HeapNode *root: Guarda a informação do HeapNode root, que
 							   vai ser eliminado da Heap.
 *
 *  Valor retornado: HeapNode *root.
 ************************************************************************/

HeapNode* extractMin(Heap* Heap);


/*************************************************************************
 *  Função: decreaseKey.
 *
 *  Descrição: Atualiza o peso de um vértice na Heap.
 *
 *  Argumentos: Heap* Heap: Heap com todos os vértices do grafo;
 *				int v:  vértice cuja informação queremos atualizar;
 *				int dist: valor no peso a ser atualizado.
 *
 *	Variáveis: int i: Guarda a posição atual do vértice v no array da Heap.
 *
 *  Valor retornado: Void.
 ************************************************************************/

void decreaseKey(Heap* Heap, int v, int dist);

/*************************************************************************
 *  Função: isInHeap.
 *
 *  Descrição: Verifica se um dado vértice v ainda se encontra na Heap.
 *
 *  Argumentos: Heap* Heap: Heap com todos os vértices do grafo;
 *				int v: vértice que queremos verificar.
 *
 *	Variáveis:
 *
 *  Valor retornado: 0, se não se encontrar na Heap;
 *					 1, se o vértice ainda se encontra na Heap.
 ************************************************************************/

int isInHeap(Heap *Heap, int v);

/*************************************************************************
 *  Função: freeHeap.
 *
 *  Descrição: Liberta a Heap e todos os seus componentes.
 *
 *  Argumentos: Heap *Heap: Heap com todos os vértices do grafo.
 *
 *	Variáveis: int i: Auxiliar contador.
 *
 *  Valor retornado: Void.
 ************************************************************************/

void freeHeap(Heap* Heap);

/*************************************************************************
 *  Função: WriteFile.
 *
 *  Descrição: Escreve uma solução no ficheiro de saída.
 *
 *  Argumentos: FILE *f: ficheiro de saída;
 *              Solution *S: Solução a ser escrita no ficheiro;
 *              char ***ArrayTables: Array de Tabelas de palavras.
 *
 *  Variáveis: int *path: Array de inteiros auxiliar;
 *             int i: Variável para fins de contagem;
 *             int j: Váriavel para fins de contagem;
 *             int next: Variável auxiliar;
 *             char **Table: Tabela de palavras do tamanho do problema;
 *             int V: Número de vértices no grafo.
 *
 *  Valor retornado: Void.
 ************************************************************************/

void WriteFile(FILE *f, Solution *S, char ***ArrayTables);

/*************************************************************************
 *  Função: SOLUTION.
 *
 *  Descrição: Cria uma estrutura Solution com todos os dados.
 *
 *  Argumentos: int src: Inteiro que indica o vértice de origem do caminho;
 *              int dest: Inteiro que indica o vértice de destino do 
 *                        caminho;
 *              int *st: Array que guarda os caminhos mais curtos até
 *                       aos vértices do grafo;
 *              int *wt: Array que guarda os pesos dos caminhos até aos
 *                       vértices do grafo:
 *              int index: Inteiro que indica o índice a aceder no 
 *                         ArrayTables;
 *              int V: Inteiro que indica o número de vértices no grafo.
 *
 *  Variáveis: Solution *S: Estrutura Solution a ser criada.
 *
 *  Valor retornado: S.
 ************************************************************************/

Solution *SOLUTION(int src, int dest, int *st, int *wt, int index, int V);

/*************************************************************************
 *  Função: getST.
 *
 *  Descrição: Retorna a st da solução.
 *
 *  Argumentos: Solution *S: Solução a que queremos aceder.
 *
 *  Variáveis: Sem variáveis.
 *
 *  Valor retornado: S->st.
 ************************************************************************/

int *getST(Solution *S);

/*************************************************************************
 *  Função: getWT.
 *
 *  Descrição: Retorna a wt da solução.
 *
 *  Argumentos: Solution *S: Solução a que queremos aceder.
 *
 *  Variáveis: Sem variáveis.
 *
 *  Valor retornado: S->wt.
 ************************************************************************/

int *getWT(Solution *S);

/*************************************************************************
 *  Função: getSRC.
 *
 *  Descrição: Retorna o inteiro src da solução.
 *
 *  Argumentos: Solution *S: Solução a que queremos aceder.
 *
 *  Variáveis: Sem variáveis.
 *
 *  Valor retornado: S->src.
 ************************************************************************/

int getSRC(Solution *S);

/*************************************************************************
 *  Função: getDEST.
 *
 *  Descrição: Retorna o inteiro dest da solução.
 *
 *  Argumentos: Solution *S: Solução a que queremos aceder.
 *
 *  Variáveis: Sem variáveis.
 *
 *  Valor retornado: S->dest.
 ************************************************************************/

int getDEST(Solution *S);

/*************************************************************************
 *  Função: getINDEX.
 *
 *  Descrição: Retorna o inteiro index da solução.
 *
 *  Argumentos: Solution *S: Solução a que queremos aceder.
 *
 *  Variáveis: Sem variáveis.
 *
 *  Valor retornado: S->index.
 ************************************************************************/

int getINDEX(Solution *S);

/*************************************************************************
 *  Função: getVer.
 *
 *  Descrição: Retorna o número de vértices da solução.
 *
 *  Argumentos: Solution *S: Solução a que queremos aceder.
 *
 *  Variáveis: Sem variáveis.
 *
 *  Valor retornado: S->V.
 ************************************************************************/

int getVer(Solution *S);

/*************************************************************************
 *  Função: FreeArrayS.
 *
 *  Descrição: Liberta o Array de Soluções.
 *
 *  Argumentos: int size: Número de problemas no ficheiro .pal;
 *              Solution **a: Array de soluções.
 *
 *  Variáveis: int i: Variável para fins de contagem.
 *
 *  Valor retornado: P->Word1;
 ************************************************************************/

void FreeArrayS(int size, Solution **a);

#endif /* Protege inclusões multiplas */
