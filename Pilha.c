#include "pilha.h"
#include "log.h"

Pilha* criar_pilha() {
    Pilha* pilha = (Pilha*) malloc(sizeof(Pilha));
    if (pilha == NULL) {
        registrar_log("ERRO CRITICO: Falha ao alocar memoria para a pilha.");
        return NULL;
    }

    pilha->topo = NULL;

    registrar_log("Pilha criada com sucesso.");
    return pilha;
}

int pilha_vazia(Pilha* pilha) {
    return (pilha->topo == NULL);
}

void empilhar(Pilha* pilha, Chamado* chamado) {
    No* novo_no = (No*) malloc(sizeof(No));
    if (novo_no == NULL) {
        registrar_log("ERRO CRITICO: Falha ao alocar memoria para novo no da pilha.");
        return;
    }
    novo_no->chamado = chamado;
    novo_no->proximo = pilha->topo;
    pilha->topo = novo_no;

    char msg[100];
    sprintf(msg, "Chamado ID %d empilhado (finalizado).", chamado->id);
    registrar_log(msg);
}

void liberar_pilha(Pilha* pilha) {
    No* atual = pilha->topo;
    while (atual != NULL) {
        No* proximo_no = atual->proximo;
        free(atual);
        atual = proximo_no;
    }

    free(pilha);
    registrar_log("Memoria da pilha liberada com sucesso.");
}
