#ifndef UTILS_H
#define UTILS_H
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef enum {
    ABERTO,
    EM_ANDAMENTO,
    FECHADO
} Status;

typedef struct Chamado {
    int id;
    char* titulo;
    int prioridade;
    Status status;
} Chamado;

typedef struct No {
    Chamado* chamado;
    struct No* proximo;
} No;

void limpar_tela();

#endif
