/* Previne inclusões multiplas */
#ifndef _UTIL_H
#define _UTIL_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "defs.h"

/*************************************************************************
 *  Tipo de data: Problem
 *
 *  Descrição: Estrutura com:
 *             1) String com a primeira palavra de um problema
 *             2) String com a segunda palavra de um problema
 *             3) Inteiro com a restriçao de um problema
 *
 ************************************************************************/

typedef struct Problem Problem;

/*************************************************************************
 *  Função: _Error.
 *
 *  Descrição: Sai do programa silenciosamente em caso de erro.
 *
 *  Argumentos: Sem argumentos.
 *
 *	Variáveis: Sem variáveis.
 *
 *  Valor retornado: Void.
 ************************************************************************/

void _Error();

/*************************************************************************
 *  Função: OpenFile.
 *
 *  Descrição: Abre um ficheiro para leitura ou escrita.
 *
 *  Argumentos: char *name: Nome do ficheiro a abrir;
 *				char *mode: Ação a executar, leitura ou escrita.
 *
 *	Variáveis: FILE *f: ficheiro.
 *
 *  Valor retornado: f.
 ************************************************************************/

FILE *OpenFile( char *name, char *mode );

/*************************************************************************
 *  Função: ReadWord.
 *
 *  Descrição: Lê uma palavra de um ficheiro
 *
 *  Argumentos: FILE *f: ficheiro que vamos ler.
 *
 *	Variáveis: static char nWord[MAX_SIZE]: Guarda a palavra lida do
 *			   ficheiro f.
 *
 *  Valor retornado: nWord;
 *					 NULL(quando acaba a leitura do ficheiro).
 ************************************************************************/

char *ReadWord( FILE * f );

/*************************************************************************
 *  Função: CheckExt.
 *
 *  Descrição: Verifica as extensões dos ficheiros .dic e .pal.
 *
 *  Argumentos: char *argv: Guarda o nome do ficheiro .dic;
 * 				char *argv1: Guarda o nome do ficheiro .pal.
 *
 *	Variáveis: char *aux: Auxiliar que aponta para '.' da string argv1;
 *			   char *aux2: Auxiliar que aponta para '.' da string argv2.
 *
 *  Valor retornado: 1, se as extensões se verificarem;
 *					 0, se as extensões forem diferentes de .dic e .pal.
 ************************************************************************/

int CheckExt(char *argv, char *argv1);

/*************************************************************************
 *  Função: ExtChange.
 *
 *  Descrição: Muda a extensão do ficheiro.
 *
 *  Argumentos: char *string: nome do ficheiro cuja extensão queremos
 							  alterar;
 *				char *ext: string com a nova extensão.
 *
 *	Variáveis: char *aux: Auxiliar que aponta para '.' do nome do ficheiro.
 *
 *  Valor retornado: Void.
 ************************************************************************/

void ExtChange(char *string, char  *ext);


/*************************************************************************
 *  Função: MaxWeight.
 *
 *  Descrição: Leitura do ficheiro .pal para determinar a restrição
 *			   máxima dos problemas existentes e o tamanho do maior
 *			   problema.
 *
 *  Argumentos: FILE *f: ficheiro que vamos ler;
 *				int *Array: Array de inteiros com a restrição máxima dos
 *							problemas de cada tamanho;
 * 				int *max_lenght: inteiro passado por referência que
 *								 guarda o tamanho da maior palavra do
 *								 ficheiro de problemas.
 *
 *	Variáveis: char Word1[MAX_SIZE]: Guarda a primeira palavra de um
 *									 problema;
 *			   char Word2[MAX_SIZE]: Guarda a segunda palavra de um
 *									 problema;
 *			   int weight: Guarda o peso de um problema;
 *			   int Pos0: Índice do tamanho da palavra;
 *			   int i: Variável para fins de contagem.
 *
 *  Valor retornado: Array.
 ************************************************************************/

int *MaxWeight(FILE *f, int *Array, int *max_lenght, int *n_problems, int *n_diff_size);

/*************************************************************************
 *  Função: PROBLEM.
 *
 *  Descrição: Cria uma estrutura problema com todos os dados.
 *
 *  Argumentos: char *Word1: String com a primeira palavra de um problema;
 *              char *Word2: String com a segunda palavra de um problema;
 *              int Restriction: Inteiro com a restriçao de um problema;
 *              int size: Tamanho das palavras do problema.
 *
 *  Variáveis: Problem *P: Estrutura Problem a ser criada.
 *
 *  Valor retornado: P;
 ************************************************************************/

Problem *PROBLEM(char *Word1,char *Word2, int Restriction, int size);

/*************************************************************************
 *  Função: getW1.
 *
 *  Descrição: Retorna a Word1 do Problema.
 *
 *  Argumentos: Problem *P: Problema a que queremos aceder.
 *
 *  Variáveis: Sem variáveis.
 *
 *  Valor retornado: P->Word1;
 ************************************************************************/

char *getW1(Problem *P);

/*************************************************************************
 *  Função: getW2.
 *
 *  Descrição: Retorna a Word2 do Problema.
 *
 *  Argumentos: Problem *P: Problema a que queremos aceder.
 *
 *  Variáveis: Sem variáveis.
 *
 *  Valor retornado: P->Word2;
 ************************************************************************/

char *getW2(Problem *P);

/*************************************************************************
 *  Função: getR.
 *
 *  Descrição: Retorna a Restrição do Problema.
 *
 *  Argumentos: Problem *P: Problema a que queremos aceder.
 *
 *  Variáveis: Sem variáveis.
 *
 *  Valor retornado: P->restriction;
 ************************************************************************/

int getR(Problem *P);

/*************************************************************************
 *  Função: FreeArrayP.
 *
 *  Descrição: Liberta o Array de Problemas.
 *
 *  Argumentos: int size: Número de problemas no ficheiro .pal;
 *              Problem **a: Array de problemas.
 *
 *  Variáveis: int i: Variável para fins de contagem.
 *
 *  Valor retornado: P->Word1;
 ************************************************************************/

void FreeArrayP(int size, Problem** a);

/*************************************************************************
 *  Função: FreeN.
 *
 *  Descrição: Liberta 4 Items.
 *
 *  Argumentos: Item a: Item a libertar;
 *				Item b: Item a libertar;
 *        		Item c: Item a libertar;
 *				Item d: Item a libertar.
 *
 *	Variáveis: Sem Variáveis.
 *
 *  Valor retornado: Void.
 ************************************************************************/
void FreeN(Item a, Item b, Item c, Item d);

#endif /* Protege inclusões multiplas */
