# Region Capture · v1.0.0

[English](../README.md) | [日本語](README_ja-JP.md) | [한국어](README_ko-KR.md) | [简体中文](README_zh-CN.md) | [繁體中文](README_zh-TW.md) | [Español](README_es-ES.md) | [Português (Brasil)](README_pt-BR.md) | [Русский](README_ru-RU.md) | [Deutsch](README_de-DE.md) | [Français](README_fr-FR.md) | [Polski](README_pl-PL.md) | [Türkçe](README_tr-TR.md) | [Bahasa Indonesia](README_id-ID.md) | [Italiano](README_it-IT.md) | [Tiếng Việt](README_vi-VN.md)

Region Capture é um plugin gratuito para OBS Studio no Windows. Selecione uma área da tela arrastando o mouse: a janela de origem é detectada automaticamente e a área acompanha seu movimento. Se a janela desaparecer, o plugin não passa a capturar a área de trabalho automaticamente.

**Testado pelo desenvolvedor no Windows 10 64 bits e OBS Studio 32.0.4. Outras versões não foram verificadas. **

## Principais recursos

Detecção automática, acompanhamento da janela e limpeza da seleção. Capturas e imagens de espera grandes demais são reduzidas proporcionalmente à tela base do OBS, sem ampliar as pequenas.

## Instalação (Windows 64 bits)

Feche completamente o OBS. Baixe `Region_Capture_Manual_v1.0.0.zip` em Releases, extraia e copie a pasta `obs-region-capture` para `C:\ProgramData\obs-studio\plugins\`. Verifique `bin\64bit\obs-region-capture.dll` e os 15 arquivos `.ini` em `data\locale`. Reinicie o OBS. Se disponível, use também o instalador `Region_Capture_Setup_v1.0.0.exe`.

## Como usar

Adicione Region Capture às Fontes do OBS, abra Propriedades e clique em “Arraste para selecionar a região”. Arraste para selecionar a área e confirme no ícone verde. Para cancelar, use Esc, clique direito ou o botão de cancelar. “Limpar seleção de captura” apaga o alvo e as coordenadas do recorte.

## Imagem de espera

Selecione um arquivo PNG/JPEG local. A imagem aparece antes da seleção, após limpá-la ou quando a janela alvo é fechada. A minimização e interrupções temporárias deixam a saída transparente. Ajuste tamanho e posição no OBS; são salvos separadamente da captura. Remover a imagem não exclui o arquivo.

## Limitações

Não há modo de captura de região da área de trabalho. Outras fontes de captura de tela no OBS ainda podem exibir o desktop. Alterações no título, minimização e alguns jogos podem interromper a captura. O recorte não é redimensionado proporcionalmente junto com a janela. Teste por gravação local antes de transmitir.

## Licença

Gratuito e de código aberto, com código-fonte correspondente e licença GNU GPL versão 2. Não é um produto oficial nem endossado pelo OBS Project ou XSplit. Revisões das traduções são bem-vindas.


## Apoie o desenvolvimento

Todos os recursos do Region Capture são gratuitos, com ou sem doações. Se quiser apoiar o desenvolvimento, consulte as [contribuições voluntárias](../SUPPORT.md). Doações não desbloqueiam recursos nem garantem suporte prioritário.

[English reference (full documentation)](../README.md) · [LICENSE](../LICENSE)
