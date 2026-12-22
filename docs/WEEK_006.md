# Tydzień 6 — LZO1X i bazowe mipmapy

Status: ODEBRANE. Wykonano: 2026-11-23. Autor: ChatGPT (Codex).

## Implementacja

native/lzo.hpp to własny ograniczony dekoder standardowej gramatyki LZO1X: literały, rozszerzenia długości, nakładające się kopie wstecz, różne klasy dopasowań, trailing literals i dokładny koniec strumienia. Sprawdza wejście, wyjście i odległość przed odczytem/kopiowaniem; limit wyjścia to 4 MiB. Nie skopiowano implementacji upstream ani biblioteki GPL.

Framing Fable uwzględnia nagłówek u16/u32, sekwencję chunków, wariant stored i trzy RAW bajty na końcu regionu. Starszy opis LIONHEAD_LZ.md sugerował dopełnianie zerami, jednak nowsze TEXTURE.md i rzeczywiste bajty archiwum pokazują zapisany ogon, często niezerowy. Zachowanie oryginalnego ogona potwierdzono przez niezależne dekodowanie 394 baz.

loadTexture używa bazy, gdy mieści się w limicie. Dla dużych obrazów zachowuje dotychczasowy bezpośredni odczyt mniejszego surowego mipu. Tryb loadRaw pozostawiono do porównania z niezależnym czytnikiem Java; błędy C++ nie uruchamiają fallbacku. Java/HostOnly nie otrzymała drugiej implementacji LZO.

## Odbiór na Huawei VNS-L21, API 29

Oddzielnie ARMv7 i ARM64, z przywróceniem ARM64 i zachowaniem danych:

- Wszystkie 394 tekstury w podglądzie i wszystkie 394 bazowe mipmapy. Cztery wcześniej brakujące tekstury rysują się bez błędu GL, także po odtworzeniu Activity.
- 394 surowe bazy: CRC32 zgodne z niezależnym lzokay 2.1.0. RGBA wszystkich 394 podglądów i 394 baz: CRC32 zgodne z Pillow po niezależnej dekompresji. Wyniki obu ABI są zgodne.
- Poprzednie 390 surowych mipów nadal bezpośrednio zgodne bajtowo z Java; 1302 kontrole etapu 5 nadal przechodzą.
- Po 1647 kontroli LZO/framingu. Wśród nich 85 oryginalnych, syntetycznych wzorców z niezależnego kompresora lzokay i ich ucięcia; dane losowe, powtarzalne, duże dystanse i długości do 65536 B.
- Dodatkowo po 2000 deterministycznych losowych strumieni, z ograniczonym rozmiarem wejścia i wyjścia. To próba stabilności; nie dowód kompletnego pokrycia ani test z sanitizerem.
- Testy znanych literałów, nakładających się kopii, odwołań przed buforem, nadmiaru/braku wyjścia, braku EOS, bajtów po EOS, obu nagłówków, wielu chunków, stored, niezerowego ogona i ucięć framingu. Multi-chunk/stored potwierdzono na danych syntetycznych; badany frontend używa pojedynczego skompresowanego chunka.
- Nadal przechodzą 6 testów Python i istniejące testy dekodera Java.

Naprawiono błąd agregacji raportu testowego: porównywał sąsiednie tryby jednego ABI zamiast całych wyników ARM32/ARM64. Po poprawce ponowiono pełny scenariusz. Nie była to rozbieżność dekodera.

## Powtórzenie i zależności

```powershell
python -m pip install --target build/lzo-oracle -r tests/requirements-lzo.txt
./build-android.ps1
./build-device-tests.ps1
./test-native-textures.ps1
```

lzokay 2.1.0 (MIT) jest wyłącznie lokalnym narzędziem testowym. Jego kod i moduł binarny nie są pakowane w aplikacji. Generator zapisuje 85 syntetycznych, niepochodzących z gry wzorców do osobnego APK testowego. Do samych testów tekstur potrzebne jest również Pillow. Aplikacja użytkowa nie zawiera danych gry.

Dowody: evidence/week-006-device.json, week-006-oracle.json, week-006-apk.json i week-006-sources.json. Raport obejmuje sumy źródeł, APK i wygenerowanego korpusu, bez numeru seryjnego urządzenia. Zachowano wcześniejsze dowody etapów 2 i 5.

## Granice i dalsza praca

Potwierdzono frontend.big, nie wszystkie tekstury świata ani tekstury wieloklatkowe. Nie deklarujemy zgodności każdego wydania gry, pełnej walidacji SAF ani odporności na każde uszkodzone wejście. Test GL potwierdza rysowanie, nie zgodność screenshotów z oryginalną grą. Nie ma świata ani rozgrywki; nie jest to benchmark FPS. Kolejne prace: inwentaryzacja fragmentu prologu i rozwiązanie zależności analizy funkcji.
