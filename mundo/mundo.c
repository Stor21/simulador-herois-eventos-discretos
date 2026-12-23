#include <stdlib.h>
#include "mundo.h"
#include "evento.h"

#define TRES_DIAS 4321 // 4321 = 60*24*3 + 1 = 3 dias + 1

// Cria o mundo (vetores e LEF) com as constantes definidas e
// inicializa herois, bases, missoes e invasoes.
// Além de agendar os eventos iniciais, retorna um ponteiro para o mundo.
mundo_t *inicializa_mundo ()
{
    mundo_t *mundo = malloc(sizeof(mundo_t));
    mundo->lef = fprio_cria();

    // Tempo do Mundo
    mundo->t_inicial        = T_INICIO;
    mundo->t_final          = T_FIM_DO_MUNDO;
    mundo->relogio          = T_INICIO;
    mundo->eventos_tratados = 0;

    // Cordenadas do mundo
    mundo->tamanho_mundo.X  = N_TAMANHO_MUNDO;
    mundo->tamanho_mundo.Y  = N_TAMANHO_MUNDO;

    // Numero de Habilidades, Herois, Bases, Missões e Invasões
    mundo->n_habilidades    = N_HABILIDADES;
    mundo->n_herois         = N_HEROIS;
    mundo->n_bases          = N_BASES;
    mundo->n_missoes        = N_MISSOES;
    mundo->n_invasoes       = N_INVASOES;

    // Vetores do mundo de Herois, Bases, Missões e Invasões
    mundo->herois   = calloc(N_HEROIS, sizeof(heroi_t));
    mundo->bases    = calloc(N_BASES, sizeof(base_t));
    mundo->missoes  = calloc(N_MISSOES, sizeof(missao_t));
    mundo->invasoes = calloc(N_INVASOES, sizeof(invasao_t));

    // Inicializa os vetores de Herois, Bases, Missões e Invasões
    inicializa_herois(mundo);
    inicializa_bases(mundo);
    inicializa_missoes(mundo);
    inicializa_invasoes(mundo);

    // Agenda os eventos iniciais
    eventos_iniciais(mundo);
    
    return mundo;
}

// Libera conjuntos, filas, vetores, a LEF e o proprio mundo.
void destroi_mundo (mundo_t *mundo)
{
    if (!mundo)
        return;

    if (mundo->lef)
        fprio_destroi(mundo->lef);

    // Libera o conjunto de habilidades dos herois e o vetor de herois.
    if (mundo->herois)
    {
        for (int i = 0; i < mundo->n_herois; i++)
            if (mundo->herois[i].habilidades)
                cjto_destroi(mundo->herois[i].habilidades);
        free(mundo->herois);
    }

    // Libera o conjunto de presentes das bases , a fila e o vetor base
    if (mundo->bases)
    {
        for (int i = 0; i < mundo->n_bases; i++)
        {
            base_t *ba = &mundo->bases[i];

            if (ba->presentes)
                cjto_destroi(ba->presentes);

            if (ba->fila_espera)
            {
                // Os itens são ponteiros para o vetor de heróis esvazia sem liberá-los
                while (fila_retira(ba->fila_espera) != NULL)
                {
                }
                fila_destroi(ba->fila_espera);
            }
        }
        free(mundo->bases);
    }

    // Libera o conjunto de habilidades das missoes e o vetor de missoes.
    if (mundo->missoes)
    {
        for (int i = 0; i < mundo->n_missoes; i++)
            if (mundo->missoes[i].habilidades)
                cjto_destroi(mundo->missoes[i].habilidades);
        free(mundo->missoes);
    }

    // Libera o vetor de invasoes
    if (mundo->invasoes)
        free(mundo->invasoes);

    free(mundo);
}

// Sorteia os atributos de cada heroi (paciencia, velocidade, habilidades).
void inicializa_herois (mundo_t *mundo)
{
    for (int i = 0; i < mundo->n_herois; i++)
    {
        heroi_t *he = &mundo->herois[i];

        he->id = i;
        he->experiencia = 0;
        he->paciencia = aleatorio(0, 100);
        he->velocidade = aleatorio(50, 5000); // em metros/minuto = 3 Km/h a 300 Km/h
        he->habilidades = cjto_aleat(aleatorio(1, 3), mundo->n_habilidades);

        he->missao = -1;
        he->estado = 1;
        he->vivo = 1;
    }
}

// Sorteia lotacao e coordenadas de cada base; cria presentes e fila de espera.
void inicializa_bases (mundo_t *mundo)
{
    for (int i = 0; i < mundo->n_bases; i++)
    {
        base_t *ba = &mundo->bases[i];

        ba->id = i;
        ba->lotacao = aleatorio(3, 10);
        ba->presentes = cjto_cria(mundo->n_herois);
        ba->coordenada = par_aleatorio(mundo); //*Duas bases podem compartilhar mesma localizacao
        ba->fila_espera = fila_cria();

        ba->numero_missoes = 0;
        ba->fila_max = 0;
        ba->estado = 1;
    }
}

