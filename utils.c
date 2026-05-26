#include "utils.h"
#include "tables.h"
#include "graph.h"
#include "defs.h"
#include "dijkstra.h"

/*************************************************************************
 *  Tipo de data: Problem
 *
 *  Descrição: Estrutura com:
 *             1) String com a primeira palavra de um problema
 *             2) String com a segunda palavra de um problema
 *             3) Inteiro com a restriçao de um problema
 *
 ************************************************************************/

struct Problem
{
    char *Word1;
    char *Word2;
    int restriction;
};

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

void _Error()
{
  exit(0);
}

/*************************************************************************
 *  Função: OpenFile.
 *
 *  Descrição: Abre um ficheiro para leitura ou escrita.
 *
 *  Argumentos: char *name: Nome do ficheiro a abrir;
 *				      char *mode: Ação a executar, leitura ou escrita.
 *
 *	Variáveis: FILE *f: ficheiro.
 *
 *  Valor retornado: f.
 ************************************************************************/

FILE *OpenFile( char *name, char *mode )
{
  FILE *f;

  f = fopen ( name, mode );
  if ( f == NULL ) {
  	_Error();
   }
  return (f); /* Retorna o ficheiro*/
}

/*************************************************************************
 *  Função: ReadWord.
 *
 *  Descrição: Lê uma palavra de um ficheiro
 *
 *  Argumentos: FILE *f: ficheiro que vamos ler.
 *
 *	Variáveis: static char nWord[MAX_SIZE]: Guarda a palavra lida do
 *			       ficheiro f.
 *
 *  Valor retornado: nWord;
 *					         NULL(quando acaba a leitura do ficheiro).
 ************************************************************************/

char *ReadWord( FILE * f )
{
  static char nWord[MAX_SIZE];

  if ( fscanf ( f, "%s", nWord ) ==1 )
    return (nWord); /* Retorna a palavra */
  else
    return ((char *) NULL); /* Retorna NULL caso não seja econtrada nenhuma palavra */
}

/*************************************************************************
 *  Função: CheckExt.
 *
 *  Descrição: Verifica as extensões dos ficheiros .dic e .pal.
 *
 *  Argumentos: char *argv: Guarda o nome do ficheiro .dic;
 * 				      char *argv1: Guarda o nome do ficheiro .pal.
 *
 *	Variáveis: char *aux: Auxiliar que aponta para '.' da string argv1;
 *			       char *aux2: Auxiliar que aponta para '.' da string argv2.
 *
 *  Valor retornado: 1, se as extensões se verificarem;
 *					         0, se as extensões forem diferentes de .dic e .pal.
 ************************************************************************/

int CheckExt(char *argv, char *argv1)
{
  char *aux = NULL;
  char *aux2= NULL;

  aux = strrchr(argv, '.');
  aux2 = strrchr(argv1, '.');          /* Os ponteiros aux e aux2 passam a apontar para a ultima instancia da posiçao do '.' */

  if((!strcmp(aux, ".dic")) && (!strcmp(aux2, ".pal"))) /*Compara as extensões dos argumentos com .dic e .pal*/
    return 1;

  return 0;                            /* Ficheiros nao aceites (diferentes de .dic e .pal */
}

/*************************************************************************
 *  Função: ExtChange.
 *
 *  Descrição: Muda a extensão do ficheiro.
 *
 *  Argumentos: char *string: nome do ficheiro cuja extensão queremos
                alterar;
 *        char *ext: string com a nova extensão.
 *
 *  Variáveis: char *aux: Auxiliar que aponta para '.' do nome do ficheiro.
 *
 *  Valor retornado: Void.
 ************************************************************************/

void ExtChange(char *string, char  *ext)
{
  char *aux = NULL;

  aux= strrchr(string, '.');

  strcpy(aux+1, ext); /* Copia o novo nome por cima do antigo */

  return;
}

/*************************************************************************
 *  Função: MaxWeight.
 *
 *  Descrição: Leitura do ficheiro .pal para determinar a restrição
 *         máxima dos problemas existentes e o tamanho do maior
 *         problema.
 *
 *  Argumentos: FILE *f: ficheiro que vamos ler;
 *        int *Array: Array de inteiros com a restrição máxima dos
 *              problemas de cada tamanho;
 *        int *max_lenght: inteiro passado por referência que
 *                 guarda o tamanho da maior palavra do
 *                 ficheiro de problemas.
 *
 *  Variáveis: char Word1[MAX_SIZE]: Guarda a primeira palavra de um
 *                   problema;
 *         char Word2[MAX_SIZE]: Guarda a segunda palavra de um
 *                   problema;
 *         int weight: Guarda o peso de um problema;
 *         int Pos0: Índice do tamanho da palavra;
 *         int i: Variável para fins de contagem.
 *
 *  Valor retornado: Array.
 ************************************************************************/

