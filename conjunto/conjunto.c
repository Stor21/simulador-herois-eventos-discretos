// TAD conjunto de inteiros, implementado com vetor de booleanos

#include <stdio.h>
#include <stdlib.h>
#include "conjunto.h"

static int item_valido (struct cjto_t *c, int item)
{
  return item >= 0 && item < c->cap;
}

struct cjto_t *cjto_cria (int cap)
{
  if (cap <= 0)
    return NULL;

  struct cjto_t *c = malloc (sizeof (struct cjto_t));
  if (!c)
    return NULL;

  c->flag = calloc (cap, sizeof (bool));
  if (!c->flag)
  {
    free (c);
    return NULL;
  }

  c->cap = cap;
  c->num = 0;
  return c;
}

struct cjto_t *cjto_destroi (struct cjto_t *c)
{
  if (c)
  {
    free (c->flag);
    free (c);
  }
  return NULL;
}

struct cjto_t *cjto_copia (struct cjto_t *c)
{
  if (!c)
    return NULL;

  struct cjto_t *copia = cjto_cria (c->cap);
  if (!copia)
    return NULL;

  for (int i = 0; i < c->cap; i++)
    copia->flag[i] = c->flag[i];
  copia->num = c->num;
  return copia;
}

// Sorteia sem repetição; se N > CAP, o conjunto fica cheio
struct cjto_t *cjto_aleat (int n, int cap)
{
  if (n < 0)
    return NULL;

  struct cjto_t *c = cjto_cria (cap);
  if (!c)
    return NULL;

  if (n > cap)
    n = cap;

  while (c->num < n)
    cjto_insere (c, rand () % cap);

  return c;
}

int cjto_insere (struct cjto_t *c, int item)
{
  if (!c)
    return -1;

  if (item_valido (c, item) && !c->flag[item])
  {
    c->flag[item] = true;
    c->num++;
  }
  return c->num;
}

int cjto_retira (struct cjto_t *c, int item)
{
  if (!c)
    return -1;

  if (item_valido (c, item) && c->flag[item])
  {
    c->flag[item] = false;
    c->num--;
  }
  return c->num;
}

int cjto_card (struct cjto_t *c)
{
  if (!c)
    return -1;
  return c->num;
}

int cjto_pertence (struct cjto_t *c, int item)
{
  if (!c)
    return -1;
  return item_valido (c, item) && c->flag[item];
}

int cjto_contem (struct cjto_t *c1, struct cjto_t *c2)
{
  if (!c1 || !c2)
    return -1;

  for (int i = 0; i < c2->cap; i++)
    if (c2->flag[i] && !cjto_pertence (c1, i))
      return 0;
  return 1;
}

int cjto_iguais (struct cjto_t *c1, struct cjto_t *c2)
{
  if (!c1 || !c2)
    return -1;
  return c1->num == c2->num && cjto_contem (c1, c2);
}

struct cjto_t *cjto_uniao (struct cjto_t *c1, struct cjto_t *c2)
{
  if (!c1 || !c2)
    return NULL;

  struct cjto_t *u = cjto_cria (c1->cap > c2->cap ? c1->cap : c2->cap);
  if (!u)
    return NULL;

  for (int i = 0; i < u->cap; i++)
    if (cjto_pertence (c1, i) || cjto_pertence (c2, i))
      cjto_insere (u, i);
  return u;
}

struct cjto_t *cjto_inter (struct cjto_t *c1, struct cjto_t *c2)
{
  if (!c1 || !c2)
    return NULL;

  struct cjto_t *r = cjto_cria (c1->cap > c2->cap ? c1->cap : c2->cap);
  if (!r)
    return NULL;

  for (int i = 0; i < r->cap; i++)
    if (cjto_pertence (c1, i) && cjto_pertence (c2, i))
      cjto_insere (r, i);
  return r;
}

struct cjto_t *cjto_dif (struct cjto_t *c1, struct cjto_t *c2)
{
  if (!c1 || !c2)
    return NULL;

  struct cjto_t *d = cjto_cria (c1->cap > c2->cap ? c1->cap : c2->cap);
  if (!d)
    return NULL;

  for (int i = 0; i < d->cap; i++)
    if (cjto_pertence (c1, i) && !cjto_pertence (c2, i))
      cjto_insere (d, i);
  return d;
}

void cjto_imprime (struct cjto_t *c)
{
  if (!c)
    return;

  const char *sep = "";
  for (int i = 0; i < c->cap; i++)
    if (c->flag[i])
    {
      printf ("%s%d", sep, i);
      sep = " ";
    }
}
