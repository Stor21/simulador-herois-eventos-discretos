// TAD Fila de números inteiros

#include <stdio.h>
#include <stdlib.h>
#include "fila.h"
#include "entidades.h"

// Cria uma fila vazia. Retorna a fila ou NULL se erro.
struct fila_t *fila_cria ()
{
  struct fila_t *pfila;

  pfila = malloc (sizeof (struct fila_t));

  pfila->num = 0;
  pfila->prim = NULL;
  pfila->fim = NULL;

  return pfila;
}

// Libera a fila e seus itens. Retorna NULL.
struct fila_t *fila_destroi (struct fila_t *f)
{
  struct fila_nodo_t *aux;

  if (f == NULL)
    return NULL;

  // Libera os itens
  while (f->prim)
  {
    aux = f->prim->prox;
    free (f->prim->item);
    free (f->prim);
    f->prim = aux;
  }
  free (f);

  return NULL;
}

// Insere o item na fila (inserir o mesmo ponteiro duas vezes é erro).
// Retorna o número de itens após a operação ou -1 se erro.
int fila_insere (struct fila_t *f, void *item)
{
  // lista nula ou item invalido
  if (!f || !item)
  return -1;
  
  struct fila_nodo_t *insr,*aux = f->prim;
  
  // Verifica se o item ja não esta na fila
  for (int i = 0; i < f->num; i++)
  {
    if (aux->item == item)
      return -1;
    aux = aux->prox;
  }
  

  insr = malloc (sizeof (struct fila_nodo_t));

  insr->item = item;
  insr->prox = NULL;

  // lista vazia
  if (!f->num)
  {
    f->prim = insr;
    f->fim = insr;
  }
  else  
  {
    f->fim->prox = insr;
    f->fim = insr;
  }

  f->num++;
  return f->num;
}

// Retira e devolve o primeiro item.
// Retorna NULL se a fila estiver vazia ou em caso de erro.
void *fila_retira (struct fila_t *f)
{
  // lista nula
  if (!f || !f->num)
    return NULL;
    
  struct fila_nodo_t *aux = f->prim;
  void *item = aux->item;
  
  // Apenas um item
  if (f->num == 1)
    {
      f->prim = NULL;
      f->fim = NULL;
    }
  else
      f->prim = aux->prox;
      
  free(aux);    
  f->num --;
  return item;
}

// Retorna o número de itens (N >= 0) ou -1 se erro.
int fila_tamanho (struct fila_t *f)
{
  if (!f)
    return -1;

  return f->num;
}

// Imprime o conteúdo da fila.
void fila_imprime (struct fila_t *f)
{
  struct fila_nodo_t *aux;

  if (!f)
    return;

  aux = f->prim;

  // Imprime o heroi do evento->heroi
  for (int i = 0; i < f->num; i++)
  {
    // 1. Converte o void* de volta para o ponteiro do herói
    heroi_t *h = (heroi_t *) aux->item;
    
    // 2. Imprime o ID do herói
    printf ("%d", h->id);
    
    if (i < f->num - 1)
      printf (" ");
    
    aux = aux->prox;
  }
}