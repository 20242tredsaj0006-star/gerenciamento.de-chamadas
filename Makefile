CC = gcc
CFLAGS = -Wall -g

EXEC = gerenciador_chamados

SRCS = src/main.c src/utils.c src/log.c src/fila.c src/pilha.c

OBJS = $(SRCS:.c=.o)

all: $(EXEC)
$(EXEC): $(OBJS)
	$(CC) $(CFLAGS) -o $(EXEC) $(OBJS)

src/%.o: src/%.c
	$(CC) $(CFLAGS) -c $< -o $@
clean:
	rm -f $(EXEC) $(OBJS)
