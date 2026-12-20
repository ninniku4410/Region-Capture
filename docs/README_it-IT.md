# Region Capture · v1.0.1

[English](../README.md) | [日本語](README_ja-JP.md) | [한국어](README_ko-KR.md) | [简体中文](README_zh-CN.md) | [繁體中文](README_zh-TW.md) | [Español](README_es-ES.md) | [Português (Brasil)](README_pt-BR.md) | [Русский](README_ru-RU.md) | [Deutsch](README_de-DE.md) | [Français](README_fr-FR.md) | [Polski](README_pl-PL.md) | [Türkçe](README_tr-TR.md) | [Bahasa Indonesia](README_id-ID.md) | [Italiano](README_it-IT.md) | [Tiếng Việt](README_vi-VN.md)

Region Capture è un plugin gratuito per OBS Studio su Windows. Trascina il mouse per selezionare un’area: il plugin riconosce automaticamente la finestra e segue la regione quando viene spostata. Se la finestra scompare, non passa automaticamente alla cattura del desktop.

**Testato dallo sviluppatore su Windows 10 a 64 bit e OBS Studio 32.0.4. Altre versioni non sono verificate. **

## Funzionalità

Riconoscimento automatico, inseguimento della finestra e cancellazione della selezione. Catture e immagini di attesa troppo grandi vengono ridotte proporzionalmente al canvas di base di OBS, senza ingrandire quelle piccole.

## Installazione (Windows 64 bit)

