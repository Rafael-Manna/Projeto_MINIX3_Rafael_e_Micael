# MINIX 3 · `get_uptime()`

**Dupla:** Micael e Rafael Manna  
**Base:** MINIX 3.3.0 x86, tag `v3.3.0` do código oficial

A chamada `time_t get_uptime(void)` devolve os segundos completos desde a inicialização do MINIX. Ela está registrada no Process Manager (PM) e disponível pela libc em `<unistd.h>`. Em caso de falha, o retorno é `(time_t)-1` e `errno` indica a causa.

- [Patch do sistema](patches/minix-3.3.0-get-uptime.patch) para o PM e a libc.
- [Programa em C](testes/teste_uptime.c) para chamar a função e imprimir o valor.
- [Relatório técnico](RELATORIO.md) com o fluxo e os critérios de validação.

## 1. Instalar o MINIX e compilar a versão original

Baixe a imagem oficial do MINIX 3.3.0 x86, descompacte a ISO e monte-a no leitor virtual. No VirtualBox, crie uma VM de tipo **Other/Unknown**, com firmware BIOS, 2 GB de RAM e 12 GB de disco virtual. Ligue o disco e o leitor virtual à controladora IDE. Inicie pela ISO, entre como `root`, execute `setup` e siga os passos do instalador. Ao concluir, retire a ISO e inicie pelo disco virtual. [Imagem oficial](https://wiki.minix3.org/doku.php?id=www:download:start) · [MINIX no VirtualBox](https://wiki.minix3.org/doku.php?id=usersguide:runningonvirtualbox).

Use o código da versão `v3.3.0` em `/usr/src`. Se a instalação trouxe a árvore em `/usr/src`, use-a e confirme a compatibilidade com a checagem do patch na etapa 2. Caso precise obter os fontes, baixe o arquivo da tag no computador hospedeiro, transfira-o por SCP ou ISO de dados e extraia o conteúdo da tag para uma árvore vazia em `/usr/src`. Transfira também a pasta do projeto para a VM. Os exemplos abaixo supõem que ela ficou em `/root/minix-uptime`. [Código oficial da tag v3.3.0](https://github.com/Stichting-MINIX-Research-Foundation/minix/tree/v3.3.0).

Confira se o compilador está disponível com `clang --version`. Se faltar o compilador, mantenha a mídia oficial conectada e execute `pkgin_cd -y install clang binutils` dentro do MINIX. Preserve finais de linha LF ao transferir os arquivos-fonte do Windows para o MINIX.

Como `root`, compile a árvore original antes de aplicar o patch.

```sh
cd /usr/src
uname -a
make build > /root/minix-original.log 2>&1
resultado=$?
tail -n 20 /root/minix-original.log
echo "make build (original): $resultado"
```

Confirme a saída `0` e capture o terminal real da VM. Salve a imagem em `evidencias/build-original.png` no repositório do trabalho. Reinicie para confirmar que o sistema original recompilado inicia. [Guia oficial de recompilação](https://wiki.minix3.org/doku.php?id=developersguide:trackingcurrent).

A [captura da validação na VM](evidencias/build-original.png) mostra a compilação nativa do kernel original com `make -C /usr/src/minix/kernel`, concluída com saída `0`, e a instalação da imagem de boot com o kernel recompilado.

## 2. Aplicar o patch e recompilar

```sh
cd /usr/src
patch -C -p1 < /root/minix-uptime/patches/minix-3.3.0-get-uptime.patch
```

Prossiga quando todos os arquivos passarem pela checagem.

```sh
patch -p1 < /root/minix-uptime/patches/minix-3.3.0-get-uptime.patch
make build > /root/minix-customizado.log 2>&1
resultado=$?
tail -n 20 /root/minix-customizado.log
echo "make build (customizado): $resultado"
```

Depois da saída `0`, reinicie e use a imagem recém-instalada no menu de boot.

## 3. Compilar e executar o programa de usuário

```sh
cd /root/minix-uptime
clang -Wall -Wextra -o teste_uptime testes/teste_uptime.c
./teste_uptime
sleep 5
./teste_uptime
```

A linha tem o formato `Tempo de atividade: N segundos`. Compare as duas leituras com `sleep 5` entre elas. A segunda deve avançar cerca de cinco segundos, ou mais se houver atraso na execução. Reinicie novamente e execute o teste assim que possível. Nessa rodada, deixe o sistema rodar pelo menos um minuto antes de reiniciar para tornar visível que a contagem voltou a começar no boot. Capture as saídas e anote os valores observados no [relatório](RELATORIO.md).

Para conferir o acesso sem privilégios, copie o binário para `/tmp` e execute-o com uma conta comum. Se a compilação acusar que a função está ausente, confira a instalação do cabeçalho e da libc. Se o programa falhar com `ENOSYS`, confira se o PM carregado no boot inclui o patch.

Na validação em QEMU, o [registro da compilação do PM](evidencias/build-customizado.png) mostra a montagem da libc estática de teste e a resposta `ENOSYS` antes da troca da imagem. Depois do boot com o PM modificado, o [programa executado na VM](evidencias/teste-uptime.png) mostrou **56** e **61 segundos**, com `sleep 5` entre as leituras. Também registramos a [execução sem privilégios](evidencias/teste-sem-root.png) e a [leitura após reiniciar](evidencias/teste-apos-reinicio.png).

## 4. Registrar as contribuições da dupla

Use esta pasta como raiz de um repositório GitHub. Cada integrante deve registrar alterações que efetivamente realizou e explicar como as verificou. A dupla pode dividir as tarefas de código entre PM/libc e programa de teste. Incluam no repositório o patch, o código C, a documentação e as capturas da VM. Completem o relatório com as observações da execução e as soluções para eventuais falhas que de fato ocorreram.
