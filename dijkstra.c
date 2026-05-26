#include "graph.h"
#include "defs.h"
#include "LinkedList.h"
#include "utils.h"
#include "dijkstra.h"


/*************************************************************************
 *  Tipo de data: Heap
 *
 *  Descrição: Estrutura com:
 *					1) Inteiro com o tamanho atual da Heap
 *					2) Inteiro com o tamanho inicial da Heap
 *          3) Array de inteiros que indica a posição de um vértice
 *					   na Heap
 *          4) Array de estruturas HeapNode
 *
 ************************************************************************/

struct Heap
{
    int size;
    int capacity;
    int *pos;
    HeapNode **array;
};

/*************************************************************************
 *  Tipo de data: HeapNode
 *
 *  Descrição: Estrutura com:
 *					1) Inteiro que indica o vértice
 *					2) Inteiro que indica o peso do caminho até ao vértice
 *
 ************************************************************************/

struct HeapNode
{
    int  v;
    int dist;
};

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

struct Solution
{
    int src;
    int dest;
    int index;
    int V;
    int *st;
    int *wt;
};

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

Solution *dijkstra(Graph *graph, int src, int destination, int Restriction, char **Table, int index)
{
  int v = 0;
  int u = 0;
  int R = 0;
  int V = 0;
  int *wt =NULL;
  int *st = NULL;
  LinkedList *aux;
  Link *N;
  Heap *Heap;
  HeapNode* HeapNode;
  Solution *S=NULL;
  
  V = getV(graph); /*Acede ao grafo para saber o número de vértices existentes*/
  R = (Restriction*Restriction); /*Calcula o peso máximo permitido no caminho entre nós do grafo*/

  st = (int*) malloc(V*sizeof(int)); /*Alocação de memória para a string st e respetiva verificação*/
  if(st==NULL)
  		_Error();

  wt = (int *) malloc(V * sizeof(int)); /*Alocação de memória para a string wt e respetiva verificação*/
  if(wt==NULL)
  		_Error();

  Heap = createHeap(V); /*Criação da heap com tamanho V*/

  for (v = 0; v < V; ++v) /*Inicialização das strings st e wt e da Heap*/
  {
    wt[v] = MAX_WEIGHT;  /*Todos os pesos são inicializados como Peso Máximo*/
    Heap->array[v] = newHeapNode(v, wt[v]); /*Criação dos nós da Heap*/
    Heap->pos[v] = v; /*O array pos é inicializado com os valores dos vértices pois ainda não houve alterações na Heap*/
    st[v]=-1; /*Todas as posições de st são inicializadas a -1, indicando que ainda não foi encontrado caminho para nenhum vértice*/
  }

  wt[src] = 0; /*Muda o valor do peso do vértice de origem para 0*/
  decreaseKey(Heap, src, wt[src]); /*Reorganiza a Heap de acordo com a mudança anterior*/

  while (!isEmpty(Heap)) /*Procura caminhos enquanto a Heap ainda contém vértices*/
  {
    HeapNode = extractMin(Heap); /*Retira o nó com menor peso da Heap*/
    u = HeapNode->v; /*Guarda o vértice do nó retirado anteriormente*/

    aux = (LinkedList*) getAdj(graph,u); /*Acede à lista de adjacências do vértice em estudo, u*/

    while (aux != NULL) /*Analisamos todos os vértices da lista de adjacências*/
    {
     	N= (Link*)getItemLinkedList(aux); /*Acede ao nó da lista de adjacências*/

      	v = getLV(N); /*Guarda o vértice do nó da lista de adjacências em estudo*/

    	/*Só iremos fazer alterações se a distância mínima até v ainda não foi finalizada e se a distância até v
    	passando por u for menor do que a distância até v previamente calculada*/
      	if (isInHeap(Heap, v) && wt[u] != MAX_WEIGHT && getLW(N) + wt[u] < wt[v] && getLW(N) <= R)
      	{
      		wt[v] = wt[u] + getLW(N);  /*Atualiza o array de pesos com a distância menor encontrada*/
        	st[v]=u;				/*Atualiza st, visto que o vértice encontrado é o melhor caminho encontrado*/
        	decreaseKey(Heap, v, wt[v]);	/*Reorganiza a Heap de acordo com as mudanças implementadas*/
      	}

      	aux = getNextNodeLinkedList(aux); /*Passa para o próximo nó da lista de adjacências*/
    }
  }

  S=SOLUTION(src,destination,st,wt, index, V); /*Cria uma estrutura SOLUTION com todos os dados necessários e guarda em S*/

  free(st); /*Liberta o array st*/
  free(wt);	/*Liberta o array wt*/
  freeHeap(Heap); /*Libert todos os componentes da Heap*/

  return S;
}

