# Region Capture · v1.0.1

[English](../README.md) | [日本語](README_ja-JP.md) | [한국어](README_ko-KR.md) | [简体中文](README_zh-CN.md) | [繁體中文](README_zh-TW.md) | [Español](README_es-ES.md) | [Português (Brasil)](README_pt-BR.md) | [Русский](README_ru-RU.md) | [Deutsch](README_de-DE.md) | [Français](README_fr-FR.md) | [Polski](README_pl-PL.md) | [Türkçe](README_tr-TR.md) | [Bahasa Indonesia](README_id-ID.md) | [Italiano](README_it-IT.md) | [Tiếng Việt](README_vi-VN.md)

Region Capture to bezpłatna wtyczka dla OBS Studio w systemie Windows. Zaznacz obszar myszą: wtyczka automatycznie wykryje okno i będzie podążać za nim podczas przesuwania. Po zamknięciu okna nie włącza automatycznie przechwytywania pulpitu.

**Testowane przez autora na Windows 10 64-bit oraz OBS Studio 32.0.4. Inne wersje nie zostały zweryfikowane. **

## Funkcje

Automatyczne wykrywanie okna, śledzenie ruchu i czyszczenie wyboru. Zbyt duże przechwytywane obszary i obrazy zastępcze są proporcjonalnie zmniejszane do płótna bazowego OBS, bez powiększania małych.

## Instalacja (Windows 64-bit)

