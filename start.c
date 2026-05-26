#include "start.h"
#include "utils.h"
#include "tables.h"
#include "graph.h"
#include "dijkstra.h"


/*************************************************************************
 *  Função: Start.
 *
 *  Descrição: Inicia o programa verificando se os ficheiros de entrada
 *             têm as extensões correctas e abrindo os mesmos caso
 *             tenham;
 *              Fecha os ficheiros de entrada.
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

void Start(char **argv)
{
  FILE *fpD=NULL;
  FILE *fpP=NULL;
  FILE *fpS=NULL;

  char *FileNamePal=NULL;

  FileNamePal=argv[2];


    switch(CheckExt(argv[1], argv[2])) /* Verifica as extensões ".dic" e ".pal" */
    {
      case 0: _Error(); /* Caso as extensões estejam incorretas sai do programa */

      case 1:
         fpD=OpenFile(argv[1], "r");
         fpP=OpenFile(argv[2], "r");

        Exeggcute(fpD,fpP,fpS,FileNamePal); /* Função que lê ficheiros .dic e .pal, resolve os seus respetivos problemas e escreve o ficheiro de saída .stat */

        fclose(fpD); /* Fecha ficheiro .dic*/
        fclose(fpP); /* Fecha ficheiro .pal*/
        break;

  }
  return;
}

/*************************************************************************
 *  Função: Exeggcute.
 *
 *  Descrição: Cria o ficheiro de saída;
 *			   Cria um array de ocorrências de palavras de cada tamanho;
 *         Cria um array de pesos com maior valor do peso respetivo
 *         a cada tamanho de palavra;
 *			   Cria um array de ponteiros para tabelas de palavras com o
 *			   mesmo tamanho;
 *			   Cria um array com os tamanhos dos problemas existentes no
 *         ficheiro .pal;
 *         Cria um array de problemas;
 *         Cria um array de soluções;
 *			   Aplica o algoritmo dijkstra para encontrar o caminho entre
 *			   duas palavras.
 *
 *
 *  Argumentos: FILE *fpD: Ficheiro de entrada .dic;
 *              FILE *fpP: Ficheiro de entrada .pal;
 *              FILE *fpS: Ficheiro de saída .path;
 *				      char *Fname: argv[2].
 *
 *  Variáveis:  int Restriction: Restrição imposta pelo problema;
 *			       	int Pos0: Índice do tamanho da palavra;
 *				      int Pos1: Índice da primeira palavra do problema;
 *				      int Pos2: Índice da segunda palavra do problema;
 *				      int max_lenght: Tamanho do maior problema a resolver;
 *              int n_problems: Número de problemas a resolver;
 *              int n_diff_size: Número de tamanhos diferentes de 
 *                               problemas a resolver;
 *              int i: Variável para fins de contagem;
 *              int j: Variável para fins de contagem;
 *              int k: Variável para fins de contagem;
 *              int first: Variável auxiliar à criação dos grafos;
 *              int *ArraySizeProblems: Array com os tamanhos dos 
 *                                      problemas a resolver;
 *				      int *Occurences: Array de ocorrências de palavras do mesmo
 *								               tamanho;
 *			       	int *WeightString: Array de pesos;
 *				      char Word1[MAX_SIZE]: Primeira palavra lida do problema;
 *				      char Word2[MAX_SIZE]: Segunda palavra lida do problema;
 *				      char *FileNameOut: Nome do ficheiro de saída;
 *				      char **Table: Tabela de palavras com o mesmo tamanho;
 *				      char ***ArrayTables: Array de tabelas de palavras;
 *				      Graph *Grph: Grafo de palavras com o mesmo tamanho;
 *              Problem **ArrayProblems: Array de Problemas;
 *              Solution **ArraySolutions: Array de Soluções;
 *
 *
 *  Valor retornado: Void.
 ************************************************************************/