/*************************************************************************
 *  Função: newHeapNode.
 *
 *  Descrição: Cria e inicializa o HeapNode.
 *
 *  Argumentos: int v: vértice correspondente ao nó;
 *			      	int dist: peso associado ao caminho até ao vértice v.
 *
 *	Variáveis: HeapNode *heapNode: estrutura onde será guardada a
 *              								   informação.
 *
 *  Valor retornado: heapNode.
 ************************************************************************/

HeapNode *newHeapNode(int v, int dist)
{
  	HeapNode* heapNode = NULL;

  	heapNode = (HeapNode*) malloc(sizeof(HeapNode)); /*Alocação de memória para o heapNode e respetiva verificação*/
  	if(heapNode==NULL)
  		_Error();

  	heapNode->v = v; /*Atribuição do valor do vértice à componente v da estrutura*/
 	  heapNode->dist = dist; /*Atribuição do peso relativo ao vértice v à componente dist da estrutura*/

  	return heapNode;
}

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

void swapHeapNode(struct HeapNode **a, struct HeapNode **b)
{
  HeapNode *t = *a; /*Copia 'a' para o auxiliar 't'*/

  *a = *b; /*Substitui 'a' por 'b'*/
  *b = t;  /*Substitui 'b' pela cópia de 'a'*/

  return;
}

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

void Heapify(Heap *Heap, int idx)
{
  int smallest = 0;
  int left = 0;
  int right = 0;
  HeapNode *smallestNode = NULL;
  HeapNode *idxNode = NULL;


  smallest = idx;
  left = 2 * idx + 1; /*left é o índice do filho esquerdo de smallest*/
  right = 2 * idx + 2; /*right é o índice do filho direito de smallest*/

  /*Comparação entre o pai(smallest) e o filho esquerdo(left); se o elemento left for menor então estes irão ser trocados posteriormente*/
  if (left < Heap->size && Heap->array[left]->dist < Heap->array[smallest]->dist )
    smallest = left;

  /*Comparação entre o pai(smallest) e o filho direito(right); se o elemento right for menor então estes irão ser trocados posteriormente*/
  if (right < Heap->size && Heap->array[right]->dist < Heap->array[smallest]->dist )
    smallest = right;

  /*Se alguma das comparações anteriores resultou na alteração do índice smallest então procedemos à troca entre pai e filho na Heap*/
  if (smallest != idx)
  {
    smallestNode = Heap->array[smallest]; /*Guarda em smallestNode as informações do HeapNode com índice smallest no array da Heap*/
    idxNode = Heap->array[idx]; /*Guarda em idxNode as informações do HeapNode com índice idx no array da Heap*/

    Heap->pos[smallestNode->v] = idx; /*Atualiza o array pos com a nova posição do pai*/
    Heap->pos[idxNode->v] = smallest; /*Atualiza o array pos com a nova posição do filho*/

    swapHeapNode(&Heap->array[smallest], &Heap->array[idx]); /*Troca a posição dos dois elementos na Heap*/

    Heapify(Heap, smallest); /*Continua a analisar a Heap, agora considerando smallest como pai*/
  }

  return;
}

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

int isEmpty(Heap *Heap)
{
  return Heap->size == 0;
}

/*************************************************************************
 *  Função: createHeap.
 *
 *  Descrição: Cria a Heap com o tamanho igual ao número de vértices do
 *			       grafo.
 *
 *  Argumentos: int capacity: número de vértices do grafo correspondente
 *						                ao problema.
 *
 *	Variáveis: int i: variável para fins de contagem.
 *
 *  Valor retornado: Heap* heap.
 ************************************************************************/

