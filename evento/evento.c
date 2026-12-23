#include <stdlib.h>
#include <stdio.h>
#include "mundo.h"
#include "evento.h"
#include "fila.h"
#include "conjunto.h"
#include "mapa.h"


#define DIA (24*60)

// H chega à base B no instante T e decide se espera na fila ou desiste.
void chega (int t, heroi_t *h, base_t *b, mundo_t *mundo)
{
    int vai_esperar;
    int tam_fila = b->fila_espera->num;
    int vagas = vagas_base(b);

    h->base_id = b->id; //atualiza o id da base do heroi

    if (!tam_fila && vagas > 0) // Sem fila e com vagas.
        vai_esperar = 1;
    else
        vai_esperar = h->paciencia > 10*tam_fila; // Calcula se espera ou não.

    if (vai_esperar && b->estado)
    {
        printf("%6d: CHEGA HEROI %2d BASE %d (%2d/%2d) ESPERA\n", t, h->id, b->id, b->presentes->num, b->lotacao);
        agenda_evento(EV_ESPERA,t,h,b,mundo);
    }
    else
    {
        printf("%6d: CHEGA HEROI %2d BASE %d (%2d/%2d) DESISTE\n", t, h->id, b->id, b->presentes->num, b->lotacao);
        agenda_evento(EV_DESISTE,t,h,NULL,mundo);
    }
}

// H entra na fila de espera de B e o porteiro é avisado.
void espera (int t, heroi_t *h, base_t *b, mundo_t *mundo)
{
    printf("%6d: ESPERA HEROI %2d BASE %d (%2d)\n", t, h->id, b->id, b->fila_espera->num);

    fila_insere(b->fila_espera,h);

    // Atualiza a maior fila que a base ja teve
    if (b->fila_max < b->fila_espera->num)
        b->fila_max = b->fila_espera->num;

    agenda_evento(EV_AVISA,t,NULL,b,mundo);
}

// H desiste de B, sorteia uma base D e viaja para lá.
void desiste (int t, heroi_t *h, mundo_t *mundo)
{
    base_t *d = base_aleat(mundo);

    printf("%6d: DESIST HEROI %2d BASE %d\n", t, h->id, h->base_id);
    agenda_evento(EV_VIAJA,t,h,d,mundo);
}

// O porteiro de B admite heróis da fila enquanto houver vagas.
void avisa (int t, base_t *b, mundo_t *mundo)
{
    printf("%6d: AVISA PORTEIRO BASE %d (%2d/%2d) FILA [ ", t, b->id, b->presentes->num, b->lotacao); // Abre colchetes dos membros da fila

    fila_nodo_t *aux = b->fila_espera->prim;
    while (aux != NULL)
    {
        heroi_t *h_espera = (heroi_t *) aux->item; // Typecast na fila de herois.
        printf("%2d ", h_espera->id);
        aux = aux->prox; // Avança a fila
    }
    printf("]\n");

    int vagas = vagas_base(b);
    int h_fila = b->fila_espera->num;
    heroi_t *h_removido;

    // Admite herois na base
    while (vagas > 0 && h_fila > 0)
    {
        h_removido = fila_retira(b->fila_espera);

        printf("%6d: AVISA PORTEIRO BASE %d ADMITE %2d\n", t, b->id, h_removido->id);

        cjto_insere(b->presentes,h_removido->id);
        vagas--;
        h_fila--;

        agenda_evento(EV_ENTRA,t,h_removido,b,mundo);
    }
}

// H entra em B e agenda a própria saída.
void entra (int t, heroi_t *h, base_t *b, mundo_t *mundo)
{
    int tpb = 15 + h->paciencia * aleatorio(1,20);

    printf("%6d: ENTRA HEROI %2d BASE %d (%2d/%2d) SAI %d\n",
        t, h->id, b->id, b->presentes->num, b->lotacao, t+tpb);

    agenda_evento(EV_SAI,t+tpb,h,b,mundo);
}

// H sai de B, viaja para uma base sorteada e o porteiro é avisado.
void sai (int t, heroi_t *h, base_t *b, mundo_t *mundo)
{
    cjto_retira(b->presentes,h->id);
    base_t *d = base_aleat(mundo);

    printf("%6d: SAI HEROI %2d BASE %d (%2d/%2d)\n",
        t, h->id, b->id, b->presentes->num, b->lotacao);

    agenda_evento(EV_VIAJA,t,h,d,mundo);
    agenda_evento(EV_AVISA,t,NULL,b,mundo);
}

