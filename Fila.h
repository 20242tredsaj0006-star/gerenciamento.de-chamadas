#ifndef FILA_H
#define FILA_H
#include "utils.h"

typedef struct Fila {
    No* inicio;
    No* fim;
} Fila;

Fila* criar_fila();
void enfileirar(Fila* fila, Chamado* chamado);
int fila_vazia(Fila* fila);
void listar_chamados_fila(Fila* fila, Status filtro);
Chamado* buscar_chamado_na_fila(Fila* fila, int id);
No* buscar_recursivo(No* no_atual, int id);
Chamado* remover_maior_prioridade(Fila* fila);
void liberar_fila(Fila* fila);

#endif
