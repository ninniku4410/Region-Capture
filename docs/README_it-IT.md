# Region Capture · v1.0.0

[English](../README.md) | [日本語](README_ja-JP.md) | [한국어](README_ko-KR.md) | [简体中文](README_zh-CN.md) | [繁體中文](README_zh-TW.md) | [Español](README_es-ES.md) | [Português (Brasil)](README_pt-BR.md) | [Русский](README_ru-RU.md) | [Deutsch](README_de-DE.md) | [Français](README_fr-FR.md) | [Polski](README_pl-PL.md) | [Türkçe](README_tr-TR.md) | [Bahasa Indonesia](README_id-ID.md) | [Italiano](README_it-IT.md) | [Tiếng Việt](README_vi-VN.md)

Region Capture è un plugin gratuito per OBS Studio su Windows. Trascina il mouse per selezionare un’area: il plugin riconosce automaticamente la finestra e segue la regione quando viene spostata. Se la finestra scompare, non passa automaticamente alla cattura del desktop.

**Testato dallo sviluppatore su Windows 10 a 64 bit e OBS Studio 32.0.4. Altre versioni non sono verificate. **

## Funzionalità

Riconoscimento automatico, inseguimento della finestra e cancellazione della selezione. Catture e immagini di attesa troppo grandi vengono ridotte proporzionalmente al canvas di base di OBS, senza ingrandire quelle piccole.

## Installazione (Windows 64 bit)

Chiudi completamente OBS. Scarica `Region_Capture_Manual_v1.0.0.zip` da Releases, estrai e copia la cartella `obs-region-capture` in `C:\ProgramData\obs-studio\plugins\`. Verifica `bin\64bit\obs-region-capture.dll` e i 15 file `.ini` in `data\locale`, poi riavvia OBS. Se disponibile, puoi usare l’installer `Region_Capture_Setup_v1.0.0.exe`.

## Utilizzo

Aggiungi Region Capture alle sorgenti OBS, apri Proprietà e premi «Trascina per selezionare un'area». Trascina per scegliere l’area e conferma con il segno verde. Per annullare usa Esc, clic destro o il pulsante Annulla. «Cancella selezione area» cancella il bersaglio e le coordinate del ritaglio.

## Immagine di attesa

Scegli un file PNG/JPEG locale. L’immagine appare prima della selezione, dopo la cancellazione o quando si chiude la finestra di destinazione. La riduzione a icona e le interruzioni temporanee producono un’uscita trasparente. Regola dimensioni e posizione in OBS: vengono salvate separatamente dalla cattura. Rimuovere l’immagine non cancella il file.

## Limitazioni

La cattura di una regione del desktop non è implementata. Altre sorgenti di cattura schermo OBS possono comunque mostrare il desktop. Cambiamenti del titolo, riduzione a icona e alcuni giochi possono interrompere la cattura. Il ritaglio non si ridimensiona proporzionalmente alla finestra. Prova una registrazione locale prima della diretta.

## Licenza

Gratuito e open source, con codice sorgente corrispondente e testo della licenza GNU GPL versione 2. Non è un prodotto ufficiale né approvato da OBS Project o XSplit. Sono gradite revisioni delle traduzioni.


## Sostieni lo sviluppo

Tutte le funzionalità di Region Capture rimangono gratuite, con o senza donazioni. Se vuoi sostenere lo sviluppo, consulta i [contributi volontari](../SUPPORT.md). Le donazioni non sbloccano funzionalità né garantiscono assistenza prioritaria.

[English reference (full documentation)](../README.md) · [LICENSE](../LICENSE)