Heap *createHeap(int capacity)
{
  int i;

  Heap* heap =(Heap*) malloc(sizeof(Heap)); /*Alocação de memória para a heap e respetiva verificação*/
  if(heap==NULL)
  		_Error();

  heap->pos = (int *)malloc(capacity * sizeof(int)); /*Alocação de memória para o array pos e respetiva verificação*/
  if(heap->pos==NULL)
  		_Error();

  heap->size = capacity; /*Inicialização da variável com o número de vértices*/
  heap->capacity = capacity; /*Inicialização da variável com o número de vértices*/

  heap->array =(HeapNode**) malloc(capacity * sizeof( HeapNode*)); /*Alocação de memória para o array de HeapNodes pos e respetiva verificação*/
  if(heap->array==NULL)
   	_Error();

  for(i=0; i<capacity;i++) /*Inicialização do array de HeapNodes*/
    heap->array[i]=NULL;

  return heap; /*Retorna a heap criada*/
}

/*************************************************************************
 *  Função: extractMin.
 *
 *  Descrição: Retira e elemento root da Heap.
 *
 *  Argumentos: Heap* Heap: Heap com todos os vértices do grafo..
 *
 *	Variáveis: HeapNode *root: Guarda a informação do HeapNode root, que
 *            							   vai ser eliminado da Heap.
 *
 *  Valor retornado: HeapNode *root.
 ************************************************************************/

HeapNode *extractMin(Heap *Heap)
{
  HeapNode *root;
  HeapNode* lastNode;

  if (isEmpty(Heap)) /*Verifica se a Heap está vazia*/
    return NULL;


  root = Heap->array[0]; /*Guarda em root a informação do elemento a ser retirado da Heap*/

  lastNode = Heap->array[Heap->size - 1];

  swapHeapNode(&Heap->array[0], &Heap->array[Heap->size - 1]); /*Troca o elemento mínimo com o último elemento da Heap*/

  Heap->pos[root->v] = Heap->size-1; /*Atualiza o array pos com a nova posição de root. Coloca-o no índice size-1, de maneira a não ser analisado quando chamarmos novamente a função*/
  /*Atualiza o array pos com a nova posição do elemento com o qual trocámos root*/
  Heap->pos[lastNode->v] = 0;


  --Heap->size; /*Decrementamos o Heap->size, de maneira a diminuir o tamanho da Heap*/
  Heapify(Heap, 0); /*Reorganizamos a Heap, de maneira a cumprir as propriedades de uma min Heap*/

    /*Note-se que a função ExtractMin não extrai realemente o elemento root da Heap; apenas o coloca no fim e diminui o size, de
    maneira a não ser mais considerado como elemento da Heap*/

  return root; /*Retornamos o HeapNode retirado da Heap*/
}



/*************************************************************************
 *  Função: decreaseKey.
 *
 *  Descrição: Atualiza o peso de um vértice na Heap.
 *
 *  Argumentos: Heap* Heap: Heap com todos os vértices do grafo;
 *				      int v:  vértice cuja informação queremos atualizar;
 *				      int dist: valor no peso a ser atualizado.
 *
 *	Variáveis: int i: Guarda a posição atual do vértice v no array da Heap.
 *
 *  Valor retornado: Void.
 ************************************************************************/

void decreaseKey(Heap *Heap, int v, int dist)
{
  int i = Heap->pos[v];

  Heap->array[i]->dist = dist; /*Atualizamos o valor dist do vértice v*/

  /*Comparamos os elementos da Heap de baixo para cima (filhos com pais), enquanto a Heap não estiver ordenada*/
  while (i && Heap->array[i]->dist < Heap->array[(i - 1) / 2]->dist)
  {
    Heap->pos[Heap->array[i]->v] = (i-1)/2; /*Atualiza o array pos com a nova posição de i*/
    Heap->pos[Heap->array[(i-1)/2]->v] = i; /*Atualiza o array pos com a nova posição do pai de i*/
    swapHeapNode(&Heap->array[i],  &Heap->array[(i - 1) / 2]); /*Trocamos o nó em análise , i, com o seu pai*/

    i = (i - 1) / 2; /*o próximo i a ser analisado é pai de i atual*/
  }

  return;
}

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

