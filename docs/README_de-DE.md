# Region Capture · v1.0.1

[English](../README.md) | [日本語](README_ja-JP.md) | [한국어](README_ko-KR.md) | [简体中文](README_zh-CN.md) | [繁體中文](README_zh-TW.md) | [Español](README_es-ES.md) | [Português (Brasil)](README_pt-BR.md) | [Русский](README_ru-RU.md) | [Deutsch](README_de-DE.md) | [Français](README_fr-FR.md) | [Polski](README_pl-PL.md) | [Türkçe](README_tr-TR.md) | [Bahasa Indonesia](README_id-ID.md) | [Italiano](README_it-IT.md) | [Tiếng Việt](README_vi-VN.md)

Region Capture ist ein kostenloses OBS-Studio-Plugin für Windows. Ziehen Sie einen Bereich auf dem Bildschirm auf: Das Quellfenster wird automatisch erkannt und der Ausschnitt folgt dessen Bewegung. Wenn das Fenster verschwindet, wird nicht automatisch der Desktop aufgenommen.

**Vom Entwickler getestet mit Windows 10 (64 Bit) und OBS Studio 32.0.4. Andere Versionen sind nicht verifiziert. **

## Funktionen

Automatische Fenstererkennung, Bewegungstracking und Zurücksetzen der Auswahl. Zu große Aufnahmen und Platzhalterbilder werden proportional an die OBS-Basisleinwand angepasst, ohne kleinere Inhalte zu vergrößern.

## Installation (Windows 64 Bit)

