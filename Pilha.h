#ifndef PILHA_H
#define PILHA_H

#include "utils.h"

typedef struct Pilha {
    No* topo;
} Pilha;
Pilha* criar_pilha();

void empilhar(Pilha* pilha, Chamado* chamado);

int pilha_vazia(Pilha* pilha);


void liberar_pilha(Pilha* pilha);

#endif
