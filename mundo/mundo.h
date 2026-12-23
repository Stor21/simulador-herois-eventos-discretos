#ifndef MUNDO_H
#define MUNDO_H

#include "entidades.h"
#include "fprio.h"


// Mundo independentes
#define T_INICIO 0
#define T_FIM_DO_MUNDO 525600 /* 525600 = 60 * 24 * 365 (365 dias em minutos) */
#define N_TAMANHO_MUNDO 20000
#define N_HABILIDADES 10

// Mundo dependentes
#define N_HEROIS (N_HABILIDADES * 5)
#define N_BASES (N_HEROIS / 5)
#define N_MISSOES (T_FIM_DO_MUNDO / 100)
#define N_INVASOES (T_FIM_DO_MUNDO / 10000)


// Estrutura do mundo simulado 
struct mundo
{
    // Parâmetros temporais e controle da simulação
    int t_inicial;
    int t_final;
    int relogio;
    int eventos_tratados;

    // Configurações do mapa e habilidades
    ponto_t tamanho_mundo;     // Limites máximos de coordenadas (X, Y)
    int n_habilidades;

    // Lista de Eventos Futuros 
    struct fprio_t *lef;

    // Coleções de entidades 
    int n_herois;
    heroi_t *herois;           // Vetor dinâmico de heróis

    int n_bases;
    base_t *bases;             // Vetor dinâmico de bases

    int n_missoes;
    missao_t *missoes;         // Vetor dinâmico de missões

    int n_invasoes;
    invasao_t *invasoes;       // Vetor dinâmico de invasões
};

// Funcoes do mundo

// Cria o mundo (vetores e LEF) com as constantes definidas e
// inicializa herois, bases, missoes e invasoes.
// Além de agendar os eventos iniciais.
mundo_t *inicializa_mundo ();

// Libera conjuntos, filas, vetores, a LEF e o proprio mundo.
void destroi_mundo (mundo_t *mundo);

// Sorteia os atributos de cada heroi (paciencia, velocidade, habilidades).
void inicializa_herois (mundo_t *mundo);

// Sorteia lotacao e coordenadas de cada base; cria presentes e fila de espera.
void inicializa_bases (mundo_t *mundo);

// Sorteia local, habilidades exigidas e perigo de cada missao.
void inicializa_missoes (mundo_t *mundo);

// Sorteia a base alvo e os tempos de penalidade de cada invasao.
void inicializa_invasoes (mundo_t *mundo);

// Agenda na LEF os eventos iniciais: CHEGA, MISSAO, INVADE e FIM.
void eventos_iniciais (mundo_t *mundo);

// Laco principal: retira eventos da LEF e os trata ate o evento FIM.
void simula (mundo_t *mundo);

// Cria o mundo, executa a simulação até o fim e libera toda a memoria do mundo.
void executa_simulacao ();

#endif