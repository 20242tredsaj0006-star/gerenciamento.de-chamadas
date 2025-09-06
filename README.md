#Sistema de Gerenciamento de Chamados em código C

Esse projeto de linguagem de programação cria um sistema
que faz o gerenciamento de chamados usando estruturas
de dados dinâmicas em codigo C.

##  Funções

**Cadastrar novos chamados em fila de atendimento.
**Listar todos esses chamados.
**Atender chamados de acordo com prioridade.
**Gerar estatísticas dos chamados.
**Buscar os chamados pelo seu ID.
**Fazer os registros das operações em um arquivo de log.txt


## PARA EXECUTAR E COMPILAR:

Obs: precisa ter as ferramentas `gcc` e `make` instaladas no seu sistema.

Etapas:

**ETAPA 1: Compilar o programa**
* Digite o comando abaixo para construção do executável.
    ```bash
    make
    ```

**ETAPA 2: Executar o programa**
* Após a compilar, use o comando abaixo para iniciar o sistema.
    ```bash
    ./gerenciador_chamados
    ```

**ETAPA 3: Se quiser limpar os arquivos compilados **
* Para apagar o programa executável e os arquivos temporários use (`.o`).
    ```bash
    make clean
    ```

