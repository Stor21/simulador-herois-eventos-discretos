#ifndef MAPA
#define MAPA


// Struct que define pontos de coordenadas (X, Y), ambas >= 0
struct ponto
{
    int X;
    int Y;
};
typedef struct ponto ponto_t;

typedef struct mundo mundo_t;

// Distância cartesiana entre dois pontos
double distancia (ponto_t a, ponto_t b);

// Retorna um par de cordenadas aleatorias.
ponto_t par_aleatorio(mundo_t *mundo);

// Devolve um inteiro aleatório em [min...max], incluindo os dois extremos.
int aleatorio (int min, int max);
#endif