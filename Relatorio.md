Relatório

Nesse sistema de gerenciamento de chamados em código C,
O log foi utilizado/criado nos arquivos log.h e log.c,
a função resgistrar_log() foi chamada no código para "salvar"
as operações feitas na execução desse programa com data e hora inclusos.

No tratamento de erros ele faz uma verificação mais rígida do
retorno malloc, e verificação de ponteiros.
Se falhar, uma mensagem de erro crítico aparece no log.
O assert foi adicionado em fila.c para que o programa pare
caso haja um erro ou bug, como uma função sendo chamada como
se fosse uma fila nula, o programa é interrompido e mostra esse erro.
