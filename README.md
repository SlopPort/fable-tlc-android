# SlopPort

Projekt natywnego portu Fable: The Lost Chapters na Androida. Autor: **[SlopPort](https://github.com/SlopPort)**. Kod i dokumentację przygotowują modele LLM: ChatGPT (Codex) i Claude. Dane gry, identyfikatory urządzeń i dane osobowe nie trafiają do repozytorium.

## Cel nadrzędny

**Działający, grywalny natywny port Fable TLC na Androida**, jako APK z osobno dodawanymi plikami Windows, zoptymalizowany pod słaby sprzęt. Kryteria ukończenia: [GOAL.md](GOAL.md). Cel pozostaje otwarty do spełnienia tych kryteriów.

Szczegółowy plan: [208 tygodni + 52 tygodnie rezerwy](docs/ROADMAP_208_WEEKS.md). Każdy tydzień zawiera TODO i test odbioru; jest to szacunek nakładu, nie obietnica terminu.

Bieżący status realizacji tygodni: [PROGRESS.md](PROGRESS.md). Raport narzędzi: [tydzień 1](docs/WEEK_001.md).

## Stan bieżący — 2026-12-22

- Port ma działający świat, walkę, scenki i kampanię. Automatyczny bot przechodzi 20 z 20 etapów głównej kampanii na telefonie Redmi Note 8. Bot przeskakuje między regionami; przejście całej fabuły pieszo nie było jeszcze sprawdzone.
- Opis kroków i otwarte sprawy: [docs/HANDOFF_CLAUDE.md](docs/HANDOFF_CLAUDE.md), skrót w [PROGRESS.md](PROGRESS.md).
- Dokumenty odwołują się do zrzutów i logów z `docs/evidence`. Nie ma ich w repozytorium, bo zawierają obrazy z gry i zajmują kilka GB.

## Podziękowania i źródła

- **[FableDecomp](https://github.com/BuffJesus/FableDecomp)** (licencja MIT): korzystaliśmy z nazw funkcji i pól, schematów definicji, opisów formatów plików i dokumentacji silnika. Bardzo nam pomogło.
- Pełna lista i treść licencji: [THIRD_PARTY.md](THIRD_PARTY.md).
- Fable: The Lost Chapters należy do swoich właścicieli. To nieoficjalny projekt; repozytorium nie zawiera gry, potrzebna jest własna legalna kopia.

## Stan z 2026-11-23 (historyczny)

Działa aplikacja Android z wyborem katalogu instalacji lub `data` przez Storage Access Framework. Pliki Windows użytkownik dodaje osobno; APK nie zawiera gry. Odczyt odbywa się w wątku roboczym, przez deskryptory, bez importowania całych archiwów do RAM.

Zbudowano i zainstalowano na Huawei VNS-L21 (Android API 29) **natywny APK z bibliotekami ARM64 i ARMv7**. Indeks GBANK, wybór mipmapy, LZO1X/framing i BGRA/DXT1/DXT3 działają w C++ i zasilają podgląd OpenGL ES 2. Wszystkie 394 tekstury frontendu, w tym cztery wcześniej brakujące, działają dla obu ABI. Porównano 394 bazowe mipy z niezależnym LZO i Pillow, a poprzednie 390 surowych mipów nadal zgadza się bajtowo z Java. Potwierdzono rysowanie i odtworzenie ekranu czterech nowych tekstur. Nie ma jeszcze świata ani rozgrywki.

`native/bigb.cpp` jest skompilowany i przetestowany przez JNI na Huawei. Kompilator NDK działa w obecnej sesji; wcześniejsza odmowa dotyczyła poprzedniego środowiska. verify-device.ps1 sprawdza oba ABI i przywraca ARM64, zachowując dane i ustawienia. Raport: docs/WEEK_002.md.

Nowy czytnik WAD w C++ odczytuje dane świata bez rozpakowania całego archiwum. Na obu ABI zweryfikowano 796 nazw i sześć plików prologu, po 30 kontroli WAD. Inwentaryzacja StartOakVale obejmuje 980 obiektów, 194 bindingi i 183 rozwiązywane definicje. Wybrano scenę z żywym ojcem przed atakiem; pełne zachowanie zadania nie jest jeszcze odtworzone. Raport: docs/WEEK_007.md.

Odtworzono pierwszą małą regułę tego zadania: bramkę początkowej rozmowy i zapis bajtu stanu. Oryginalne dwa bloki wykonano w osobnym procesie x86 Windows, a 512 obserwacji porównano z C++ na Huawei w obu ABI. Nie uruchomiono całej rozmowy ani oryginalnego silnika Windows. Raport: docs/WEEK_008.md.

Działa też wersjonowany replay tej reguły: pięć scenariuszy i 31 kroków, po trzy identyczne powtórzenia na Windows, ARMv7 i ARM64. Stan przechodzi między krokami wewnątrz kodu natywnego. Raport porównuje każdy krok i wskazuje pierwszą rozbieżność. To zdarzenia granic kodu, nie nagranie sterowania ani pełnej rozmowy. Raport: docs/WEEK_009.md.

## Budowanie

Sprawdzona konfiguracja: JDK 8 do kompilacji klas aplikacji i JDK 21 dla narzędzi SDK (D8/podpisywanie), Android SDK, build-tools 35.0.1, platform android-35 i NDK 27.2.12479018. Parametry można nadpisać, w tym kompilator parametrem -Javac. Builder zatrzymuje pakowanie przy wewnętrznej awarii javac nawet z kodem wyjścia 0. Skrypt nie pobiera zależności i używa lokalnego klucza testowego SlopPort AI w ignorowanym katalogu build.

```powershell
./build-android.ps1                 # ARM64 + ARMv7, wymaga działającego NDK
./build-android.ps1 -HostOnly       # tylko host Android i podgląd katalogów Java
python ./audit_bigb.py ../data      # niezależna walidacja indeksów
python -m unittest discover -s tests
./test-textures.ps1                # JDK + Python/Pillow, porównanie dekoderów
python -m pip install --target build/lzo-oracle -r tests/requirements-lzo.txt # tylko narzędzie testowe
./build-device-tests.ps1           # osobny APK testowy
./verify-device.ps1                # produkcyjny JNI ARMv7/ARM64 na Huawei
./test-native-textures.ps1         # test urządzenia + porównanie z Pillow dla obu ABI
python world_inventory.py ../data --output build/prologue-inventory.json
python level_inventory.py ../data build/levels/expected.json
python tools/audit_levels.py        # porównanie prefixu/siatki LEV z przypiętym upstream
./analyze-prologue.ps1             # lokalna Ghidra/JDK 25; analiza bez uruchamiania EXE
./verify-father-rule.ps1           # dwa oryginalne bloki w osobnym procesie x86 Windows
./verify-quest-replay.ps1          # scenariusze -> Windows -> oba ABI Huawei -> porównanie
./verify-coordinates.ps1           # macierze oryginalnego PC -> C++ na obu ARM Huawei
```

APK: `build/android/SlopPort.apk`. W aplikacji wybierz katalog zawierający oryginalne archiwa `.big`. Alternatywna ścieżka testowa ADB: `/sdcard/Android/data/org.slopport.fable/files/Fable/`, następnie przycisk sprawdzania danych ADB. Po znalezieniu `frontend.big` przycisk **Pokaż tekstury Fable / OpenGL ES** otwiera tło gry; **Wybierz teksturę** udostępnia listę zasobów. Numer urządzenia przekazuj do `adb -s` lokalnie; nie zapisuj go w raportach.

Ekran swobodnego chodzenia wymaga również oryginalnego `Fable/data/CompiledDefs/script.bin`, obok `names.bin` i `game.bin`. Plik zawiera dane scen; APK nie zawiera tych danych.

Rozszerzony test urządzenia wymaga również oryginalnego `FinalAlbion.wad` w `Fable/data/Levels/` we wskazanym katalogu aplikacji. APK testowy zawiera wyłącznie sumy i liczniki oczekiwanych plików, nie pliki świata. build-device-tests.ps1 przyjmuje -GameData dla innego położenia instalacji.

APK testowy zawiera też tabelę 512 wyników reguły rozmowy, odczytaną z próby Windows. Nie zawiera kodu x86 gry. Jego budowa wymaga istniejących Visual C++ x86 Build Tools i Windows SDK; oryginalny EXE musi mieć tożsamość podaną w WEEK_008.md. Aplikacja Android nie wymaga tych narzędzi ani oryginalnego EXE.

## Weryfikacja i wydajność

Niezależny audytor Python przeszedł wszystkie osiem archiwów lokalnej instalacji: 65 905 wpisów. Dla `textures.big` odczytuje 1 527 877 B metadanych z pliku 533 633 077 B. Nie dekoduje tekstur. To miara operacji I/O, nie FPS ani pamięci całej gry.

Natywny podgląd obsługuje **394/394** tekstury frontendu. Wybiera mip bazowy, jeśli mieści się w limicie 512; dla większych obrazów odczytuje mniejszy surowy mip bez niepotrzebnej dekompresji bazy. Test bazowych mipów używa limitu 1024. Oba ABI: po 1302 dotychczasowe kontrole tekstur i 1647 kontroli LZO, dodatkowo 2000 ograniczonych losowych strumieni. Niezależne lzokay/Pillow potwierdziły CRC32 394 surowych baz i 394 obrazów w każdym trybie. Tryb Java/HostOnly nadal obsługuje 390 obrazów, co pozostaje osobnym wzorcem bajtowym. Przeszły też dotychczasowe testy JVM i Python.

Na Huawei potwierdzono renderowanie `FRONTEND_BACKDROP_01`: mip 1, 512×256, 65 536 B odczytu pikseli, 524 288 B RGBA. Statyczny ekran rysuje na żądanie, bez ciągłej pętli; nie jest benchmarkiem FPS. Renderer odtwarza teksturę po utracie kontekstu i zachowuje proporcje obrazu oraz zakres UV opisany w metadanych. Szczegóły ograniczeń: [docs/TEXTURE_CHECKPOINT.md](docs/TEXTURE_CHECKPOINT.md).

Zasady i cele dla słabego sprzętu: [docs/PERFORMANCE.md](docs/PERFORMANCE.md). Profilowanie rozgrywki jest otwarte: brak renderowanej sceny uniemożliwia wiarygodne wyniki FPS.

## Źródła i blokady

- https://github.com/morluto/rea — lokalna wersja przypięta do ca26f2ac8499fa06af59f2590ec071af8a020094. CLI 6.10.1 i diagnostyka działają z projektowymi Ghidra 12.2/JDK 25. Pełny świeży import tego EXE przekroczył 300 s. Wskazane funkcje przeanalizowano bezpośrednio przez Ghidra w lokalnej bazie, z jawnymi ograniczeniami; nie deklarujemy udanego pełnego importu REA. Globalna konfiguracja agenta pozostała bez zmian.
- https://github.com/BuffJesus/FableDecomp — lokalna wersja przypięta do 3a03a83e406951c6c3d87b0ba03946b02676ad71, dokumentacja formatów i silnika. Sprawdzono licencję MIT i jej zakres. Własny czytnik bazuje na formacie BIGB; nie skopiowano kodu silnika. Szczegóły: docs/WEEK_003.md.

Kontrakt współrzędnych i transformacji sprawdzono na obu ARM: po 1107 zgodności z oryginalną funkcją PC oraz 18 875 asercji, bez renderowania modeli świata (docs/WEEK_010.md). Działa natywna symulacja 60 Hz z ekranem **Sprawdź ruch 30 / 60 FPS**: testowy punkt zachowuje prędkość przy zmianie limitu, a pauza zatrzymuje callbacki. Na obu ARM przeszło po 68 522 kontrole symulacji i 16 kontroli ekranu (docs/WEEK_011.md). Działa diagnostyka czasu klatek, CPU, pamięci i payloadu I/O; na obu ARM potwierdzono odtworzenie kontekstu w tym samym ekranie i zgodność fragmentu obrazu bez ponownego odczytu archiwum (docs/WEEK_012.md). Przycisk **Pokaż scenę 3D C++** otwiera natywną geometrię testową GLES2: sześcian i podłoże, kamera, ruch stałego kroku, 640×360 i limit 30/60 FPS. Oba ABI przeszły test pełnego obrazu po utracie kontekstu oraz pomiary (docs/WEEK_013.md). Parser C++/JNI sprawdza już strukturę LEV: trzy mapy prologu na obu ARM, po 398 kontroli; audyt hosta obejmuje 398/398 LEV i niezależne porównanie granic siatki (docs/WEEK_014.md). Przycisk **Pokaż teren ogrodu Oakvale** renderuje już oryginalne wysokości LEV w poglądowych kolorach: 36 fragmentów, bez materiałów i obiektów. Oba ARM potwierdziły wszystkie 50 947 wysokości trzech map i odtworzenie obrazu (docs/WEEK_015.md). Przycisk **Pokaż model niedźwiedzia z Fable** wczytuje oryginalną statyczną siatkę MBANK z `graphics.big`, z oryginalnymi teksturami głowy i tułowia oraz poglądowym oświetleniem. Trzy modele przeszły bitowe porównanie pozycji i indeksów na obu ARM, a podgląd odtwarza się po utracie kontekstu (docs/WEEK_016.md). Etap 17 jest w trakcie: UV i dwa diffuse są zweryfikowane na obu ARM, ale mieszanie przezroczystości i materiały terenu nadal wymagają pracy (docs/WEEK_017.md). Replay małej reguły odebrano (docs/WEEK_009.md). Silnik świata, animacja, sterowanie i pełna logika gry wymagają osobnej implementacji oraz testów.

## Zgodność

Priorytetem jest natywny kod ARM i zgodność zachowania z wydaniem Windows. Identyczne bajty instrukcji x86 i ARM nie są możliwe w natywnym porcie. Dotychczasowy dokumentowany cel emulacji x86 zastępuje natywny port wskazany przez użytkownika. `fingerprint.py` nadal identyfikuje oryginalny PE32 i sekcje kodu; dawne `probe.c` i `build.ps1` są tylko syntetycznym benchmarkiem, nie silnikiem gry.

---

**SlopPort** · 2026 · nieoficjalny projekt fanowski, niezwiązany z właścicielami marki Fable. / Unofficial fan project, not affiliated with the owners of Fable.
