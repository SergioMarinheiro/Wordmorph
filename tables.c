#include "defs.h"
#include "tables.h"
#include "utils.h"

#define key(A) (A)
#define less(A,B) (key(A) < key(B))
#define exch(A,B) {Item t = A; A=B; B=t;}
#define eq(A,B) (!less(A,B) && !less(B,A))

/*************************************************************************
 *  Função: OccurString.
 *
 *  Descrição: Inicializa um array com as ocorrências de palavras de cada
 *			   tamanho.
 *			   Preenche o array com o número de ocorrências de cada
 *			   palavra, de acordo com o seu tamanho.
 *
 *  Argumentos: FILE * f: Ficheiro .dic;
 *				int *Occurences: Ponteiro para o array de ocorrências.
 *
 *	Variáveis: int lenght: Tamanho da palavra lida;
 *			   int i: Auxiliar contador;
 *			   char *word: Ponteiro para palavra lida.
 *
 *  Valor retornado: Retorna o ponteiro para o array de occorrências.
 ************************************************************************/

int *OccurString(FILE * f, int *Occurences, int size)
{
	int lenght=0;
	int i=0;
	char *word;

	Occurences=(int*)malloc(size*sizeof(int));  /*Aloca memória para a string de ocorrências*/
  	if(Occurences==NULL)
  		_Error();

  	for(i=0;i<size;i++)	/*Inicialização da string de ocorrências*/
 		Occurences[i]=0;

   	while ( ( word = ReadWord ( f ) ) != NULL ) /*Loop que lê uma palavra de cada vez do ficheiro .dic até chegar ao fim*/
   	{
   		lenght = strlen(word);	/*Tamanho da palavra é guardado na variável lenght*/
   		Occurences[lenght-1]++; /*Incrementa as ocorrências das palavras de tamanho lenght*/
   	}

	rewind(f); /*Cursor regressa ao início do ficheiro .dic para futuras leituras*/

   	return Occurences;
}

/*************************************************************************
 *  Função: CreateArrayTables.
 *
 *  Descrição: Inicializa um array, que aponta para as tabelas de palavras
 *			   de cada tamanho, a NULL.
 *
 *  Argumentos: int NumberTables: Tamanho do array;
 *				char ***ArrayTables: Ponteiro para um array de tabelas de
 *									 palavras.
 *
 *	Variáveis: int i: Auxiliar contador;
 *
 *  Valor retornado: Ponteiro triplo para as tabelas de palavras.
 ************************************************************************/

char ***CreateArrayTables(int NumberTables, char ***ArrayTables )
{
	int i=0;

	ArrayTables=(char***)malloc(NumberTables*sizeof(char**)); /*Aloca memória para o array*/
	if(ArrayTables==NULL)
		_Error();

	for(i=0;i<NumberTables;i++) /*Inicialização do array*/
		ArrayTables[i]=NULL;

	return ArrayTables;
}

/*************************************************************************
 *  Função: CreateArraySizeProblems.
 *
 *  Descrição: Cria um array com os tamanhos dos problemas existentes no 
 *			   ficheiro .pal.
 *
 *  Argumentos: int *WeightString: Array com o peso máximo para cada 
 *								   tamanho de palavra do ficheiro de 
 *								   problemas;
 *				int max: Tamanho do maior problema a resolver;
 *				int size: Número de tamanhos diferentes de problemas a 
 *						  resolver.
 *
 *	Variáveis: int i: Variável para fins de contagem;
 *			   int j: Variável para fins de contagem;
 *			   int *Array: String a ser criada.
 *
 *  Valor retornado: Array.
 ************************************************************************/

int *CreateArraySizeProblems(int *WeightString, int max, int size)
{
  int i=0;
  int j=0;
  int *Array;

  Array=(int*)malloc(size*sizeof(int)); /*Alocação de memória para a string Array e respetiva verificação*/
  if(Array==NULL)
      _Error();

  for(i=0;i<max;i++) /*Percorremos o array WeightString para vermos quais os tamanhos que têm problemas a resolver*/
  {
    if(WeightString[i]!=0)
    {
      Array[j]=i;
      j++;
    }
  }

  return Array;
}

