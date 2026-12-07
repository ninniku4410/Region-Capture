# Region Capture · v1.0.0

[English](../README.md) | [日本語](README_ja-JP.md) | [한국어](README_ko-KR.md) | [简体中文](README_zh-CN.md) | [繁體中文](README_zh-TW.md) | [Español](README_es-ES.md) | [Português (Brasil)](README_pt-BR.md) | [Русский](README_ru-RU.md) | [Deutsch](README_de-DE.md) | [Français](README_fr-FR.md) | [Polski](README_pl-PL.md) | [Türkçe](README_tr-TR.md) | [Bahasa Indonesia](README_id-ID.md) | [Italiano](README_it-IT.md) | [Tiếng Việt](README_vi-VN.md)

Region Capture to bezpłatna wtyczka dla OBS Studio w systemie Windows. Zaznacz obszar myszą: wtyczka automatycznie wykryje okno i będzie podążać za nim podczas przesuwania. Po zamknięciu okna nie włącza automatycznie przechwytywania pulpitu.

**Testowane przez autora na Windows 10 64-bit oraz OBS Studio 32.0.4. Inne wersje nie zostały zweryfikowane. **

## Funkcje

Automatyczne wykrywanie okna, śledzenie ruchu i czyszczenie wyboru. Zbyt duże przechwytywane obszary i obrazy zastępcze są proporcjonalnie zmniejszane do płótna bazowego OBS, bez powiększania małych.

## Instalacja (Windows 64-bit)

Zamknij OBS. Pobierz `Region_Capture_Manual_v1.0.0.zip` z Releases, rozpakuj i skopiuj folder `obs-region-capture` do `C:\ProgramData\obs-studio\plugins\`. Sprawdź obecność `bin\64bit\obs-region-capture.dll` oraz 15 plików `.ini` w `data\locale`, a następnie uruchom ponownie OBS. Jeśli jest dostępny, można użyć instalatora `Region_Capture_Setup_v1.0.0.exe`.

**Wymagania:** OBS Studio 32 lub nowszy (64-bit). Starsze wersje OBS nie mogą wczytać wtyczki.

**SmartScreen:** Instalator i plik DLL nie mają podpisu cyfrowego, więc Windows SmartScreen może wyświetlić ostrzeżenie. Pobieraj pliki wyłącznie z oficjalnych GitHub Releases i porównaj wartości SHA256 z `SHA256SUMS.txt`.

**Odinstalowanie:** Wersja z instalatorem: zamknij OBS i odinstaluj „Region Capture (OBS Plugin)” w Ustawienia > Aplikacje systemu Windows. Wersja ZIP: zamknij OBS i usuń folder `C:\ProgramData\obs-studio\plugins\obs-region-capture`. Usuwany jest tylko folder Region Capture; OBS, inne wtyczki i kolekcje scen pozostają bez zmian.

## Użycie

Dodaj źródło Region Capture w OBS, otwórz Właściwości i kliknij „Przeciągnij, aby zaznaczyć obszar”. Przeciągnij myszą, aby wybrać obszar, i zatwierdź zielonym znacznikiem. Anuluj klawiszem Esc, prawym przyciskiem lub przyciskiem anulowania. „Wyczyść wybór obszaru” czyści cel i współrzędne wycięcia.

## Obraz zastępczy

Wybierz lokalny plik PNG/JPEG. Obraz pojawia się przed wyborem, po jego wyczyszczeniu, gdy okno docelowe jest zminimalizowane, lub po jego zamknięciu. Chwilowe przerwy dają przezroczysty obraz. Rozmiar i położenie ustaw w OBS; są zapisywane niezależnie od przechwytywania. Usunięcie ustawienia nie usuwa pliku.

## Ograniczenia

Nie ma trybu przechwytywania obszaru pulpitu. Inne źródła przechwytywania ekranu w OBS mogą nadal pokazywać pulpit. Zmiana tytułu okna, minimalizacja i niektóre gry mogą przerwać przechwytywanie. Wycięcie nie skaluje się proporcjonalnie przy zmianie rozmiaru okna. Przed transmisją wykonaj próbne nagranie lokalne.

- **Po ponownym uruchomieniu:** Jeśli uruchomisz ponownie tylko OBS, a okno docelowe pozostanie otwarte, przechwytywanie zostanie wznowione. Po ponownym uruchomieniu aplikacji docelowej lub systemu Windows przechwytywanie nie jest przywracane automatycznie (obraz zastępczy lub przezroczystość) — wybierz obszar ponownie. Nigdy nie zostanie pokazane inne okno.
- **Okna o tym samym tytule:** OBS wyszukuje okna po tytule, klasie i pliku wykonywalnym, a nie po unikalnym identyfikatorze. Jeśli otwarte jest inne okno o dokładnie takim samym tytule, wybór zostanie odrzucony lub obraz pozostanie przezroczysty, dopóki nie zostanie tylko jedno okno. Gdy obraz jest ukryty, na górze właściwości źródła wyświetla się ostrzeżenie z instrukcjami.
- Nie można wybrać ukrytych okien, np. znajdujących się na innych pulpitach wirtualnych.
- **Metoda przechwytywania:** jeśli gra lub inne okno jest czarne, wybierz **WGC** w ustawieniu „Metoda przechwytywania” we właściwościach źródła. Tryb automatyczny już używa WGC dla przeglądarek (Chrome, Edge, Firefox) i pakietu Office. W niektórych wersjach Windows przy WGC wokół przechwytywanego okna może pojawić się żółta ramka (zachowanie systemu Windows). Gdy ponownie wykorzystywane jest istniejące źródło przechwytywania okna/gry, obowiązuje jego własna metoda.
- **Dźwięk nie jest przechwytywany.** W razie potrzeby dodaj osobno źródło dźwięku OBS (np. Przechwytywanie dźwięku aplikacji).
- **Przechwytywanie kursora** zmienia też ustawienie kursora istniejącego źródła przechwytywania gry/okna, które Region Capture ponownie wykorzystuje; zmiana pozostaje po usunięciu Region Capture.
- Wybór obszaru jest niemożliwy, jeśli prostokąt obejmujący wszystkie monitory przekracza 40 milionów pikseli.

## Licencja

Bezpłatne oprogramowanie open source z kodem źródłowym i treścią licencji GNU GPL wersja 2. Nie jest to oficjalny produkt ani projekt wspierany przez OBS Project. Zachęcamy do weryfikacji tłumaczeń.

Copyright (C) 2026 ninniku4410. Udostępniane na licencji GNU GPL w wersji 2 lub (według uznania) dowolnej późniejszej, bez żadnej gwarancji. Wszystkie pakiety zawierają kompletny odpowiadający kod źródłowy, w tym skrypty kompilacji i pakowania oraz skrypt instalatora (`installer.iss`). Jedynymi komponentami zewnętrznymi są libobs z OBS Studio (GPL-2.0-or-later) i środowisko uruchomieniowe Microsoft Visual C++; instalator utworzono w Inno Setup.


## Wsparcie rozwoju

Wszystkie funkcje Region Capture są bezpłatne, niezależnie od darowizn. Jeśli chcesz wesprzeć rozwój projektu, zobacz [dobrowolne wpłaty](../SUPPORT.md). Wpłaty nie odblokowują funkcji ani nie zapewniają priorytetowego wsparcia.

[English reference (full documentation)](../README.md) · [LICENSE](../LICENSE)
