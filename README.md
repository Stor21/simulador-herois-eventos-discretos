# Simulador de heróis a eventos discretos

Simulação a eventos discretos em C99. Durante um ano simulado, 50 heróis circulam entre 10 bases, formam equipes para cumprir missões e sofrem invasões.

O relógio não avança minuto a minuto: ele salta direto para o próximo evento agendado em uma fila de prioridades, a lista de eventos futuros (LEF). Uma execução trata centenas de milhares de eventos.

## Como funciona

- **Heróis** têm habilidades, paciência, velocidade e experiência. Ao chegar a uma base lotada ou com fila, esperam ou desistem, conforme a paciência e o tamanho da fila.
- **Bases** têm lotação máxima e uma fila de espera. Um porteiro admite heróis enquanto houver vagas.
- **Missões** exigem um conjunto de habilidades. Quem atende é a base ativa mais próxima cujos heróis ativos, juntos, tenham todas elas. Se não houver nenhuma, a missão é adiada em 24 horas. Os heróis da equipe ganham experiência ou morrem, conforme o perigo.
- **Invasões** esvaziam uma base e a deixam inativa por um tempo, assim como os heróis que estavam nela.

## Compilar e executar

Em Linux ou WSL, com `gcc` e `make`:

```bash
make
./simulador
```

A saída tem centenas de milhares de linhas. Para ver só as estatísticas finais:

```bash
./simulador | tail -n 5
```

Outros comandos:

| Comando | O que faz |
| --- | --- |
| `make run` | compila e executa |
| `make valgrind` | executa com verificação de memória (requer `valgrind`) |
| `make clean` | remove os arquivos gerados |

## Exemplo de saída

Cada linha de evento começa pelo instante, em minutos:

```
     9: MISSAO 1265 TENT 1 HAB REQ: [ 0 1 2 3 4 5 8 9 ]
     9: MISSAO 1265 IMPOSSIVEL
```

No fim, o programa mostra a situação de cada herói e base e as estatísticas gerais:

```
EVENTOS TRATADOS: 329793
MISSOES CUMPRIDAS: 5256/5256 (100.0%)
INVASÕES REALIZADAS: 34/52 (65.4%)
TENTATIVAS/MISSAO: MIN 1, MAX 296, MEDIA 25.9
TAXA MORTALIDADE: 38.0%
```

Os números mudam a cada execução, porque a semente aleatória vem do relógio do sistema.

## Organização

| Pasta | Conteúdo |
| --- | --- |
| `mundo/` | parâmetros, inicialização, laço principal e liberação de memória |
| `evento/` | tratamento de cada tipo de evento e estatísticas |
| `entidades/` | estruturas de herói, base, missão e invasão |
| `mapa/` | coordenadas, distância e sorteios |
| `fprio/` | fila de prioridades genérica, usada como LEF |
| `fila/` | fila genérica, usada na espera das bases |
| `conjunto/` | conjunto de inteiros, usado para habilidades e presença nas bases |

A duração da simulação e a quantidade de heróis, bases, missões e invasões são definidas em `mundo/mundo.h`.

## Decisões de projeto

- **Fila de prioridades em lista encadeada:** a inserção é O(n) e a retirada do próximo evento é O(1). Eventos no mesmo instante saem na ordem em que foram agendados.
- **Evento com dois campos:** cada evento guarda a base e um ponteiro genérico para o herói, a missão ou a invasão. Isso simplifica o agendamento, mas o compilador não verifica o tipo desse ponteiro.

## Créditos

Projeto desenvolvido a partir de um trabalho de disciplina de programação. As interfaces dos TADs são baseadas no material da disciplina.

O módulo `conjunto/conjunto.c` foi escrito com IA, que também ajudou na organização das pastas, no `Makefile`, na simplificação do agendamento de eventos e neste README.
