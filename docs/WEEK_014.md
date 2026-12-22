# Tydzień 14 — struktura kontenera poziomu LEV

Status: ODEBRANE dla struktury LEV; 2026-11-23.

Zakres: tylko odczyt i walidacja granic sekcji. Siatka komórek, przeszkody oraz węzły
nawigacji pozostają nierozkodowanymi payloadami. Nie renderujemy jeszcze terenu Fable.

## Implementacja

`level_inventory.py` odczytuje strukturalne metadane LEV z oryginalnego WAD, bez
rozpakowywania instalacji. Wersja C++ jest w `native/level.hpp`; produkcyjny JNI
`NativeWorldBank.inspectLevel` przyjmuje bufor LEV i zwraca opis JSON.
`NativeWorldBank.read` pozostaje ograniczonym czytnikiem wpisu WAD.

Obsługiwany profil: little endian, nagłówek LEV 25 B / wersja 6404, wersja mapy 8,
podwersje 8 i 9 oraz wersja komórek 3. Mapowy bajt przy +25 jest zachowany jako
`map_header_tag` — jego wartość 34 nie jest używana jako długość 22-bajtowego nagłówka.
UID 64-bit jest zwracany jako ciąg dziesiętny, bez utraty precyzji JSON.

| Zakres | Sposób wyznaczenia granic |
| --- | --- |
| Nagłówki | stałe 25 B + 22 B dla wskazanego profilu |
| Tablica 256 motywów podłoża | 256 × (128 B + u32), 33 792 B |
| Metadane komórek | u32 cellVersion + u32 themeCount |
| Paleta | 33 792 B, zawartość opaque |
| Dodatkowe pole podwersji 9 | u32, nieobecne w podwersji 8 |
| Nazwy motywów dźwiękowych | themeCount−1 ciągów, każdy poprzedzony u32 długości |
| Siatka komórek | (width+1) × (height+1) × 21 B |
| Dane po siatce | od końca siatki do obsOffset z nagłówka, opaque |
| Blok przeszkód | obsOffset..navOffset; jego pierwsze u32 musi odpowiadać całej długości bloku |
| Katalog nawigacji | zapisany absolutny navDirEnd oraz liczba nazw i absolutnych offsetów |
| Payloady nawigacji | kolejny offset lub EOF; pierwsze u32 bloku musi wskazywać ten sam absolutny koniec |

Katalog nawigacji musi skończyć się dokładnie przy navDirEnd. Payloady muszą następować
bez luk i nakładania, mieć wersję 8 i końcowy znacznik `0xACBDEF12`.
Pusty katalog jest poprawny wyłącznie wtedy, gdy kończy plik.
Nie szukamy kolejnej sekcji przez skanowanie znaków ani nie dobieramy jej długości
do oczekiwanego wyniku. Każdy bajt pliku należy do jednego kolejnego zakresu;
zakresy o zerowej długości są jawne.

## Granice bezpieczeństwa

Najwyżej 8 MiB na LEV, wymiary 0..4096, 1..1024 motywów, 0..256 sekcji
nawigacji i 1..4096 B na nazwę. Niepoprawny/nieobsługiwany profil jest błędem,
bez automatycznego zgadywania wariantu. Zakresy sprawdzamy przed dostępem do bufora;
rozmiar siatki jest liczony w 64 bitach. Nazwy muszą być drukowalnym ASCII,
nazwy sekcji unikalne, a offsety i końce zgodne z rozmiarem pliku.
JNI odrzuca null i zbyt duży bufor przed kopiowaniem do C++.

To nie jest parser semantyki przeszkód ani całego navmesha. Poprawny framing
nie dowodzi poprawności wszystkich pól znajdujących się w środku payloadu.

## Porównanie źródeł i danych

Layout zestawiono z `LEV_WRITER.md`, `LEVEL_CONTAINER_INDEX.md` i framingiem
opisanym w `NAVIGATION.md` przypiętego FableDecomp
`3a03a83e406951c6c3d87b0ba03946b02676ad71`, a następnie sprawdzono na własnej instalacji.
`tools/audit_levels.py` pobiera z tego commita `tools/lev_rw.py` wyłącznie do
ignorowanego katalogu build i porównuje niezależną implementację prefixu/siatki
z naszym parserem. Kod upstream nie jest dołączany do aplikacji.

Wszystkie **398/398** oryginalnych LEV przeszły własną kontrolę framingu.
Rozmiary map, UID, podwersje, liczby motywów i komórek oraz początki/długości
siatek zgodziły się z niezależnym czytnikiem. Ten czytnik nie sprawdza semantyki
naszych sekcji nawigacji — raport nie przedstawia takiego porównania jako wykonanego.

## Wybrane mapy StartOakVale

| Mapa | Rozmiar pliku (B) | Wymiary | Siatka: początek / długość (B) | obsOffset / navOffset | Sekcje nav |
| --- | ---: | --- | --- | --- | ---: |
| West | 1 545 850 | 128×224 | 69 182 / 609 525 | 698 419 / 732 220 | 3 |
| East | 451 313 | 96×128 | 68 812 / 262 773 | 340 033 / 373 834 | 2 |
| MemorialGarden | 306 489 | 96×96 | 68 755 / 197 589 | 272 680 / 306 481 | 0 |

Ogród ma pusty TNG, lecz LEV zawiera 9409 rekordów komórek. Brak obiektów
nie oznacza pustego terenu. Payload siatki nie jest jeszcze zamieniany w wysokości.

## Testy i odtworzenie

Testy Python obejmują oba warianty podwersji, pusty/jedno-/dwusekcyjny katalog,
UID 2^64−1, pokrycie pliku oraz uszkodzone długości, offsety, wersje, nazwy,
zakończenia bloków i ucięcia na granicach zakresów.

`NativeLevelChecks` wywołuje produkcyjny JNI dla sztucznych plików obu podwersji
i oryginalnych trzech map. Porównuje wszystkie pola JSON z manifestem hosta,
SHA-256 całego pliku i każdego zakresu, ciągłość zakresów oraz pełne pokrycie EOF.
Uszkodzone pliki muszą zgłaszać IOException. Manifest w APK testowym zawiera tylko
metadane i sumy, bez oryginalnych komórek lub kodu gry.

Polecenia:

```
python level_inventory.py ../data build/levels/expected.json
python tools/audit_levels.py
python -m unittest discover -s tests
./build-android.ps1
./build-device-tests.ps1
./verify-device.ps1 -ReportPath build/levels/device.json
```

Wynik odbioru: **23 testy Python**, **398/398 plików LEV** w audycie hosta
i po **398 kontroli natywnego parsera na ARMv7 i ARM64 Huawei** dla trzech map
prologu i sztucznych danych. Przeszły dotychczasowe próby tekstur/Pillow/lzokay,
WAD, replay, symulacji, metryk i natywnej sceny GL. Końcowy raport zachowuje pełne
zagnieżdżenie list sekcji; przekroczenie limitu serializacji jest teraz błędem.
Sumy APK, testów, zakresów i źródeł znajdują się w `docs/evidence/week-014-*.json`.
Telefon pozostawiono z ARM64.

Następny pakiet: dekodowanie wysokości i podział terenu na fragmenty, z porównaniem
wartości odniesienia przed integracją z rendererem.
