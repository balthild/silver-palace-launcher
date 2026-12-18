# Launcher de Silver Palace para Mac: perguntas frequentes

[English](FAQ.en.md) · [한국어](FAQ.ko.md) · [日本語](FAQ.ja.md) · [简体中文](FAQ.zh-Hans.md) · [繁體中文](FAQ.zh-Hant.md) · [ไทย](FAQ.th.md) · [Français](FAQ.fr.md) · [Deutsch](FAQ.de.md) · [Español](FAQ.es.md) · [Русский](FAQ.ru.md) · **Português (Brasil)** · [Bahasa Indonesia](FAQ.id.md)

Problemas comuns e como resolver. Se nada aqui ajudar, envie um relatório pelo launcher ou pergunte no [Discord](https://discord.gg/y9mxJv2ctT).

## Instalação e download

### 1. O macOS bloqueia o app na primeira vez que você abre

Abra pela pasta Aplicativos. O app não é notarizado, então o macOS bloqueia a primeira abertura: vá em **Ajustes do Sistema > Privacidade e Segurança** e clique uma vez em **Abrir Mesmo Assim**.

### 2. O download trava em “Verificando o instalador oficial”, ou diz que não foi possível acessar o endereço do instalador oficial

Em algumas redes o servidor oficial não responde. Desde a 0.3.34 o launcher espera no máximo 45 segundos por tentativa e depois baixa o instalador direto da rede de download oficial (CDN), então atualize o launcher primeiro. Se ainda falhar, baixe você mesmo o instalador para PC no site oficial e escolha-o em **Ajustes > Jogo > Jogo instalado > Instalar pelo instalador…**.

### 3. Aparece “Download parado” enquanto o launcher oficial mostra “Instalando” (por exemplo, parado em 44,1 GB)

O download já terminou e o launcher oficial está verificando e descompactando os arquivos. Nessa etapa a pasta de download para de crescer, então versões antigas achavam por engano que tinha parado. Desde a 0.3.33 aparece “Descompactando arquivos do jogo”. Não aperte Retomar; espere terminar. A descompactação também precisa de espaço em disco, então deixe espaço livre suficiente.

### 4. Ao instalar em um disco externo, o instalador mostra `Storage available: -1B`

Acontecia quando os dados do launcher tinham sido movidos para um disco externo e a pasta de instalação era um caminho `Z:\Volumes\…`. Corrigido no Silver Wine sp12 (launcher 0.3.30): confira em **Ajustes > Wine** se o ambiente é sp12 ou mais novo. Mantenha a pasta de instalação padrão `C:\Program Files\SilverPalaceLauncherGlobal`: ela fica no disco que guarda os dados do launcher, então acaba no disco externo de qualquer forma.

### 5. O jogo está instalado, mas o launcher pede para baixar de novo (cerca de 123 GB)

O launcher perdeu o local do jogo. Desde a 0.3.29 ele procura de novo a cada 30 segundos enquanto está aberto. Para procurar na hora, aperte **Ajustes > Jogo > Jogo instalado > Procurar novamente**. Se ainda não encontrar, envie um relatório antes de baixar de novo. ([#11](https://github.com/SELCORE/silver-palace-launcher/issues/11))

## Abrir o jogo

### 6. Apertar Jogar não faz nada, e Mostrar launcher diz “no Qt platform plugin could be initialized”

Trocar o motor gráfico para D3DMetal apagava o d3d9.dll, que a janela do launcher oficial precisa. Corrigido na 0.3.29: depois de atualizar, o arquivo volta sozinho quando você aperta Jogar. Se ainda acontecer, aperte **Ajustes > Avançado > Solução de problemas > Reparar launcher**.

### 7. A janela do jogo nunca aparece e a memória não para de crescer

Acontece no macOS 26.2 e anteriores (no 15 também). Depois de atualizar o macOS para o 27, o jogo abriu.

### 8. A tela do jogo está preta ou parece travada

Clique na janela do jogo para trazê-la para a frente. Quando ela fica atrás de outras janelas, o jogo para de desenhar.

### 9. Abrir o User Center mostra um “fatal error” e o jogo fecha

As páginas web do jogo (User Center, janela de login) são desenhadas por um navegador embutido que não consegue usar a GPU no Wine. Desde a 0.3.32 o launcher faz o jogo desenhar essas páginas sem GPU (`r.CEFGPUAcceleration=0` no Engine.ini) antes de cada início. Atualize o launcher. ([#12](https://github.com/SELCORE/silver-palace-launcher/issues/12))

## Login

### 10. Ao fazer login aparece "Falha na autenticação"

O login do jogo abre no navegador padrão. Com o Safari como padrão ele falhava; definir outro navegador, como o Chrome, como padrão resolveu.

### 11. A janela de login do jogo fica preta

Acontece com DX11. Mude Ajustes > Jogo > DirectX para Automático ou DX12.

### 12. O login falha com o erro -21001, ou a página de login fica carregando

O jogo não conseguiu acessar seus servidores de configuração ou de login. Jogadores de Windows também veem isso, então é um problema de rede, não do launcher nem do Wine. Veja se `login.elementagames.com` abre no seu navegador e tente outra rede (roteador do celular) ou uma VPN para Singapura ou Japão. Um jogador cujo Wi-Fi falhava conseguiu entrar pelo roteador do celular.

## Imagem e gráficos

### 13. A imagem do jogo parece desbotada, clara demais e acinzentada

Isso pode acontecer quando a saída HDR do jogo está ligada. A partir da 0.3.31, o inicializador desliga o HDR toda vez que inicia o jogo. Feche o jogo e inicie de novo pelo inicializador. Se ainda parecer desbotado, mude o motor para D3DMetal em Ajustes > Gráficos.

### 14. Manchas pretas ou buracos em árvores, cabelo, pilares e outros objetos

É um problema conhecido do motor DXMT. Em **Ajustes > Gráficos**, defina Motor gráfico > Motor como **D3DMetal** (o padrão) e abra o jogo de novo. Detalhes: [#10](https://github.com/SELCORE/silver-palace-launcher/issues/10)

### 15. Em um monitor 4K o jogo renderiza em 8K

Desligue "Resolução Retina" em Ajustes > Gráficos. Desde a 0.3.21 ela desliga sozinha quando a escala da tela do macOS é 1x.

### 16. Com o MetalFX (DLSS) ligado, o jogo trava e fecha em uma cena de diálogo

Isso foi relatado como tempo limite da GPU com configurações pesadas, como 4K Muito alto. Desligue o MetalFX em Ajustes > Gráficos, escolha TSR ou FSR como anti-aliasing no jogo e baixe a qualidade da névoa e da iluminação volumétricas para Médio.

## Controles e chat

### 17. O controle não é reconhecido, ou as dicas de botões ficam alternando entre controle e teclado

Confira em Ajustes > Wine se o runtime é sp11 ou mais novo e reconecte o controle. Se continuar, envie um relatório.

### 18. Uso um DualSense, mas aparecem botões do Xbox (Y A X)

Escolha PlayStation em Ajustes > Avançado > Controle > Ícones dos botões. Vale com o jogo fechado.

### 19. No chat, o coreano só aparece depois de apertar Espaço

Ainda em correção. Aperte Espaço uma vez antes do Enter e a última letra também entra.

## Desempenho

### 20. Menos de 16 GB de memória, e o jogo trava ou fecha

O jogo recomenda 16 GB ou mais. Feche outros apps enquanto joga e experimente Máquinas modestas em Ajustes > Wine.

## Ainda não resolveu?

- Envie um relatório em **Ajustes > Avançado > Relatar um problema…**. Pode escrever em português.
- Pergunte na [comunidade do Discord](https://discord.gg/y9mxJv2ctT).
- Problemas conhecidos e outros relatórios: [GitHub Issues](https://github.com/SELCORE/silver-palace-launcher/issues)
