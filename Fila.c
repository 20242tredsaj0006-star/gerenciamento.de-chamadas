#include <assert.h>
#include "fila.h"
#include "log.h"


Fila* criar_fila() {
    Fila* fila = (Fila*) malloc(sizeof(Fila));
    if (fila == NULL) {
        registrar_log("ERRO CRITICO: Falha ao alocar memoria para a fila.");
        return NULL;
    }
    fila->inicio = NULL;
    fila->fim = NULL;
    registrar_log("Fila criada com sucesso.");
    return fila;
}

int fila_vazia(Fila* fila) {
    return (fila->inicio == NULL);
}

void enfileirar(Fila* fila, Chamado* chamado) {
    assert(fila != NULL);

    No* novo_no = (No*) malloc(sizeof(No));
    if (novo_no == NULL) {
        registrar_log("ERRO CRITICO: Falha ao alocar memoria para novo no da fila.");
        return;
    }
    novo_no->chamado = chamado;
    novo_no->proximo = NULL;

    if (fila_vazia(fila)) {
        fila->inicio = novo_no;
        fila->fim = novo_no;
    } else {
        fila->fim->proximo = novo_no;
        fila->fim = novo_no;
    }
    char msg[100];
    sprintf(msg, "Chamado ID %d enfileirado.", chamado->id);
    registrar_log(msg);
}

void listar_chamados_fila(Fila* fila, Status filtro) {
    if (fila_vazia(fila)) {
        printf("\nNenhum chamado na fila.\n");
        return;
    }

    printf("\n--- Lista de Chamados ---\n");
    No* atual = fila->inicio;
    int encontrou_algum = 0;

    while (atual != NULL) {
        if (filtro == -1 || atual->chamado->status == filtro) {
            printf("ID: %d | Titulo: %s | Prioridade: %d | Status: %d (0=Aberto, 1=Em Andamento, 2=Fechado)\n",
                   atual->chamado->id,
                   atual->chamado->titulo,
                   atual->chamado->prioridade,
                   atual->chamado->status);
            encontrou_algum = 1;
        }
        atual = atual->proximo;
    }

    if (!encontrou_algum) {
        printf("Nenhum chamado encontrado com o filtro especificado.\n");
    }
    printf("-------------------------\n");
}

void liberar_fila(Fila* fila) {
    No* atual = fila->inicio;
    while (atual != NULL) {
        No* proximo_no = atual->proximo;
        free(atual->chamado->titulo);
        free(atual->chamado);
        free(atual);
        atual = proximo_no;
    }
    free(fila);
    registrar_log("Memoria da fila liberada com sucesso.");
}


No* buscar_recursivo(No* no_atual, int id) {
    if (no_atual == NULL) {
        return NULL;
    }
    if (no_atual->chamado->id == id) {
        return no_atual;
    }
    return buscar_recursivo(no_atual->proximo, id);
}

Chamado* buscar_chamado_na_fila(Fila* fila, int id) {
    No* no_encontrado = buscar_recursivo(fila->inicio, id);
    if (no_encontrado != NULL) {
        return no_encontrado->chamado;
    }
    return NULL;
}

Chamado* remover_maior_prioridade(Fila* fila) {
    if (fila_vazia(fila)) {
        return NULL;
    }

    No* no_atual = fila->inicio;
    No* no_anterior = NULL;
    No* no_maior_prioridade = fila->inicio;
    No* anterior_maior_prioridade = NULL;

    while (no_atual != NULL) {
        if (no_atual->chamado->prioridade < no_maior_prioridade->chamado->prioridade) {
            no_maior_prioridade = no_atual;
            anterior_maior_prioridade = no_anterior;
        }
        no_anterior = no_atual;
        no_atual = no_atual->proximo;
    }

    if (anterior_maior_prioridade == NULL) {
        fila->inicio = no_maior_prioridade->proximo;
    } else {
        anterior_maior_prioridade->proximo = no_maior_prioridade->proximo;
    }

    if (no_maior_prioridade == fila->fim) {
        fila->fim = anterior_maior_prioridade;
    }

    Chamado* chamado_removido = no_maior_prioridade->chamado;
    free(no_maior_prioridade);

    return chamado_removido;
}
