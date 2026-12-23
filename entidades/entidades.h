#ifndef ENTIDADES
#define ENTIDADES

#include "conjunto.h"
#include "mapa.h"
#include "fila.h"

struct heroi
{
    int id;
    struct cjto_t *habilidades; // Conjunto de habilidades (int >= 0)
    int estado;                 // 1 = ativo 0 = inativo
    int vivo;                   // 1 = vivo 0 = morto
    int paciencia;              // Afeta tempo de permanência em bases/filas
    int velocidade;             // Afeta tempo de viagem entre bases
    int experiencia;            // Total de missões participadas
    int base_id;                // ID da base atual
    int missao;                 // ID da missao atual
};
typedef struct heroi heroi_t;

struct base
{
    int id;
    int lotacao;                // Máximo de heróis permitidos
    struct cjto_t *presentes;   // IDs dos heróis na base (equipes disponíveis)
    int estado;                 // 1 = ativa 0 = inativa
    struct fila_t *fila_espera; // Fila de espera base
    ponto_t coordenada;         // Localização (X, Y >= 0)
    int fila_max;               // Tamanho da maior fila
    int numero_missoes;         // Missoes por base individual

};
typedef struct base base_t;

struct missao
{
    int id;
    struct cjto_t *habilidades; // Habilidades necessárias para sucesso
    int perigo;                 // Nível de risco
    ponto_t local;              // Localização (X, Y >= 0)
    int cumprida;               // Missao Concluida? 1 = sim 0 = nao
    int tentativas;             // Número de tentativas da missao individual 
};
typedef struct missao missao_t;

struct invasao
{
    int id;
    int local;                 // ID da base alvo
    int tpenalidade_base;      // Tempo de inatividade da base invadida
    int tpenalidade_heroi;     // Tempo de inatividade dos heróis atingidos
    int invadiu;               // A base foi invadida? 1 = sim 0 = nao
};
typedef struct invasao invasao_t;



#endif