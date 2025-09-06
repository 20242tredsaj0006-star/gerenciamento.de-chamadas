#include <stdio.h>
#include <time.h>
#include "log.h"

void registrar_log(const char* mensagem) {
    FILE* arquivo_log;

    arquivo_log = fopen("log.txt", "a");
    if (arquivo_log == NULL) {
        perror("ERRO: Nao foi possivel abrir o arquivo de log.");
        return;
    }

    time_t tempo_atual = time(NULL);
    struct tm* tm_info = localtime(&tempo_atual);
    char buffer_tempo[26];
    strftime(buffer_tempo, 26, "[%d-%m-%Y %H:%M:%S]", tm_info);
    fprintf(arquivo_log, "%s %s\n", buffer_tempo, mensagem);

    fclose(arquivo_log);
}