Chiudi completamente OBS. Scarica `Region_Capture_Manual_v1.0.1.zip` da Releases, estrai e copia la cartella `obs-region-capture` in `C:\ProgramData\obs-studio\plugins\`. Verifica `bin\64bit\obs-region-capture.dll` e i 15 file `.ini` in `data\locale`, poi riavvia OBS. Se disponibile, puoi usare l’installer `Region_Capture_Setup_v1.0.1.exe`.

Per aggiornare una compilazione locale, sostituisci la DLL e tutti i 15 file di lingua in `obs-region-capture\data\locale\` con quelli dello stesso pacchetto sorgente. Copiare solo la DLL lascia i nuovi controlli senza traduzione. Lo script incluso `Install-Windows.ps1` installa entrambi.

**Requisiti:** OBS Studio 32 o successivo (64 bit). Le versioni precedenti di OBS non possono caricare il plugin.

**SmartScreen:** Il programma di installazione e la DLL non sono firmati digitalmente, quindi Windows SmartScreen potrebbe mostrare un avviso. Scaricali solo dalle GitHub Releases ufficiali e confronta i valori SHA256 in `SHA256SUMS.txt`.

**Disinstallazione:** Versione con programma di installazione: chiudi OBS e disinstalla «Region Capture (OBS Plugin)» da Impostazioni > App di Windows. Versione ZIP manuale: chiudi OBS ed elimina la cartella `C:\ProgramData\obs-studio\plugins\obs-region-capture`. Viene rimossa solo la cartella di Region Capture; OBS, gli altri plugin e le raccolte di scene non vengono modificati.

## Utilizzo

Aggiungi Region Capture alle Sorgenti di OBS e apri Proprietà. Premi **Trascina per selezionare un’area** e trascina un rettangolo sulla finestra di destinazione. Termina la selezione con la spunta verde ✓ o Invio; annulla con il pulsante di annullamento, ×, clic destro o Esc.

**Applica subito l’area di cattura** determina quando viene applicata la selezione.

- **Disattivo (predefinito):** ✓ torna alle Proprietà. Controlla la nuova area nell’anteprima superiore e premi **OK** in quella finestra per applicarla. Annulla, Esc o chiudere le Proprietà scarta la proposta non applicata.
- **Attivo:** ✓ applica subito l’area e chiude le Proprietà usando la normale azione OK di OBS.

L’opzione è salvata per sorgente. Le proprietà di Region Capture hanno uno sfondo grigio antracite, un’intestazione e una cornice di anteprima; le altre sorgenti mantengono il tema OBS. Prima dell’applicazione, la proposta è mostrata solo nelle Proprietà, non nell’uscita della sorgente. Non esiste una finestra di conferma separata.

Durante il controllo, le coordinate appaiono sopra l’anteprima; i campi numerici sono nascosti e il pulsante dei valori predefiniti è disattivato. Un nuovo trascinamento sostituisce la proposta. Metodo di cattura, cursore e immagine di attesa sono modificabili come prima e l’anteprima li rispecchia. **Annulla** scarta la proposta e ripristina le impostazioni all’apertura delle Proprietà. **Cancella selezione area** scarta la proposta e azzera destinazione e coordinate, mantenendo l’immagine di attesa. Fuori dal controllo i campi numerici agiscono direttamente.

## Immagine di attesa

Scegli un file PNG/JPEG locale. L’immagine appare prima della selezione, dopo la cancellazione, mentre la finestra originale è ridotta a icona o chiusa, oppure quando il suo titolo o la sua classe cambia (ad esempio separando una scheda del browser). Le interruzioni temporanee producono un’uscita trasparente. Regola dimensioni e posizione in OBS: vengono salvate separatamente dalla cattura. Rimuovere l’immagine non cancella il file.

## Limitazioni

La cattura di una regione del desktop non è implementata. Altre sorgenti di cattura schermo OBS possono comunque mostrare il desktop. Cambiamenti del titolo, riduzione a icona e alcuni giochi possono interrompere la cattura. Il ritaglio non si ridimensiona proporzionalmente alla finestra. Prova una registrazione locale prima della diretta.

- **Dopo un riavvio:** se viene riavviato solo OBS e la finestra di destinazione resta aperta, l’acquisizione riprende. Dopo il riavvio dell’applicazione di destinazione o di Windows non viene ripristinata automaticamente (immagine di attesa o trasparenza); seleziona di nuovo l’area. Non viene mai mostrata un’altra finestra al suo posto.
- **Finestre con lo stesso titolo:** OBS individua le finestre tramite titolo, classe ed eseguibile, non tramite un identificatore univoco. Se è aperta un’altra finestra con esattamente lo stesso titolo, la selezione viene rifiutata o l’uscita resta trasparente finché non ne rimane una sola. Finché l’uscita è nascosta, in cima alle proprietà della sorgente appare un avviso con le istruzioni.
- Non è possibile selezionare finestre nascoste, ad esempio quelle su altri desktop virtuali.
- **Metodo di acquisizione:** Automatico preferisce WGC quando disponibile in OBS; altrimenti mantiene la selezione automatica di OBS (di solito BitBlt). Non rileva in modo affidabile le immagini nere. In caso di problemi, scegliere manualmente BitBlt o WGC. Con WGC, in alcune versioni di Windows può apparire un bordo giallo. Le sorgenti di cattura finestra/gioco esistenti mantengono le proprie impostazioni.
- **L’audio non viene acquisito.** Aggiungi separatamente una sorgente audio di OBS (ad esempio Cattura audio applicazione).
- **Acquisisci cursore** modifica anche l’impostazione del cursore di una sorgente di cattura gioco/finestra esistente riutilizzata da Region Capture; la modifica resta anche dopo aver rimosso Region Capture.
- Non è possibile selezionare un’area se il rettangolo che comprende tutti i monitor supera i 40 milioni di pixel.

## Licenza

Gratuito e open source, con codice sorgente corrispondente e testo della licenza GNU GPL versione 2. Non è un prodotto ufficiale né approvato da OBS Project. Sono gradite revisioni delle traduzioni.

Copyright (C) 2026 ninniku4410. Distribuito con licenza GNU GPL versione 2 o (a tua scelta) qualsiasi versione successiva, senza alcuna garanzia. Tutti i pacchetti includono il codice sorgente corrispondente completo, compresi gli script di compilazione e pacchettizzazione e lo script del programma di installazione (`installer.iss`). Gli unici componenti di terze parti sono libobs di OBS Studio (GPL-2.0-or-later), Qt 6 fornito con OBS e il runtime Microsoft Visual C++; il programma di installazione è creato con Inno Setup.


## Sostieni lo sviluppo

Tutte le funzionalità di Region Capture rimangono gratuite, con o senza donazioni. Se vuoi sostenere lo sviluppo, consulta i [contributi volontari](../SUPPORT.md). Le donazioni non sbloccano funzionalità né garantiscono assistenza prioritaria.

[English reference (full documentation)](../README.md) · [LICENSE](../LICENSE)
