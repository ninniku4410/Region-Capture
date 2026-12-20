# Region Capture · v1.0.1

[English](../README.md) | [日本語](README_ja-JP.md) | [한국어](README_ko-KR.md) | [简体中文](README_zh-CN.md) | [繁體中文](README_zh-TW.md) | [Español](README_es-ES.md) | [Português (Brasil)](README_pt-BR.md) | [Русский](README_ru-RU.md) | [Deutsch](README_de-DE.md) | [Français](README_fr-FR.md) | [Polski](README_pl-PL.md) | [Türkçe](README_tr-TR.md) | [Bahasa Indonesia](README_id-ID.md) | [Italiano](README_it-IT.md) | [Tiếng Việt](README_vi-VN.md)

Region Capture é um plugin gratuito para OBS Studio no Windows. Selecione uma área da tela arrastando o mouse: a janela de origem é detectada automaticamente e a área acompanha seu movimento. Se a janela desaparecer, o plugin não passa a capturar a área de trabalho automaticamente.

**Testado pelo desenvolvedor no Windows 10 64 bits e OBS Studio 32.0.4. Outras versões não foram verificadas. **

## Principais recursos

Detecção automática, acompanhamento da janela e limpeza da seleção. Capturas e imagens de espera grandes demais são reduzidas proporcionalmente à tela base do OBS, sem ampliar as pequenas.

## Instalação (Windows 64 bits)

