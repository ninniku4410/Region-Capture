# Region Capture · v1.0.0

[English](../README.md) | [日本語](README_ja-JP.md) | [한국어](README_ko-KR.md) | [简体中文](README_zh-CN.md) | [繁體中文](README_zh-TW.md) | [Español](README_es-ES.md) | [Português (Brasil)](README_pt-BR.md) | [Русский](README_ru-RU.md) | [Deutsch](README_de-DE.md) | [Français](README_fr-FR.md) | [Polski](README_pl-PL.md) | [Türkçe](README_tr-TR.md) | [Bahasa Indonesia](README_id-ID.md) | [Italiano](README_it-IT.md) | [Tiếng Việt](README_vi-VN.md)

Region Capture ist ein kostenloses OBS-Studio-Plugin für Windows. Ziehen Sie einen Bereich auf dem Bildschirm auf: Das Quellfenster wird automatisch erkannt und der Ausschnitt folgt dessen Bewegung. Wenn das Fenster verschwindet, wird nicht automatisch der Desktop aufgenommen.

**Vom Entwickler getestet mit Windows 10 (64 Bit) und OBS Studio 32.0.4. Andere Versionen sind nicht verifiziert. **

## Funktionen

Automatische Fenstererkennung, Bewegungstracking und Zurücksetzen der Auswahl. Zu große Aufnahmen und Platzhalterbilder werden proportional an die OBS-Basisleinwand angepasst, ohne kleinere Inhalte zu vergrößern.

## Installation (Windows 64 Bit)

OBS vollständig schließen. `Region_Capture_Manual_v1.0.0.zip` aus Releases herunterladen, entpacken und den Ordner `obs-region-capture` nach `C:\ProgramData\obs-studio\plugins\` kopieren. Prüfen Sie `bin\64bit\obs-region-capture.dll` und 15 `.ini`-Dateien unter `data\locale`; danach OBS neu starten. Alternativ den Installer `Region_Capture_Setup_v1.0.0.exe` verwenden, sofern verfügbar.

## Verwendung

Region Capture als OBS-Quelle hinzufügen, Eigenschaften öffnen und „Bereich durch Ziehen auswählen“ anklicken. Bereich aufziehen und mit dem grünen Häkchen bestätigen; Abbruch mit Esc, Rechtsklick oder Abbrechen. „Aufnahmebereich zurücksetzen“ setzt Ziel und Zuschnittkoordinaten zurück.

## Platzhalterbild

Wählen Sie eine lokale PNG/JPEG-Datei. Das Bild erscheint nur vor der Auswahl, nach dem Zurücksetzen oder wenn das Zielfenster geschlossen wurde. Bei Minimierung oder vorübergehenden Unterbrechungen bleibt die Ausgabe transparent. Größe und Position lassen sich in OBS einstellen und werden getrennt von der Aufnahme gespeichert. Das Entfernen der Einstellung löscht die Datei nicht.

## Einschränkungen

Desktop-Bereichsaufnahme wird nicht unterstützt. Andere Bildschirmaufnahmequellen in OBS können weiterhin den Desktop anzeigen. Änderungen des Fenstertitels, Minimierung und manche Spiele können die Aufnahme stoppen. Der Zuschnitt skaliert bei Fenstergrößenänderungen nicht proportional mit. Vor einem Livestream eine lokale Testaufnahme durchführen.

## Lizenz

Kostenlos und quelloffen; der zugehörige Quellcode und die GNU-GPL-Lizenz Version 2 liegen bei. Kein offizielles oder von OBS Project bzw. XSplit unterstütztes Produkt. Muttersprachliche Übersetzungsprüfung ist willkommen.


## Entwicklung unterstützen

Alle Funktionen von Region Capture bleiben kostenlos, unabhängig von Spenden. Wenn Sie die Entwicklung unterstützen möchten, finden Sie unter [freiwillige Unterstützung](../SUPPORT.md) weitere Informationen. Spenden schalten keine Funktionen frei und gewähren keinen bevorzugten Support.

[English reference (full documentation)](../README.md) · [LICENSE](../LICENSE)
