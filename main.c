#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#include "start.h"
#include "utils.h"

/*************************************************************************
 *  Função: main.
 *
 *  Descrição: Verifica se o número de argumentos passados são 3;
 			   Inicia o programa.
 *
 *  Argumentos: int argc: Número de argumentos passados;
 *				char **argv: Ponteiro para uma matriz de strings com os 
 *							 parametros passados ao executar o programa. 
 *
 *	Variáveis: Sem variáveis.
 *
 *  Valor retornado: 0.
 ************************************************************************/


int main ( int argc, char **argv )
{

  if ( argc != 3 ) /*Verifica se são passados 3 argumentos ao executar o programa */
  {
  	_Error(); /* Produz mensagem de erro e sai silenciosamente do programa */
  }  

  Start(argv); /* Dá início ao programa */   
  exit(0);
}
