# get_uptime() no MINIX 3

**Dupla:** Rafael Manna e Micael  
**Função:** `get_uptime()`

## Ambiente e compilação

O objetivo foi implementar uma chamada de sistema que informa há quantos segundos o MINIX está rodando. A instalação do MINIX 3.3.0 foi feita no QEMU. A primeira tentativa parou antes do instalador. O boot avançou após ajustar a VM para usar o controlador de interrupções legado.

Os arquivos-fonte transferidos do Windows tinham finais de linha CRLF, incompatíveis com o `make` do MINIX. A exportação foi refeita em LF. O Clang e o Binutils foram instalados pela mídia do sistema. Em seguida, a compilação do kernel original terminou com código de saída 0.

## Implementação e teste

A chamada `get_uptime()` foi registrada no Process Manager (PM). O programa em C chama a função pela biblioteca C. O PM consulta a contagem de ticks do kernel e divide esse valor pela frequência do relógio para obter os segundos desde a inicialização.

Após recompilar o PM e preparar a biblioteca de teste, o programa foi executado com o PM original ainda carregado. A resposta foi “Function not implemented”. Com a imagem modificada em execução, o teste retornou 56 e 61 segundos, com `sleep 5` entre as leituras.

## Validação e aprendizado

O teste funcionou com a conta `nobody`, sem privilégios de administrador. Após reiniciar a VM, a leitura foi de 38 segundos, contados a partir da nova inicialização.

O trabalho permitiu acompanhar o caminho da chamada entre o programa, a biblioteca C, o PM e o kernel. O teste antes e depois do reboot também mostrou que a chamada só fica disponível quando o sistema inicia com o PM modificado.

A validação usou uma versão estática da biblioteca C. A compilação completa do sistema com `make build` ficou pendente.