// H viaja até a base D; a chegada é agendada conforme distância e velocidade.
void viaja (int t, heroi_t *h, base_t *d, mundo_t *mundo)
{
    int dist = distancia(mundo->bases[h->base_id].coordenada,d->coordenada);
    int durac = dist/h->velocidade;

    printf("%6d: VIAJA HEROI %2d BASE %d BASE %d DIST %d VEL %d CHEGA %d\n",
        t, h->id, h->base_id, d->id, dist, h->velocidade, t+durac);

    agenda_evento(EV_CHEGA,t+durac,h,d,mundo);
}

// H morre: sai da base e seus eventos futuros são removidos da LEF.
void morre (int t, heroi_t *h, base_t *b, mundo_t *mundo)
{
    cjto_retira(b->presentes,h->id);
    h->estado = 0;
    h->vivo = 0;

    printf("%6d: MORRE HEROI %2d MISSAO %d\n", t, h->id, h->missao);
    remove_eventos_heroi(h,-1,mundo);
    agenda_evento(EV_AVISA,t,NULL,b,mundo);
}

// A missão escolhe a base ativa mais próxima com equipe apta; se não houver,
// é adiada em 24 horas. Os heróis da equipe ganham experiência ou morrem.
void missao (int t, missao_t *mi, mundo_t *mundo)
{
    int BPM = base_mais_proxima(mi,mundo);
    mi->tentativas++;

    printf("%6d: MISSAO %d TENT %d HAB REQ: [ ", t, mi->id, mi->tentativas);
    cjto_imprime(mi->habilidades);
    printf(" ]\n");

    // Missao falhou, nenhuma base encontrada
    if (BPM == -1) 
    {
        printf("%6d: MISSAO %d IMPOSSIVEL\n", t, mi->id);
        mi->cumprida = 0;
        agenda_evento(EV_MISSAO,t+DIA,mi,NULL,mundo);
        return;
    }
    // Missao Concluida.
    base_t *base = &mundo->bases[BPM]; // Base da missao
    struct cjto_t *hab = habilidades_base(base, mi->habilidades->cap, mundo);

    printf("%6d: MISSAO %d CUMPRIDA BASE %d HABS: [ ", t, mi->id, base->id);
    if (hab)
    {
        cjto_imprime(hab);
        cjto_destroi(hab);
    }
    printf(" ]\n");

    mi->cumprida = 1;
    base->numero_missoes++;

    // Calcula o risco e mata os herois.
    risco_missao(t,base,mi,mundo);
}

// A base B é esvaziada e fica inativa; seus heróis ficam inativos.
// Ignorada se B já está inativa.
void invade (int t, invasao_t *i, base_t *b, mundo_t *mundo)
{
    if (!b->estado)
        return;
    i->invadiu = 1;

    printf("%6d: INVADE BASE %d INVADE %d\n", t, b->id, i->id);
    printf("%6d: INVADE %d BASE %d HEROIS INATIVOS [", t, i->id, b->id);

    int primeiro = 1;
    for (int j = 0; j < mundo->n_herois; j++)
    {
        heroi_t *he = &mundo->herois[j];

        // Invativa os herois, agenda a sua recuperacao e reagenda sua saída
        if (heroi_presente_base(b,j) == 1)
        {
            if (!primeiro)
                printf(", ");
            printf("%d", he->id);
            primeiro = 0;

            he->estado = 0;
            agenda_evento(EV_RECUPERA_HEROI,t+i->tpenalidade_heroi,he,NULL,mundo);
            remove_eventos_heroi(he,EV_SAI,mundo);
            agenda_evento(EV_SAI,t,he,b,mundo);
        }
    }
    printf("]\n");

    b->estado = 0;
    printf("%6d: INVADE %d BASE %d INATIVA\n", t, i->id, b->id);
    agenda_evento(EV_RECONSTROI_BASE,t+i->tpenalidade_base,NULL,b,mundo);
}

// H volta a ficar ativo (se estiver vivo).
void recupera_heroi (heroi_t *h)
{
    if (h->vivo == 0)
        return;
    h->estado = 1;
}

// B volta a ficar ativa.
void reconstroi_base (base_t *b)
{
    b->estado = 1;
}

