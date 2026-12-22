# Tydzień 11 — natywna symulacja ze stałym krokiem

Status: ODEBRANE dla testowej symulacji; 2026-11-23.
Wyniki urządzenia: `docs/evidence/week-011-device.json`.
Zakres: ruch syntetyczny w produkcyjnym JNI i ekranie Androida; bez fizyki i świata gry.

## Co działa

`native/simulation.hpp` przechowuje zegar, akumulator, poprzednią i aktualną pozycję
oraz liczniki kroków i odrzuconego czasu. Każdy krok C++ przesuwa punkt ze stałą
prędkością `(3, -1.5, 0.75)` jednostek świata na sekundę.

`NativeSimulation` jest właścicielem pojedynczej sesji JNI. Java przekazuje wyłącznie
monotoniczny znacznik czasu w nanosekundach, nie oblicza kroków ani pozycji.
Wywołania i zamknięcie są synchronizowane, zamknięcie jest idempotentne, a dostęp
po zamknięciu jest odrzucany. Dwie sesje mają niezależny stan.

W menu aplikacji przycisk **Sprawdź ruch 30 / 60 FPS** otwiera `SimulationActivity`.
Choreographer dostarcza czas; przełącznik ogranicza częstotliwość prezentacji i wywołań JNI.
Widoczny punkt korzysta z interpolowanej pozycji natywnej. Rysowanie jest prostym Canvas,
nie rendererem świata OpenGL. Zawijanie punktu na ekranie nie zmienia pozycji symulacji.

Po schowaniu ekranu usuwamy callback Choreographer i resetujemy kotwicę czasu.
Wznowienie zachowuje pozycję, ale nie nadrabia czasu spędzonego w tle.
Zniszczenie Activity zamyka sesję natywną.

## Kontrakt czasu i przeciążenia

- Stały krok to `1/60 s`, niezależnie od liczby klatek prezentacji.
  Akumulator przechowuje całkowite `elapsedNanoseconds * 60`; jeden krok kosztuje
  miliard takich jednostek. Nie zaokrąglamy pojedynczego kroku do 16 666 667 ns.
- Pierwsza klatka ustala kotwicę bez ruchu. Ten sam czas nie wywołuje dodatkowego kroku.
  Czas ujemny lub cofnięty jest błędem i nie zmienia zegara.
- Przyjmujemy najwyżej 250 ms różnicy czasu i wykonujemy najwyżej osiem kroków na klatkę.
  Nadmiar pełnych kroków odrzucamy, pozostawiając część ułamkową do interpolacji.
  Osobno raportujemy liczbę odrzuconych kroków i nanosekund obciętych przez limit 250 ms.
  Liczniki diagnostyczne nasycają się zamiast zawijać.
- Interpolacja pokazuje pozycję między poprzednim a aktualnym krokiem; nie modyfikuje
  stanu symulacji. Reset zegara zeruje ułamek i zrównuje obie pozycje prezentacji.
- Biblioteka aplikacji jest kompilowana bez fast-math i kontrakcji FMA,
  zgodnie z kontraktem liczb z etapu 10.

Są to jawne zasady portu, nie odzyskany harmonogram oryginalnego silnika.
Przy przeciążeniu świadomie odrzucamy czas zamiast tworzyć rosnącą kolejkę zaległych
kroków. Równość ruchu przy różnych FPS dotyczy przebiegów mieszczących się w tych limitach.

## Weryfikacja

`NativeSimulationChecks` w osobnym APK testowym wywołuje produkcyjny JNI.
Przez dziesięć sekund wprowadzonego czasu bada harmonogramy 30, 60, 120 i 144 FPS.
Oczekiwane 600 kroków wynika z czasu i częstotliwości; oczekiwana pozycja `(30,-15,7.5)`
wynika niezależnie z prędkości, z tolerancją 0.001 na akumulację binary32.
Końcowe stany poszczególnych harmonogramów muszą być identyczne bitowo w obrębie ABI.

Dodatkowo: nierówne odstępy klatek, przełączenie 30→60 FPS po pięciu sekundach,
granica pierwszego kroku, duplikat/cofnięcie/ujemny czas, interpolacja, pauza,
sekundowy zastój, brak długu po przeciążeniu, zamknięcie i niezależne sesje.
Sekundowy zastój ma wykonać osiem kroków, odrzucić siedem oraz obciąć 750 ms.

`SimulationScreenChecks` otwiera rzeczywiste Activity, czeka na callbacki i rysowanie,
naciska oba przyciski FPS, zasłania ekran innym Activity i potwierdza brak callbacków
w pauzie. Następnie sprawdza wznowienie i zamknięcie sesji przy zniszczeniu Activity.
Nie traktujemy tej próby jako pomiaru osiągniętych FPS telefonu.

Odtworzenie: `./verify-quest-replay.ps1` buduje oba APK i uruchamia wszystkie kontrole
na ARMv7 i ARM64 Huawei. `verify-device.ps1` wymaga także raportów symulacji oraz jej ekranu.
Same testy na już zbudowanych APK: `./verify-device.ps1`.

## Wynik odbioru

Na Huawei VNS-L21 przeszło po **68 522 kontrole symulacji** i **16 kontroli ekranu**
na ARMv7 oraz ARM64. Wszystkie harmonogramy dały 600 kroków i pozycję
`(29.999828338623047, -14.999914169311523, 7.499957084655762)` po 10 sekundach.
Stan końcowy był identyczny również pomiędzy ABI.

Przeszły także 19 testów Python, ponowne porównanie 1107 transformacji PC/ARM
na obu ABI, dotychczasowe kontrole BIGB/WAD/LZO/GL, niezależne porównania tekstur
z Pillow/lzokay oraz pięć scenariuszy replay oryginalnej reguły ojca.
APK i APK testowy są powiązane sumami SHA-256 z raportem; telefon pozostawiono z ARM64.

## Dalsza praca

Następny pakiet roadmapy to pomiary czasu klatek, CPU, pamięci i I/O oraz pełniejsze
sprawdzenie pauzy i utraty kontekstu GL. Ruch testowy nie steruje postacią Fable,
nie uruchamia questów, animacji ani kolizji.
