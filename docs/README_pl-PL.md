# Region Capture · v1.0.0

[English](../README.md) | [日本語](README_ja-JP.md) | [한국어](README_ko-KR.md) | [简体中文](README_zh-CN.md) | [繁體中文](README_zh-TW.md) | [Español](README_es-ES.md) | [Português (Brasil)](README_pt-BR.md) | [Русский](README_ru-RU.md) | [Deutsch](README_de-DE.md) | [Français](README_fr-FR.md) | [Polski](README_pl-PL.md) | [Türkçe](README_tr-TR.md) | [Bahasa Indonesia](README_id-ID.md) | [Italiano](README_it-IT.md) | [Tiếng Việt](README_vi-VN.md)

Region Capture to bezpłatna wtyczka dla OBS Studio w systemie Windows. Zaznacz obszar myszą: wtyczka automatycznie wykryje okno i będzie podążać za nim podczas przesuwania. Po zamknięciu okna nie włącza automatycznie przechwytywania pulpitu.

**Testowane przez autora na Windows 10 64-bit oraz OBS Studio 32.0.4. Inne wersje nie zostały zweryfikowane. **

## Funkcje

Automatyczne wykrywanie okna, śledzenie ruchu i czyszczenie wyboru. Zbyt duże przechwytywane obszary i obrazy zastępcze są proporcjonalnie zmniejszane do płótna bazowego OBS, bez powiększania małych.

## Instalacja (Windows 64-bit)

Zamknij OBS. Pobierz `Region_Capture_Manual_v1.0.0.zip` z Releases, rozpakuj i skopiuj folder `obs-region-capture` do `C:\ProgramData\obs-studio\plugins\`. Sprawdź obecność `bin\64bit\obs-region-capture.dll` oraz 15 plików `.ini` w `data\locale`, a następnie uruchom ponownie OBS. Jeśli jest dostępny, można użyć instalatora `Region_Capture_Setup_v1.0.0.exe`.

## Użycie

Dodaj źródło Region Capture w OBS, otwórz Właściwości i kliknij „Przeciągnij, aby zaznaczyć obszar”. Przeciągnij myszą, aby wybrać obszar, i zatwierdź zielonym znacznikiem. Anuluj klawiszem Esc, prawym przyciskiem lub przyciskiem anulowania. „Wyczyść wybór obszaru” czyści cel i współrzędne wycięcia.

## Obraz zastępczy

Wybierz lokalny plik PNG/JPEG. Obraz pojawia się przed wyborem, po jego wyczyszczeniu lub po zamknięciu okna docelowego. Minimalizacja i chwilowe przerwy dają przezroczysty obraz. Rozmiar i położenie ustaw w OBS; są zapisywane niezależnie od przechwytywania. Usunięcie ustawienia nie usuwa pliku.

## Ograniczenia

Nie ma trybu przechwytywania obszaru pulpitu. Inne źródła przechwytywania ekranu w OBS mogą nadal pokazywać pulpit. Zmiana tytułu okna, minimalizacja i niektóre gry mogą przerwać przechwytywanie. Wycięcie nie skaluje się proporcjonalnie przy zmianie rozmiaru okna. Przed transmisją wykonaj próbne nagranie lokalne.

## Licencja

Bezpłatne oprogramowanie open source z kodem źródłowym i treścią licencji GNU GPL wersja 2. Nie jest to oficjalny produkt ani projekt wspierany przez OBS Project lub XSplit. Zachęcamy do weryfikacji tłumaczeń.


## Wsparcie rozwoju

Wszystkie funkcje Region Capture są bezpłatne, niezależnie od darowizn. Jeśli chcesz wesprzeć rozwój projektu, zobacz [dobrowolne wpłaty](../SUPPORT.md). Wpłaty nie odblokowują funkcji ani nie zapewniają priorytetowego wsparcia.

[English reference (full documentation)](../README.md) · [LICENSE](../LICENSE)
