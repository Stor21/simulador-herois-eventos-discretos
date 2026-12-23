// TAD Fila de prioridades (FPRIO) genérica
// Definição da interface


#ifndef FPRIO
#define FPRIO

// descreve um nodo da fila de prioridades
struct fpnodo_t
{
	void *item ;			// item associado ao nodo
	int   tipo ;			// tipo do item
	int   prio ;			// prioridade do item
	struct fpnodo_t *prox;	// próximo nodo
};
typedef struct fpnodo_t fpnodo_t;

// descreve uma fila de prioridades
struct fprio_t
{
	struct fpnodo_t *prim ;	// primeiro nodo da fila
	struct fpnodo_t *fim;		// último nodo da fila
	int num ;			// número de itens na fila
} ;
typedef struct fprio_t fprio_t;

// Cria uma fila vazia e retorna um ponteiro para a fila criada ou NULL se erro.
struct fprio_t *fprio_cria ();

// Libera todas as estruturas de dados da fila, inclusive os itens,Retorna null.
struct fprio_t *fprio_destroi (struct fprio_t *f);

// Insere o item na fila, mantendo a ordem de prioridades crescentes
// (FIFO para itens de mesma prioridade). 
// Inserir o mesmo ponteiro duas vezes é um erro.
// Retorna o número de itens na fila ou -1 em caso de erro.
int fprio_insere (struct fprio_t *f, void *item, int tipo, int prio);

// Remove e retorna o primeiro item da fila (tipo e prio via parâmetros).
// Retorna NULL se a fila estiver vazia ou em caso de erro.
void *fprio_retira (struct fprio_t *f, int *tipo, int *prio);

// Informa o número de itens na fila.
// Retorno: N >= 0 ou -1 se erro.
int fprio_tamanho (struct fprio_t *f);

// Imprime a fila no formato "(tipo prio) (tipo prio) ...", com um espaço
// entre itens, sem espaços nas pontas e sem nova linha no final.
void fprio_imprime (struct fprio_t *f);

// Remove da fila o item igual ao ponteiro dado.
// Retorna 0 se removeu, 1 se o item não foi encontrado ou -1 em caso de erro.
int fprio_remove (struct fprio_t *f, void *item);

#endif