Feche completamente o OBS. Baixe `Region_Capture_Manual_v1.0.1.zip` em Releases, extraia e copie a pasta `obs-region-capture` para `C:\ProgramData\obs-studio\plugins\`. Verifique `bin\64bit\obs-region-capture.dll` e os 15 arquivos `.ini` em `data\locale`. Reinicie o OBS. Se disponível, use também o instalador `Region_Capture_Setup_v1.0.1.exe`.

Ao atualizar uma compilação local, substitua a DLL e os 15 arquivos de idioma de `obs-region-capture\data\locale\` pelos arquivos do mesmo pacote de código-fonte. Copiar apenas a DLL deixa os novos controles sem tradução. O script incluído `Install-Windows.ps1` instala ambos.

**Requisitos:** OBS Studio 32 ou posterior (64 bits). Versões mais antigas do OBS não conseguem carregar o plugin.

**SmartScreen:** O instalador e a DLL não têm assinatura de código, então o Windows SmartScreen pode exibir um aviso. Baixe somente do GitHub Releases oficial e compare os valores SHA256 de `SHA256SUMS.txt`.

**Desinstalação:** Versão com instalador: feche o OBS e desinstale "Region Capture (OBS Plugin)" em Configurações > Aplicativos do Windows. Versão ZIP manual: feche o OBS e exclua a pasta `C:\ProgramData\obs-studio\plugins\obs-region-capture`. Somente a pasta do Region Capture é removida; o OBS, outros plugins e as coleções de cenas não são afetados.

## Como usar

Adicione Region Capture às Fontes do OBS e abra Propriedades. Clique em **Arraste para selecionar a região** e arraste sobre a janela desejada. Conclua a seleção com o ✓ verde ou Enter; cancele pelo botão de cancelar, ×, clique direito ou Esc.

**Aplicar a região de captura imediatamente** controla quando a seleção entra em vigor.

- **Desativado (padrão):** ✓ volta a Propriedades. Confira a nova região na prévia superior e clique em **OK** nessa janela para aplicá-la. Cancelar, Esc ou fechar Propriedades descarta a proposta ainda não aplicada.
- **Ativado:** ✓ aplica a região imediatamente e fecha Propriedades pela ação OK normal do OBS.

A opção é salva por fonte. As propriedades do Region Capture têm fundo cinza carvão, cabeçalho e moldura da prévia; outras fontes mantêm o tema do OBS. Antes de aplicar, a proposta aparece apenas em Propriedades, não na saída da fonte. Não há janela de confirmação separada.

Durante a conferência, as coordenadas aparecem acima da prévia; os campos numéricos ficam ocultos e o botão de valores padrão fica desativado. Arraste novamente para substituir a proposta. O método de captura, o cursor e a imagem de espera podem ser alterados como antes, com reflexo na prévia. **Cancelar** descarta a proposta e restaura as configurações da abertura de Propriedades. **Limpar seleção de captura** descarta a proposta e redefine o alvo e as coordenadas, mantendo a imagem de espera. Fora da conferência, os campos numéricos se aplicam diretamente.

## Imagem de espera

Selecione um arquivo PNG/JPEG local. A imagem aparece antes da seleção, após limpá-la, quando a janela original é minimizada ou fechada ou quando seu título ou classe muda (por exemplo, ao destacar uma aba do navegador). Interrupções temporárias deixam a saída transparente. Ajuste tamanho e posição no OBS; são salvos separadamente da captura. Remover a imagem não exclui o arquivo.

## Limitações

Não há modo de captura de região da área de trabalho. Outras fontes de captura de tela no OBS ainda podem exibir o desktop. Alterações no título, minimização e alguns jogos podem interromper a captura. O recorte não é redimensionado proporcionalmente junto com a janela. Teste por gravação local antes de transmitir.

- **Após reiniciar:** Se apenas o OBS for reiniciado com a janela de destino aberta, a captura é retomada. Se o aplicativo de destino ou o Windows for reiniciado, a captura não é restaurada automaticamente (imagem de espera ou transparência); selecione a região novamente. Outra janela nunca é exibida no lugar.
- **Janelas com o mesmo título:** O OBS localiza janelas por título, classe e executável, não por um identificador único. Se outra janela com exatamente o mesmo título estiver aberta, a seleção é recusada ou a saída fica transparente até restar apenas uma. Enquanto estiver oculta, um aviso com instruções aparece no topo das propriedades da fonte.
- Janelas ocultas, como as de outras áreas de trabalho virtuais, não podem ser selecionadas.
- **Método de captura:** Automático prioriza WGC quando disponível no OBS; caso contrário, mantém a seleção automática do OBS (geralmente BitBlt). Uma tela preta não é detectada de maneira confiável como falha. Se houver problemas, escolha BitBlt ou WGC manualmente. Em algumas versões do Windows pode aparecer uma borda amarela ao usar WGC. Fontes existentes de captura de janela/jogo mantêm suas configurações.
- **O áudio não é capturado.** Adicione separadamente uma fonte de áudio do OBS (por exemplo, Captura de áudio de aplicativo).
- **Capturar cursor** também altera a configuração de cursor de uma fonte existente de captura de jogo/janela reutilizada pelo Region Capture; a alteração permanece após remover o Region Capture.
- Não é possível selecionar uma região se o retângulo que abrange todos os monitores ultrapassar 40 milhões de pixels.

## Licença

Gratuito e de código aberto, com código-fonte correspondente e licença GNU GPL versão 2. Não é um produto oficial nem endossado pelo OBS Project. Revisões das traduções são bem-vindas.

Copyright (C) 2026 ninniku4410. Distribuído sob a GNU GPL versão 2 ou (a seu critério) qualquer versão posterior, sem qualquer garantia. Todos os pacotes incluem o código-fonte correspondente completo, com os scripts de compilação e empacotamento e o script do instalador (`installer.iss`). Os únicos componentes de terceiros são a libobs do OBS Studio (GPL-2.0-or-later), Qt 6 incluído no OBS e o runtime do Microsoft Visual C++; o instalador é criado com o Inno Setup.


## Apoie o desenvolvimento

Todos os recursos do Region Capture são gratuitos, com ou sem doações. Se quiser apoiar o desenvolvimento, consulte as [contribuições voluntárias](../SUPPORT.md). Doações não desbloqueiam recursos nem garantem suporte prioritário.

[English reference (full documentation)](../README.md) · [LICENSE](../LICENSE)