// Encerra a simulação e imprime as estatísticas.
void fim (int t, mundo_t *mundo)
{
    int cumpridas = 0, realizadas = 0;
    int tmin = 0, tmax = 0;
    long soma = 0;

    printf("%6d: FIM\n", t);
    
    // Imprime os mortos e retorna o número deles
    int mortos = imprime_herois(mundo);
    
    imprime_bases(mundo);

    // Atualiza as estatiscas da missao
    estatisticas_missao(&cumpridas,&soma,&tmin,&tmax,&realizadas,mundo);

    // Imprime as estatisticas
    printf("EVENTOS TRATADOS: %d\n", mundo->eventos_tratados);
    printf("MISSOES CUMPRIDAS: %d/%d (%.1f%%)\n",
        cumpridas, mundo->n_missoes, 100.0 * cumpridas / mundo->n_missoes);
    printf("INVASÕES REALIZADAS: %d/%d (%.1f%%)\n",
        realizadas, mundo->n_invasoes, 100.0 * realizadas / mundo->n_invasoes);
    printf("TENTATIVAS/MISSAO: MIN %d, MAX %d, MEDIA %.1f\n",
        tmin, tmax, (double) soma / mundo->n_missoes);
    printf("TAXA MORTALIDADE: %.1f%%\n", 100.0 * mortos / mundo->n_herois);
}

// Funcoes auxiliares

// Sorteia uma base do mundo e devolve um ponteiro para ela.
base_t *base_aleat (mundo_t *mundo)
{
    int id_base = aleatorio(0,mundo->n_bases - 1);

    return &mundo->bases[id_base];
}

// Cria um evento do tipo dado (NULL nas entidades não usadas) e o insere
// na LEF no instante dado. Retorna 0 se deu certo ou -1 se erro.
int agenda_evento (int tipo, int tempo, void *quem, base_t *b, mundo_t *mundo)
{
    evento_t *ev = malloc(sizeof(evento_t));

    if (!ev)
        return -1;

    ev->quem = quem;
    ev->base = b;

    if (fprio_insere(mundo->lef, ev, tipo, tempo) == -1)
    {
        free(ev);
        return -1;
    }

    return 0;
}

// Remove da LEF os eventos do herói h. Se tipo < 0, remove todos;
// senão, remove apenas os eventos desse tipo (ex.: EV_SAI).
void remove_eventos_heroi (heroi_t *h, int tipo, mundo_t *mundo)
{
    struct fpnodo_t *aux = mundo->lef->prim;
    evento_t *ev;

    while (aux)
    {
        ev = (evento_t *) aux->item;
        int tipo_ev = aux->tipo;
        aux = aux->prox;            // avança antes de remover

        // Escolhe se remove todos ou apenas o tipo indicado
        if (ev->quem == h && (tipo < 0 || tipo_ev == tipo))
        {
            fprio_remove(mundo->lef, ev);
            free(ev);
        }
    }
}

// Devolve o id da base ativa mais próxima com equipe apta, ou -1 se não houver.
int base_mais_proxima (missao_t *mi, mundo_t *mundo)
{
    int ids[mundo->n_bases];        // ids das bases candidatas
    double dist[mundo->n_bases];    // dist[k] é a distância da base ids[k]
    int n = 0;

    // preenche só com bases ativas e não vazias
    for (int i = 0; i < mundo->n_bases; i++)
    {
        base_t *b = &mundo->bases[i];
        if (!b->estado || b->presentes->num == 0)
            continue;

        ids[n] = i;
        dist[n] = distancia(b->coordenada, mi->local);
        n++;
    }

    // Ordena as bases em relacao a distancia movendo os ids junto do indice da dist
    insertion_sort_dupla(ids, dist, n);

    // A primeira apta na ordem é a mais próxima
    for (int k = 0; k < n; k++)
        if (base_apta(&mundo->bases[ids[k]], mi, mundo))
            return ids[k];

    return -1;
}

// Ordena duplas de vetores em relacao a v2.
void insertion_sort_dupla(int *v1,double *v2,int n)
{
    for (int i = 1; i < n; i++)
    {
        int v1_aux = v1[i];
        double v2_aux = v2[i];
        int j = i - 1;

        while (j >= 0 && v2[j] > v2_aux)
        {
            v1[j + 1] = v1[j];
            v2[j + 1] = v2[j];
            j--;
        }
        v1[j + 1] = v1_aux;
        v2[j + 1] = v2_aux;
    }
}

