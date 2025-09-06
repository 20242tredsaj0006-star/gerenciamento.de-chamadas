#include "utils.h"
#include "log.h"
#include "fila.h"
#include "pilha.h"


void cadastrar_novo_chamado(Fila* fila, int* proximo_id);
void realizar_busca_chamado(Fila* fila_atendimento, Pilha* pilha_finalizados);
void executar_atendimento_chamado(Fila* fila_atendimento, Pilha* pilha_finalizados);
void exibir_estatisticas(Fila* fila_atendimento, Pilha* pilha_finalizados);


void exibir_menu() {
    printf("\n--- Sistema de Gerenciamento de Chamados ---\n");
    printf("1. Cadastrar Chamado\n");
    printf("2. Listar Chamados\n");
    printf("3. Executar Atendimento\n");
    printf("4. Buscar Chamado\n");
    printf("5. Exibir Estatisticas\n");
    printf("0. Sair\n");
    printf("-------------------------------------------\n");
    printf("Escolha uma opcao: ");
}


int main() {
    Fila* fila_atendimento = criar_fila();
    Pilha* pilha_finalizados = criar_pilha();

    if (fila_atendimento == NULL || pilha_finalizados == NULL) {
        printf("Erro critico de alocacao de memoria ao iniciar. Verifique o log.txt\n");
        return 1;
    }

    int opcao;
    int proximo_id = 1;

    do {
        limpar_tela();
        exibir_menu();
        scanf(" %d", &opcao);

        switch (opcao) {
            case 1:
                cadastrar_novo_chamado(fila_atendimento, &proximo_id);
                break;
            case 2:
                printf("\nOpcao 2 selecionada: Listar Chamados\n");
                listar_chamados_fila(fila_atendimento, -1);
                break;
            case 3:
                executar_atendimento_chamado(fila_atendimento, pilha_finalizados);
                break;
            case 4:
                realizar_busca_chamado(fila_atendimento, pilha_finalizados);
                break;
            case 5:
                exibir_estatisticas(fila_atendimento, pilha_finalizados);
                break;
            case 0:
                printf("\nSaindo do sistema...\n");
                break;
            default:
                printf("\nOpcao invalida! Tente novamente.\n");
                break;
        }

        if (opcao != 0) {
            printf("\nPressione Enter para continuar...");
            while(getchar() != '\n');
            getchar();
        }

    } while (opcao != 0);

    printf("Liberando toda a memoria alocada...\n");
    liberar_fila(fila_atendimento);
    liberar_pilha(pilha_finalizados);
    registrar_log("Sistema finalizado. Memoria liberada.");
    printf("Sistema finalizado com sucesso.\n");

    return 0;
}

void executar_atendimento_chamado(Fila* fila_atendimento, Pilha* pilha_finalizados) {
    printf("\nBuscando chamado de maior prioridade para atendimento...\n");

    Chamado* chamado_atendido = remover_maior_prioridade(fila_atendimento);

    if (chamado_atendido != NULL) {
        printf("Atendendo chamado ID %d: \"%s\"\n", chamado_atendido->id, chamado_atendido->titulo);

        chamado_atendido->status = FECHADO;
        printf("Status alterado para: FECHADO\n");

        empilhar(pilha_finalizados, chamado_atendido);
        printf("Chamado movido para a pilha de finalizados.\n");
    } else {
        printf("Nenhum chamado na fila para atender.\n");
    }
}

void realizar_busca_chamado(Fila* fila_atendimento, Pilha* pilha_finalizados) {
    int id_busca;
    printf("\nDigite o ID do chamado a ser buscado: ");
    scanf("%d", &id_busca);

    Chamado* chamado_encontrado = buscar_chamado_na_fila(fila_atendimento, id_busca);

    if (chamado_encontrado != NULL) {
        printf("\n--- Chamado Encontrado ---\n");
        printf("ID: %d\n", chamado_encontrado->id);
        printf("Titulo: %s\n", chamado_encontrado->titulo);
        printf("Prioridade: %d\n", chamado_encontrado->prioridade);
        printf("Status: %d (0=Aberto, 1=Em Andamento, 2=Fechado)\n", chamado_encontrado->status);
        printf("---------------------------\n");
    } else {
        printf("\nChamado com ID %d nao encontrado na fila de atendimento.\n", id_busca);
    }
}

void cadastrar_novo_chamado(Fila* fila, int* proximo_id) {
    Chamado* novo_chamado = (Chamado*) malloc(sizeof(Chamado));
    if (novo_chamado == NULL) {
        registrar_log("ERRO: Falha ao alocar memoria para novo chamado.");
        printf("Erro de memoria! Nao foi possivel criar o chamado.\n");
        return;
    }

    char buffer_titulo[200];

    printf("\n--- Cadastro de Novo Chamado ---\n");

    novo_chamado->id = (*proximo_id);
    (*proximo_id)++;

    printf("ID do Chamado: %d\n", novo_chamado->id);

    printf("Digite o titulo: ");
    while(getchar() != '\n');
    fgets(buffer_titulo, 200, stdin);
    buffer_titulo[strcspn(buffer_titulo, "\n")] = 0;

    novo_chamado->titulo = (char*) malloc(strlen(buffer_titulo) + 1);
    if (novo_chamado->titulo == NULL) {
        registrar_log("ERRO: Falha ao alocar memoria para o titulo do chamado.");
        printf("Erro de memoria! Nao foi possivel criar o chamado.\n");
        free(novo_chamado);
        return;
    }
    strcpy(novo_chamado->titulo, buffer_titulo);

    printf("Digite a prioridade (1-5): ");
    scanf("%d", &novo_chamado->prioridade);

    novo_chamado->status = ABERTO;
    printf("Status definido como: ABERTO\n");

    enfileirar(fila, novo_chamado);

    printf("\nChamado cadastrado com sucesso!\n");
}

void exibir_estatisticas(Fila* fila_atendimento, Pilha* pilha_finalizados) {
    printf("\n--- Estatisticas do Sistema ---\n");

    int abertos = 0;
    int em_andamento = 0;
    int fechados = 0;

    No* no_atual_fila = fila_atendimento->inicio;
    while (no_atual_fila != NULL) {
        if (no_atual_fila->chamado->status == ABERTO) {
            abertos++;
        } else if (no_atual_fila->chamado->status == EM_ANDAMENTO) {
            em_andamento++;
        }
        no_atual_fila = no_atual_fila->proximo;
    }

    No* no_atual_pilha = pilha_finalizados->topo;
    while (no_atual_pilha != NULL) {
        fechados++;
        no_atual_pilha = no_atual_pilha->proximo;
    }

    printf("Total de chamados ABERTOS: %d\n", abertos);
    printf("Total de chamados EM ANDAMENTO: %d\n", em_andamento);
    printf("Total de chamados FECHADOS: %d\n", fechados);

    if (fila_atendimento->inicio != NULL) {
        Chamado* mais_antigo = fila_atendimento->inicio->chamado;
        printf("Chamado mais antigo em aberto: ID %d - \"%s\"\n", mais_antigo->id, mais_antigo->titulo);
    } else {
        printf("Nao ha chamados em aberto.\n");
    }

    int total_chamados = abertos + em_andamento + fechados;
    if (total_chamados > 0) {
        float percentual_concluidos = ((float)fechados / total_chamados) * 100.0;
        printf("Percentual de chamados concluidos: %.2f%%\n", percentual_concluidos);
    } else {
        printf("Nenhum chamado no sistema para calcular o percentual.\n");
    }

    printf("--------------------------------\n");
}
