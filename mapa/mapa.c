#include <math.h>
#include <stdlib.h>
#include "mapa.h"
#include "mundo.h"

// Distância cartesiana entre dois pontos.
double distancia (ponto_t a, ponto_t b)
{
    double dx = a.X - b.X;
    double dy = a.Y - b.Y;

    return sqrt(dx*dx + dy*dy);
}

// Retorna um par de cordenadas aleatorios.
ponto_t par_aleatorio(mundo_t *mundo)
{
    ponto_t par;
    par.X = rand() % mundo->tamanho_mundo.X;
    par.Y = rand() % mundo->tamanho_mundo.Y;

    return par;
}

// Devolve um inteiro aleatório em [min...max], incluindo os dois extremos.
int aleatorio (int min, int max)
{
    return min + rand() % (max - min + 1);
}