OBS vollständig schließen. `Region_Capture_Manual_v1.0.1.zip` aus Releases herunterladen, entpacken und den Ordner `obs-region-capture` nach `C:\ProgramData\obs-studio\plugins\` kopieren. Prüfen Sie `bin\64bit\obs-region-capture.dll` und 15 `.ini`-Dateien unter `data\locale`; danach OBS neu starten. Alternativ den Installer `Region_Capture_Setup_v1.0.1.exe` verwenden, sofern verfügbar.

Bei einer lokal erstellten Aktualisierung sowohl die DLL als auch alle 15 Sprachdateien in `obs-region-capture\data\locale\` aus demselben Quellpaket ersetzen. Wird nur die DLL kopiert, fehlen die Übersetzungen der neuen Bedienelemente. Das mitgelieferte `Install-Windows.ps1` installiert beides.

**Voraussetzungen:** OBS Studio 32 oder neuer (64 Bit). Ältere OBS-Versionen können das Plugin nicht laden.

**SmartScreen:** Installer und DLL sind nicht codesigniert, daher kann Windows SmartScreen eine Warnung anzeigen. Nur von den offiziellen GitHub Releases herunterladen und die SHA256-Werte in `SHA256SUMS.txt` vergleichen.

**Deinstallation:** Installer-Version: OBS beenden und „Region Capture (OBS Plugin)“ unter Windows-Einstellungen > Apps deinstallieren. Manuelle ZIP-Version: OBS beenden und den Ordner `C:\ProgramData\obs-studio\plugins\obs-region-capture` löschen. Nur der Region-Capture-Ordner wird entfernt; OBS, andere Plugins und Szenensammlungen bleiben unverändert.

## Verwendung

Region Capture als OBS-Quelle hinzufügen und die Eigenschaften öffnen. **Bereich durch Ziehen auswählen** anklicken und einen Bereich im Zielfenster aufziehen. Das grüne Häkchen ✓ oder Enter beendet die Auswahl; Abbrechen, ×, Rechtsklick oder Esc verwirft sie.

**Aufnahmebereich sofort übernehmen** bestimmt, wann die Auswahl wirksam wird.

- **Aus (Standard):** ✓ kehrt zu den Eigenschaften zurück. Prüfen Sie den neuen Bereich in der Vorschau oben und übernehmen Sie ihn mit **OK** in diesem Fenster. Abbrechen, Esc oder Schließen verwirft den noch nicht übernommenen Bereich.
- **Ein:** ✓ übernimmt den Bereich sofort und schließt die Eigenschaften über die normale OK-Aktion von OBS.

Die Option wird pro Quelle gespeichert. Die Eigenschaften von Region Capture haben einen anthrazitgrauen Hintergrund, einen Titel und einen Vorschaurahmen; andere Quellen behalten das OBS-Design. Bis zur Übernahme wird der Vorschlag nur in den Eigenschaften gezeigt, nicht am Ausgang der Quelle. Ein separates Bestätigungsfenster entfällt.

Während der Prüfung stehen die Koordinaten über der Vorschau; die Live-Zahlenfelder sind ausgeblendet und die Standardwerte-Schaltfläche deaktiviert. Erneutes Ziehen ersetzt den Vorschlag. Aufnahmemethode, Cursor und Platzhalter können weiterhin wie gewohnt geändert werden; die Vorschau folgt ihnen. **Abbrechen** verwirft den Vorschlag und stellt die Einstellungen vom Öffnen der Eigenschaften wieder her. **Aufnahmebereich zurücksetzen** verwirft den Vorschlag und löscht Ziel und Koordinaten, behält aber das Platzhalterbild bei. Außerhalb der Prüfung wirken die Zahlenfelder weiterhin direkt.

## Platzhalterbild

Wählen Sie eine lokale PNG/JPEG-Datei. Das Bild erscheint vor der Auswahl, nach dem Zurücksetzen, solange das Zielfenster minimiert ist, nach dem Schließen oder wenn sich Titel oder Klasse des ursprünglichen Fensters ändern (z. B. beim Abtrennen eines Browser-Tabs). Bei vorübergehenden Unterbrechungen bleibt die Ausgabe transparent. Größe und Position lassen sich in OBS einstellen und werden getrennt von der Aufnahme gespeichert. Das Entfernen der Einstellung löscht die Datei nicht.

## Einschränkungen

Desktop-Bereichsaufnahme wird nicht unterstützt. Andere Bildschirmaufnahmequellen in OBS können weiterhin den Desktop anzeigen. Änderungen des Fenstertitels, Minimierung und manche Spiele können die Aufnahme stoppen. Der Zuschnitt skaliert bei Fenstergrößenänderungen nicht proportional mit. Vor einem Livestream eine lokale Testaufnahme durchführen.

- **Nach einem Neustart:** Wird nur OBS neu gestartet und bleibt das Zielfenster geöffnet, wird die Aufnahme fortgesetzt. Nach einem Neustart der Zielanwendung oder von Windows wird sie nicht automatisch wiederhergestellt (Platzhalterbild oder transparent); den Bereich erneut auswählen. Ein anderes Fenster wird nie stattdessen angezeigt.
- **Fenster mit gleichem Titel:** OBS sucht Fenster über Titel, Klasse und Programmdatei, nicht über eine eindeutige Kennung. Ist ein weiteres Fenster mit exakt gleichem Titel geöffnet, wird die Auswahl abgelehnt bzw. die Ausgabe bleibt transparent, bis nur noch eines übrig ist. Solange die Ausgabe ausgeblendet ist, erscheint oben in den Quelleigenschaften eine Warnung mit Hinweisen zur Abhilfe.
- Ausgeblendete Fenster, etwa auf anderen virtuellen Desktops, können nicht ausgewählt werden.
- **Aufnahmemethode:** Automatisch bevorzugt WGC, wenn OBS es unterstützt; andernfalls bleibt die OBS-Automatik aktiv (meist BitBlt). Schwarze Bildinhalte werden nicht zuverlässig als Fehler erkannt. Bei Problemen BitBlt oder WGC manuell auswählen. Je nach Windows-Version kann bei WGC ein gelber Rahmen erscheinen. Bereits vorhandene Fenster-/Spielaufnahmequellen behalten ihre eigene Einstellung.
- **Ton wird nicht aufgenommen.** Bei Bedarf separat eine OBS-Audioquelle (z. B. Anwendungsaudioaufnahme) hinzufügen.
- **Mauszeiger aufnehmen** ändert auch die Zeigereinstellung einer vorhandenen Spiel-/Fensteraufnahmequelle, die Region Capture wiederverwendet; die Änderung bleibt nach dem Entfernen von Region Capture bestehen.
- Übersteigt das Rechteck um alle Monitore 40 Millionen Pixel, ist keine Bereichsauswahl möglich.

## Lizenz

Kostenlos und quelloffen; der zugehörige Quellcode und die GNU-GPL-Lizenz Version 2 liegen bei. Kein offizielles oder von OBS Project unterstütztes Produkt. Muttersprachliche Übersetzungsprüfung ist willkommen.

Copyright (C) 2026 ninniku4410. Lizenziert unter der GNU GPL Version 2 oder (nach Ihrer Wahl) jeder späteren Version, ohne jede Gewährleistung. Alle Pakete enthalten den vollständigen zugehörigen Quellcode einschließlich Build- und Paketierungsskripten sowie des Installer-Skripts (`installer.iss`). Einzige Fremdkomponenten sind libobs aus OBS Studio (GPL-2.0-or-later), Qt 6 aus OBS und die Microsoft-Visual-C++-Laufzeit; der Installer wird mit Inno Setup erstellt.


## Entwicklung unterstützen

Alle Funktionen von Region Capture bleiben kostenlos, unabhängig von Spenden. Wenn Sie die Entwicklung unterstützen möchten, finden Sie unter [freiwillige Unterstützung](../SUPPORT.md) weitere Informationen. Spenden schalten keine Funktionen frei und gewähren keinen bevorzugten Support.

[English reference (full documentation)](../README.md) · [LICENSE](../LICENSE)