// Devolve um conjunto novo com a união das habilidades dos heróis ativos
// presentes em b (quem chama deve destruí-lo).
struct cjto_t *habilidades_base (base_t *b, int cap, mundo_t *mundo)
{
    struct cjto_t *hab = cjto_cria(cap);
    if (!hab)
        return NULL;

    int faltam = b->presentes->num;   // Quantos presentes não vistos

    // Percorre a base ate achar todos os herois e insere as habilidades deles no conjunto hab
    for (int j = 0; j < mundo->n_herois && faltam > 0; j++)
        if (heroi_presente_base(b,j))
        {
            faltam--;

            heroi_t *he = &mundo->herois[j];
            if (!he->estado)
                continue;

            for (int k = 0; k < he->habilidades->cap; k++)
                if (cjto_pertence(he->habilidades, k) == 1)
                    cjto_insere(hab, k);
        }

    return hab;
}

// Informa se os heróis ativos presentes em b, juntos, têm todas as habilidades
// exigidas pela missão mi. Retorna 1 se sim, 0 se não.
int base_apta (base_t *b, missao_t *mi, mundo_t *mundo)
{
    struct cjto_t *hab = habilidades_base(b, mi->habilidades->cap, mundo);
    if (!hab)
        return 0;

    int apta = (cjto_contem(hab, mi->habilidades) == 1);
    cjto_destroi(hab);

    return apta;
}

// Informa se um heroi esta presente na base  
int heroi_presente_base (base_t *b,int id)
{
    if (cjto_pertence(b->presentes,id) == 1)
        return 1;
    return 0;
}

// Informa o numero de vagas de uma base
int vagas_base (base_t *b)
{
    return b->lotacao - b->presentes->num;
}

// Calcula o risco e determina se os herois da base morrem.
// Atualiza a missao atual do heroi.
void risco_missao (int t, base_t *b, missao_t *mi, mundo_t *mundo)
{
    for (int j = 0; j < mundo->n_herois; j++)
    {
        heroi_t *he = &mundo->herois[j];

        // Decide se o heroi da base morre ou não
        if (heroi_presente_base(b,j) && he->estado)
        {
            // Com inteiros, pois com double a mortalidade sobe para 80% aproximadamente.
            int risco = mi->perigo / (he->paciencia + he->experiencia + 1);

            he->missao = mi->id;

            if (risco > aleatorio(0,30))
                agenda_evento(EV_MORRE,t,he,b,mundo);
            else
                he->experiencia++;
        }
    }
}

// Imprime todas as estatiscas dos herois do mundo e retorna o numero de mortos.
int imprime_herois (mundo_t *mundo)
{
    int mortos = 0;
    for (int i = 0; i < mundo->n_herois; i++)
    {
        heroi_t *he = &mundo->herois[i];

        if (!he->vivo)
            mortos++;

        printf("HEROI %2d %s PAC %3d VEL %4d EXP %4d HABS [ ",
            he->id, he->vivo ? "VIVO" : "MORTO", he->paciencia, he->velocidade, he->experiencia);
        cjto_imprime(he->habilidades);
        printf(" ]\n");
    }    
    return mortos;
}

// Devolve as estatisticas das missoes nos ponteiros cumpridas, soma, tmin tmax e realizadas
void estatisticas_missao(int *cumpridas,long *soma, int *tmin,int *tmax,int *realizadas,mundo_t *mundo)
{
    for (int i = 0; i < mundo->n_missoes; i++)
    {
        missao_t *mi = &mundo->missoes[i];

        *cumpridas += mi->cumprida;
        *soma += mi->tentativas;

        if (i == 0 || mi->tentativas < *tmin)
            *tmin = mi->tentativas;
        if (i == 0 || mi->tentativas > *tmax)
            *tmax = mi->tentativas;
    }
    for (int i = 0; i < mundo->n_invasoes; i++)
        *realizadas += mundo->invasoes[i].invadiu;
}
// Imprime as bases do mundo
void imprime_bases (mundo_t *mundo)
{
    for (int i = 0; i < mundo->n_bases; i++)
    {
        base_t *ba = &mundo->bases[i];

        printf("BASE %2d LOT %2d FILA MAX %2d MISSOES %d\n",
            ba->id, ba->lotacao, ba->fila_max, ba->numero_missoes);
    }
}