int isInHeap(Heap *Heap, int v)
{
  if (Heap->pos[v] < Heap->size) /*Se o índice do vértice no array pos for menor do que o Heap->size então este ainda se encontra na Heap*/
    return 1;
  return 0;
}

/*************************************************************************
 *  Função: freeHeap.
 *
 *  Descrição: Liberta a Heap e todos os seus componentes.
 *
 *  Argumentos: Heap *Heap: Heap com todos os vértices do grafo.
 *
 *  Variáveis: int i: Auxiliar contador.
 *
 *  Valor retornado: Void.
 ************************************************************************/

void freeHeap(Heap *Heap)
{
  int i;

  free(Heap->pos); /*Liberta o array pos*/

  for(i=0;i<(Heap->capacity);i++) /*Liberta todos os HeapNodes componentes do array*/
  {
    free(Heap->array[i]);
  }
  free(Heap->array); /*Liberta os apontadores para os HeapNodes*/

  free(Heap); /*Liberta a Heap*/

  return;
}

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

void WriteFile(FILE *f, Solution *S, char ***ArrayTables)
{
  int *path=NULL;
  int i=0;
  int j=0;
  int next=0;
  char **Table= ArrayTables[S->index];
  int V= S->V;

  if(S->dest == S->src) /*Caso as duas palavras do problema sejam iguais*/
  {
     fprintf(f, "%s 0\n%s\n\n",Table[S->src],Table[S->dest]);
    return;
  }

  if(S->st[S->dest]== -1) /*Caso não exista caminho entre as duas palavras*/
  {
    fprintf(f, "%s -1\n%s\n\n",Table[S->src],Table[S->dest]);
    return;
  }

  path=(int*)malloc(V*sizeof(int)); /*Alocação de memória para a string path e respetiva verificação*/
  if(path==NULL)
    _Error();

  i= S->dest; /*i guarda o vértice destino*/

  while(S->st[i] != -1) /*Percorre a st desde o seu destino até à origem e guarda os vértices na string path*/
  {
    path[next]=i;
    i=S->st[i];
    next++;
  }

  fprintf(f,"%s %d\n",Table[S->src],S->wt[S->dest]); /*Imprime o caminho encontrado*/

  for(j=next-1;(j>=0);j--)
    fprintf(f,"%s\n",Table[path[j]]);
  fprintf(f,"\n");

  free(path); /*Liberta a string path*/

  return;
}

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

Solution *SOLUTION(int src, int dest, int *st, int *wt, int index, int V)
{
  Solution *S=NULL;
  int i;

  S=(Solution*)malloc(sizeof(Solution)); /*Alocação para a estrutura S e respetiva verificação*/
  if(S==NULL)
    _Error();

  S->st=(int*)malloc(V*sizeof(int)); /*Alocação de memória para a string st e respetiva verificação*/
  if(S->st==NULL)
    _Error();

  S->wt=(int*)malloc(V*sizeof(int)); /*Alocação de memória para a string wt e respetiva verificação*/
  if(S->wt==NULL)
    _Error();

  /*Guarda os dados na estrutura */
  S->index=index; 
  S->src=src;
  S->dest=dest;
  S->V=V;

  for(i=0;i<V;i++)
  {
    S->st[i]=st[i];
    S->wt[i]=wt[i];
  }

  return S;
}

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

int *getST(Solution *S)
{
  return S->st;
}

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

int *getWT(Solution *S)
{
  return S->wt;
}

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

int getSRC(Solution *S)
{
  return S->src;
}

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

int getDEST(Solution *S)
{
  return S->dest;
}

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

int getINDEX(Solution *S)
{
  return S->index;
}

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

int getVer(Solution *S)
{
  return S->V;
}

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

void FreeArrayS(int size, Solution **a)
{
  int i;

  for(i=0;i<size;i++) /*Liberta todos as Solutions componentes do array*/
  {
    free(a[i]->st);
    free(a[i]->wt);
    free(a[i]);
  }  
  free(a); /*Liberta os apontadores para as Solutions*/
}