Zamknij OBS. Pobierz `Region_Capture_Manual_v1.0.1.zip` z Releases, rozpakuj i skopiuj folder `obs-region-capture` do `C:\ProgramData\obs-studio\plugins\`. Sprawdź obecność `bin\64bit\obs-region-capture.dll` oraz 15 plików `.ini` w `data\locale`, a następnie uruchom ponownie OBS. Jeśli jest dostępny, można użyć instalatora `Region_Capture_Setup_v1.0.1.exe`.

Przy aktualizacji własnej kompilacji zastąp zarówno DLL, jak i wszystkie 15 plików językowych w `obs-region-capture\data\locale\` plikami z tego samego pakietu źródeł. Po wymianie samej DLL nowe elementy nie będą miały tłumaczeń. Dołączony skrypt `Install-Windows.ps1` instaluje oba zestawy.

**Wymagania:** OBS Studio 32 lub nowszy (64-bit). Starsze wersje OBS nie mogą wczytać wtyczki.

**SmartScreen:** Instalator i plik DLL nie mają podpisu cyfrowego, więc Windows SmartScreen może wyświetlić ostrzeżenie. Pobieraj pliki wyłącznie z oficjalnych GitHub Releases i porównaj wartości SHA256 z `SHA256SUMS.txt`.

**Odinstalowanie:** Wersja z instalatorem: zamknij OBS i odinstaluj „Region Capture (OBS Plugin)” w Ustawienia > Aplikacje systemu Windows. Wersja ZIP: zamknij OBS i usuń folder `C:\ProgramData\obs-studio\plugins\obs-region-capture`. Usuwany jest tylko folder Region Capture; OBS, inne wtyczki i kolekcje scen pozostają bez zmian.

## Użycie

Dodaj Region Capture do źródeł OBS i otwórz Właściwości. Kliknij **Przeciągnij, aby zaznaczyć obszar** i zaznacz prostokąt w docelowym oknie. Zakończ wybór zielonym znacznikiem ✓ lub Enter; anuluj przyciskiem anulowania, ×, prawym przyciskiem myszy lub Esc.

Opcja **Zastosuj obszar przechwytywania natychmiast** określa moment zastosowania.

- **Wyłączona (domyślnie):** ✓ wraca do właściwości. Sprawdź nowy obszar w podglądzie u góry i kliknij **OK** w tym oknie, aby zastosować. Anuluj, Esc lub zamknięcie właściwości odrzuca niezastosowaną propozycję.
- **Włączona:** ✓ natychmiast stosuje obszar i zamyka właściwości zwykłą akcją OK w OBS.

Opcja jest zapisywana dla każdego źródła. Właściwości Region Capture mają antracytowe tło, nagłówek i ramkę podglądu; pozostałe źródła zachowują motyw OBS. Przed zastosowaniem propozycja jest widoczna tylko we właściwościach, nie w wyjściu źródła. Nie ma osobnego okna potwierdzenia.

Podczas sprawdzania współrzędne są widoczne nad podglądem; pola liczbowe są ukryte, a przycisk wartości domyślnych nieaktywny. Ponowne przeciągnięcie zastępuje propozycję. Metodę przechwytywania, kursor i obraz zastępczy można zmieniać jak wcześniej; podgląd uwzględnia ustawienia. **Anuluj** odrzuca propozycję i przywraca ustawienia z momentu otwarcia właściwości. Wyczyszczenie zaznaczenia odrzuca propozycję, zeruje cel i współrzędne, zachowując obraz zastępczy. Poza sprawdzaniem pola liczbowe działają bezpośrednio.

## Obraz zastępczy

Wybierz lokalny plik PNG/JPEG. Obraz pojawia się przed wyborem, po jego wyczyszczeniu, gdy pierwotne okno jest zminimalizowane lub zamknięte albo gdy zmieni się jego tytuł lub klasa (np. po odłączeniu karty przeglądarki). Chwilowe przerwy dają przezroczysty obraz. Rozmiar i położenie ustaw w OBS; są zapisywane niezależnie od przechwytywania. Usunięcie ustawienia nie usuwa pliku.

## Ograniczenia

Nie ma trybu przechwytywania obszaru pulpitu. Inne źródła przechwytywania ekranu w OBS mogą nadal pokazywać pulpit. Zmiana tytułu okna, minimalizacja i niektóre gry mogą przerwać przechwytywanie. Wycięcie nie skaluje się proporcjonalnie przy zmianie rozmiaru okna. Przed transmisją wykonaj próbne nagranie lokalne.

- **Po ponownym uruchomieniu:** Jeśli uruchomisz ponownie tylko OBS, a okno docelowe pozostanie otwarte, przechwytywanie zostanie wznowione. Po ponownym uruchomieniu aplikacji docelowej lub systemu Windows przechwytywanie nie jest przywracane automatycznie (obraz zastępczy lub przezroczystość) — wybierz obszar ponownie. Nigdy nie zostanie pokazane inne okno.
- **Okna o tym samym tytule:** OBS wyszukuje okna po tytule, klasie i pliku wykonywalnym, a nie po unikalnym identyfikatorze. Jeśli otwarte jest inne okno o dokładnie takim samym tytule, wybór zostanie odrzucony lub obraz pozostanie przezroczysty, dopóki nie zostanie tylko jedno okno. Gdy obraz jest ukryty, na górze właściwości źródła wyświetla się ostrzeżenie z instrukcjami.
- Nie można wybrać ukrytych okien, np. znajdujących się na innych pulpitach wirtualnych.
- **Metoda przechwytywania:** Tryb automatyczny preferuje WGC, gdy OBS udostępnia tę metodę; w przeciwnym razie pozostaje automatyczny wybór OBS (zwykle BitBlt). Czarny obraz nie jest niezawodnie rozpoznawany jako błąd. W razie problemów wybierz ręcznie BitBlt lub WGC. Niektóre wersje Windows pokazują żółtą ramkę podczas używania WGC. Istniejące źródła przechwytywania okna/gry zachowują własne ustawienia.
- **Dźwięk nie jest przechwytywany.** W razie potrzeby dodaj osobno źródło dźwięku OBS (np. Przechwytywanie dźwięku aplikacji).
- **Przechwytywanie kursora** zmienia też ustawienie kursora istniejącego źródła przechwytywania gry/okna, które Region Capture ponownie wykorzystuje; zmiana pozostaje po usunięciu Region Capture.
- Wybór obszaru jest niemożliwy, jeśli prostokąt obejmujący wszystkie monitory przekracza 40 milionów pikseli.

## Licencja

Bezpłatne oprogramowanie open source z kodem źródłowym i treścią licencji GNU GPL wersja 2. Nie jest to oficjalny produkt ani projekt wspierany przez OBS Project. Zachęcamy do weryfikacji tłumaczeń.

Copyright (C) 2026 ninniku4410. Udostępniane na licencji GNU GPL w wersji 2 lub (według uznania) dowolnej późniejszej, bez żadnej gwarancji. Wszystkie pakiety zawierają kompletny odpowiadający kod źródłowy, w tym skrypty kompilacji i pakowania oraz skrypt instalatora (`installer.iss`). Jedynymi komponentami zewnętrznymi są libobs z OBS Studio (GPL-2.0-or-later), Qt 6 dostarczane z OBS i środowisko uruchomieniowe Microsoft Visual C++; instalator utworzono w Inno Setup.


## Wsparcie rozwoju

Wszystkie funkcje Region Capture są bezpłatne, niezależnie od darowizn. Jeśli chcesz wesprzeć rozwój projektu, zobacz [dobrowolne wpłaty](../SUPPORT.md). Wpłaty nie odblokowują funkcji ani nie zapewniają priorytetowego wsparcia.

[English reference (full documentation)](../README.md) · [LICENSE](../LICENSE)
