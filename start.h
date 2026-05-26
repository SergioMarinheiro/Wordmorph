/* Previne inclusões multiplas */
#ifndef _START_H
#define _START_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>


/*************************************************************************
 *  Função: Start.
 *
 *  Descrição: Inicia o programa verificando se os ficheiros de entrada
 *             têm as extensões correctas e abrindo os mesmos caso
 *             tenham;
               Fecha os ficheiros de entrada.
 *
 *  Argumentos: char **argv: Ponteiro para uma matriz de strings com os
 *                           parametros passados ao executar o programa.
 *
 *  Variáveis: FILE *fpD: Ficheiro de entrada .dic;
 *             FILE *fpP: Ficheiro de entrada .pal;
 *             FILE *fpS: Ficheiro de saída .path.
 *
 *  Valor retornado: Void.
 ************************************************************************/

void Start(char **argv);

/*************************************************************************
 *  Função: Exeggcute.
 *
 *  Descrição: Cria o ficheiro de saída;
 *			   Cria um array de ocorrências de palavras de cada tamanho;
 *			   Cria um array de ponteiros para tabelas de palavras com o
 *			   mesmo tamanho;
 *			   Cria um array de pesos com maior valor do peso respetivo
 *			   a cada tamanho de palavra;
 *			   Cria um array de ponteiros para grafos de palavras com o
 *			   mesmo tamanho;
 *			   Aplica o algoritmo dijkstra para encontrar o caminho entre
 *			   duas palavras.
 *
 *
 *  Argumentos: FILE *fpD: Ficheiro de entrada .dic;
 *              FILE *fpP: Ficheiro de entrada .pal;
 *              FILE *fpS: Ficheiro de saída .path;
 *				char *Fname: argv[2].
 *
 *  Variáveis:  int Restriction: Restrição imposta pelo problema;
 *				int Pos0: Índice do tamanho da palavra;
 *				int Pos1: Índice da primeira palavra do problema;
 *				int Pos2: Índice da segunda palavra do problema;
 *				int max_lenght: Tamanho de ArrayGraphs;
 *				int *Occurences: Array de ocorrências de palavras do mesmo
 								 tamanho;
 *				int *WeightString: Array de pesos;
 *				char Word1[MAX_SIZE]: Primeira palavra lida do problema;
 *				char Word2[MAX_SIZE]: Segunda palavra lida do problema;
 *				char *FileNameOut: Nome do ficheiro de saída;
 *				char **Table: Tabela de palavras com o mesmo tamanho;
 *				char ***ArrayTables: Array de tabelas de palavras;
 *				Graph *Grph: Grafo de palavras com o mesmo tamanho;
 *				Graph **ArrayGraphs: Array de grafos com o mesmo tamanho;
 *
 *  Valor retornado: Void.
 ************************************************************************/

void Exeggcute(FILE *fp, FILE *fp1, FILE *fpS, char *Fname);

#endif /* Protege inclusões multiplas */
