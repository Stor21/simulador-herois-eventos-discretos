// TAD Fila de prioridades (FPRIO) genérica
// Implementação com lista encadeada simples
#include <stdio.h>
#include <stdlib.h>
#include "fprio.h"




// Cria uma fila vazia e retorna um ponteiro para a fila criada ou NULL se erro.
struct fprio_t *fprio_cria ()
{
  struct fprio_t *fila = malloc(sizeof(struct fprio_t));
  if(!fila)
    return NULL;
  fila->num = 0;
  fila->prim = NULL;   
  fila->fim = NULL;   
  return fila;
}

// Libera todas as estruturas de dados da fila, inclusive os itens,Retorna null.
struct fprio_t *fprio_destroi (struct fprio_t *f)
{
  if(!f)
    return NULL;
  
  struct fpnodo_t *aux;
  
  for (int i = 0; i < f->num; i++)
  {
    aux = f->prim;
    f->prim = aux->prox;
    
    free(aux->item);
    free(aux);
  }
  
  free(f);
  return NULL;
}

// Insere o item na fila, mantendo a ordem de prioridades crescentes
// (FIFO para itens de mesma prioridade). 
// Inserir o mesmo ponteiro duas vezes é um erro.
// Retorna o número de itens na fila ou -1 em caso de erro.
int fprio_insere (struct fprio_t *f, void *item, int tipo, int prio)
{
  if (!f || !item)
    return -1;

  struct fpnodo_t *aux = f->prim, *ins = malloc(sizeof(struct fpnodo_t));
  if (!ins)
    return -1;

  for (int i = 0; i < f->num; i++)
  {
    if (aux->item == item)
    {
      free(ins);
      return -1;
    }
    aux = aux->prox;
  }

  aux = f->prim;
  ins->item = item;
  ins->tipo = tipo;
  ins->prio = prio;

  if (!f->num)
  {
    f->prim = ins;
    f->fim = ins;
    ins->prox = NULL;
  }
  else
  {
    if (aux->prio > prio)
    {
      f->prim = ins;
      ins->prox = aux;
    }
    else
    {
      while (aux->prox != NULL && aux->prox->prio <= prio)
        aux = aux->prox;

      ins->prox = aux->prox;
      aux->prox = ins;
      if (ins->prox == NULL)
        f->fim = ins;
    }
  }

  f->num++;
  return f->num;
}

// Remove e retorna o primeiro item da fila (tipo e prio via parâmetros).
// Retorna NULL se a fila estiver vazia ou em caso de erro.
void *fprio_retira (struct fprio_t *f, int *tipo, int *prio)
{
  if (!f || !tipo || !prio)
    return NULL;
  
  if (!f->num)
    return NULL;
  
  void *item;
  struct fpnodo_t *aux = f->prim;
  
  *tipo = aux->tipo;
  *prio = aux->prio;
  item = aux->item;
  
  if (f->num == 1)
  {
    free(aux);
    f->prim = NULL;
    f->fim = NULL;
  }
  else
  {
    f->prim = aux->prox;
    free(aux);
  }
  
  f->num--;
  return item;
}

// Informa o número de itens na fila.
int fprio_tamanho (struct fprio_t *f)
{
  if(!f)
    return -1;
  return f->num;
}

// Imprime a fila no formato "(tipo prio) (tipo prio) ...", com um espaço
// entre itens, sem espaços nas pontas e sem nova linha no final.
void fprio_imprime (struct fprio_t *f)
{
    struct fpnodo_t *aux;

  if (!f)
    return;

  aux = f->prim;
  for (int i = 0; i < f->num; i++)
  {
    printf ("(%d %d)", aux->tipo,aux->prio);
    if (i < f->num - 1)
      printf (" ");
    aux = aux->prox;
  }
}

// Remove da fila o item igual ao ponteiro dado.
// Retorna 0 se removeu, 1 se o item não foi encontrado ou -1 em caso de erro.
int fprio_remove (struct fprio_t *f, void *item)
{
  if (!f || !item)
    return -1;

 
  struct fpnodo_t *aux = f->prim, *ant = NULL;

  for (int i = 0; i < f->num; i++)
  {
    if (aux->item == item)
    {
      if (ant == NULL)
        f->prim = aux->prox; //primeiro elemento da fila
      else
        ant->prox = aux->prox; //caso generico
      
      if (aux->prox == NULL) // ultimo elemento da fila
        f->fim = ant;
      
      free(aux);
      f->num--;
      return 0;
    }
    ant = aux;  
    aux = aux->prox;
  }
  
  return 1;
}