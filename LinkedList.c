#include "LinkedList.h"

/*************************************************************************
 *  Tipo de data: LinkedListStruct
 *
 *  Descrição: Estrutura com:
 *                  1) Ponteiro para o item de um nó da LinkedList
 *                  2) Ponteiro para o proximo nó da LinkedList
 *
 ************************************************************************/

struct LinkedListStruct
{
  Item this;
  LinkedList * next;
};

/*************************************************************************
 *  Função: initLinkedList
 *
 *  Descrição: Inicializa uma nova LinkedList.
 *
 *  Argumentos: Sem argumentos.
 *
 *  Variáveis: Sem variáveis.
 *
 *  Valor retornado: Ponteiro para a nova LinkedList.
 ************************************************************************/

LinkedList * initLinkedList(void)
{
  return NULL;
}

/*************************************************************************
 *  Função: insertUnsortedLinkedList.
 *
 *  Descrição: Cria um novo nó do tipo LinkedList e insere-o no início da
 *             Linkedlist.
 *
 *  Argumentos: LinkedList *first: Ponteiro para o primeiro nó da 
 *                                 LinkedList;
 *              Item item: Item a associar ao novo nó.
 *
 *  Variáveis: LinkedList *new: Novo nó a ser inserido na LinkedList.
 *
 *  Valor retornado: Ponteiro para o novo nó da linkedList.
 ************************************************************************/

LinkedList * insertUnsortedLinkedList(LinkedList *first, Item item)
{
  LinkedList *new;


  new = (LinkedList *) malloc(sizeof(LinkedList));


  if(new == NULL)
    return NULL;


  new->this = item;
  new->next = first;

  return new;
}

/*************************************************************************
 *  Função: getNextNodeLinkedList.
 *
 *  Descrição: Retorna o próximo nó da LinkedList.
 *
 *  Argumentos: LinkedList *node: Ponteiro para o nó atual da LinkedList.
 *
 *  Variáveis: Sem variáveis.
 *
 *  Valor retornado: Ponteiro para o próximo nó da LinkedList;
 *                   É retornado NULL caso o nó atual esteja vazio ou 
 *                   não haja um próximo nó.
 ************************************************************************/

LinkedList *getNextNodeLinkedList(LinkedList *node)
{
  return ((node == NULL) ? NULL : node->next);
}

/*************************************************************************
 *  Função: getItemLinkedList.
 *
 *  Descrição: Retorna o item da LinkedList.
 *
 *  Argumentos: LinkedList *node: Ponteiro para o nó atual da LinkedList.
 *
 *  Variáveis: Sem variáveis.
 *
 *  Valor retornado: Ponteiro para o item da LinkedList;
 *                   É retornado NULL caso o nó ou o item estejam vazios.
 ************************************************************************/

Item getItemLinkedList(LinkedList *node)
{
  
  if(node == NULL) /* Verifica se o nó não está vazio */
    return NULL;

  return node->this;
}

/*************************************************************************
 *  Função: freeLinkedList.
 *
 *  Descrição: Liberta a memoria alocada para a LinkedList.
 *
 *  Argumentos: LinkedList *first: Ponteiro para o primeiro nó da 
 *                                 LinkedList;
 *              void (* freeItemFnt)(Item): Função que liberta a memória
 *                                          alocada para os items;
 *
 *  Variáveis: LinkedList * next: Ponteiro para o próximo nó da 
 *                                LinkedList;
 *             LinkedList * aux: Ponteiro auxiliar, para o elemento atual
 *                               da LinkedList, que serve para percorrer
 *                               a mesma.
 *
 *  Valor retornado: Void.
 ************************************************************************/
void freeLinkedList(LinkedList *first, void (* freeItemFnt)(Item))
{
  LinkedList * next;
  LinkedList * aux;

  
  for(aux = first; aux != NULL; aux = next) /* Ciclo do primeiro ao ultimo elemento da lista */
    {
   
      next = aux->next;

     
      freeItemFnt(aux->this); /* Liberta o item atual*/

     
      free(aux); /* Liberta o nó atual */
    }

  return;
}

