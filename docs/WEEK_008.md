# Tydzień 8 — pierwszy warunek zadania i zmiana stanu

Status: ODEBRANE w zakresie minimalnego kontraktu. Wykonano: 2026-11-23. Autor: ChatGPT (Codex).

## Odzyskana reguła

Związek z rzeczywistym zadaniem:

- Q_NewOakValeIntro rejestruje binding NOVI_LiveFather przez callback 0x00DAC2C0.
- Callback tworzy zachowanie z vtable 0x012D8388; slot 1 wskazuje 0x00DB86B0.
- W tej funkcji początkowy dialog jest pomijany, gdy bajt w obiekcie zadania pod offsetem +0x52 jest niezerowy.
- Ścieżka początkowej rozmowy wskazuje nazwę CS_OAKVALE_INTRO_FATHER przy wywołaniu interpretera scen 0x00CBFB7D. Po następnych wywołaniach silnika zapisuje 1 w +0x52.

Natywna implementacja native/prologue.hpp zachowuje tę małą regułę: 0 wymaga wejścia do początkowej rozmowy; osiągnięcie wskazanej granicy zapisu zmienia 0 na 1; istniejący niezerowy bajt pomija tę ścieżkę i zachowuje swoją wartość. W szczególności 2 lub 255 nie jest po cichu normalizowane do 1.

Wejście reachedCommitBoundary oznacza wyłącznie, że wykonanie dotarło do oryginalnego miejsca zapisu. Nie oznacza odtworzonego zdarzenia „dialog zakończony sukcesem”. Nie wywnioskowano jeszcze, jak przerwanie sceny, anulowanie skryptu i harmonogram doprowadzają do tego miejsca. Nie implementowano pełnego zachowania ojca.

## Wzorzec Windows

tools/windows-father-oracle.cpp to osobny, natywny program x86 Windows. Weryfikuje SHA-256 całego wskazanego EXE, odczytuje z niego dwa oryginalne fragmenty i wykonuje je w prywatnej stronie pamięci:

| Fragment | Adres | Długość | Co obserwujemy |
|---|---|---:|---|
| Bramka początkowej rozmowy | 0x00DB878A | 14 B | wybór ścieżki dla każdego bajtu stanu |
| Zapis po wskazanych wywołaniach sceny | 0x00DB891E | 7 B | zmiana bajtu +0x52 na 1 |

Wyjścia warunku i koniec zapisu wracają przez własne stuby testowe. Stubów nie ma wewnątrz badanych oryginalnych fragmentów. Żadne inne instrukcje z gry nie są wykonywane. Otoczenie obiektów wypełnia wzorzec kontrolny; program sprawdza, że bramka nie zmienia danych, a zapis nie narusza sąsiednich bajtów ani obiektu zachowania. Strona jest zapisywalna podczas przygotowania, a wykonywalna tylko do odczytu podczas próby.

Nie uruchomiono Fable.exe jako całej gry, jego pełnej funkcji ojca ani oryginalnych wywołań scen, animacji i kamery. Nie użyto emulatora jako wzorca Windows. Wzorzec dotyczy faktycznego wykonania dwóch bloków na x86 Windows z kontrolowanym otoczeniem.

Obsługiwana tożsamość EXE: 41dc91090ae853715ac06d2e9fc96e5d545381d197ed55d624c642f34509ac10. Inna tożsamość jest odrzucana przed wykonaniem jakiegokolwiek kodu z gry. Oryginalne bajty nie są zapisane w źródłach ani dystrybuowane. APK użytkowe zawiera wyłącznie własny C++; APK testowy zawiera tabelę obserwacji, nie instrukcje x86 gry.

## Odbiór na Huawei

512 wejść: wszystkie 256 wartości bajtu × zatrzymanie przed zapisem / osiągnięcie granicy zapisu. Wyniki oryginalnych bloków Windows zapisano jako tabelę obserwacji, bez obliczania wartości oczekiwanych nową implementacją.

NativeQuestRules/quest-jni.cpp uruchamia tę samą regułę w skompilowanym C++ na Huawei VNS-L21, API 29. ARMv7 i ARM64: po 512 zgodnych wyników obejmujących wybór ścieżki, końcowy bajt i wybór ścieżki przy ponownym wejściu. Przeszła również próba sekwencyjna: przed granicą bajt pozostaje 0, po granicy jest 1, kolejne wejście pomija początkową rozmowę. Ujemna i zbyt duża wartość wejściowa JNI są odrzucane.

Wykryto i poprawiono różnicę końców linii tabeli: pierwszy zapis Windows używał CRLF, podczas gdy suma była liczona z LF. Wartości 512 przypadków były zgodne; poprawiono właściciela formatu, wymuszając LF i licząc sumę z faktycznie zapisanego pliku. Po poprawce ponowiono pełny scenariusz obu ABI i niezależne testy zasobów. Kontrola sumy tabeli jest obowiązkowa.

Nadal przechodzą testy WAD, LZO, 394 tekstur i 12 testów Python. Po próbach przywrócono instalację ARM64 bez usuwania danych. To test fragmentu logiki; nie jest benchmarkiem FPS ani dowodem grywalnej sceny.

## Powtórzenie

```powershell
./analyze-prologue.ps1 -Addresses '0x00DAC2C0','0x00DB86B0' -ReportName ghidra-father
./verify-father-rule.ps1
./build-android.ps1
./build-device-tests.ps1
./test-native-textures.ps1
python -m unittest discover -s tests
```

Test Windows korzysta z istniejących Visual C++ x86 Build Tools i Windows SDK. Skrypt ustawia INCLUDE/LIB/PATH tylko na czas próby i odtwarza poprzednie wartości. build-device-tests.ps1 uruchamia go automatycznie przed pakowaniem wzorca.

Dowody: evidence/week-008-windows.json, week-008-device.json, week-008-oracle.json, week-008-analysis.json, week-008-apk.json, week-008-sources.json. Raporty zawierają tożsamości bloków, tabeli, narzędzia i APK oraz ograniczenia. Surowe dekompilacje pozostają w ignorowanym build.

## Przegląd wykonalności

Potwierdzono pierwszą ścieżkę od realnego bindingu zadania i oryginalnych instrukcji do zgodnej reguły ARM. Można badać następne małe warunki z niezależnym wzorcem, zamiast zgadywać zachowanie. Nadal trzeba odtworzyć interfejs silnika, coroutines, zdarzenia dialogów, kolejne podzadania i trwałość stanu. Badana reguła nie ustanawia zgodności pełnego questa ani gotowości pozostałej kampanii.

Następny etap: ogólne zapisywanie i powtarzanie sekwencji wejść ze stanami po każdym kroku. Samo porównanie tabeli oraz zakodowana trzyetapowa próba nie zastępują narzędzia replay z tygodnia 9.
