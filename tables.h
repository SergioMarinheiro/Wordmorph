/* Previne inclusões multiplas */
#ifndef _TABLES_H
#define _TABLES_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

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

int *OccurString(FILE * f, int *Occurences, int size); 

/*************************************************************************
 *  Função: CreateArrayTables.
 *
 *  Descrição: Inicializa um array, que aponta para as tabelas de palavras 
 *  		   de cada tamanho, a NULL.
 *
 *  Argumentos: int NumberTables: Tamanho do array;
 *				char ***ArrayTables: Ponteiro para um array de tabelas de 
 *									 palavras.
 *
 *	Variáveis: int i: Auxiliar contador;
 *
 *  Valor retornado: Ponteiro triplo para as tabelas de palavras.
 ************************************************************************/

char ***CreateArrayTables(int Tables, char ***ArrayTables); 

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

int *CreateArraySizeProblems(int *WeightString, int max, int size);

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

Item *CreateArray(int size, Item *Array);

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

char **CreateTable(FILE *f, int Columns, int Rows,char **Table); 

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

int SweepTable(Item a[], char *name, int Begin, int End); 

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

int Alphabetic(Item a, Item b); 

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

void quicksort(Item a[], int l, int r); 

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

void FreeTables(int *Occurences, int Tables, char ***ArrayTables); 

#endif /* Protege inclusões multiplas */
