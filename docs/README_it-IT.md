# Region Capture · v1.0.0

[English](../README.md) | [日本語](README_ja-JP.md) | [한국어](README_ko-KR.md) | [简体中文](README_zh-CN.md) | [繁體中文](README_zh-TW.md) | [Español](README_es-ES.md) | [Português (Brasil)](README_pt-BR.md) | [Русский](README_ru-RU.md) | [Deutsch](README_de-DE.md) | [Français](README_fr-FR.md) | [Polski](README_pl-PL.md) | [Türkçe](README_tr-TR.md) | [Bahasa Indonesia](README_id-ID.md) | [Italiano](README_it-IT.md) | [Tiếng Việt](README_vi-VN.md)

Region Capture è un plugin gratuito per OBS Studio su Windows. Trascina il mouse per selezionare un’area: il plugin riconosce automaticamente la finestra e segue la regione quando viene spostata. Se la finestra scompare, non passa automaticamente alla cattura del desktop.

**Testato dallo sviluppatore su Windows 10 a 64 bit e OBS Studio 32.0.4. Altre versioni non sono verificate. **

## Funzionalità

Riconoscimento automatico, inseguimento della finestra e cancellazione della selezione. Catture e immagini di attesa troppo grandi vengono ridotte proporzionalmente al canvas di base di OBS, senza ingrandire quelle piccole.

## Installazione (Windows 64 bit)

Chiudi completamente OBS. Scarica `Region_Capture_Manual_v1.0.0.zip` da Releases, estrai e copia la cartella `obs-region-capture` in `C:\ProgramData\obs-studio\plugins\`. Verifica `bin\64bit\obs-region-capture.dll` e i 15 file `.ini` in `data\locale`, poi riavvia OBS. Se disponibile, puoi usare l’installer `Region_Capture_Setup_v1.0.0.exe`.

**Requisiti:** OBS Studio 32 o successivo (64 bit). Le versioni precedenti di OBS non possono caricare il plugin.

**SmartScreen:** Il programma di installazione e la DLL non sono firmati digitalmente, quindi Windows SmartScreen potrebbe mostrare un avviso. Scaricali solo dalle GitHub Releases ufficiali e confronta i valori SHA256 in `SHA256SUMS.txt`.

**Disinstallazione:** Versione con programma di installazione: chiudi OBS e disinstalla «Region Capture (OBS Plugin)» da Impostazioni > App di Windows. Versione ZIP manuale: chiudi OBS ed elimina la cartella `C:\ProgramData\obs-studio\plugins\obs-region-capture`. Viene rimossa solo la cartella di Region Capture; OBS, gli altri plugin e le raccolte di scene non vengono modificati.

## Utilizzo

Aggiungi Region Capture alle sorgenti OBS, apri Proprietà e premi «Trascina per selezionare un'area». Trascina per scegliere l’area e conferma con il segno verde. Per annullare usa Esc, clic destro o il pulsante Annulla. «Cancella selezione area» cancella il bersaglio e le coordinate del ritaglio.

## Immagine di attesa

Scegli un file PNG/JPEG locale. L’immagine appare prima della selezione, dopo la cancellazione, mentre la finestra di destinazione è ridotta a icona o quando viene chiusa. Le interruzioni temporanee producono un’uscita trasparente. Regola dimensioni e posizione in OBS: vengono salvate separatamente dalla cattura. Rimuovere l’immagine non cancella il file.

## Limitazioni

La cattura di una regione del desktop non è implementata. Altre sorgenti di cattura schermo OBS possono comunque mostrare il desktop. Cambiamenti del titolo, riduzione a icona e alcuni giochi possono interrompere la cattura. Il ritaglio non si ridimensiona proporzionalmente alla finestra. Prova una registrazione locale prima della diretta.

- **Dopo un riavvio:** se viene riavviato solo OBS e la finestra di destinazione resta aperta, l’acquisizione riprende. Dopo il riavvio dell’applicazione di destinazione o di Windows non viene ripristinata automaticamente (immagine di attesa o trasparenza); seleziona di nuovo l’area. Non viene mai mostrata un’altra finestra al suo posto.
- **Finestre con lo stesso titolo:** OBS individua le finestre tramite titolo, classe ed eseguibile, non tramite un identificatore univoco. Se è aperta un’altra finestra con esattamente lo stesso titolo, la selezione viene rifiutata o l’uscita resta trasparente finché non ne rimane una sola. Finché l’uscita è nascosta, in cima alle proprietà della sorgente appare un avviso con le istruzioni.
- Non è possibile selezionare finestre nascoste, ad esempio quelle su altri desktop virtuali.
- **Metodo di acquisizione:** se un gioco o un’altra finestra appare nera, imposta **WGC** in «Metodo di acquisizione» nelle proprietà della sorgente. Automatico usa già WGC per i browser (Chrome, Edge, Firefox) e Office. In alcune versioni di Windows, con WGC può comparire un bordo giallo attorno alla finestra acquisita (comportamento di Windows). Se viene riutilizzata una sorgente di cattura finestra/gioco esistente, si usa il metodo di quella sorgente.
- **L’audio non viene acquisito.** Aggiungi separatamente una sorgente audio di OBS (ad esempio Cattura audio applicazione).
- **Acquisisci cursore** modifica anche l’impostazione del cursore di una sorgente di cattura gioco/finestra esistente riutilizzata da Region Capture; la modifica resta anche dopo aver rimosso Region Capture.
- Non è possibile selezionare un’area se il rettangolo che comprende tutti i monitor supera i 40 milioni di pixel.

## Licenza

Gratuito e open source, con codice sorgente corrispondente e testo della licenza GNU GPL versione 2. Non è un prodotto ufficiale né approvato da OBS Project. Sono gradite revisioni delle traduzioni.

Copyright (C) 2026 ninniku4410. Distribuito con licenza GNU GPL versione 2 o (a tua scelta) qualsiasi versione successiva, senza alcuna garanzia. Tutti i pacchetti includono il codice sorgente corrispondente completo, compresi gli script di compilazione e pacchettizzazione e lo script del programma di installazione (`installer.iss`). Gli unici componenti di terze parti sono libobs di OBS Studio (GPL-2.0-or-later) e il runtime Microsoft Visual C++; il programma di installazione è creato con Inno Setup.


## Sostieni lo sviluppo

Tutte le funzionalità di Region Capture rimangono gratuite, con o senza donazioni. Se vuoi sostenere lo sviluppo, consulta i [contributi volontari](../SUPPORT.md). Le donazioni non sbloccano funzionalità né garantiscono assistenza prioritaria.

[English reference (full documentation)](../README.md) · [LICENSE](../LICENSE)