/*************************************************************************
 *  Função: CreateArray.
 *
 *  Descrição: Cria um array com tamanho size.
 *
 *  Argumentos: int size: Tamanho do Array a criar;
 *				Item *Array: Array a ser criado.
 *
 *	Variáveis: int i: Variável para fins de contagem.
 *
 *  Valor retornado: Array.
 ************************************************************************/

Item *CreateArray(int size, Item *Array)
{
  int i;

  Array=(Item*)malloc(size*sizeof(Item)); /*Alocação de memória para a string Array e respetiva verificação*/
  if(Array==NULL)
    _Error();

  for(i=0;i<size;i++) /*Inicialização da string Array*/
  {
    Array[i]=NULL;
  }

  return Array;

}

/*************************************************************************
 *  Função: CreateTable.
 *
 *  Descrição: Inicializa um array duplo, que aponta para a tabela de
 *			   palavras, a NULL;
 *			   Preenche a tabela com as palavras, do mesmo tamanho;
 *			   Ordena a tabela.
 *
 *  Argumentos: FILE * f: Ficheiro .dic;
 *				int Columns: Número de colunas da tabela;
 *				int Rows: Número de linhas da tabela;
 *				char **Table: Ponteiro duplo para a tabela de palavras.
 *
 *	Variáveis: int i: Auxiliar contador;
 *			   char *wrd: Ponteiro para palavra lida;
 *
 *  Valor retornado: Ponteiro duplo para a tabela de palavras.
 ************************************************************************/

char **CreateTable(FILE *f,int Columns, int Rows, char **Table) /* Função que cria uma tabela de palavras de tamanho Columns*Rows */
{
  int i =0;
  char *wrd;

   Table = (char**)malloc(Columns*sizeof(char*)); /*Aloca memória para a primeira linha da tabela com o tamanho das ocorrências de palavras no tamanho Rows*/
   if(Table==NULL)
   	_Error();

   for(i=0;i<Columns;i++)
   {
   	Table[i]=(char*)malloc((Rows+1)*sizeof(char)); /*Aloca as colunas da tabela com o tamanho das palavras*/
   	if(Table[i]==NULL)
   		_Error();
   	Table[i][0]='\0'; /*Inicialização da tabela de palavras*/
   }

  	i=0;
	while ( ( wrd = ReadWord( f ) ) != NULL ) /*Loop que lê uma palavra de cada vez do ficheiro .dic até chegar ao fim*/
	{
		if(strlen(wrd)==Rows) /*Se o tamanho da palavra lida for do tamanho da palavra no problema adiciona à tabela de palavras*/
		{
		  strcpy(Table[i], wrd);
    	  i++;
		}
	}

	quicksort((Item*)Table, 0, Columns-1); /*quicksort((Item*)Table, 0, Columns-1); */
	rewind(f);

	return Table;
}

/*************************************************************************
 *  Função: SweepTable.
 *
 *  Descrição: Aplica Procura Binária para encontrar a posição de uma
 *			   palavra numa tabela ordenada.
 *
 *  Argumentos: Item a[]: Ponteiro para a tabela;
 *				char *name: Ponteiro para palavra;
 *				int Begin: Início da tabela;
 *				int End: Fím da tabela.
 *
 *	Variáveis: int Half: Meio da tabela.
 *
 *  Valor retornado: Half- Caso a palavra se encontre no meio da tabela;
 *					 0- Caso não encontre a palavra.
 ************************************************************************/

int SweepTable(Item a[], char *name, int Begin, int End)
{
	int Half=0;

	while(End>=Begin)
	{
		Half = (Begin+End)/2; /* Índice do meio da tabela */

		if(strcmp(name,a[Half])==0) /* Compara a palavra com a palavra no meio da tabela, caso verdade retorna o índice */
			return Half;
		if(strcmp(name,a[Half])<0) /* Compara a palavra com a palavra no meio da tabela, caso a palavra no meio da tabela seja maior que a palavra define o fim da tabela como o fim da primeira metade */
			End=Half-1;
		else /* Caso contrário define o início da tabela como o início da segunda metade */
			Begin=Half+1;
	}
	return 0;
}

/*************************************************************************
 *  Função: Alphabetic.
 *
 *  Descrição: Compara duas palavras com o propósito de saber qual se
 *			   encontra primeiro no alfabeto, em relação à outra.
 *
 *  Argumentos: Item a: Ponteiro para um item a ser comparado;
 *				Item b: Ponteiro para um item a ser comparado.
 *
 *	Variáveis: Sem variáveis.
 *
 *  Valor retornado: 1- Caso "a" seja menor que "b";
 *					 0- Caso "a" seja maior que "b".
 ************************************************************************/

