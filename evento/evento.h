#ifndef EVENTO
#define EVENTO

#include "entidades.h"
#include "mundo.h"
// Tipos de evento da simulação (usados como "tipo" na LEF)
// H = herói, B = base, D = base destino, M = missão, I = invasão, T = tempo
enum tipo_evento
{
    EV_CHEGA,
    EV_ESPERA,
    EV_DESISTE,
    EV_AVISA,
    EV_ENTRA,
    EV_SAI,
    EV_VIAJA,
    EV_MORRE,
    EV_MISSAO,
    EV_INVADE,
    EV_RECUPERA_HEROI,
    EV_RECONSTROI_BASE,
    EV_FIM,
};

// Item guardado na LEF. Nenhum evento usa mais que duas entidades.
struct evento
{
  void *quem;       // heroi_t, missao_t ou invasao_t, conforme o tipo (ou NULL)
  base_t *base;     // base do evento (ou NULL)
};
typedef struct evento evento_t;

// H chega à base B no instante T e decide se espera na fila ou desiste.
void chega (int t, heroi_t *h, base_t *b, mundo_t *mundo);

// H entra na fila de espera de B e o porteiro é avisado.
void espera (int t, heroi_t *h, base_t *b, mundo_t *mundo);

// H desiste de B, sorteia uma base D e viaja para lá.
void desiste (int t, heroi_t *h, mundo_t *mundo);

// O porteiro de B admite heróis da fila enquanto houver vagas.
void avisa (int t, base_t *b, mundo_t *mundo);

// H entra em B e agenda a própria saída.
void entra (int t, heroi_t *h, base_t *b, mundo_t *mundo);

// H sai de B, viaja para uma base sorteada e o porteiro é avisado.
void sai (int t, heroi_t *h, base_t *b, mundo_t *mundo);

// H viaja até a base D; a chegada é agendada conforme distância e velocidade.
void viaja (int t, heroi_t *h, base_t *d, mundo_t *mundo);

// H morre: sai da base e seus eventos futuros são removidos da LEF.
void morre (int t, heroi_t *h, base_t *b, mundo_t *mundo);

// A missão escolhe a base ativa mais próxima com equipe apta; se não houver,
// é adiada em 24 horas. Os heróis da equipe ganham experiência ou morrem.
void missao (int t, missao_t *mi, mundo_t *mundo);

// A base B é esvaziada e fica inativa; seus heróis ficam inativos.
// Ignorada se B já está inativa.
void invade (int t, invasao_t *i, base_t *b, mundo_t *mundo);

// H volta a ficar ativo (se estiver vivo).
void recupera_heroi (heroi_t *h);

// B volta a ficar ativa.
void reconstroi_base (base_t *b);

// Encerra a simulação e imprime as estatísticas.
void fim (int t, mundo_t *mundo);

// funcoes auxiliares

// Sorteia uma base do mundo e devolve um ponteiro para ela.
base_t *base_aleat (mundo_t *mundo);

// Cria um evento do tipo dado (NULL nas entidades não usadas) e o insere
// na LEF no instante dado. Retorna 0 se deu certo ou -1 se erro.
int agenda_evento (int tipo, int tempo, void *quem, base_t *b, mundo_t *mundo);

// Remove da LEF os eventos do herói h. Se tipo < 0, remove todos;
// senão, remove apenas os eventos desse tipo (ex.: EV_SAI).
void remove_eventos_heroi (heroi_t *h, int tipo, mundo_t *mundo);

// Devolve o id da base ativa mais próxima com equipe apta, ou -1 se não houver.
int base_mais_proxima (missao_t *mi, mundo_t *mundo);

// Ordena duplas de vetores em relacao a v2.
void insertion_sort_dupla(int *v1,double *v2,int n);

// Devolve um conjunto novo com a união das habilidades dos heróis ativos
// presentes em b (quem chama deve destruí-lo).
struct cjto_t *habilidades_base (base_t *b, int cap, mundo_t *mundo);

// Informa se os heróis ativos presentes em b, juntos, têm todas as habilidades
// exigidas pela missão mi. Retorna 1 se sim, 0 se não.
int base_apta (base_t *b, missao_t *mi, mundo_t *mundo);

// Informa se um heroi esta presente na base  
int heroi_presente_base (base_t *b,int id);

// Informa o numero de vagas de uma base
int vagas_base (base_t *b);

// Calcula o risco e determina se os herois da base morrem.
// Atualiza a missao atual do heroi.
void risco_missao (int t, base_t *b, missao_t *mi, mundo_t *mundo);

// Imprime todos os herois do mundo e retorna o numero de mortos.
int imprime_herois (mundo_t *mundo);

// Devolve as estatisticas das missoes nos ponteiros cumpridas, soma, tmin e tmax
void estatisticas_missao(int *cumpridas,long *soma, int *tmin,int *tmax,int *realizadas, mundo_t *mundo);

// Imprime as bases do mundo
void imprime_bases (mundo_t *mundo);

#endif