int *MaxWeight(FILE *f, int *Array, int *max_lenght, int *n_problems, int *n_diff_size)
{
  char Word1[MAX_SIZE];
  char Word2[MAX_SIZE];
  int weight = 0;
  int Pos0 = 0;
  int i = 0;


  Array=(int*)malloc(MAX_SIZE*sizeof(int)); /*Alocação de memória para Array e respetiva verificação*/
  if(Array==NULL)
      _Error();

  for(i=0;i<MAX_SIZE;i++) /*Inicialização do Array*/
      Array[i]=0;

  while ( fscanf(f,"%s %s %d", Word1,Word2,&weight) ==3 ) /*Enquanto a leitura do ficheiro de problemas ainda não terminou*/
  {
      Pos0 = strlen(Word1)-1;

      if(Array[Pos0]<weight*weight) /*Se a restrição do problema lido for mais elevada do que o que se encontra guardada no Array, substituimos*/
      {
        Array[Pos0]=weight*weight;
      }

      if((*max_lenght) < Pos0+1) /*Se as palavras do problema lido forem as de maior tamanho presentes no ficheiro até esse momento, guardamos esse tamanho*/
      {
        (*max_lenght)=Pos0+1;
      }
      (*n_problems)++;
  }
  rewind(f); /*Colocamos o cursor no início do ficheiro para futuras leituras*/

  for(i=0;i<MAX_SIZE;i++)
  {
    if(Array[i]!=0)
    {
      (*n_diff_size)++;
    }
  }
  return Array;
}

/*************************************************************************
 *  Função: PROBLEM.
 *
 *  Descrição: Cria uma estrutura Problem com todos os dados.
 *
 *  Argumentos: char *Word1: String com a primeira palavra de um problema;
 *              char *Word2: String com a segunda palavra de um problema;
 *              int Restriction: Inteiro com a restriçao de um problema;
 *              int size: Tamanho das palavras do problema.
 *
 *  Variáveis: Problem *P: Estrutura Problem a ser criada.
 *
 *  Valor retornado: P.
 ************************************************************************/

Problem *PROBLEM(char *Word1,char *Word2, int Restriction, int size)
{
  Problem *P=NULL;

  P=(Problem*)malloc(sizeof(Problem)); /*Alocação para a estrutura P e respetiva verificação*/
  if(P==NULL)
    _Error();

  P->Word1=(char*)malloc((size+1)*sizeof(char)); /*Alocação de memória para a string Word1 e respetiva verificação*/
  if(P->Word1==NULL)
    _Error();

  P->Word2=(char*)malloc((size+1)*sizeof(char)); /*Alocação de memória para a string Word2 e respetiva verificação*/
  if(P->Word2==NULL)
    _Error();

  /*Guardamos os dados na estrutura P*/
  strcpy(P->Word1,Word1);
  strcpy(P->Word2,Word2);
  P->restriction=Restriction;

  return P;
}

/*************************************************************************
 *  Função: getW1.
 *
 *  Descrição: Retorna a Word1 do Problema.
 *
 *  Argumentos: Problem *P: Problema a que queremos aceder.
 *
 *  Variáveis: Sem variáveis.
 *
 *  Valor retornado: P->Word1.
 ************************************************************************/

char *getW1(Problem *P)
{
  return P->Word1;
}

/*************************************************************************
 *  Função: getW2.
 *
 *  Descrição: Retorna a Word2 do Problema.
 *
 *  Argumentos: Problem *P: Problema a que queremos aceder.
 *
 *  Variáveis: Sem variáveis.
 *
 *  Valor retornado: P->Word2.
 ************************************************************************/

char *getW2(Problem *P)
{
  return P->Word2;
}

/*************************************************************************
 *  Função: getR.
 *
 *  Descrição: Retorna a Restrição do Problema.
 *
 *  Argumentos: Problem *P: Problema a que queremos aceder.
 *
 *  Variáveis: Sem variáveis.
 *
 *  Valor retornado: P->restriction.
 ************************************************************************/
int getR(Problem *P)
{
  return P->restriction;
}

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

void FreeArrayP(int size, Problem** a)
{
  int i;

  for(i=0;i<size;i++) /*Liberta todos os Problems componentes do array*/
  {
    free(a[i]->Word1);
    free(a[i]->Word2);
    free(a[i]);
  }
  free(a); /*Liberta os apontadores para os Problems*/
}

/*************************************************************************
 *  Função: FreeN.
 *
 *  Descrição: Liberta 4 Items.
 *
 *  Argumentos: Item a: Item a libertar;
 *				      Item b: Item a libertar;
 *              Item c: Item a libertar;
 *				      Item d: Item a libertar.
 *
 *	Variáveis: Sem Variáveis.
 *
 *  Valor retornado: Void.
 ************************************************************************/

void FreeN(Item a, Item b, Item c, Item d) 
{
	free(a);
	free(b);
	free(c);
  free(d);

	return;
}
