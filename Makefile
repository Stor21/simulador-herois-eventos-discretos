CC      = gcc
MODULOS = conjunto entidades evento fila fprio mapa mundo
CFLAGS  = -Wall -Wextra -Werror -g -std=c99 $(addprefix -I,$(MODULOS))
LDLIBS  = -lm
MAIN    = simulador

HDR = $(wildcard */*.h)
SRC = $(MAIN).c $(wildcard */*.c)
OBJ = $(addprefix build/,$(SRC:.c=.o))

$(MAIN): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^ $(LDLIBS)

build/%.o: %.c $(HDR)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c -o $@ $<

run: $(MAIN)
	./$(MAIN)

valgrind: $(MAIN)
	valgrind --leak-check=full --track-origins=yes ./$(MAIN)

clean:
	rm -rf build $(MAIN)

.PHONY: run valgrind clean