int Alphabetic(Item a, Item b)
{
  if (strcasecmp(a,b) < 0)
    return 1;
  else
    return 0;
}

/*************************************************************************
 *  Função: quicksort.
 *
 *  Descrição: Ordena, alfabeticamente uma tabela de palavras usando o
 *			   algoritmo Quicksort.
 *
 *  Argumentos: Item a[]: Ponteiro para a tabela;
 *				int l: Início da tabela;
 *				int r: Fím da tabela;
 *
 *	Variáveis: int i: Auxiliar que guarda o índice anterior do início da
 *					  tabela;
 *			   int j: Auxiliar que guarda o índice do fim da tabela;
 *			   int k: Auxiliar contador;
 *			   int p: Auxiliar que guarda o índice anterior do início da
 *					  tabela;
 *			   int q: Auxiliar que guarda o índice do fim da tabela;
 *			   Item v: Ponteiro para o pivot.
 *
 *  Valor retornado: Void.
 ************************************************************************/

void quicksort(Item a[], int l, int r)
{
	int i = 0;
	int j = 0;
	int k = 0;
	int p = 0;
	int q = 0;

	Item v;

	if (r <= l)
		return;

	v = a[r];
	i = l-1;
	j = r;
	p = l-1;
	q = r;

	for (;;)
	{
		while (Alphabetic(a[++i], v)); /* Procura, começando no início da tabela, pelo primeiro elemento maior que o pivot */

		while (Alphabetic(v, a[--j])) /* Procura, começando no fim da tabela sem contar com o pivot, pelo primeiro elemento menor que o pivot */
		 if (j == l) /* Caso o elemento menor que o pivot seja o início da tabela sai do ciclo while */
		 break;

		if (i >= j) /* Caso todos os elementos estejam divididos na tabela (menores que o pivot para a esquerda e maiores que o pivot para a direita) sai do ciclo for*/
			break;

		exch(a[i], a[j]); /* Troca os dois elementos encontrados pelos ciclos whiles descritos acima*/

		if (eq(a[i],v)) /* Caso o elemento seja igual ao pivot coloca-o no lado esquerdo da tabela */
		{
		   p++;
		   exch(a[p],a[i]);
		}

		if (eq(v,a[j])) /* Caso o elemento seja igual ao pivot coloca-o no lado direito da tabela */
		{
		   q--;
		   exch(a[q],a[j]);
		}
	}

	exch(a[i], a[r]); /* Troca o primeiro elemento maior que o pivot com o mesmo */
	j = i-1;
	i = i+1;
	for (k = l ; k < p; k++, j--)
		exch(a[k], a[j]); /* Move os elementos da esquerda, iguais ao pivot, para o centro da partição */
	for (k = r-1; k > q; k--, i++)
		exch(a[k], a[i]); /* Move os elementos da direita, iguais ao pivot, para o centro da partição */

	quicksort(a, l, j); /* Chama recursivamente a função quicksort para ordenar a primeira metade da tabela */
	quicksort(a, i, r); /* Chama recursivamente a função quicksort para ordenar a segunda metade da tabela */

	return;

}

/*************************************************************************
 *  Função: FreeTables.
 *
 *  Descrição: Liberta tabelas e o array de tabelas.
 *
 *  Argumentos: int *Occurences: Ponteiro para o array de ocorrências;
 *				int Tables: Tamanho do ArrayTables;
 *				char ***ArrayTables: Ponteiro triplo para as tabelas de
 *									 palavras.
 *
 *	Variáveis: int j: Auxiliar contador;
 *			   int i: Auxiliar contador;
 *
 *  Valor retornado: Void.
 ************************************************************************/

void FreeTables(int *Occurences, int Tables, char ***ArrayTables)
{
	int j=0,i=0;

	for(i=0;i<Tables;i++){

		if(ArrayTables[i] != NULL)
 			for(j=0;j<Occurences[i];j++)
 				free(ArrayTables[i][j]); /* Liberta todos os arrays da tabela [i] */
 			free(ArrayTables[i]); /* Liberta o array[i] */
 		}

 	free(ArrayTables); /* Liberta o array de tabelas */

 	return;
}
