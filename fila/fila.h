#ifndef FILA
#define FILA

// Nodo da fila
struct fila_nodo_t
{
	void *item;			// item do nodo
	struct fila_nodo_t *prox;	// próximo nodo
};
typedef struct fila_nodo_t fila_nodo_t;

// Fila
struct fila_t
{
	struct fila_nodo_t *prim;	// primeiro nodo
	struct fila_nodo_t *fim;	// último nodo
	int num;			// número de itens
};
typedef struct fila_t fila_t;

// Cria uma fila vazia. Retorna a fila ou NULL se erro.
struct fila_t *fila_cria ();

// Libera a fila e seus itens. Retorna NULL.
struct fila_t *fila_destroi (struct fila_t *f);

// Insere o item na fila (inserir o mesmo ponteiro duas vezes é erro).
// Retorna o número de itens após a operação ou -1 se erro.
int fila_insere (struct fila_t *f, void *item);

// Retira e devolve o primeiro item.
// Retorna NULL se a fila estiver vazia ou em caso de erro.
void *fila_retira (struct fila_t *f);

// Retorna o número de itens (N >= 0) ou -1 se erro.
int fila_tamanho (struct fila_t *f);

// Imprime o conteúdo da fila.
void fila_imprime (struct fila_t *f);

#endif