// Sorteia local, habilidades exigidas e perigo de cada missao.
void inicializa_missoes (mundo_t *mundo)
{
    for (int i = 0; i < mundo->n_missoes; i++)
    {
        missao_t *mi = &mundo->missoes[i];

        mi->id = i;
        mi->local = par_aleatorio(mundo);
        mi->habilidades = cjto_aleat(aleatorio(6, 10), mundo->n_habilidades);
        mi->perigo = aleatorio(0, 100);

        mi->tentativas = 0;
        mi->cumprida = 0;
    }
}

// Sorteia a base alvo e os tempos de penalidade de cada invasao.
void inicializa_invasoes (mundo_t *mundo)
{
    for (int i = 0; i < mundo->n_invasoes; i++)
    {
        invasao_t *in = &mundo->invasoes[i];

        in->id = i;
        in->local = aleatorio(0, mundo->n_bases - 1);
        in->tpenalidade_heroi = aleatorio(0, TRES_DIAS - 1);
        in->tpenalidade_base = aleatorio(0, 7200); //  7200 = 60*24*5 = 5 dias

        in->invadiu = 0;
    }
}

// Agenda na LEF os eventos iniciais: CHEGA, MISSAO, INVADE e FIM.
void eventos_iniciais (mundo_t *mundo)
{
    int tempo;

    // Chega: cada heroi chega a uma base aleatoria nos 3 primeiros dias
    for (int i = 0; i < mundo->n_herois; i++)
    {
        heroi_t *he = &mundo->herois[i];

        he->base_id = aleatorio(0, mundo->n_bases - 1);
        tempo = aleatorio(0, TRES_DIAS - 1);
        agenda_evento(EV_CHEGA,tempo,he,&mundo->bases[he->base_id],mundo);
    }

    // Missao: cada missao ocorre em um instante aleatorio da simulacao
    for (int i = 0; i < mundo->n_missoes; i++)
    {
        missao_t *mi = &mundo->missoes[i];

        tempo = aleatorio(0, mundo->t_final);
        agenda_evento(EV_MISSAO,tempo,mi,NULL,mundo);
    }

    // Invade: cada invasao ocorre apos os 3 primeiros dias, na base sorteada
    for (int i = 0; i < mundo->n_invasoes; i++)
    {
        invasao_t *in = &mundo->invasoes[i];
        base_t *b = &mundo->bases[in->local];

        tempo = aleatorio(TRES_DIAS, mundo->t_final);
        agenda_evento(EV_INVADE,tempo,in,b,mundo);
    }

    // FIM: encerra a simulacao no ultimo instante
    tempo = mundo->t_final;
    agenda_evento(EV_FIM,tempo,NULL,NULL,mundo);
}

// Laco principal: retira eventos da LEF e os trata ate o evento FIM.
void simula (mundo_t *mundo)
{
    int finalizou = 0;

    // Repete ate o FIM ou ate a LEF esvaziar
    while (!finalizou && fprio_tamanho(mundo->lef) > 0)
    {
        int tipo;
        // Retira o proximo evento e o relogio recebe o instante dele
        evento_t *ev = fprio_retira(mundo->lef,&tipo,&mundo->relogio);

        // Nada foi retirado
        if (!ev)
            continue;

        mundo->eventos_tratados++;

        // Chama a funcao do evento com as entidades que ele carrega
        switch (tipo)
        {
            case EV_CHEGA:
                chega(mundo->relogio, ev->quem, ev->base, mundo);
                break;
            case EV_ESPERA:
                espera(mundo->relogio, ev->quem, ev->base, mundo);
                break;
            case EV_DESISTE:
                desiste(mundo->relogio, ev->quem, mundo);
                break;
            case EV_AVISA:
                avisa(mundo->relogio, ev->base, mundo);
                break;
            case EV_ENTRA:
                entra(mundo->relogio, ev->quem, ev->base, mundo);
                break;
            case EV_SAI:
                sai(mundo->relogio, ev->quem, ev->base, mundo);
                break;
            case EV_VIAJA:
                viaja(mundo->relogio, ev->quem, ev->base, mundo);
                break;
            case EV_MORRE:
                morre(mundo->relogio, ev->quem, ev->base, mundo);
                break;
            case EV_MISSAO:
                missao(mundo->relogio, ev->quem, mundo);
                break;
            case EV_INVADE:
                invade(mundo->relogio, ev->quem, ev->base, mundo);
                break;
            case EV_RECUPERA_HEROI:
                recupera_heroi(ev->quem);
                break;
            case EV_RECONSTROI_BASE:
                reconstroi_base(ev->base);
                break;
            case EV_FIM:
                fim(mundo->relogio, mundo);
                finalizou = 1;   // encerra o laco
                break;
            default:
                break;
        }

        // Libera so o evento; as entidades pertencem ao mundo
        free(ev);
    }
}

// Cria o mundo, executa a simulação até o fim e libera toda a memoria do mundo.
void executa_simulacao ()
{
    mundo_t *mundo = inicializa_mundo();
    simula(mundo);
    destroi_mundo(mundo);
}