// programa principal do simulador
// Autor: Daniel Stor

#include "mundo.h"
#include <stdlib.h>
#include <time.h>

// programa principal
int main ()
{
  // Semente randomica
  srand(time(NULL));
  
  executa_simulacao();
  
  return (0);
}