void Exeggcute(FILE *fpD, FILE *fpP, FILE *fpS, char *Fname)
{

  int Restriction=0;
  int Pos0=0;
  int Pos1=0;
  int Pos2=0;
  int max_lenght=0;
  int n_problems=0;
  int n_diff_size=0;
  int i=0;
  int j=0;
  int k=0;
  int first=0;
  int *ArraySizeProblems=NULL;
  int *Occurences=NULL;
  int *WeightString = NULL;
  char Word1[MAX_SIZE];
  char Word2[MAX_SIZE];
  char *FileNameOut=NULL;
  char **Table=NULL;
  char ***ArrayTables=NULL;
  Graph *Grph=NULL;
  Problem **ArrayProblems=NULL;
  Solution **ArraySolutions=NULL;

  FileNameOut=(char*)malloc((strlen(Fname)+2)*sizeof(char)); /* Aloca memória para o nome do ficheiro de saída */

  if(FileNameOut==NULL)
    _Error();

  strcpy(FileNameOut,Fname); /* Copia o nome do ficheiro de saída para a string alocada */

  ExtChange(FileNameOut, "path"); /* Muda o nome da extensão para .path */

  fpS =fopen(FileNameOut, "w"); /* Abre ficheiro de saída */

  if(fpS==NULL)
    _Error();

  Occurences = OccurString(fpD,Occurences,MAX_SIZE);/* Cria um array com o número de ocorrências do tamanho de cada palavras do dicionário */

  WeightString = MaxWeight(fpP, WeightString, &max_lenght, &n_problems,&n_diff_size); /* Cria um array com o peso máximo para cada tamanho de palavra do ficheiro de problemas */

  ArrayTables= CreateArrayTables(max_lenght,ArrayTables); /* Cria o array de ponteiros inicializado a NULL que irá guardar as várias tabelas criadas ao longo da segunda funcionalidade */

  ArraySizeProblems= CreateArraySizeProblems(WeightString,max_lenght,n_diff_size); /*Cria um array com os tamanhos dos problemas existentes no ficheiro .pal */

  ArrayProblems=(Problem**)CreateArray(n_problems,(Item*)ArrayProblems); /*Cria um array de problemas */

  ArraySolutions=(Solution**)CreateArray(n_problems,(Item*)ArraySolutions); /*Cria um array de soluções */

  while ( fscanf(fpP,"%s %s %d", Word1,Word2,&Restriction) == 3 ) /* Lê 1 problema do ficheiro .pal */
  {
    ArrayProblems[j]=PROBLEM(Word1,Word2,Restriction,strlen(Word1)+1); /*Cria uma estrutura PROBLEM com todos os dados necessários e insere no Array de Problemas*/
    j++;
  }
      
  for(i=0; i<n_diff_size; i++) /*Percorremos o ArraySizeProblems para criar um grafo por problema */ 
  {
      Pos0=ArraySizeProblems[i]; 

      for(k=0; k<n_problems; k++) /*Percorremos o Array de Problemas para resolver todos os problemas do mesmo tamanho */
      {
          if(strlen(getW1(ArrayProblems[k]))== (Pos0+1)) /*Verificamos se o tamanho do Problema a ser lido é o que está a ser resolvido*/
          {
    	         if(first==0) /*Se for o primeiro problema deste tamanha a ser resolvido*/
    	         {
      		          Table = CreateTable(fpD,Occurences[Pos0],Pos0+1,Table); /* Cria uma tabela ordenada de tamanho Occurences[Pos0]*(Pos0+1), ou seja número de ocorrências do tamanho da palavra pelo tamanho da palavra */

  			            ArrayTables[Pos0]=Table; /* Guarda a tabela na sua respetiva posição do array de tabelas */

	   		            Grph= CreateGraph(Occurences[Pos0],Table, WeightString[Pos0]); /* Cria um grafo de tamanho Occurences[Pos0] */

                    first++;
                }

  	           Pos1 = SweepTable((Item*)ArrayTables[Pos0],getW1(ArrayProblems[k]),0,Occurences[Pos0]-1); /* Aplica a procura binária para encontrar a posição da primeira palavra do problema na tabela */

               Pos2 = SweepTable((Item*)ArrayTables[Pos0],getW2(ArrayProblems[k]),0,Occurences[Pos0]-1); /* Aplica a procura binária para encontrar a posição da segunda palavra do problema na tabela */
     	
               ArraySolutions[k] = dijkstra(Grph,Pos1,Pos2,getR(ArrayProblems[k]),ArrayTables[Pos0],Pos0); /* Aplica o algoritmo dijkstra para encontrar o caminho de menor custo entre Pos1 e Pos2 e guarda no Array de Soluções*/
  	      } 
      }

      FreeGraph(Grph); /*Liberta o Grafo */
      first=0;
  }

	for(i=0;i<n_problems;i++)
	{
	    WriteFile(fpS,ArraySolutions[i],ArrayTables); /*Escreve o ficheiro de saída, percorrendo o Array de Soluções */
	}
	
 	FreeTables(Occurences,max_lenght,ArrayTables); /*Liberta as Tabelas de Palavras */

  FreeArrayP(n_problems, ArrayProblems); /*Liberta o Array de Problemas */

 	FreeArrayS(n_problems, ArraySolutions); /*Liberta o Array de Soluções */

	FreeN(Occurences,FileNameOut,WeightString,ArraySizeProblems); /* Liberta o array de ocorrências, o nome do ficheiro de saída e o array de pesos */

 	fclose(fpS); /* Fecha o ficheiro de saída */
}
