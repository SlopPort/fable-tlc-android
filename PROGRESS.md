# Postęp SlopPort

Aktualizacja: 2026-12-01. Najnowsze zweryfikowane kroki i ograniczenia: wpisy na końcu pliku.

Numery tygodni oznaczają pakiety TODO. Nie czekamy siedmiu dni na przejście dalej: następny zależny pakiet rozpoczyna się po zaliczeniu testów odbioru poprzedniego. Niezależne części kolejnych pakietów mogą być rozwijane bez oznaczania otwartych odbiorów jako zakończonych. Nie deklarujemy pracy w tle poza aktywnymi sesjami.

| Pakiet | Status | Potwierdzony wynik / blokada |
|---|---|---|
| Tydzień 1 — narzędzia | ODEBRANE | JDK 8 buduje APK. NDK działa w zwykłym PowerShellu; ARMv7 i ARM64 skompilowane oraz wykonane na Huawei z prawidłową sumą. |
| Tydzień 2 — powtarzalny build ARM/JNI | ODEBRANE | APK z obiema bibliotekami, audyt ELF/DEX i podpis; JNI wykonane na Huawei w procesach ARM32 i ARM64. Czyste katalogi staging przy kolejnych budowach. |
| Tydzień 3 — REA i upstream | ODEBRANE | Repozytoria przypięte, licencje sprawdzone. Lokalna Ghidra 12.2/JDK 25 i analiza trzech funkcji oryginalnego EXE przez Ghidra oraz kotwic LLVM. Pełny świeży import REA przekroczył 300 s; nie jest zgłaszany jako udana analiza REA. |
| Tydzień 4 — natywny BIGB/JNI | ODEBRANE | Produkcyjny JNI: 394 wpisy frontend.big, odrzucanie uciętych danych, zachowanie deskryptora i dwa cykle otwarcia/zamknięcia Activity dla obu ABI. |
| Tydzień 5 — GBANK i dekodery C++ | ODEBRANE | Natywny indeks i BGRA/DXT1/DXT3 podłączone do podglądu. Oba ABI: po 1302 kontrole tekstur, 390 bezpośrednich zgodności bajtów C++/Java i 390 zgodności CRC32 z Pillow. Potwierdzone rysowanie GL i odtworzenie Activity. |
| Tydzień 6 — LZO i bazowe mipmapy | ODEBRANE | Wszystkie 394 tekstury frontendu i 394 mipy bazowe działają na obu ABI. Porównane CRC32 surowych mipów z lzokay i RGBA z Pillow; cztery brakujące tekstury rysowane po odtworzeniu Activity. 85 niezależnych wzorców i 2000 ograniczonych losowych strumieni na ABI. |
| Tydzień 7 — inwentaryzacja prologu | ODEBRANE | Trzy mapy StartOakVale, 980 obiektów, 194 nazwane bindingi i 183 rozwiązywane definicje obiektów. Wybrano żywego ojca w sekcji PreAttack. Natywny WAD: 796 nazw i sześć payloadów zgodnych SHA-256 na obu ABI; po 30 kontroli WAD. Powiązano dwie klasy questów z allocatorami i vtable. |
| Tydzień 8 — minimalny warunek i zapis stanu | ODEBRANE — ograniczony kontrakt | Pierwszy dialog NOVI_LiveFather: oryginalna bramka bajtu +0x52 i zapis 1 odtworzone w C++. Dwa oryginalne bloki wykonane natywnie na Windows; po 512 zgodnych przypadków na ARM32 i ARM64. Nie uruchomiono całej rozmowy ani silnika Windows. |
| Tydzień 9 — replay i porównanie stanów | ODEBRANE — znana reguła | Wersjonowane scenariusze, stan przenoszony wewnątrz C++ i oryginalnych bloków Windows. Pięć scenariuszy/31 kroków, po trzy powtórzenia Windows i każdego ABI Huawei. Wszystkie kroki zgodne; celowo uszkodzony raport wykryty z numerem kroku i nazwą pola. |
| Tydzień 10 — współrzędne i transformacje | ODEBRANE — kontrakt matematyczny | C++: skala, osie, macierze, kamera i perspektywa. Po 1107 zgodności z oryginalnym PC i 18 875 asercji na obu ARM Huawei; uszkodzony wzorzec odrzucony. Bez renderowania modeli świata. |
| Tydzień 11 — stały krok symulacji | ODEBRANE — ruch testowy | Produkcyjny C++/JNI 60 Hz, ekran 30/60 FPS, po 68 522 kontrole symulacji i 16 kontroli ekranu na obu ARM. Harmonogramy 30/60/120/144 FPS: identyczne 600 kroków po 10 s. Pauza i przeciążenie sprawdzone. |
| Tydzień 12 — pomiary i cykl życia GL | ODEBRANE — diagnostyka podglądu | CPU, pamięć, logiczny payload I/O i percentyle klatek. Po 19 kontroli metryk/GL i 19 ekranu na obu ARM; rzeczywista utrata kontekstu w tym samym Activity, zgodny fragment obrazu, bez ponownego odczytu tekstury. |
| Tydzień 13 — scena natywna | ODEBRANE — geometria syntetyczna | Renderer C++ GLES2: 640×360, podłoże i sześcian, 14 trójkątów / 2 draw calls. Oba ARM: po 121 klatek w oknach 30/60 FPS, zgodny pełny obraz po utracie kontekstu, brak pracy w tle. Dwie budowy: identyczne DEX i ELF. |
| Tydzień 14 — kontener poziomu LEV | ODEBRANE — struktura pliku | Zakresy sekcji, komórek, przeszkód i katalogu/payloadów nav. Host: 398/398 LEV zgodnych z niezależnym prefixem. Oba ARM Huawei: po 398 kontroli dla trzech map i błędnych danych. 23 testy Python. Zawartość siatki i nav pozostaje opaque. |
| Tydzień 15 — wysokości i fragmenty terenu | ODEBRANE — siatka LEV | Oba ARM: 50 947 wysokości bitowo zgodnych z niezależnym czytnikiem, po 1962 kontrole. 196 fragmentów trzech map. Podgląd ogrodu: 36 fragmentów, 18 432 trójkąty, zgodny pełny obraz po utracie EGL. Materiały i oryginalna triangulacja STB otwarte. |
| Tydzień 16 — siatka statyczna MBANK | ODEBRANE — wybrane LOD0 | Trzy oryginalne modele: po 30 675 kontroli na obu ARM; 3221 pozycji i 6983 trójkąty bitowo zgodne z odniesieniem. Podgląd niedźwiedzia 6596 tri, 1 draw call; pełny obraz zgodny po utracie EGL. Materiały/UV i animacja otwarte. |
| Tydzień 17 — materiały i UV | W TRAKCIE — diffuse i podgląd odbić działają | Oba ARM: po 37 668 kontroli pozycji, UV i routingu; dwa obrazy diffuse zgodne z lzokay/Pillow. Teksturowany posąg odzyskuje pełny obraz po utracie kontekstu. Kontrolowana próba GPU UV/binary cutout: sześć dokładnych próbek na obu ARM. Audyt: 46 z 59 wybranych siatek ma transparent; wybrano okno diffuse 3685 z częściowym alfa. Blend/depth oryginału i materiały terenu nadal otwarte. |
| Tydzień 18 — rozmieszczenie instancji | W TRAKCIE — WLD, rekordy i macierze | Oba ARM: po16 710 kontroli;398 map WLD,141 regionów,980 rekordów trzech TNG i976 macierzy porównanych z oryginalnym PC. Dwa UID łączą mapę, definicję i model w próbie GLES (po57 kontroli, zgodne macierze i odtworzone obrazy). Teren i wybrany UID mają wspólną scenę (po73 kontrole). Trzy UID współdzielą dwa modele w scenie z terenem (po86 kontroli). Pełna populacja StartOakValeWest: 549/588 obiektów, 484k tri, ARM64 p50 26.6 ms, ładowanie 13.6 s (Claude, 2026-11-27). Pominięte typy graphic, appearance/bank, oryginalne materiały i aktywacja pozostają otwarte. |
| Tygodnie 19–20 | DO ZROBIENIA | Kryteria w docs/ROADMAP_208_WEEKS.md. |
| Tydzień 21 — definicje obiektu i NPC | W TRAKCIE — odczyt payloadów | Oba ARM: po279 kontroli definicji i62699 siatek;2 definicje ładują pełną geometrię LOD0 w jawnej grupie. Parametry NPC, warianty bazowe, automatyczny wybór grupy i renderowanie instancji pozostają otwarte. |
| Tygodnie 22–208 | DO ZROBIENIA | Kolejność i kryteria opisuje docs/ROADMAP_208_WEEKS.md. |

## Tydzień 1 — wykonane

- [x] Wyodrębniono test minimalnego C++: native/toolchain-smoke.cpp. Oczekiwany wynik to slopport-cpp-smoke 468acf02; nie uzyskano jeszcze działającego pliku wykonywalnego.
- [x] Potwierdzono, że NDK kończy pracę kodem 1 i Permission denied już dla --version. To blokada wcześniejsza niż kompilacja kodu projektu.
- [x] Sprawdzono podstawowe ACL i nagłówek PE kompilatora. Nie wykryto jawnej odmowy w odczytanych regułach pliku; efektywna przyczyna odmowy nie jest ustalona.
- [x] Przetestowano zainstalowany javac 1.8.0_462: wszystkie 12 klas aplikacji skompilowane bez błędu android.jar.
- [x] Builder wybiera dostępny JDK 8 dla klas aplikacji albo pozwala wskazać kompilator parametrem -Javac. Narzędzia SDK nadal korzystają z istniejącego JAVA_HOME. Nie zmieniano globalnych ustawień systemu.
- [x] Builder odrzuca wewnętrzną awarię javac także wtedy, gdy proces zwróci 0.
- [x] Podpisany kandydat APK jest sprawdzany przed zastąpieniem stabilnego pliku.
- [x] Powtórzono rzeczywistą awarię JDK 21; budowa została zatrzymana, a SHA-256 poprzedniego APK pozostało identyczne.
- [x] Zainstalowano nowy APK zbudowany JDK 8 na Huawei i potwierdzono wyświetlenie FRONTEND_BACKDROP_01 przez OpenGL ES 2.
- [x] Dodano ograniczone czasowo próby narzędzi w tools/probe-toolchain.py oraz raport lokalny bez wymagania zmiany uprawnień.
- [x] Przygotowano verify-native.ps1: kompilacja ARMv7/ARM64, kontrola ELF, automatyczny wybór Huawei, wynik checksum i czyszczenie własnych plików testowych. Sprawdzono składnię i negatywną ścieżkę brakującego NDK.
- [x] Uzyskano poprawną kompilację i wykonanie minimalnego C++ na Androidzie dla ARMv7 oraz ARM64.
- [x] Potwierdzono działającą konfigurację poza Work Mode przez kompilację od zera. Odmowa w środowisku agenta pozostaje ograniczeniem wykonania, opisanym bez zmiany uprawnień.

Wynik próby kompilatora Windows również nie spełnia odbioru: GCC zatrzymuje się na cc1plus; zawieszone procesy własnej próby zostały zatrzymane. To nie jest działająca alternatywa dla NDK.

## Następny krok

Tydzień 1 odebrano po sprawdzeniu rzeczywistych ELF, SHA-256 i wyników obu wykonań. Dowód: docs/evidence/week-001-native.json. Weryfikację przeprowadzono przez przygotowany skrypt wykonany przez użytkownika w zwykłym PowerShellu; nie oznacza to odblokowania NDK w środowisku agenta.

Aktualizacja wykonania: kompilator NDK działa teraz bezpośrednio w sesji agenta. Poprzedni opis odmowy dotyczy wcześniejszego środowiska. Zbudowano natywny APK, dodano osobny APK testowy i verify-device.ps1. Każdy wariant przeszedł 26 kontroli: natywne ładowanie, syntetyczny BIGB, błędne pliki, pięć odczytów oryginalnego frontendu (trzy powtórzenia i dwa po zamknięciu Activity). Biblioteka C++ nie została zastąpiona fallbackiem Java w tych testach. Telefon pozostawiono z APK ARM64; nie usuwano danych ani ustawień.

Aktualizacja etapu 5: native/textures.hpp implementuje GBANK, wybór surowej mipmapy oraz BGRA/DXT1/DXT3, a texture-jni.cpp udostępnia je aplikacji. Parser bazowy Cursor/Input jest współdzielony przez bigb.hpp. TextureActivity używa C++ w natywnym APK; Java pozostaje dla HostOnly i jako wzorzec porównawczy. Błąd natywnego dekodera jest zgłaszany bez przełączania na Java.

Aktualizacja etapu 6: własny dekoder LZO1X i framing Fable znajdują się w native/lzo.hpp. Zachowują trzy rzeczywiste bajty końca mipu, nie dopełniają zerami. loadTexture wybiera mip bazowy, gdy mieści się w limicie podglądu, a większe obrazy nadal korzystają z surowych mniejszych mipów. Poprzedni tryb raw pozostaje do bezpośredniego porównania 390 obrazów z Java. Testy i dependency lzokay są osobne od aplikacji użytkowej.

Aktualizacja etapów 3/7: world_inventory.py odczytuje WLD, WAD, TNG i indeksy definicji bez rozpakowywania całego świata. NativeWorldBank/world.hpp odczytuje wybrane wpisy WAD przez JNI. Zidentyfikowano Q_SunnyvaleMaster oraz Q_NewOakValeIntro i rozdzielono sceny tekstowe od skompilowanej logiki. Lokalna analiza Ghidra obejmuje 0x00CBFAB8, 0x00CDD360 i właściwy Main prologu 0x00DABAC0; szczegóły i ograniczenia w WEEK_003.md/WEEK_007.md.

Aktualizacja etapu 8: odnaleziono callback tworzący zachowanie ojca 0x00DAC2C0, jego vtable 0x012D8388 i właściwą funkcję zachowania 0x00DB86B0. Wykonano oryginalny warunek (0x00DB878A, 14 B) i zapis stanu (0x00DB891E, 7 B) w osobnym procesie x86 Windows; 512 obserwacji są wzorcem testów C++ na obu ABI telefonu. Oryginalne bajty są odczytywane z własnego EXE użytkownika dopiero podczas testu Windows, nigdy nie trafiają do APK ani repozytorium. Nie jest to test całego przebiegu rozmowy w uruchomionej grze.

Aktualizacja etapu 9: replay_quest.py czyta scenariusze JSON, wykonuje je przez oryginalne bloki Windows i zapisuje stan po każdym kroku. replayFatherIntro w C++ przenosi stan między krokami wewnątrz jednego wywołania JNI, bez ustawiania flag przez Java. compare_replay.py wskazuje pierwszą rozbieżność. verify-quest-replay.ps1 buduje i sprawdza wybrane scenariusze na obu ABI. Aktualnie obsługiwana jest jedna odzyskana reguła i zdarzenia osiągnięcia granicy kodu; nie są to nagrania sterowania grą ani pełne questy.

Etap 10: odebrano kontrakt matematyczny współrzędnych, skali, macierzy i kamery; szczegóły w docs/WEEK_010.md. Etap 11: odebrano natywną symulację ze stałym krokiem i ekran ruchu testowego (docs/WEEK_011.md). Etap 12: odebrano diagnostykę i odtwarzanie podglądu po utracie kontekstu (docs/WEEK_012.md). Etap 13: odebrano natywną scenę syntetyczną i pierwsze pomiary (docs/WEEK_013.md). Etap 14: odebrano strukturę LEV i zakresy sekcji (docs/WEEK_014.md). Etap 15: odebrano wysokości LEV, fragmenty i podgląd ogrodu (docs/WEEK_015.md). Etap 16: odebrano wybrane statyczne LOD0 MBANK i podgląd posągu (docs/WEEK_016.md). Etap 17 w trakcie: diffuse, cutout, przezroczyste okna, fading i dane oświetlenia sceny zweryfikowane na obu ARM; integracja odbić i dalszych wariantów materiałów pozostaje otwarta (docs/WEEK_017.md). Dalsza logika rozmowy i harmonogramu skryptów pozostaje osobną pracą. Nie ma jeszcze renderera świata ani rozgrywki.

Raporty: docs/WEEK_001.md, docs/WEEK_002.md, docs/WEEK_003.md, docs/WEEK_005.md, docs/WEEK_006.md, docs/WEEK_007.md, docs/WEEK_008.md, docs/WEEK_009.md, docs/WEEK_010.md, docs/WEEK_011.md, docs/WEEK_012.md, docs/WEEK_013.md, docs/WEEK_014.md, docs/WEEK_015.md, docs/WEEK_016.md, docs/WEEK_017.md (w trakcie). Dowody etapów: docs/evidence/week-*. Harmonogram: docs/ROADMAP_208_WEEKS.md.

Etap 17 — kolejna analiza oryginału PC: potwierdzono przepływ flag Transparent/BooleanAlpha do rekordu rysowania oraz normalną gałąź SRCALPHA/INVSRCALPHA, blend włączony, zapis głębokości wyłączony. Skrypt audit_static_render_states.py sprawdził tożsamość EXE, 7 identyfikatorów stanów i 2 stałe blendu; hashe i ograniczenia w docs/evidence/week-017-static-render-states.json. To dowód statycznej analizy, bez nowego odbioru Android/Xbox. Pozostały implementacja przezroczystości, weryfikacja porównania alfa i kolejności oraz próba GPU częściowego alfa.

Etap 17 — próba częściowego alfa przeszła na obu ABI Huawei. Wspólny helper stanów i produkcyjny shader dały oczekiwane RGBA dla alfa 85/170; kontrola potwierdziła wyłączenie zapisu głębokości. Nadal brak odbioru rzeczywistego transparent modelu i zasłaniania geometrii. Wszystkie kontrole urządzenia, Pillow/replay i 23 testy Python przeszły dla APK 0145c343f6cee6869d3ec44c1858765d51ce7129db8b92774c0b51f808335eb2. Dowody: docs/evidence/week-017-fractional-*.json.

Etap 17 — dodatkowa próba rzeczywistego depth-test na własnych płaszczyznach przeszła na obu ARM: obiekt nieprzezroczysty zasłania szkło z tyłu, szkło nie zapisuje głębokości, szkło z przodu miesza się z tłem. Posąg nadal CRC32 67b461a9; wszystkie dotychczasowe kontrole i 23 testy Python przeszły. Dowody: docs/evidence/week-017-depth-*.json. Odnaleziono także ustawienie D3DCMP_GREATER przed rysowaniem kolejki w oryginale PC. Rzeczywisty transparent model, źródło AlphaRef i sortowanie nadal otwarte.

Etap 17 — pierwsze rzeczywiste okno MESH_WINDOW_6_NOTBROKEN działa z diffuse DXT3/3685 i częściowym alfa. Na obu ABI obraz CRC32 261a31df, identyczny po utracie kontekstu; wszystkie piksele tekstury zgodne SHA-256 z lzokay/Pillow. Testy urządzenia, 23 Python i replay przeszły. Obsługiwany jest jeden prosty transparent materiał ze stałą kamerą i sortowaniem środków trójkątów; złożone/mnogie grupy nadal odrzucane. Dowody i ograniczenia: docs/WEEK_017.md, docs/evidence/week-017-window-*.json. Etap 17 nadal w trakcie.

Etap 17 — sortowanie pojedynczej transparent grupy korzysta teraz z model-view i aktualizuje IBO po zmianie kamery. Dwie warstwy w kontrolowanej próbie GPU dały poprawne różne kompozycje z przeciwnych stron; rzeczywiste okno przeszło dokładny powrót kamery i odtworzenie kontekstu na obu ARM. Wszystkie kontrole, Pillow/replay i 23 Python przeszły. Dowody: docs/evidence/week-017-camera-order-*.json. Wiele grup, swobodna kamera i przecinające się powierzchnie nadal nieodebrane.

Etap 17 — wspólna kolejka sortuje trójkąty wielu grup i zwraca zakresy IBO, także przeplatanie 0/1/0. Renderer statycznego modelu korzysta z tej listy; loader dopuszcza wiele prostych transparent grup. Kontrolowana próba GPU routingu i kompozycji trzech warstw przeszła na obu ARM; okno nadal CRC32 261a31df. Przeszły pozostałe kontrole, Pillow/replay i 23 Python. Pełna ścieżka wielu grup przez IBO sceny wymaga odrębnego odbioru; dowody i ograniczenia: docs/WEEK_017.md, docs/evidence/week-017-multi-order-*.json.

Etap 17 — wspólna z rendererem funkcja drawMaterialRange przeszła kontrolowaną próbę dwóch VBO/IBO, przeplatania grup i niezerowego offsetu indeksów. Wynik 68712694 zgodny na obu ARM; komplet kontroli, Pillow/replay i 23 Python przeszedł. Dowody: docs/evidence/week-017-indexed-groups-*.json. Rzeczywista scena wielu transparent materiałów i dalsze warianty materiałów nadal nieodebrane.

Etap 17 — odzyskano źródło AlphaRef w runtime obiektu i definicji ENGINE. Ograniczony odczyt zlib chunk game.bin i wszystkich 17 tagów pola wykazał DefaultPrimitiveAlphaRef=240 oraz LocalDetailBooleanAlphaDefaultAlphaRef=160. Dla drawAlpha=255 normalna reguła daje próg 239. Android nadal używa starego uproszczenia 0.5; wdrożenie nowej reguły jest następną bramką. Dowody: docs/evidence/week-017-engine-alpha.json. 30 testów Python przeszło, bez nowej próby urządzenia w tej analizie.

Etap 17 — renderer stosuje już normalny próg GREATER 239 dla profilu niezmodyfikowanego retail PC (base 240, drawAlpha 255). Próba GPU 238/239/240 przeszła na obu ABI; posąg CRC32 669b890d, okno bez BooleanAlpha nadal 261a31df, obrazy odtwarzają się po utracie kontekstu. Komplet kontroli, Pillow/replay, audyt ENGINE i 30 Python przeszły. Dowody: docs/evidence/week-017-alpha-reference-*.json. Runtime ustawień ENGINE, local detail, fading i wariant mieszany nadal otwarte.

Etap 17 — połączone Transparent+BooleanAlpha wybiera teraz normalny depth-writing cutout bez blendu. Rzeczywiste MESH_VILLAGE_WINDOW_TYPE_03 / DXT1 357 przeszło oba ABI: CRC32 c3adb9b7 przed/po utracie kontekstu, wszystkie piksele zgodne z Pillow. Wspólna reguła steruje kolejkowaniem i stanami GPU. Pełne kontrole, Pillow/replay i 30 Python przeszły. Dowody: docs/evidence/week-017-combined-cutout-*.json. Fading, local detail, dodatkowe mapy i pełna zgodność obrazu nadal otwarte.

Etap 17 — natywny parser odczytuje ustawienia ENGINE z names.bin/game.bin użytkownika; renderer nie używa już stałego progu profilu. Na obu ABI prawdziwe 240/160 i własne 32/64 dały oczekiwaną zmianę obrazu, a cztery uszkodzone kontenery zachowały poprzednią poprawną konfigurację. Pełne kontrole, Pillow/replay, audyt i 30 Python przeszły po poprawce katalogu cache testów. Dowody: docs/evidence/week-017-runtime-policy-*.json. Local detail jest odczytywane, ale jego zastosowanie, fading i dodatkowe mapy nadal otwarte.

Etap 17 — analiza fadingu potwierdziła osobne flagi dla drawAlpha < 255 i runtime 0x200 oraz normalizację bajtu przez 1/255 do stałej shadera. Zapisano osiem kotwic trybów i hashe kodu: docs/evidence/week-017-material-fade-policy.json. Operacja alfa konkretnego shadera nadal niepotwierdzona, bez wdrożenia fadingu i bez nowej próby urządzenia. Audyt i 30 Python przeszły.

Etap 17 — systemowy disassembler D3DX odczytał dwa oryginalne shadery diffuse z shaders.big i potwierdził alfa=texture.a*vertexDiffuse.a*constant0.a. Powiązano nazwę diffuse z wrapperem używanym przez normalny tryb 2. Dowody: docs/evidence/week-017-diffuse-shader-alpha.json. Audyt i 30 Python przeszły; bez zmiany APK i nowej próby urządzenia. Fading wymaga podłączenia stałej/alfa wierzchołka i odbioru Androida.

Etap 17 — zwykły diffuse obsługuje końcowy drawAlpha: mnożenie alfa, skalowany próg, blend/depth i przeniesienie grup do transparent kolejki. Na obu ABI modele posągu i dwóch okien przeszły 255→128→0→255; 0 nie emituje rysowań, powrót odtwarza dokładny obraz. Próba GPU, komplet kontroli, Pillow/replay i 30 Python przeszły. Dowody: docs/evidence/week-017-fade-*.json. Funkcja odległość→alfa, gałąź 0x200 i dokładność kwantyzacji oryginalnego GPU nadal otwarte.

Etap 17 — wykonano oryginalny shader diffuse w Direct3D9 HAL i porównano 28 kontrolowanych odczytów z Huawei. Oba ABI: 27 dokładnych, jeden różni się o 1 w dwóch kanałach przy drawAlpha=1/textureAlpha=128. Próba przechodzi z tolerancją 1; decyzja cutout w tym przypadku i pełna siatka alfa nadal nieodebrane. Komplet kontroli, Pillow/replay i 30 Python przeszły. Dowody: docs/evidence/week-017-dx9-alpha-*.json.

Etap 17 — pełne 65 536 par alfa ujawniło 55 dużych rozbieżności (max kanału 232). Poprawka highp i obserwowanej 12-bitowej kwantyzacji usunęła je bez zwiększania tolerancji. Na obu ABI: 64 842 dokładne, 694 różnice najwyżej 1, zero poza tolerancją. Point sampling/baseRef240/vertexAlpha1 odebrane w tym zakresie; inne progi, filtracja i specjalne przebiegi nadal otwarte. Kontrole, Pillow/replay i 30 Python przeszły. Dowody, także początkowy błąd: docs/evidence/week-017-alpha-grid-*.json.

Etap 17 — renderer korzysta teraz z normalnych zapisanych w statycznej siatce zamiast wyliczanych z trójkątów. Oryginalny konwerter PC typu 12 wykonał 3221 konwersji; wszystkie float32 trzech modeli są dokładnie zgodne na obu ABI Huawei. Przeszły pełne kontrole urządzenia, Pillow/replay i 30 Python. Dowody: docs/evidence/week-017-source-normals-*.json. Odbicia, bump i oryginalne oświetlenie nadal otwarte; etap 17 pozostaje w trakcie.

Odczytano systemowym D3DX cztery oryginalne shadery statyczne environment/bump. Potwierdzono dodawanie reflection do diffuse, zachowanie alfa diffuse oraz współrzędne z normalnej i c9/c10. Powtarzalny audyt: tools/audit_environment_shaders.py; hashe i ograniczenia: docs/evidence/week-017-environment-shaders.json. Konstrukcja stałych i macierzy bump nadal wymaga analizy. Bez zmiany APK i nowego odbioru GPU; 30 testów Python przeszło. Etap 17 i pełny cel pozostają aktywne.

Analiza sphere mapping PC potwierdziła c9/c10: dwie osie z view*world, normalizacja przybliżonym reciprocal sqrt, skala 0.5 i przesunięcie w=0.5. Odnaleziono także inicjalizator 128-elementowej tablicy oraz nadpisanie elementu 64 wartością 255. Audyt tools/audit_sphere_mapping.py przeszedł; dowody: docs/evidence/week-017-sphere-mapping.json. Rekonstrukcja tablicy jest kandydatem do porównania z oryginalnym x87, bez nowej implementacji/odbioru Androida. Etap 17 pozostaje otwarty.

Wykonano ograniczony oryginalny inicjalizator x87: wszystkie 128 elementów tablicy reciprocal sqrt dokładnie zgodne. Następnie oryginalne UpdateLocalisedSphereMapping przeszło 537 własnych macierzy w dwóch ścieżkach (1074 wykonania). Rekonstrukcja daje maksymalny błąd bezwzględny 8.940696716308594e-08 przy tolerancji 1e-6; 209 pełnych wektorów dokładnych float32. Powtarzalny test: python tools/verify_sphere_mapping.py. Dowody: docs/evidence/week-017-sphere-{mapping,oracle}.json. Bez zmiany APK i nowego odbioru Huawei; siła reflection, powiązanie materiału i Android nadal otwarte. Etap 17 pozostaje w trakcie.

Natywna reguła sphere mapping jest wdrożona i sprawdzona przez JNI na obu ABI Huawei. Każde przeszło 1074 porównania z oryginalną funkcją PC: 209 wektorów dokładnych, maksymalny błąd 8.940696716308594e-08 przy tolerancji 1e-6. Kontrole niepoprawnych macierzy, pełne testy urządzenia, Pillow/replay i 30 Python przeszły. Dowody: docs/evidence/week-017-sphere-native-*.json. To funkcja przygotowania współrzędnych; renderer nie rysuje jeszcze odbić. Etap 17 i pełny cel pozostają aktywne.

Powiązano zwykły tryb odbić 7 z PSHADER_TEXTURE_DIFFUSE_ENV_FOG (wrapper +0x104), teksturą materiału w samplerze 1 i wejściowym czynnikiem koloru z kanału oświetlenia otoczenia (+0x30 w rekordzie 0x70). Audyt tools/audit_reflection_binding.py przeszedł; hashe i ograniczenia: docs/evidence/week-017-reflection-binding.json. Wybór trybu i pochodzenie wartości kanału nadal wymagają integracji; bez nowej zmiany APK ani odbioru GPU. Etap 17 pozostaje w trakcie.

Parser zachowuje teraz pełne 32-bitowe pole features materiału. Na obu ABI Huawei sześć syntetycznych masek (także bit31) oraz rzeczywista czerwona moneta przeszły: feature5, diffuse1749/reflection27, 50 wierzchołków/96 trójkątów. Łącznie cztery modele i 3271 normalnych zgodnych z oryginalnym konwerterem; 48 054 kontrole siatek na ABI. Pełne kontrole, Pillow/replay i 30 Python przeszły. Dowody: docs/evidence/week-017-reflection-features-*.json. Odbicia nadal nierenderowane; wykryto kolizję ID27 między MAIN i GUI, wymagającą poprawy resolvera. Etap 17 pozostaje otwarty.

Naprawiono bank tekstur materiałów: TextureEntry zachowuje bank, a wspólny resolver wybiera wyłącznie GBANK_MAIN_PC i odrzuca duplikaty w tym banku. Na obu ABI Huawei MAIN27 (256x128) i MAIN1749 (128x128) są dokładnie zgodne RGBA z lzokay/Pillow; kolidująca ikona GUI27 jest pomijana. Dwa własne archiwa (duplicate MAIN/GUI-only) odrzucono właściwymi błędami. Pełne kontrole, Pillow/replay i 30 Python przeszły. Dowody: docs/evidence/week-017-world-bank-*.json. Sam materiał odbijający nadal nierenderowany; etap 17 otwarty.

Oryginalny VSHADER_STATIC_ENV_DIRLIGHT_FOG wykonano na Windows D3D9 HAL ze sprzętowym przetwarzaniem wierzchołków. 63 próby wykazały normal.w=1 dla deklaracji FLOAT3, z kontrolami FLOAT4/w0 i FLOAT4/w1; maksymalna różnica od oczekiwanych kanałów wynosi1. Narzędzie tools/verify_normal_w.py i dowody docs/evidence/week-017-normal-w.json. To kontrolowana deklaracja i własny shader odczytu UV, nie pełny materiał retail. Bez zmiany APK/nowej próby Huawei; 30 Python przeszło. Etap17 pozostaje otwarty.

Odzyskano źródło koloru odbić: ENVIRONMENT.ColourLookupTexture=lighting_colours.tga, ReflectionLookupRow=4 (+0x4c). Oryginalny D3DX25 potwierdził wszystkie3990 pikseli i orientację tabeli190x21; oryginalne LookupFloatColour dało dokładną zgodność190 float4 wiersza odbić. Reguła to float32((bajt+0.5)/255) z zachowaniem precyzji do końcowego zapisu; wcześniejsze zaokrąglenie skali nie było zgodne. Dowody: docs/evidence/week-017-lighting-lookup.json. Bez nowej zmiany APK/Huawei; 30 Python przeszło. Integracja kanału/czasu i renderowanie odbić nadal otwarte.

Wdrożono natywny odczyt lighting_colours.tga i wierszy float4. Na obu ABI Huawei wszystkie 3990 pikseli i190 kolorów odbić są dokładnie zgodne z oryginalnym D3DX25/LookupFloatColour; cztery własne orientacje z ID obrazu oraz uszkodzone dane przeszły kontrole. Pełne testy urządzenia, Pillow/replay i30 Python przeszły. Dowody: docs/evidence/week-017-lighting-native-*.json. Dane gry pozostają osobno; odczyt ENV, wybór kanału/czasu i podłączenie odbić do renderera nadal otwarte. Etap17 pozostaje w trakcie.

Natywny parser ENVIRONMENT sprawdza wszystkie62 tagi i pobiera nazwę tabeli oraz cztery indeksy wierszy. Oba ABI Huawei: retail lighting_colours.tga/0,1,3,4 i własne own_lighting.tga/1,2,3,5 zgodne; siedem uszkodzonych kontenerów odrzuconych. Wspólny bounded loader definicji obsługuje teraz także dotychczasowe ENGINE, którego regresje przeszły. Pełne kontrole, Pillow/replay i30 Python przeszły. Dowody: docs/evidence/week-017-environment-native-*.json. Podłączenie polityki do sceny, kolumny/kanały i odbicia nadal otwarte; etap17 w trakcie.

Scena ładuje teraz ENVIRONMENT i wskazaną tabelę kolorów, sprawdza nazwę oraz wiersze względem obrazu i zachowuje komplet CPU danych. Na obu ABI Huawei zmieniona polityka wybiera wiersz5 zamiast4; sześć błędnych reloadów zachowuje poprzedni stan, a kontekst GL nie usuwa ustawień. Naprawiono także walidację układu macierzy sphere: przesunięcie3/7/11, końcowy wiersz0/0/0/1, potwierdzone2148 wykonaniami oryginalnych setterów i1074 porównaniami na ABI. Pełne kontrole, Pillow/replay i30 Python przeszły. Dowody: docs/evidence/week-017-scene-lighting-*.json i week-017-sphere-retail-layout.json. Dane oświetlenia nie są jeszcze używane przez shader; etap17 nadal otwarty.

Wdrożono moduł GLES environment shader i porównano go z oryginalnym pixel shaderem PC dla224 własnych prób RGB/alpha. Oba ABI Huawei:210 dokładnych,14 różnic najwyżej1,zero poza tolerancją1. Próby obejmują8 faktorów (także >1 i ujemny), fading oraz cutout. Potwierdzono ograniczenie składowych c1 powyżej1 w badanym przebiegu oryginału. Pełne kontrole, Pillow/replay i30 Python przeszły. Dowody: docs/evidence/week-017-environment-shader-*.json. Moduł nie jest jeszcze podłączony do rzeczywistego modelu; UV reflection, filtracja i pełny materiał nadal otwarte.


## Odbicia na rzeczywistym modelu monety — 2026-11-24

Podłączono materiał feature5 (diffuse MAIN1749, reflection MAIN27), normalne i sphere mapping do produkcyjnego renderera GLES2. Podgląd czerwonej monety działa na Huawei w ARM32 i ARM64; oba ABI dają pełny obraz CRC32 eeff8254. Obraz sprawdzono także wizualnie. Odtworzenie kontekstu EGL zachowuje obraz; zmiana azymutu kamery, zmiana kolumny oświetlenia i wygaszanie mają sprawdzony powrót, a praca w tle ustaje. Każdy profil 30/60 FPS zebrał 121 klatek. Budżet: 1 draw, 54 rysowane trójkąty, 2524 B buforów, 2 tekstury / 196608 B RGBA. Pierwsza próba ujawniła błędne oczekiwanie testu 96 tri /2776 B; niezależny czytnik potwierdził 42 trójkąty materiału sentinel, więc skorygowano oczekiwanie, bez zmiany renderera.

Pełna kontrola obu ABI, niezależny odczyt tekstur Pillow, replay i 30 testów Python przeszły. APK SHA256: 50a832e7280166c2c1f3b62a1316e9ab2cac2e9e04eff03b17bbd0058651f15a. Dowody: docs/evidence/week-017-reflection-coin-{device,textures,replay,counts,initial-failure,summary}.json. Kod odrzuca pozostałe nieobsługiwane mapy zamiast je pomijać.

Zakres pozostaje podglądem: kolumna oświetlenia 0 jest jawnie stała, bez wyboru czasu/kanału świata; podstawowy kolor wierzchołków nadal pochodzi z przybliżonego oświetlenia podglądu. Dwa azymuty nie dowodzą obu stron monety. Nie wykonano pełnego porównania obrazu tego modelu z Windows ani odbioru filtrowania i oświetlenia świata. Etap 17 pozostaje W TRAKCIE; tygodnie 18–208 i cel wydania 1.0 pozostają otwarte.


## Environment sampling conformance — 2026-11-24

Added 48 own patterned 4x4 texture cases against the original Windows ENV pixel shader: point/linear filters, clamp/repeat and independent diffuse/normal-derived reflection UV, including coordinates outside [0,1]. Both Huawei ABIs passed: 42 exact and 6 with channel delta at most 1. Independent CPU sampler agrees with Windows within 1. Full device checks, Pillow, replay and 30 Python tests passed; coin CRC remains eeff8254. APK SHA256: 9d6d92d50d8592673835b2fb293a9f61656e8c22f9f76dd9f59114011c1e183e. Evidence: docs/evidence/week-017-environment-sampling-{oracle,device,textures,replay,summary}.json.

Explicit sampler settings and constant per-triangle coordinates do not prove retail state selection, perspective interpolation, mipmaps or full model image equality. Bump-prefix inventory found 17 static candidates; smallest is MESH_TG_COIN_GOLD_01 (feature7, diffuse3942/bump3941/reflection26). Geometry, bump conversion and texbem state remain unverified. Evidence: docs/evidence/week-017-bump-candidates.json. Stage17 remains in progress; the complete roadmap through208 remains the objective.


## Retail material mode selection — 2026-11-24

Implemented tools/verify_material_modes.py and a bounded Windows x86 oracle for the closed 111-byte original selector. All 2560 observations exactly agree with the independent mode rule; own input records and canaries remain unchanged. Full EXE identity and closed branch targets are checked. Feature7 selects mode8 without runtime0x200, mode11 with0x200 and mode13 with0x210. Static anchors prove ordinary mode8 binds PSHADER_TEXTURE_DIFFUSE_FOG, whereas ENV_BUMP is loaded separately at shader resource offset0x110. Presence of a bump map or feature7 therefore does not prove ENV_BUMP use. Gold coin MAIN26/3941/3942 all store format31/DXT1.

Evidence: docs/evidence/week-017-material-mode-oracle.json. 30 Python tests passed; APK unchanged (9d6d92d50d8592673835b2fb293a9f61656e8c22f9f76dd9f59114011c1e183e), no new Huawei acceptance. Actual runtime flag conditions, complete modes11/13, bump conversion and texture-stage matrix remain open; no bump renderer was claimed. Stage17 and full roadmap through208 remain active.


## Native material mode selector — 2026-11-24

Added native/material-mode.hpp and used it in production ordinary reflection validation (explicit preview runtime flags0). Both Huawei ABIs exactly matched all2560 original PC selector observations, including high feature bits; four malformed JNI inputs rejected. Full device checks, Pillow, replay and30 Python tests passed. Coin image remains CRC32 eeff8254; ARM64 restored. APK SHA256:2d68b2dee163b62ed784150ae857f1dcc41b9d5f3432c0aa751e269926edcdce. Evidence: docs/evidence/week-017-material-mode-native-{device,textures,replay,summary}.json.

Static audit tools/audit_shadow_material_modes.py connects alternate feature7 modes to shadow paths: with verified initial aliases, mode11 uses DP3_BUMP_FOG_SHADOW/OUTPUT_FACTOR and stage3 shadow setup; mode13 uses ENV_FOG_SHADOW with sampler1 reflection, stage2 shadow setup and spotlight setup. Runtime0x200 is conditional on per-object eligibility and a manager enable byte;0x10 additionally depends on lighting state2. Later aliases, eligibility computation, all passes and rendered shadows remain unverified. Evidence: docs/evidence/week-017-shadow-material-modes.json. No new bump/shadow GPU support claimed; stage17 and the full1–208 objective remain active.


## Native tangent stream decode — 2026-11-24

Native meshes now retain tangent float4 streams and expose per-primitive tangent counts through JNI. Original stream constructor selects type11 short4 when flags2 and4 are set, otherwise float4 for tangent data. The original divisor is32768, confirmed by the original constant and bounded ConvertFrom execution; the initial32767 reconstruction failed and was corrected before APK build. All65682 host records (146 retail,65536 own) match exactly. Five real meshes now cover3417 source normals. Both Huawei ABIs passed50705 mesh checks, including all146 gold coin tangents, exact geometry/UV/routing and own float4/malformed cases. Full device checks, Pillow/replay and30 Python tests passed; ARM64 restored.

APK SHA256:696c78f0a50723d15efe0cf3f7b3389dca7fc192c607822cc1cd00931e0b92f2. Evidence: docs/evidence/week-017-tangent-{device,textures,replay,reference,summary}.json. Static shader/input audit: docs/evidence/week-017-bump-inputs.json; DP3 needs the tangent frame and squared directional weight. Tangent VBO upload, bump shader GPU comparison, complete lighting and shadows remain unimplemented. Stage17 and full roadmap1–208 remain active.


## DP3 bump pixel-stage conformance — 2026-11-24

Added a GLES fragment module and isolated GL probe against two pinned original DP3 bump/shadow pixel shaders on Windows HAL. All1024 own input cases match an independent CPU equation exactly on Windows. Both Huawei ABIs:1022 exact and2 with maximum channel delta1, none outside tolerance1. Full device checks, Pillow/replay and30 Python tests passed; red coin image remains CRC32 eeff8254 and ARM64 was restored. APK SHA256:4f2ca2e12404fb762f3281cc4c5a2cb050a8189ecc601e44848e4f83865ce511. Evidence: docs/evidence/week-017-bump-pixel-oracle.json and week-017-bump-shader-{device,textures,replay,summary}.json.

This accepts only pixel math for constant own1x1 inputs, two alpha values and disabled blending/cutout/fog. Tangent-frame vertex work, retail material binding, actual lighting, real shadow-map projection/filtering and broader alpha cases remain open. Main renderer still rejects the incomplete bump material. Stage17 remains in progress; stage18 instance placement may proceed while preserving these unresolved material/world-lighting dependencies. No stage17 or full1–208 completion claimed.


## Native prologue placement records — 2026-11-24

Started the independent serialized-placement work of stage18 without accepting the remaining stage17 material gaps. Added bounded TNGv2 extraction and JNI records/matrices. Both Huawei ABIs passed16647 checks: all980 prologue records match the independent canonical parser,976 oriented frames match the original Windows builder (max error1.862645149230957e-09), four position-only records stay without invented orientation, and23 malformed cases are rejected. UIDs retain uint64 precision as strings; sections are retained without activation. Full device checks, Pillow/replay and30 Python tests passed; ARM64 restored.

APK SHA256:b09ddee847ff2ebddc64dfe69c3bb73b6ac3503eaafb0bf7ef85912bdb60a27d. Evidence: docs/evidence/week-018-placements-{device,textures,replay,expected,summary}.json; scope and remaining work: docs/WEEK_018.md. Map origin and appearance scale are explicit test/API inputs; native WLD lookup, appearance/model binding, section activation and drawing instances remain unimplemented. Stage18 and stage17 remain in progress; the full roadmap1–208 remains active.


## Native WLD origins and region references — 2026-11-24

Added native/world-layout.hpp and JNI WLD-to-placement resolution. Both Huawei ABIs match an independent canonical parse of all398 map records,141 region names/lists and1325 map references. Native origin resolution gives identical arrays for the976 previously original-PC-checked prologue matrices; maximum original matrix error remains1.862645149230957e-09. Each ABI passed16684 placement checks including28 malformed WLD/query cases. Full device checks, Pillow/replay and30 Python tests passed; ARM64 restored.

APK SHA256:b83a702e891f5db6b8bd11e37e6d6e05bc6875f1b524224ec81fef41c49126a3. Evidence: docs/evidence/week-018-world-layout-{device,textures,replay,apk-audit,reference,summary}.json. WLD source and Windows observations remain separate phone test data, outside both APKs. Region display/minimap fields, full loader/activation semantics, automatic WLD/WAD/TNG pairing, appearance/model binding and scene instance rendering remain open. TNG coverage remains three prologue files; WLD map metadata coverage does not establish all-map entity coverage. Stages17/18 and full roadmap1–208 remain active.


## Archive-linked map placement loading — 2026-11-24

Added native/map-placements.hpp and NativeMapPlacements JNI results. A selected WLD map now determines its own full TNG archive path, origin and record set; the caller no longer supplies a separate TNG payload to this operation. Both Huawei ABIs verified all980 prologue records and976 original-PC-checked matrices through the linked path. Own same-basename maps resolve distinct archive payloads and origins. Eight malformed/missing/duplicate load cases are rejected, borrowed descriptors remain open, and prior returned Java snapshots remain independent. Shared file cursor preservation and running-scene rollback are not claimed.

Each ABI passed16710 placement checks; full device checks, Pillow/replay and30 Python tests passed. ARM64 restored. APK SHA256:8b711d4ef9b08a252107e7cd1e1ab1bd798d0810c3a2cf3c60b3d242fb587e54. Evidence: docs/evidence/week-018-map-load-{device,textures,replay,reference,summary}.json. Appearance definition/model binding, activation and placed-instance rendering remain open, with retail TNG coverage limited to three prologue files. Stages17/18 and the complete1–208 objective remain active.


## Named and indexed definition payload access — 2026-11-25

Generalized the bounded native names.bin/game.bin reader with explicit expected-class validation, named and global-index lookup, anonymous records and independent class-local indices. JNI returns copied payload snapshots and leaves borrowed descriptors open. Both Huawei ABIs passed54 checks each: nine retail payload hashes/metadata, six named/indexed matches, three anonymous records and18 rejected malformed/query cases. Own fixtures cover uint32 class-index preservation and snapshot independence. Full device checks, independent Pillow comparisons, known-rule replay and30 Python tests passed; ARM64 restored.

APK SHA256:3766f8495df4d433cab0bfcbc9ac21eee7003708acc65ec642b608bb836eae37. Evidence: docs/evidence/week-021-definition-reader-{device,textures,replay,reference,summary}.json. This starts the independent reader foundation of stage21 while17/18 remain open. Payload bytes are opaque: object/NPC parameter interpretation, component binding, appearance/model resolution, activation and instance rendering remain unimplemented. No stage21 acceptance or complete-game claim; all roadmap packages through208 remain the goal.


## Strict host OBJECT field interpretation — 2026-11-25

Added tools/object_definition.py: sequential field-tag validation from prefix through complete tail, bounded reference/component sections, 20 base booleans, base scalars, 17-byte Graphic, object scalars and five tail booleans. No CRC searching/resynchronization is used. Original Transfer anchors:0x45912f,0x676be0,0x8707a0,0x67d830. Tail names were independently read at original literal addresses against the pinned executable SHA. Four-byte script fields remain raw references, and DieOffTimer remains integer bits (not float).

Reproducible audit: python tools/audit_object_definitions.py ../data ../Fable.exe --output docs/evidence/week-021-object-fields-host.json. Of2858 named OBJECT definitions,2763 parse completely;94 template/base-prefix records and one null record remain explicitly rejected. Selected fence and tavern-sign Graphic bank identifiers are7704 and4921 respectively. RenderSizeX is not assumed to be placement appearance scale. All34 Python tests pass, including every truncation, each field-tag corruption, noncanonical booleans, nonfinite floats, oversized counts and trailing bytes on own data.

This is host format work only. APK unchanged from3766f8495df4d433cab0bfcbc9ac21eee7003708acc65ec642b608bb836eae37; no new Huawei field acceptance. Native parameter interpretation, NPC fields, reference/component semantics, bank binding, activation and rendered instances remain open. Stages17/18/21 and the full roadmap through208 remain in progress.


## Native OBJECT parameters on Huawei — 2026-11-25

Ported the strict host field sequence to native/object-definition.hpp. NativeDefinitionBank now exposes bounded byte-payload and named user-file parameter access, including all scalar/boolean fields and structured Graphic. Both Huawei ABIs passed266 definition checks each, including26 malformed/query cases. All fields of the fence and tavern sign match the independent Python parser through both APIs; floating-point JSON values round-trip to identical float32 bits. Native Graphic bank identifiers are7704 and4921. This does not yet bind those identifiers to a mesh.

Full device checks, independent Pillow comparisons, known-rule replay and34 Python tests passed. ARM64 restored. APK SHA256:6ad2de56fc88c4b496b0b07815f1ced85ab798b9c262b228d12ec19392fa7e6c. Evidence: docs/evidence/week-021-object-parameters-{device,textures,replay,reference,summary}.json. Future device runs now require two parameter records and at least26 rejected cases.

Acceptance remains limited to two retail OBJECT parameter sets; the2763-record host coverage does not establish equivalent Android coverage. Unsupported95 OBJECT variants, NPC parameter interpretation, reference/component binding, model resolution, activation and instance rendering remain open. Stages17/18/21 and the full roadmap through208 remain active.


## Explicit-bank static object model metadata — 2026-11-25

Added native mesh lookup by identifier in an explicit MBANK and NativeDefinitionBank.namedStaticObjectMesh. Named user OBJECT parameters now resolve Graphic index to exact archive metadata (bank/name/id/kind/offset/length). Type5 and nonzero index are required, and only mesh kind1 is accepted. Caller selects the bank; this does not reconstruct original runtime bank dispatch or aliases. Existing name-based mesh access retains its prior behavior.

Both Huawei ABIs passed276 definition checks each,31 malformed/query cases and two retail bindings: fence7704 -> MESH_OBJECT_OAKVALE_FENCE_01 and sign4921 -> MESH_OBJECT_SHOP_SIGN_TAVERN in MBANK_ALLMESHES. Own archives verify an ID collision in another bank is ignored, duplicate selected IDs are rejected, and kind2 is rejected. Borrowed graphics descriptors remain open. Full device checks, independent Pillow, known-rule replay and34 Python tests passed; ARM64 restored. APK SHA256:8ca4688eeff6535bf6b2693a116bd34da15b3b5bc17dfcb83bbcc091a4bd5551. Evidence: docs/evidence/week-021-static-binding-{device,textures,replay,reference,summary}.json.

Host metadata inventory docs/evidence/week-021-mesh-associations-host.json covers2763 parsed named OBJECT records in explicit MBANK_ALLMESHES:2611 type5/kind1,128 type4/kind5, two type5/kind2, six type5 with no matching ID, and16 other associations. These observations do not prove original runtime dispatch. API returns metadata only; geometry/material load, automatic scene placement, activation, NPC parameters and rendered instances remain open. Stages17/18/21 and the full roadmap through208 remain active.


## Definition-linked LOD0 geometry — 2026-11-25

Added native/static-object.hpp as the shared resolver and NativeWorldBank.loadStaticObject. Definition lookup, strict OBJECT parameters and explicit-bank ID resolution now feed the exact MeshEntry into the static decoder. The new entry overload avoids a second global name lookup. Metadata-only binding uses the same resolver. A malformed own descriptor is rejected before geometry is returned. No scene state is changed by this read-only API.

Expanded independent mesh coverage from five to seven models. Fence:224 vertices/391 triangles. Tavern sign:592 vertices/1028 triangles,344 tangents. Both Huawei ABIs passed62699 mesh checks and279 definition checks each, including32 invalid requests/fixtures and two definition-linked geometry arrays exactly equal to the independently checked name path across positions, indices, UV, normals, tangents, triangle materials and report. Independent references now cover4233 normal vertices and490 retail tangents against bounded original Windows converters (66026 total short4 records including65536 own).

Full device checks, Pillow comparisons, known-rule replay and34 Python tests passed; ARM64 restored. APK SHA256:06fb60f2d6c3f9d8093baacfe8827de56510d5a44abb7e2a2e332e090b0175b9. Evidence: docs/evidence/week-021-object-geometry-{device,textures,replay,definitions-reference,meshes-reference,summary}.json. The exact tested APK supplies both reference manifests.

Geometry is decoded on CPU; no placed instances are rendered yet. Bank dispatch remains caller-selected; automatic appearance scale, NPC fields, activation, world materials/lighting and remaining definition variants remain open. Stages17/18/21 and all roadmap packages through208 remain active.


## UID-linked placed-object GLES diagnostic — 2026-11-25

Added native/placed-static-object.hpp and synchronized NativeScene.loadPlacedObject. WLD selection determines the TNG path and origin; exact UID selects the record, which determines the OBJECT definition and Graphic index, explicit-bank mesh entry and decoded LOD0. The original-tested matrix uses actual map origin, position, Up/Forward and instance scale, with caller appearance1. Scene rendering now uses this matrix; the diagnostic camera frames transformed bounds. Existing mesh/terrain loads clear placed mode. A successful CPU load commits after all lookups/decode/report creation.

Both Huawei ABIs passed57 new checks each for two explicit StartOakValeWest UIDs. Fence:391 triangles,7347 foreground pixels, CRC803a56c8. Tavern sign:1028 triangles,7091 foreground pixels, CRCa39906ea. Both matrices exactly match their original Windows observations (maximum error0 at established tolerance). Full RGBA images match after actual EGL context destruction/recreation and across ABIs. Missing-UID errors preserve the previous rendered image. All four borrowed descriptors remain open. Separate original WLD/matrix files stay outside APKs.

Full device checks, independent Pillow comparisons, known-rule replay and34 Python tests passed; ARM64 restored. APK SHA256:3e2f8719c9c3a2d5b9f5d54853232097645a8f3db8cb3b72cf53168e77e58fc7. Evidence: docs/evidence/week-018-placed-object-scene-{device,textures,replay,reference,summary}.json. Visually inspected build/placed-object-scene/placed-object-arm64.png: original fence geometry is visible with diagnostic colours. PNG remains under ignored build only.

Scope is two explicitly selected objects rendered one at a time in an offscreen GLES diagnostic. No terrain composition, multi-instance scene, original materials/lighting, automatic appearance/bank selection, section activation, gameplay or original-PC screenshot equivalence is accepted. Missing-UID preservation does not establish rollback for all GPU failures. Stages17/18/21 and the full roadmap through208 remain active.


## Terrain and selected UID in one GLES scene — 2026-11-25

Added NativeScene.loadPlacedMap using the same WLD/UID/definition/model resolver. The resolved WLD level also determines its own LEV archive path. CPU terrain and model decode complete before scene commit. Terrain vertices receive the WLD origin; model and terrain now share view/projection and the depth buffer. Existing single-object mode remains available. New placed-object visibility control leaves terrain resident and drawn.

Initial test failed because it tried the existing textured-only alpha API on an untextured model; the alpha guard was preserved and the test now uses dedicated visibility control. The failed report is retained as docs/evidence/week-018-placed-map-initial-failure.json. Only the subsequent passing APK is accepted below.

Both Huawei ABIs passed73 composed-scene checks each. West terrain submits57344 triangles; with the fence57735, with the sign58372. Hiding each selected object gives a different terrain-only image, and restoring it recovers the exact full image. Both full composed images survive actual EGL context destruction and match across ABIs: fence CRCc031ac9a, sign CRC89d1cb67. Missing UID preserves the prior composed image; original PC model matrix maximum error remains0. Single-object57 checks, full device regressions, independent Pillow, known-rule replay and34 Python tests also passed; ARM64 restored.

APK SHA256:a452f0789bba3782f1e8e1eb9ca4b87388ec44ea37fdce87a1909d711d4d044e. Evidence: docs/evidence/week-018-placed-map-{device,textures,replay,reference,summary}.json. Visually reviewed build/placed-map-scene/placed-map-arm64.png: fence and terrain visible together with diagnostic colours. PNG stays under ignored build.

This is one explicitly selected object plus terrain at a time, with an auto-framing diagnostic camera. Multiple simultaneous instances, original materials/lighting and STB triangulation, automatic appearance/bank selection, section activation, gameplay, PC image equivalence and world performance budgets remain open. Shared depth is enabled; an original-PC occlusion image comparison is not claimed. Stages17/18/21 and the complete roadmap through208 remain active.


## Multiple UID instances with shared model buffers — 2026-11-25

Added native/placed-static-batch.hpp and NativeScene.loadPlacedBatch. A single WLD/TNG map load resolves explicit UID selections; definition and mesh-ID caches retain one decoded model per unique mesh in the selected bank. Instances keep independent original-tested matrices and asset indices. The selected LEV terrain is loaded before scene commit. A dedicated GLES batch path uploads each unique asset once and reuses its buffers for ordinary per-instance draws. Context recreation rebuilds both terrain and shared asset buffers from retained CPU data. Existing scene loaders clear batch state. Implemented bounds:1–1024 unique UID selections and64MiB decoded geometry; these are code limits, not measured capacity.

Both Huawei ABIs passed86 batch checks each: two fence UIDs and one sign use two assets, three matrices exactly match original Windows observations,59154 submitted triangles/117 draw calls/1148994 unique resident buffer bytes. Shared asset indexing and byte totals are checked independently from mesh/terrain counts. Hiding/restoring the batch changes/restores the full image. Empty, duplicate, partially valid/missing UID, wrong-bank, NaN and zero-scale requests are rejected and retain the previous image. All borrowed descriptors remain open. Full image CRC680045c4 is identical between ABIs and after actual EGL destruction/recreation.

Full device regressions (including single-object and composed modes), independent Pillow comparisons, known-rule replay and34 Python tests passed; ARM64 restored. APK SHA256:d4ff63e8623e4f1b596b84a9da8afabdfedd0ac4f285927160056ee8c51022a1. Evidence: docs/evidence/week-018-placed-batch-{device,textures,replay,reference,summary}.json. Visually inspected build/placed-batch-scene/placed-batch-arm64.png; PNG stays in ignored build.

This accepts three explicit selections with shared buffers, not full-map population, hardware instanced rendering, streaming, original material/lighting or STB triangulation, section activation, automatic appearance/bank selection, gameplay or world performance budgets. Stages17/18/21 and the complete roadmap through208 remain active.


## Full-map static population — 2026-11-27 (Claude Opus 5.5)

Prace przejął Claude (Anthropic); ChatGPT/Codex był autorem wcześniejszych wpisów. Dziennik przekazania: docs/HANDOFF_CLAUDE.md.

Added slopport::loadPlacedStaticPopulation (native/placed-static-batch.hpp) and NativeScene.loadPlacedPopulation. Every oriented OBJECT record of the selected TNG is attempted in source order through the same definition/bank/mesh resolver as the explicit batch; unresolved definitions are skipped and reported with the resolver error. CPU decode finishes before scene commit. Limit: 4096 instances, 64 MiB decoded geometry.

Huawei VNS-L21, both ABIs, StartOakValeWest (bank MBANK_ALLMESHES): 588 considered, 549 rendered, 39 skipped (skeletal OBJECT_SCARECROW_HAPPY, unsupported graphic type for doors/beds), 131 unique assets, 3.89 MB geometry, 484561 triangles, 702 draw calls. The three known batch UIDs keep original PC matrices (max error 0). Image CRC ed80a17f identical on both ABIs and after real EGL destruction/recreation. Offscreen 640×360 timing with glFinish (30 frames): ARM64 p50 26.6 ms / max 53.2 ms; ARMv7 p50 34.8 ms / max 55.1 ms. Load time ARM64 13.6 s, ARMv7 16.3 s — too slow, next optimisation target. Full verify-device.ps1 passed. APK SHA256 5ced28a7…0d224. Evidence: docs/evidence/week-018-map-population-device.json. Visually reviewed PNG (ignored build/placed-population-scene).

Environment fixes (no behaviour change): this machine has only Windows PowerShell 5.1, no pwsh. All top-level *.ps1 now set Out-File encoding to UTF-8 (PS 5.1 '>' wrote UTF-16 and broke Python oracle readers); Python tools fall back from pwsh to powershell.exe; tests/make_father_vectors.py also accepts UTF-16.

Not accepted: no culling/LOD, no original materials/lighting, no skeletal/door/bed graphics, no section activation, diagnostic colours. Stage 18 remains W TRAKCIE.


## Indexed bulk loading — 2026-11-27 (Claude Opus 5.5)

Cause of the 13.6 s population load: readDefinitionRecord() re-read and CRC-validated all of names.bin plus the game.bin table and chunk table for every definition, and meshEntryById() re-read the whole MBANK TOC for every mesh. Added native/load-index.hpp: DefinitionIndex (names/table/chunk validation once, zlib chunks inflated once and cached) and MeshBankIndex (one TOC pass, id -> entry, duplicate ids rejected on lookup). Same structural checks and error texts as the per-query functions. New indexed resolveStaticObject overload in native/static-object.hpp; loadPlacedStaticPopulation uses it and reports index_ms/resolve_ms/decode_ms. The explicit-UID paths still use the original per-query functions (unchanged behaviour).

Huawei VNS-L21: ARM64 load 13564 ms -> 499 ms (index 128, resolve 7.6, mesh decode 90 ms; rest = TNG/terrain/report). ARMv7 16332 -> 727 ms. Output unchanged: 549/588 instances, 131 assets, 484561 triangles, image CRC ed80a17f on both ABIs. Full verify-device.ps1 passed. APK SHA256 7decfa0b...813d97. Evidence: docs/evidence/week-018-map-population-indexed-device.json.


## Batch bounds cache, frustum culling, caller camera — 2026-11-27 (Claude Opus 5.5)

native/scene-jni.cpp batch path: per-instance world bounding spheres and whole-map bounds are now computed once per loaded batch (previously 549x8 matrix transforms every frame just to frame the camera). Added conservative sphere-vs-frustum culling (default on, NativeScene.setBatchCulling) and a world-space camera override (NativeScene.setBatchCamera; disabled = previous automatic framing). Draw state[9] reports culled instances.

Huawei VNS-L21: automatic whole-map view unchanged (CRC ed80a17f, 0 culled). Bounds cache alone: ARMv7 p50 33.3 -> 26.2 ms; ARM64 ~27 ms (unchanged within noise). Ground-level camera at the first known fence UID looking into Oakvale: image identical with and without culling (CRC cb37f545, both ABIs); 30 instances culled, 484561 -> 471068 triangles, ARM64 p50 27.4 -> 25.9 ms. The view faces the village, so frustum culling alone gives little; the GPU is vertex-bound on ~470k triangles. Next: distance culling/LOD, terrain chunk culling, smaller vertex format (24 -> 12-16 B). Full verify-device.ps1 passed. APK SHA256 8326fd7430342f771fc03f1f6913364bf458b87737ff12560257ae430d1de3e3. Evidence: docs/evidence/week-018-map-population-culling-device.json. Ground view PNG reviewed (ignored build/placed-population-scene/ground-arm64.png).


## Full-screen walk scene — 2026-11-27 (Claude Opus 5.5)

New android/src/org/slopport/fable/WalkActivity.java, button "Spacer po Oakvale (pełny ekran)" in MainActivity. Immersive landscape full screen; GLSurfaceView renders a fixed 640×360 buffer scaled to the display (deliberately low resolution for weak GPUs). Loads StartOakValeWest via NativeScene.loadPlacedPopulation on a worker thread; starts at the first OBJECT_OAKVALE_FENCE_01 instance facing the instance centroid. Left half of the screen = virtual joystick (move, 6 units/s), right half = drag to look. Camera height = terrain + 1.7 via new NativeScene.groundHeight (bilinear over the LEV grid, NaN outside; moves leaving the grid are rejected). HUD: load time, FPS, frame submission ms, triangles, draw calls, culled instances.

Requires Fable/data/Levels/FinalAlbion.wld in the app files folder (pushed from the user's own install; the test harness used a copy under checks/).

Manual run on Huawei VNS-L21 (ARM64, continuous rendering, vsync): load 518 ms; at the start fence 452249 triangles/631 draws/61 culled at ~52 FPS; after walking forward and turning 258893 triangles/372 draws/323 culled at ~60 FPS (HUD readings from screenshots, not an automated benchmark). Screenshots reviewed: build/placed-population-scene/walk-1.png, walk-2.png (ignored build). APK SHA256 7dbaa1b5...31af1. No automated device test covers WalkActivity yet.

Not included: hero/character model (skeletal meshes unsupported), collision with objects, textures/materials, original camera behaviour, pause/resume state persistence beyond GL context recreation.


## Textured map objects in the walk scene — 2026-11-27 (Claude Opus 5.5)

New native/batch-materials.hpp (loadBatchMaterials/batchMaterialsReport) and NativeScene.loadBatchMaterials(texturesFd,maxDimension). Every diffuse map (MeshMaterial.maps[1]) used by any asset of the loaded batch is decoded once for the whole map from textures.big (GBANK_MAIN_PC via worldTextureEntry), at the largest mip <= maxDimension. Failing/non-POT textures are reported and their triangles use a neutral 1×1 fallback. GPU: textures shared between instances, glGenerateMipmap + GL_LINEAR_MIPMAP_NEAREST, per-material index buffers, Transparent materials drawn with alpha cutout 127 (no sorting/blending). Other maps (bump/reflection/etc.) are ignored. Context loss rebuilds textures from retained CPU images. Replacing the batch drops its textures.

WalkActivity uses maxDimension 128 (low RAM/bandwidth). Manual run on Huawei VNS-L21 ARM64: 99/99 textures, 5984 KiB RGBA, 167 ms decode; objects show original textures (fences, barrels, benches, jugs, shop signs). HUD: start view ~40 FPS (846 draws; untextured was ~52 FPS/631 draws), after turning ~61 FPS. dumpsys meminfo: TOTAL PSS 98.6 MB, Native Heap 29.2 MB, GL mtrack 52.2 MB. Screenshots: build/placed-population-scene/walk-tex-1.png, walk-tex-2.png (ignored build). APK SHA256 95a1a8207db40c8a226918e82d34ce9ea524d5e34d62b1adcd86cb0914a564ed. Not covered by an automated device test yet; full verify-device.ps1 re-run after this change passed on both ABIs (untextured population image still CRC ed80a17f).

Terrain stays diagnostic green: LEV/terrain material decoding is still open (WEEK_017). Not original material modes, lighting or blending.


## Static batching of textured map objects — 2026-11-27 (Claude Opus 5.5)

native/scene-jni.cpp, textured batch path only (untextured path and its CRC-checked images unchanged). At upload every instance is pre-transformed to world space (position by instance.model, normal by its 3x3 for the diagnostic light term) and merged into groups keyed by (64 m XY cell of the instance origin, diffuse texture, cutout); a group splits when it would exceed 65535 vertices (16-bit indices). One draw per group with the plain view-projection matrix, one world bounding sphere per group for frustum culling, groups ordered by texture then cutout so binds/uniform changes are minimal. Draw state[9] now counts culled groups (not instances) in textured mode. Trade-off: geometry is duplicated per instance on GPU (more VRAM than shared per-asset buffers), coarser culling draws a few more triangles.

Manual run on Huawei VNS-L21 ARM64, same start view: before 846 draws / 262714 tri / ~39.5 FPS; 24 m cells 478 draws / ~47 FPS; 64 m cells (kept) 285 draws / 271787 tri / 59.9 FPS (vsync cap), frame 12.4 ms. Load 605 ms + textures 172 ms. Screenshots identical by eye: build/placed-population-scene/walk-tex-1.png vs walk-batch-64.png (ignored build). verify-device.ps1 passed on both ABIs after the change. APK SHA256 73dd3f999eccb4cde5f3bfe97cde50fd7f45511d0891c9662f579faf87ddf8b0. No automated test of the textured/batched path yet.


## Textured terrain from LEV ground themes — 2026-11-27 (Claude Opus 5.5)

New native/terrain-themes.hpp. Findings (PC data, StartOakValeWest):
- LEV header +47: 256 x {char name[128]; u32} ground themes (41 used in Oakvale West: GROUND_GRASS_GREEN, GROUND_PATH_DRYMUD_GREEN, BEACH_SAND, SEA_OAKVALE_0..4, ...). Each name is an ENGINE_THEME definition in game.bin.
- Cell (21 B): theme layer indices +10..12, strengths s0/s1 at +13..14, s2 = 255-s0-s1 (upstream FableDecomp lev_rw.py layout).
- ENGINE_THEME payload: 5-byte prefix then {u32 field CRC, u32 value} pairs. Field 0x3193753f = flat ground texture ID in GBANK_MAIN_PC (GROUND_GRASS_GREEN -> 4216 UNASSIGNED_GRASS_PLAIN; GROUND_PATH_DRYMUD_GREEN -> UNASSIGNED_PATH_DRYMUD; BEACH_SAND -> UNASSIGNED_SAND_FINE). Field 0x7a1c6732 = cliff texture (UNASSIGNED_CLIFF_LAYERED_01, BW_CLIFF_EARTH). Another field points at *_BUMP textures (unused). Field names unknown (CRC only).

Rendering (textured batch path only; untextured terrain and its CRC tests unchanged): loadPlacedPopulation resolves themes via DefinitionIndex; loadBatchMaterials also decodes all theme flat/cliff textures (same 128 px cap). Terrain is uploaded as 64x64-cell regions: one shared VBO per region (pos, light from height-gradient normal, UV = cell * 0.25 i.e. 4-cell repeat), one IBO per texture, region bounding-sphere culling, sorted by texture. Each cell uses only its strongest theme layer (hard edges, no blending); triangles with height span > 1.2 use the theme cliff texture. uploadBatch now runs before uploadTerrain (terrain needs the texture names).

Not original: no layer blending, no detail/bump maps, UV scale and cliff threshold are guesses, water/sea themes show their seabed texture (no water surface).

Huawei VNS-L21 ARM64 manual run, start view: 126/126 textures (7664 KiB, 216 ms), load 662 ms, 255403 tri, 212 draws, 60.1 FPS. Screenshot build/placed-population-scene/walk-terrain-1.png (ignored build). verify-device.ps1 passed on both ABIs. APK SHA256 c219c39593803686ef2c156c6cbb2dae736e105395554d4322960154164e2c16. No automated test of textured terrain yet.


## Sea level water plane + overview toggle — 2026-11-27 (Claude Opus 5.5)

ENGINE definition field 3 SeaHeight = 3.25 (float bits 0x40500000), same units as LEV cell heights (raw*2048); SEA_OAKVALE_0..4 cells lie at 0..3.05, i.e. depth bands under that level. Textured terrain upload now adds one flat quad at SeaHeight per 64x64 region whose minimum height is below it; drawn after objects with alpha blending (opacity 0.7, 1x1 colour 38,74,92), depth writes off, region-sphere culling. SeaHeight is a constant in scene-jni.cpp taken from the PC game.bin (not read at runtime yet). Not original water: no texture, waves, reflections or shoreline blending.

WalkActivity: tapping the HUD text toggles a whole-map overview camera (debug aid for checking terrain/water).

Huawei VNS-L21 ARM64: overview shows Oakvale bay with water, beach and cliffs, 281868 tri, 244 draws, 60.1 FPS. Screenshot build/placed-population-scene/walk-water-overview.png (ignored build). verify-device.ps1 passed both ABIs. APK SHA256 91aacd5c5262842de4afa1b80163df3e9b14f4d02f0a981286c555da16592c13.


## Object collision in the walk scene — 2026-11-27 (Claude Opus 5.5)

New JNI NativeScene.collideMove(x,y,feet,nx,ny,radius) at the end of native/scene-jni.cpp. Every placed instance is an oriented box (mesh min/max under instance.model; inverse affine cached per batch, boxes lower than 0.4 world units ignored). The player is two sample points (feet+0.5, feet+1.5) with horizontal radius 0.35 (radius converted to local units by the instance X scale). A blocked move slides along X, then Y, else stops; when the start position is already inside a box, any move is allowed (escape). Cost: ~549 point-in-box tests x2 per moving frame, no allocation.

Diagnostic, not the original game: no use of the LEV obstacle/nav data or object collision meshes; box bounds are conservative (e.g. a long diagonal fence is still an oriented box, so OK; concave buildings/doorways are fully blocked); no step-up onto objects.

Huawei VNS-L21 manual run: walking forward 4 s from the start stops against the boulder by the bell post; another 3 s push only slides slightly (screenshots build/placed-population-scene/walk-col-1.png, walk-col-2.png, ignored build). 60 FPS unchanged. verify-device.ps1 passed both ABIs. APK SHA256 53fa4040f7ad317b3e478c7fcecc95d6bd4e88de733c5887e3cd44d4b550713d. No automated collision test yet.


## Automated device test for the textured walk path — 2026-11-27 (Claude Opus 5.5)

NativePlacedSceneChecks.runPopulation now also: decodes all batch + terrain-theme textures (126/126, none skipped); renders the ground view textured with and without group culling (images must match, culling must remove draws, draws < instance count, image must differ from diagnostic colours); destroys/recreates the EGL context and requires the same textured image; renders the overview (terrain + sea plane); walks 58 sample instances from 6 m away in 5 cm steps via collideMove (must be deterministic, some blocked and some open), and checks radius 0 disables collision. Results identical on both ABIs: ground CRC 6b2f5051 (225 draws with culling / 244 without), overview CRC ede35ee1 (281868 tri), collision 44 blocked / 14 open. Evidence docs/evidence/week-018-walk-textured-device.json. verify-device.ps1 passed on both ABIs. APK 5242D87D47ADE2E04E1CF7CC979B416B0ADF56A188E12C428A0B93CCA5CB7795, tests 1E0F109AC0A080DC7A893181A3841C619BF5D166912E873856593A89DA0A7D4C.


## Terrain theme blending — 2026-11-27 (Claude Opus 5.5)

TerrainThemes keeps per-sample layers (3 theme indices + strengths). Each terrain cell takes its two strongest themes (strengths summed over its 4 corners; the second is dropped if < 1/50 of the first); vertices carry the weight of the second theme (sB/(sA+sB) at that sample) in the otherwise unused light.z channel. New terrainProgram (mediump): mix(tex0, tex1, w) * light, second fetch only when the group's two textures differ (uniform `blend`, coherent branch). Pairs are unordered (A<B) to merge groups; steep triangles still use the strongest theme's cliff texture. Terrain region size raised 64 -> 256 cells (one region for Oakvale West) because draw calls, not the second texture fetch, were the cost: 64-cell regions gave ~383 draws / ~44-49 FPS; same build with the second fetch disabled was only ~5 FPS faster; 256-cell regions give 260 draws / 59.3 FPS at the start view and 60.1 FPS turned.

Not original: the real terrain shader/weights are unknown; 3rd layer ignored; hard cliff switch.

Device test (unchanged code, new expected images): ground CRC d9151bce (271 draws with culling), overview CRC 240b967c, identical on both ABIs; verify-device.ps1 passed. Evidence docs/evidence/week-018-walk-blend-device.json. APK 6047D38E7DB7922A2D00E6E25E1594F9AFC1ED7A772D84251D6C87CA43E19D40.


## Buildings in the map population + backface culling — 2026-11-27 (Claude Opus 5.5)

StartOakValeWest.tng has 9 `NewThing Building` records (BUILDING_OAKVALE_TAVERN, BUILDING_OAKVALE_HOUSE_LARGE, BUILDING_OV_SHOP_GIFTSHOP_01, ...) that the OBJECT-only population skipped, so the village had no houses. BUILDING payloads carry the same "Graphic" field encoding as OBJECT (tag CRC32("Graphic"), u32 type 5, u32 mesh bank index; tavern -> 6913, house large -> 6904) but at a different, undecoded offset. New resolveStaticBuilding (native/static-object.hpp) locates the tag, requires it exactly once, type 5 and a nonzero index (diagnostic tag scan, not a strict reader). loadPlacedStaticPopulation now takes oriented Object and Building records. Result: 558/597 records placed (9/9 buildings), 137 textures (8280 KiB).

Houses cost ~8 FPS (59 -> 51.5 at the start view). Fixed with backface culling in the batched textured path: static-batch key gains a cull mode (0 two-sided/transparent material, 1 det(model)>0 -> front CCW, 2 mirrored -> front CW); state changes only between groups. Winding verified visually (solid houses/fences). Start view back to 59.8 FPS (283 draws, 303922 tri).

Device test: passes both ABIs; new images ground CRC 822d32c (printed without leading zero), overview 43ec6d5a; draws 291 ground/300 overview. Evidence docs/evidence/week-018-walk-buildings-device.json. APK 4070BA7AA54DAF68047CC33195EC0241FCBFDB17C966CB15711FA9D3CFE3C607.

## Whole Oakvale region (multi-level population) — 2026-11-27 (Claude Opus 5.5)

loadPlacedPopulation now accepts several LEV names separated by ';' (max 8). The first level defines terrainOrigin; each further level is loaded with loadPlacedStaticPopulation(..., allowEmpty=true), its assets/instances merged into the single batch (asset indices offset, same 64 MiB / 4096-instance budgets for the total), and its terrain + ground themes stored in Scene::extraGrounds with the WLD MapX/MapY origin. Textured terrain is uploaded per level by uploadTerrainRegion(terrain, themes, offset) with the offset baked into vertices (relative to terrainOrigin), so water, culling spheres and blending work unchanged; groups are sorted by texture across all levels. groundHeight falls through to extra levels. loadBatchMaterials also decodes the extra levels' theme textures. Untextured/legacy terrain paths still draw only the first level.

WalkActivity LEVEL = StartOakValeWest;StartOakValeEast;StartOakvaleMemorialGarden (the WLD region's ContainsMap list; SeesMap filler/sea levels not loaded). Edges line up with no visible seams in the overview.

Huawei VNS-L21 ARM64 manual run: 628/667 objects, load 1292 ms, 146/146 textures (8856 KiB, 238 ms). Start view 343162 tri, 358 draws, 49 culled, 60.2 FPS after warm-up (53.8 in the first seconds). Overview 407 draws, 57.7 FPS. verify-device.ps1 passed on both ABIs (tests still load one level; no automated multi-level test yet). APK SHA256 d8702128a405f6ece9e5613f6df814be66ee60ff5c433d00b820506f745d3bb3.

## Oakvale scenery levels (filler/sea) + shared indexes — 2026-11-27 (Claude Opus 5.5)

WalkActivity now also loads the 9 WLD SeesMap levels of the Oakvale region (StartOakVale_Filler_01..05, StartOakVale_Sea_01..04). Level names prefixed with "~" are scenery: their objects (none resolve today) are merged as usual, but terrain goes through the new Scene::uploadScenery(): every 2nd height sample (2 m cells), dominant theme only (no blending), cliff texture when a 2 m triangle spans > 2.4, and triangles of ALL scenery levels are merged into one buffer per texture (flushed at 65535 vertices), so scenery costs roughly one draw per texture instead of one per level x theme pair. One water quad per scenery level below SeaHeight. Culling for scenery buckets is coarse (whole bucket sphere). Level limit raised to 16.

Load time fix: multi-level loads build DefinitionIndex and MeshBankIndex once and pass them to loadPlacedStaticPopulation (new optional pointer args) and readTerrainThemes; previously each extra level rebuilt the definition index twice.

Huawei VNS-L21 ARM64 manual runs (start view):
- 3 levels (previous step): 358 draws, 343k tri, 60.2 FPS, load 1292 ms.
- +9 scenery levels, full-res per-level terrain: 477 draws, 482k tri, 48.4 FPS, load 3637 ms.
- scenery LOD per level: 456 draws, 43.7-54 FPS.
- merged scenery buckets: 373 draws, 399k tri, 53.8 FPS; overview 428 draws, 49.4 FPS.
- + shared indexes: load 998 ms, textures 150/150 (9112 KiB). 53.8 FPS at CPU 46 C / GPU 45 C (the 60.2 FPS reference was measured cooler, ~40 C); not separated from thermal throttling yet.
verify-device.ps1 passed on both ABIs (tests still use one level). APK SHA256 831086904b1f632c5f80637b46a061cb3fa673b781847b4719460e7bc318e0cb.
Open: distance culling / fog for scenery and small objects to get back to a stable 60 FPS.

## Distance fog + far-plane culling — 2026-11-27 (Claude Opus 5.5)

New JNI NativeScene.setFog(start,end) (end<=0 = off, default off so all existing tests/CRCs are unchanged). Material and terrain shaders get uniform vec2 fogr (start, 1/(end-start)); vertex computes fog=clamp((clip w - start)*k,0,1), fragment mixes to the clear colour (0.04,0.06,0.09). Applied only with a caller camera (setBatchCamera enabled); then the projection far plane = fog end, so the existing frustum test also culls groups beyond it. WalkActivity: FOG_START=50, FOG_END=115.

Huawei VNS-L21 ARM64 (13 levels incl. scenery): start view 363 draws / 397k tri / 57.9 FPS at CPU 43 C (fog 70-160: 368 draws, 53.7 FPS); turned around towards the barns 169 draws, 259 culled, 60.2 FPS. Group spheres are large (64 m cells, merged scenery buckets), so the far plane removes few draws in the start view; finer-grained groups for distant content are a possible next step. Load 892 ms. verify-device.ps1 passed on both ABIs. APK SHA256 becf7ea22ce3706f1035c5795c42769c6b2e8df058ff1a839e09be0eacc51c87.

## Scenery buckets per 128 m tile — 2026-11-27 (Claude Opus 5.5)

uploadScenery buckets are now keyed by (texture, 128 m world tile) instead of texture only, so the fog far plane culls distant scenery. Huawei start view: 366 draws, 88 culled, 360k tri, 58.5 FPS (before: 363 draws, 65 culled, 397k tri, 57.9 FPS). Debug overview (no fog) gets worse: 454 draws, 44.9 FPS — acceptable, it is a debug view. Remaining start-view cost is mostly village object groups (~280 visible draws). verify-device.ps1 passed on both ABIs. APK SHA256 333850a7d457c063a94432b18a1a51fd90fba7a0bf77a6fcd05a69c9dbee831e.

## Skinned (type-5) meshes in bind pose: doors, beds, birds — 2026-11-28 (Claude Opus 5.5)

The 39 skipped Oakvale objects were OBJECT definitions with Graphic type 4 (sparrows, beds, building doors, region gate door) whose MBANK entry is kind 5 = skinned (FableDecomp docs/formats/MESH.md, MIT: 1 static, 2 instanced, 3 physics, 4 particle, 5 skinned). resolveStaticObject (indexed variant) now accepts Graphic type 4 or 5 and mesh kind 1 or 5; error messages now include graphic type/bank/components and mesh kind.

parseStaticMesh(bytes,name,skinned): skinned LODs are decoded in BIND POSE only (no animation): animated flag must be 1, TotalStaticBlocks 0, bones > 0; bone tables are skipped as before; each primitive has StaticBlockCount 0 and >=1 CAnimatedBlock {u32 count,u32 start,u8 strip,u8 change,u8 degenerate,u32 vertexCount,u16 bonesPerVertex,u8 paletted,u8 groupCount,u8 groups[groupCount]} read as draw ranges with the primitive material; vertices have 4 joint + 4 weight bytes after the position (normal/UV offsets +8; default stride +8; the static stride-24/36 special cases are disabled for skinned). Skinned packed positions overshoot the declared bounds by about one quantisation step (10-bit Z), so skinned+packed uses a bounds slack of 0.4% of the extent. Static mesh decoding is unchanged. Totals check: sum of animated blocks == TotalAnimatedBlocks.

Result (Huawei, WalkActivity, 12 levels): 666/667 objects (was 628/667), 161/161 textures (9784 KiB), load 917 ms, start view 397 draws, 45.9 FPS at CPU 45 C (target 45-50 accepted by user). Only OBJECT_SCARECROW_HAPPY remains (cloth flag). The overview showed no mis-scaled objects. The door/bed close-ups were NOT visually checked yet. Skinned objects get the same OBB colliders as static ones (beds and doors are solid).

WalkActivity also logs the skipped list to logcat (tag SlopPortWalk). Note: logcat truncates long lines at about 4 KiB.
verify-device.ps1 -Serial DEVICE_SERIAL passed on both ABIs (2026-11-28). APK SHA256 24651217ada9f24740d8117632b079aa34643283cf4f1ddea81ccf94e7f96fd1.

## Krok 18 (Claude, 2026-11-28): dzienne niebo + recenzent wizualny
- `native/scene-jni.cpp`: glClearColor i kolor mgły w obu shaderach (materiał, teren) = (0.62,0.71,0.80) zamiast (0.04,0.06,0.09). Muszą być równe.
- Huawei: 52.6 FPS, 397 draw. Zrzuty: `build/shots/s18_start.png` (przed), `s18_haze.png` (po).
- Nowy subagent `.claude/agents/screen-reviewer.md` (Sonnet, read-only) ocenia zrzuty. Uwaga: jego wnioski weryfikować w kodzie (raz błędnie zgłosił niezgodność kolorów mgły).
- Otwarte wg recenzji: (1) duża omszała skarpa po prawej w widoku startowym z ostrą ukośną krawędzią tekstury, podejrzenie szwu terenu/fillera lub kamery za nisko; (2) ciemny kolczasty obiekt przy podstawie domu (ok. 560,590), możliwy zły skinned mesh; (3) teren ciemny względem nieba, niebo płaskie.
- verify-device NIE uruchomione po tej zmianie (tylko shadery/kolor).
- Krok 18b: zbadane. "Kolczasty obiekt" = wróble (skinned, bind pose) — renderują się poprawnie (skrzydła, łapy). "Skarpa" = skała-prop wchodząca w trawę tuż przy kamerze, nie błąd siatki; start był przy pierwszym płocie przyklejonym do skały. WalkActivity: start przesunięty 10 m w stronę środka wioski. Zrzut `build/shots/s18_spawn.png`: otwarty widok na Oakvale, 57.6 FPS, 371 draw.

## Krok 19 (Claude, 2026-11-28): bohater (MESH_YOUNGHERO_02) w pozycji spoczynkowej + kamera TPP
- `NativeScene.loadHero(graphicsFd,name)` (po loadPlacedPopulation, PRZED loadBatchMaterials): siatka trafia do `batch->assets` bez instancji, więc jej tekstury ładują się razem z resztą (165 tekstur). `setHero(visible,x,y,z,yaw)` co klatkę.
- scene-jni: `heroGpu` budowane w uploadBatch (przestrzeń lokalna), rysowane po statykach z `modelPlacement(pos,up,forward(yaw),1,1)` (skala 0.01). Bez cullingu ścian.
- mesh.hpp: siatki skinned z flagą cloth są akceptowane; prymitywy cloth (układ nieudokumentowany w FableDecomp) są POMIJANE: po prymitywie z ClothPrimitiveCount>0 parser szuka następnego nagłówka prymitywu (ścisły test nagłówka skinned); brak → reszta odrzucona. Komunikat "Unsupported mesh stats" podaje teraz liczby.
- WalkActivity: kamera z trzeciej osoby (CAM_BACK=3.2, CAM_UP=2.0, celuje w 1.1 m nad stopami; nie schodzi pod teren). HERO_MESH="MESH_YOUNGHERO_02".
- Huawei: 4 prymitywy, bounds Z 0..200 (2 m), 58.3 FPS, 365 draw. Zrzut `build/shots/s19_hero.png`.
- Dalej: animacje (ANIM_* typ 6/7/9 w MBANK, docs FableDecomp ANIM.md) + skinning w shaderze/CPU (IBM z bloków kości, 60 B/kość).
- Krok 19b: kolor nieba/mgły jest teraz parametrem `NativeScene.setSky(r,g,b)` (uniform `fogc` + glClearColor). Domyślnie ciemny (0.04,0.06,0.09), bo testy urządzenia liczą piksele "foreground" względem ciemnego tła; WalkActivity ustawia dzienny (0.62,0.71,0.80). verify-device PASS na ARM32 i ARM64.

## Krok 20 (Claude, 2026-11-28): animacje bohatera (szkielet + skinning CPU)
- `native/mesh.hpp`: dla siatek skinned parsowany szkielet (MESH.md §8: nazwy, rodzic = lokalny slot, IBM wiersze 0..2) do `StaticMesh::bones`, oraz wagi per wierzchołek (§9: 4 bajty jointów = indeks palety*3 → `Groups[]` bloku animowanego, 4 bajty wag /255, normalizacja; bloki właścicielami kolejnych `VertexCount` wierzchołków) do `StaticPrimitive::joints/weights`.
- `native/anim.hpp` (nowy): `loadAnimation` (ANIM.md §2/§9: u32 decompSize + LZO1X; skan chunków XSEQ, każdy walidowany przez pełne zużycie rozmiaru; palety u8/u16; pozycje i16*positionFactor; sekcje opcjonalne od końca; ANRT cyclic; Info: duration + movementVector). `bindLocals`, `skinMatrices` (klucz quat = sprzężenie rotacji kolumnowej → `affineFromQuat(-x,-y,-z,w)`; kości bez ścieżki = bind local; G = G_parent·L; skin = G·IBM; nlerp + lerp, pętla dla cyclic).
- scene-jni: `loadHeroAnimation(fd,name)` (JSON: duration, tracks, bound), `setHeroAnimation(clip,time)`; skinning CPU co klatkę do dynamicznych VBO per prymityw (`heroPrimVbo`), światło z przekształconej normalnej. clip<0 = bind pose.
- WalkActivity: klipy ANIM_HERO_IDLE / ANIM_HERO_WALK / ANIM_HERO_RUN; drążek <0.1 idle, <0.75 walk, wyżej run; bohater obraca się w kierunku ruchu (`heroFace`).
- Huawei: 69/76 kości z wiązaniem (reszta = bind), 56–58 FPS. Zrzuty `build/shots/s20_idle|walk|run.png`.
- Otwarte: prędkość ruchu nie jest zsynchronizowana z klipem (MVEC: walk 2.67 m/s, run 3.9 m/cykl 0.6 s = 6.5 m/s); brak blendowania przejść; tkanina dalej pomijana; brak cienia.
- Krok 20: verify-device PASS (ARM32+ARM64).

## Krok 21 (Claude, 2026-11-28): oryginalne oświetlenie pory dnia (tabela Fable)
- Odzyskany układ (schemat FableDecomp `ghidra_out/def_schema.json`, sprawdzony bajt w bajt na ENVIRONMENT 518/518 i ENVIRONMENT_OAKVALE 1968/1968):
  - ENVIRONMENT: wiersze tabeli `lighting_colours.tga` — Diffuse 0, Ambient 1, Backlight 3, Reflection 4, Mist 5, FogColour 6, FogAlpha 7, Sun 8, Cloud 2, SkyTop 13, SkyBottom 15, Water 17, Sea 18, Glow 19/20; DayStartTime 6.0, DaySpeed 1500.
  - ENVIRONMENT_OAKVALE (klasa ENVIRONMENT_THEME_DAY = CEnvironmentThemeDaySetDef): 7 tematów (269 B każdy: TimeOfDay, MoonLit, FogStartZ, FogEndZ, …) o godzinach 0,4,5,12,16,20,21 + ColourLookupColumn=36. Kolumna tematu i = 36+i (segmenty tabeli rozdzielone kolumnami magenta).
- `native/world-lighting.hpp` (nowy): `loadWorldLighting(names,game,tga,themeSet)`, `at(hour)` interpoluje kolory między sąsiednimi tematami (zawijanie przez północ) + fog start/end tematu; kierunek słońca to PRZYBLIŻENIE (SunRotate + łuk dnia), nie formuła silnika.
- scene-jni: tryb `sceneLit` — atrybut koloru wierzchołka niesie normalną świata (teren/scenery: n.xy + blend w c.z, n.z odtwarzane), shadery materiału i terenu liczą `(ambient + diffuse·max(N·L,0) + backlight·max(−N·L,0))·2` per wierzchołek; kolor nieba/mgły = wiersz FogColour. Bez załadowanego oświetlenia (`lit`=0) shadery działają jak wcześniej (testy). Bohater: normalne po skinningu obracane macierzą modelu.
- JNI `loadWorldLighting(namesFd,gameFd,tga,themeSet)`, `setWorldHour(h)`; WalkActivity: THEME_SET="ENVIRONMENT_OAKVALE", HOUR=11.
- Huawei: 46.7 FPS (wcześniej ~56; koszt oświetlenia per wierzchołek — w granicach celu 45–50). Zrzuty `build/shots/s20_idle.png` (przed) / `s21_lit.png` (po).
- Otwarte: współczynnik ×2 (overbright) przyjęty, niezweryfikowany z D3D; dokładny kierunek słońca; gradient nieba (SkyTop/Bottom), glow/bloom; region→temat brany na sztywno (docelowo CRegionDef.EnvironmentTheme).
- Krok 21: verify-device PASS (ARM32+ARM64).

## Krok 22 (Claude, 2026-11-28): prędkość z root motion klipu + przejścia animacji
- WalkActivity: prędkość ruchu = |MovementVector|·0.01 / duration klipu (z JSON `loadHeroAnimation`): walk 2.67 m/s, run 6.5 m/s, idle 0; drążek wyznacza tylko kierunek i wybór klipu (<0.1 idle, <0.75 walk, wyżej run). Stała SPEED nie jest już używana do ruchu.
- Crossfade 0.2 s: `anim.hpp` `skinMatrices(..., a2,b2,t2,w)` lerpuje lokalne macierze kości poprzedniego i bieżącego klipu; JNI `setHeroBlend(fromClip,time,fade)` (fade 1→0).
- Huawei: 50–57 FPS, zrzuty `build/shots/s22_walk.png`, `s22_fade.png`.
- Krok 22: verify-device PASS (ARM32+ARM64).

## Krok 23 (Claude, 2026-11-28): kamera omija przeszkody
- JNI `segmentClear(a,b)` → ułamek odcinka do pierwszej przeszkody: pudełka kolizji obiektów (te same co `collideMove`, test slab w przestrzeni pudełka, start wewnątrz pudełka ignorowany) oraz teren (próbki co ~0.25 m, margines 0.15 m).
- WalkActivity: odcinek cel (1.1 m nad stopami) → pozycja kamery; dystans = max(0.7 m, clear·3.2 − 0.3); przy przeszkodzie natychmiast bliżej, potem powrót 3 m/s. Nadal pilnuje 0.4 m nad terenem.
- Huawei: 57–60 FPS przy obrocie kamery przy ścianie/studni; zrzut `build/shots/s23_strip.png` (3 klatki obrotu, w 3. kamera przysunięta).
- Ograniczenia: kolizja to pudełka z granic siatek (przy dużych budynkach z pustą przestrzenią kamera może przysuwać się za wcześnie); brak testu z obiektami cieńszymi niż próbkowanie.

## Krok 24 — GPU skinning bohatera (Claude 2026-11-29)
- `native/scene-jni.cpp`: osobny program `skinProgram` (atrybuty p,c(normal),u,j(joints),w(weights); stride 64 B; `uniform vec4 bones[240]` = 3 wiersze macierzy skin na kość, max 80 kości). Fragment shader = ten sam co materiały (mgła, cutout, LIT).
- Statyczne VBO `heroSkinVbo` budowane raz w `uploadBatch`; w klatce tylko `glUniform4fv(bones)` — pętla CPU po wierzchołkach pomijana dla prymitywów z GPU.
- Fallback CPU (stara ścieżka) gdy `GL_MAX_VERTEX_UNIFORM_VECTORS < 256`, link się nie uda lub >80 kości. Log `SlopPort: GPU skinning: maxVertexUniforms=… program=ok|fallback CPU` (dodano `-llog` w build-android.ps1).
- Huawei (Mali-T830): maxVertexUniforms=1024, program=ok. FPS: stanie 55.9, bieg 55.8 (wcześniej CPU 50–57). verify-device PASS (ARM32+ARM64).

## Krok 25 — tkanina (cloth): dokładny układ rekordów + statyczny fallback (Claude 2026-11-29)
- Źródło: Fable.exe (capstone, bo Ghidra nie zdążył z analizą 16 MB): `C3DPrimitive2::LoadBinary` ogon @0x00a93027 → `C3DClothPrimitive::LoadBinary` @0x00ac3bd0.
  Po buforze indeksów: `u32 ClothPrimitiveCount`, potem na rekord: `u32 a, u32 b, u32 blobSize` + blob `blobSize` bajtów czytany TYM SAMYM chunked-LZO co VB/IB (`MeshCursor::block`). Blob parsuje obiekt symulacji @0x00ae3c30.
- `native/mesh.hpp`: `ClothRecord{a,b,blob}` w `StaticPrimitive::cloth`; usunięty heurystyczny skan nagłówków z kroku 18 (koniec LOD znów ściśle sprawdzany). Cloth dozwolony też w meshach statycznych (wcześniej odrzucane w całości).
- Efekt: skan wszystkich nazw MESH_* z graphics.big: 2996 → 3032 meshy OK, 0 nowych błędów; m.in. MESH_OBJECT_SCARECROW_01/02 i flagi/banery. Oakvale 667/667 obiektów (było 666). Bohater: prim 0 (mat 3, 478 wierzch.) niesie 1 rekord (a=0,b=3, 28304 B).
- Tkanina rysuje się statycznie (bohater: skinning z kośćmi, obiekty: poza wiązania) — bez symulacji.
- Rozpoznany początek bloba (bohater): `u32 333`, `u32 6356` (= bajty sprężyn), 227×28 B sprężyn `{u32 2,u32 1,u32 16,u32 i,u32 j,f32 restLen,f32 0.1}` (cząstki 0..130), potem `f32 1/15, f32 0, f32 1.0, u32 131`, pozycje cząstek (cm?), dalej tablice floatów 0..0.5 (masa/odwrotna masa?) i ~20 KB nierozpoznane (prawdopodobnie mapowanie wierzchołki↔cząstki). Kolejne czytniki w 0xae3c30: 0xae1bc0, 0xa97a50 (elementy 6 B), 0xae7aa0 (8 B), 0xae7830 (4 B), 0xadf460.
- Huawei: 57 FPS, verify-device PASS (ARM32+ARM64).
- TODO (symulacja): dokończyć dekodowanie bloba wg 0xae3c30 i podpiąć Verlet na cząstkach z przypięciem do kości.

## Krok 26 — niebo z tekstur tematu + region → temat (Claude 2026-11-29)
- Region → temat: `loadWorldLighting(...,"REGION_*")` czyta CRegionDef, pole `EnvironmentTheme` (tag CRC32 0x4a59983b, u32 globalny indeks definicji) i ładuje ENVIRONMENT_THEME_DAY po indeksie. Zweryfikowane: REGION_OAK_VALE → 2355 ENVIRONMENT_OAKVALE (to co było na sztywno), REGION_OAK_VALE_INTRO → 2346 ENVIRONMENT_THEME1. WalkActivity używa teraz REGION_OAK_VALE_INTRO (młody bohater = prolog); log `lighting {"theme":...}`.
- CEnvironmentThemeDef: odczyt `SkyTexture0/1` (+33/+41) i `SkyTexture1Blend` (+49) — id textures.big 388 MIDNIGHT, 389 EVENING, 390 MORNING, 391 MIDDAY. Offsety chmur (CloudLower/Upper) z tego samego wzoru dają śmieci — NIE użyte, do sprawdzenia.
- `native/textures.hpp`: dekoder DXT5 (format 35; tekstury nieba 512²). Tekstury nieba dodawane do `extra` w loadBatchMaterials.
- `scene-jni.cpp`: pełnoekranowy trójkąt nieba przed sceną (czyszczenie koloru przeniesione przed niebo). u = |azymut|/π (lustrzane — bez szwu), v = 1 − elewacja/(π/2) (górny wiersz = zenit). Mieszanie 4 tekstur (temat a/b × tex0/tex1 wg godziny i Blend), nakładka SkyGradientBottom→Top z ich wierszami alfa (dzień: top α=0), horyzont w kolor mgły. Złożenie przybliżone (nie z kodu silnika).
- ENVIRONMENT: dodane wiersze CloudColour (pole 9; beżowy — kolor chmur, nie nieba), SkyGradientTop/TopAlpha/BottomAlpha (pola 14/15/17). SkyTop (wiersz 13) jest w całej tabeli czarny.
- Huawei: niebieskie niebo z chmurami, 54–60 FPS; verify-device PASS (ARM32+ARM64).
- Otwarte: warstwy chmur (ruchome), glow/bloom (wiersze 24/25 + GlowThreshold/BloomScale z tematu), słońce/flara.

## Krok 27 — NPC Oakvale (idle) (2026-11-29, Claude)
- `native/creatures.hpp` (nowy): rekordy `AICreature` z .tng poziomów → definicja CREATURE → tag `Graphic` (CRC32) → mesh MBANK_ALLMESHES (typ 5, ≤80 kości). u32 na offsecie 21 payloadu = indeks CAppearanceDef → lista animacji; idle wybierany HEURYSTYKĄ nazw (`creatureIdleScore`: GENERIC_IDLE > BREATHE_IDLE > *_IDLE), nie logiką CIdleSchedulerDef.
- `mesh.hpp`: `loadStaticMeshLod(input,entry,k)` (rozmiary LOD od offsetu 44 info); LOD1 używany, gdy ma <3/4 trójkątów LOD0.
- `scene-jni.cpp`: JNI `loadCreatures`, `ActorKind`/`actorSpawns`, rysowanie skinProgram (GPU) przed wodą; faza animacji per spawn; cull: dystans min(fogEnd,45 m) + frustum; LOD1 powyżej 12 m.
- Huawei: 30/30 stworzeń, 13 rodzajów, 11 meshy, ładowanie ~1.75 s; 42–52 FPS w wiosce; verify-device PASS (ARM32+ARM64).
- Otwarte: ubrania (części HEAD/TORSO/LEGS, rekordy 41 B w CCreatureDef — nie zdekodowane; mieszkańcy wyglądają na nagich), prawdziwy harmonogram idle, ruch/AI.

## Krok 28 — interakcja z NPC i pierwsze zdarzenie (2026-11-29, Claude)
- JNI: `nearestActor(x,y,maxDist)`, `actorName(i)`, `actorPosition(i)`, `faceActor(i,x,y)` (obrót placementu NPC do punktu; uwaga: `modelPlacement` mnoży skalę ×0.01, stąd `sc*100`).
- WalkActivity: przycisk „Porozmawiaj” gdy NPC ≤ 2.5 m; dotknięcie → NPC i bohater obracają się do siebie, napis (nazwa z definicji + „Dzień dobry.” — ZASTĘPCZY tekst, dialogi gry nie są zdekodowane), licznik rozmówców, log `event=FIRST_TALK` przy pierwszej rozmowie. HUD pokazuje odległość do najbliższego NPC.
- Huawei: działa (CREATURE_OAKVALE_VILLAGER_MALE_UNEMPLOYED), 43–51 FPS; verify-device PASS.
- Otwarte: drzwi — statyczne obiekty są zapieczone w świat-przestrzeni w komórki 64 m (uploadBatch), więc otwieranie wymaga wydzielenia instancji drzwi do osobnego rysowania; teksty dialogów; skrypty zadań.

## Krok 29 — kolizja trójkątowa, schody, raport wydajności (2026-11-29, Claude)
- `native/walk-collision.hpp` (nowy): trójkąty świata z GEOMETRII RENDERU obiektów statycznych (prawdziwe dane kolizji/fizyki Fable nie są zdekodowane), siatka XY 2 m. Pomija materiały przezroczyste/zdegenerowane i obiekty < 0.4 m. ~246k trójkątów, budowa ~190 ms na Huaweiu.
  - `surface(x,y,feet)`: najwyższa powierzchnia „podłogowa” (|nz| ≥ 0.55) pod graczem nie wyżej niż stopy + 0.45 m → schody, ganki, mostki.
  - `blocked(x,y,feet,r)`: walec gracza cięty płaszczyznami na stopy+0.55/1.0/1.6 m; tylko trójkąty strome (nie-podłogowe) blokują. Podłogi nigdy nie blokują (wcześniej pochyłe meshe gruntu blokowały ruch).
- `scene-jni.cpp`: JNI `buildWalkCollision`, `surfaceHeight`; `collideMove` używa trójkątów (stare pudełka OBB = fallback), ślizg: obrót kroku o ±15..75° ze skróceniem cos.
- WalkActivity: stan `heroZ` (wejście na obiekt natychmiast, spadanie do 9 m/s), log „on object/on terrain”, HUD „stopy +X m”, log „blocked at …” (co 30 klatek), log `perf` co 30 s (fps + RuntimeMetrics).
- Huawei: wejście po schodach karczmy (+0.40 m) do drzwi; ściany/płoty blokują, ślizg po skośnym płocie działa.
- Raport po rozgrzaniu (5 min, skrypt chodzi/obraca): 40–57 FPS w ruchu po wiosce, 58–60 gdy stoi przy ścianie; PSS 184→194 MB bez wzrostu (bez wycieku); CPU procesu ~30–60% jednego rdzenia. Część okien zawyżona (bohater utknął przy ścianie terenu) — pełny pomiar ze stałą trasą: otwarte.
- Host: `scratchpad wc.cpp` (g++ -include memory) pokazuje, które obiekty blokują punkt.

## Krok 30 — ubrania NPC (2026-11-30, Claude)
- Payload CREATURE: lista komponentów `{u32 tag, u32 indeks definicji, u32 właściciel}` od offsetu 5 (indeksy na 9+12k). Komponent `CCreatureDef` zawiera rekordy opcji części z id MBANK_ALLMESHES (np. mężczyzna z Oakvale: 8× MESH_BS_MALE_MIDDLE_HEAD_*, 4× TORSO, 4× LEGS; rekordy ~41/29 B — układ nie w pełni zdekodowany).
- `creatures.hpp`: id znajdowane skanem (mesh typu 5) i grupowane po nazwie _HEAD_/_TORSO_/_LEGS_ (heurystyka nazw); każdy spawn dostaje deterministyczny zestaw (indeks spawnu). Prawdziwego losowania/CTCRandomAppearanceMorph nie odtworzono.
- `load-index.hpp`: `DefinitionIndex::typeOf(i)`, `indexed(i,klasa)` (szybki odczyt po indeksie globalnym); poprawka: definicje bez nazwy (komponenty, name=0xFFFFFFFF) nie rzucają już `unordered_map::at`.
- `scene-jni.cpp`: części = dodatkowe ActorKind (mesh części + idle właściciela), `CreatureSpawn.extraKinds`; gdy są głowa+tors+nogi, ciało UNCLOTHED jest ukryte (części tworzą całą postać — potwierdzone wizualnie, bez dziur). Części zawsze LOD0.
- Huawei: 38 rodzajów części, mieszkańcy, strażnik i handlarz ubrani; tekstury 283 (17 MiB); ładowanie stworzeń ~1.9 s; ~60 FPS w ujęciu z 3 NPC; verify-device PASS.
- Otwarte: LOD części, kolory/warianty tekstur (CAppearanceModifierDef), włosy (CHairCardDef).

## Krok 31 — drzwi (2026-11-30, Claude)
- Drzwi wioski to siatki ze szkieletem (MBANK typ 5, np. MESH_VILLAGE_DOOR_TYPE_03: 4 kości „Scene Root/Box05/Box01/Box03”) z klipami `ANIM_<nazwa bez MESH_>_OPEN` / `_CLOSE` (30 fps, 41 klatek, 1.37 s). Pierwsza klatka OPEN = zamknięte.
- JNI `loadDoors(graphicsFd)` (wołać PO loadCreatures — ono zastępuje listę spawnów): instancje batcha z meshem „*DOOR*” ze szkieletem → wyjęte z zapieczonych komórek 64 m (`Scene::batchHidden`) i rysowane jako spawny GPU skinning (`CreatureSpawn.door` = indeks instancji, `open`, `doorStart`, `doorDur`, środek `cx/cy`). Otwieranie = OPEN do przodu, zamykanie = OPEN wstecz (od bieżącej pozy, gdy przerwane w połowie).
- UWAGA: klip ma w pliku flagę cyclic=1; próbkowany cyklicznie miesza ostatnią klatkę z pierwszą (drzwi „wracały” z 90° do ~30°). Dla drzwi `cyclic=false` (sprawdzone hostem `scratchpad/dr.cpp`: rozwarcie y −18 → −105 cm).
- `nearestDoor(x,y,max)` (po środku bbox), `toggleDoor(i)` → stan; `nearestActor` pomija drzwi. Kolizja: `WalkCollision.owner/off` — trójkąty instancji drzwi (poza zamknięta) wyłączane, gdy otwarte.
- WalkActivity: przycisk „Otwórz drzwi”/„Zamknij drzwi” w zasięgu 2.2 m, log `event=DOOR_OPEN/DOOR_CLOSE`. Hook testowy: plik `door_test` w `/sdcard/Android/data/org.slopport.fable/files/` (treść „<kąt°> <odl. m>”) → start obok najbliższych drzwi, ukryty bohater, przełączanie co 4 s. USUNĄĆ plik po teście.
- Huawei: 7 drzwi (wszystkie MESH_VILLAGE_DOOR_TYPE_03) w Oakvale, skrzydło obraca się widocznie, 45–60 FPS. ANIM_REGION_TRANSITION_GATE_DOOR_01_OPEN nie istnieje (brama regionu zostaje statyczna).
- Otwarte: testowane drzwi stoją na podeście bez domu wokół (do sprawdzenia, czy brakuje budynku czy to taki obiekt); otwierane z obu stron tak samo (brak warunków/zamków); klipy _CLOSE nieużywane.

## Krok 32 — prawdziwe kwestie NPC z text.big (2026-11-30, Claude)
- `native/text-bank.hpp` (nowy): `lang/English/text.big` = BIGB v100, jeden bank TEXT_ENGLISH_MAIN (28913 wpisów: 26807 linii, 2105 grup, 1 [NarratorList]). TOC: u32 liczba statystyk + pary {typ, n}, dalej zwykłe rekordy BIGB.
  - typ 0 (linia): UTF-16LE zakończony 0, potem lp plik źródłowy („ScriptDialogue.lug”), lp GŁOS/mówca („AM1”, „AF2”, „CF1”, „LEV2GRD1”, „NONE”), lp identyfikator.
  - typ 1 (grupa): u32 n + n id linii (warianty). Nazwy wpisów = `Defs/RetailHeaders/text.h`.
- JNI `loadTextBank(fd)` (trzyma własny dup deskryptora), `textLines(name)` → byte[] UTF-8 „mówca\ttekst” (NewStringUTF nie przyjmuje 4-bajtowego UTF-8); Java `NativeScene.textLines` → String[][].
- WalkActivity: rozmowa pokazuje kwestię z grupy `TEXT_AI_OPINION_ACT_GREET_TO_HERO_ASBOY` (bohater jest dzieckiem), kolejne rozmowy z tym samym NPC → `..._REGREET_TO_HERO_ASBOY`, straż → `TEXT_AI_GUARD_GREET_TO_HERO_ASBOY`. Głos = HEURYSTYKA nazw (FEMALE→AF1-3, CHILD/BOY/GIRL→CM1/CF1, reszta AM1-3 wg indeksu NPC); zwierzęta milczą. Prawdziwe przypisanie głosu do stworzenia (CCreatureDef?) niezdekodowane. Tekst angielski (jedyny język w instalacji).
- Telefon: trzeba wgrać `Fable/data/lang/English/text.big` (6.6 MB) do katalogu danych aplikacji.
- Hook testowy: plik `talk_test` w getExternalFilesDir → co 3 s skok do kolejnego NPC i rozmowa. USUNĄĆ po teście.
- Huawei: 30 NPC obejrzanych, 23 ludzi mówi (np. AF2 „Hello boy.”, AM2 „Hello sprog.”, straż „Go careful, sonny.”), 7 kur milczy; 53–54 FPS.
- Otwarte: wybór wariantu nie jest losowy jak w silniku (straże powtarzają tę samą kwestię), audio (dialogue.big/.lut) — brak, polskie tłumaczenie — brak w danych.

## Krok 33 — głos NPC (Dialogue.lut) (2026-11-30, Claude)
- Połączenie tekst→dźwięk wg FableDecomp `docs/formats/AUDIO.md` (MIT), sprawdzone tutaj: `data/Defs/dialoguesnds.bin` = u32 n + n×{crc, soundID}, crc = `definitionTag("SND_"+nazwa wpisu text.big)` (CRC-32 seed 0, bez końcowego xor). soundID = indeks klipu w `Dialogue.lut` = `Dialogue_<N>` w dialogue.big (lipsync).
- `native/dialogue-audio.hpp` (nowy): `SoundIndex` (snds.bin), `VoiceBank` (.lut: TocOffset @+0x28, tabela „LHAudioBankLookupTable” {index,rozmiar,offset-0x2c}, klip 1 niejawnie @0x2c; rekord = u32 index + 32 B nagłówka + RIFF), dekoder Xbox IMA ADPCM (0x0069, mono 22050, blok 36 B → 64 próbki: s0 + 63 nibble, 64. odrzucony).
- Weryfikacja hostem: czasy klipów = czasy lipsync z dialogue.big (8550 „Hello boy.” 0.84 s, 8538 1.19 s, 5528 1.15 s). WAV-y do odsłuchu wysłane użytkownikowi.
- JNI `loadVoices(sndsBytes, lutFd)`, `voiceClip(nazwa)` → short[] PCM; `textLines` zwraca teraz też nazwę wpisu (Java: {mówca, tekst, nazwa}).
- WalkActivity: przy rozmowie odtwarza klip przez AudioTrack (MODE_STATIC, STREAM_MUSIC), nowa kwestia przerywa poprzednią; log `audio_samples=`. Wariant kwestii: indeks `actor*5+licznik` (straże już nie mówią tego samego).
- Telefon: trzeba wgrać `Fable/data/lang/English/Dialogue.lut` (268 MB) i `Fable/data/Defs/dialoguesnds.bin`. Wolne miejsce po wgraniu: 4.0 GB.
- Huawei: bank 12134 klipów, każda kwestia ludzi ma dźwięk (np. AF1 „Good day, lad.” 27200 próbek). Głośności/jakości na telefonie nie odsłuchano (sprawdzone tylko logi + WAV na PC).
- Otwarte: ScriptDialogue(.lut) dla kwestii zadań, ruch ust (lipsync z dialogue.big), 3D/odległość głośności, zwolnienie AudioTrack w onDestroy.

## Krok 34 — ruch ust (lipsync) (2026-11-30, Claude)
- `native/lipsync.hpp` (nowy): `dialogue.big` bank LIPSYNC_ENGLISH_MAIN, wpis `Dialogue_<N>` (N = soundID z kroku 33). Payload: u32 liczba wizemów, {u8 id, cstring nazwa}, u32 fps (43), u32 klatki, na klatkę u8 n + n×{u8 wizem, u8 waga}. Parser kończy dokładnie na końcu wszystkich 12134 wpisów (host `scratchpad/lp.cpp`). Wizemy: AH/EE/OH zawsze, SZ w 8698.
- Pozy: `ANIM_VILLAGER_{MALE,FEMALE}_PHONEME_{AH,EE,MM,OH,SZ,WW}` (graphics.big typ 9, jedna klatka, ale z torami całego ciała — maski AMSK nie parsujemy). Dlatego mieszane są tylko kości twarzy = nie-Bip01/root/movement (Chin, Chin_tip, Top_lip_st, policzki, brwi, oczy).
- `anim.hpp`: `PoseMix` + parametr `skinMatrices(..., mix)` — dla kości z maski lerp macierzy lokalnej do każdej pozy wg wagi. Host `scratchpad/ph2.cpp`: poza AH przesuwa ~190/846 wierzchołków głowy MESH_BS_MALE_MIDDLE_HEAD_01, max 1.3 cm (MM 1.7 cm).
- JNI `loadLipsync(dialogueFd, graphicsFd)` (zestaw wg FEMALE w nazwie rodzaju), `speakActor(i, nazwaKwestii)` → sekundy; jeden mówiący NPC naraz (`Scene::speech`). WalkActivity woła je razem z głosem.
- Telefon: wgrać `Fable/data/lang/English/dialogue.big` (17 MB).
- Huawei: 12 póz, 64 rodzaje powiązane, czasy lipsync = długości kwestii (0.65–1.42 s), 52 FPS. Ruchu ust NIE obejrzano z bliska (kamera za bohaterem) — tylko pomiar hosta.
- Otwarte: parsowanie AMSK zamiast heurystyki nazw kości, zestawy dla straży/dzieci (GENERIC_MAN, BOY_01), zbliżenie kamery przy rozmowie.

## Krok 35 — kamera rozmowy, pozy twarzy straży i dzieci (2026-11-30, Claude)
- WalkActivity: podczas kwestii (czas lipsync, min. 1.2 s, +0.6 s) kamera płynnie (smoothstep, 3/s) przechodzi na ujęcie przez ramię bohatera: oko 1.7 m od NPC w stronę bohatera, 0.45 m w bok, na wysokości głowy (NPC z + 1.6 m), cel = głowa NPC. Gdy odcinek głowa→kamera jest zasłonięty (segmentClear < 0.95), zostaje zwykła kamera.
- loadLipsync: 4 zestawy póz — VILLAGER_MALE (0), VILLAGER_FEMALE (1), BIPED_GENERIC_MAN (2, straż; nie ma pozy AH), BIPED_BOY_01 (3, dzieci). Wybór po nazwie rodzaju (GUARD / CHILD|BOY|GIRL / FEMALE).
- Huawei: zbliżenia na 6 kolejnych rozmówców, usta widocznie otwarte (zęby) w trakcie kwestii; 46–60 FPS.
- Uwaga: w trakcie mówienia oczy wyglądają na przymknięte — pozy fonemów niosą też kości powiek (eye_top/eye_bottom). Do rozważenia: wyłączyć eye_*/brwi z maski albo sparsować AMSK.

## Krok 36 — oczy/brwi poza maską lipsync (2026-11-30, Claude)
- loadLipsync: kości z „eye”/„brow” w nazwie nie biorą póz fonemów (zostają w pozie idle). Po zmianie oczy w zbliżeniach nadal wyglądają na wąskie — najpewniej to sama tekstura/model twarzy w niskiej rozdzielczości, nie lipsync (nie porównano z oryginalną grą). Usta dalej otwierają się widocznie.

## Krok 37 — dźwięki otoczenia i kroki (2026-11-30, Claude)
- Muzyka gry to luźne `data/Sound/*.ogg`, ale nie ma utworu dla Oakvale (dzieciństwo) — region używa motywów dźwiękowych (SOUND_THEME_VILLAGE itp., niezdekodowane). Zamiast muzyki: banki efektów `.lug`.
- `native/sound-bank.hpp` (nowy): `.lug` wg FableDecomp AUDIO.md cz. B (MIT): bloki {char[32], u32, payload}; LHAudioWaveData, LHAudioBankSampleTable (rekordy 652 B: id @260, riffSize @268, riffOffset @272), LHAudioBankCriteiaInfo (tag → id). `decodeRiff`: Xbox ADPCM mono/stereo (nagłówki kanałów po 4 B, słowa 4 B przeplatane per kanał) i PCM16.
- Host: VillageBackground_02 stereo 10.03 s (tabela 10.0 s), krok trawa 0.27 s; WAV-y w scratchpad.
- JNI `openSoundBank(fd)` → slot, `soundClip(slot,id)` → PCM z prefiksem {kanały, rate/10}, `soundTag(slot,tag)` → id.
- `SoundBoard.java` (nowy): pętla tła village.lug #79 (głośność 0.35), losowy odgłos co 3–9 s (krowie dzwonki 1–4, ptaki 5–39, kogut 56–59, psy 40–55, gwar 76–78; WYBÓR RĘCZNY, nie harmonogram silnika); kroki z prawdziwego tagu `SI_HERO_CHILD;SE_FOOTSTEP;MATERIAL_<M>` z Ingame.lug, co 0.55 m (WOOD gdy stoi na obiekcie, inaczej GRASS). AudioTrack MODE_STATIC, odtwarzanie przez reloadStaticData. Pauza/wznowienie z cyklem życia; onDestroy zwalnia też AudioTrack głosu.
- Telefon: wgrać `Fable/data/Sound/village.lug` (3.6 MB) i `Sound/Ingame.lug` (43 MB). Dekodowanie 102 klipów ~3.2 s w wątku ładowania, PO pokazaniu sceny.
- Huawei: kroki podczas marszu (log co 20.), tło i odgłosy startują. Odsłuchu na telefonie nie było.
- Otwarte: materiał z prawdziwej nawierzchni (tekstury terenu), dźwięk 3D/odległość, harmonogram SOUND_THEME, muzyka (.ogg) w innych regionach, pora nocna (NightCreature, nightloop).

## Krok 38 (Claude 2026-11-30): materiał kroków z terenu
- native: TerrainThemes.names (nazwa ENGINE_THEME per indeks), JNI groundTheme(x,y) -> nazwa motywu najbliższej próbki terenu (główny teren lub extraGrounds), "" poza terenem.
- Java: NativeScene.groundTheme, SoundBoard.materialOfTheme (HEURYSTYKA po nazwie: WATER/SEA_->WATER, COBBLE/PAVING/ROCK/STONE->ROCK, SAND/BEACH->SAND, MUD/PATH/EARTH/CROPFIELD->EARTH, reszta GRASS); na obiekcie (most/podest) WOOD.
- Ingame.lug ma kroki dla 7 materiałów (EARTH,SAND,ROCK,WOOD,GRASS,MUD,WATER). Logcat: "footstep MAT theme=..." przy zmianie materiału.
- Test Huawei: marsz po Oakvale przełącza EARTH (GROUND_PATH_DRYMUD_GREEN) / GRASS / ROCK (GROUND_PAVING_GRASS_GREEN) / WOOD. verify-device PASS.
- Nie zrobione: prawdziwy materiał dźwiękowy motywu (jeśli ENGINE_THEME go przechowuje) nie jest zdekodowany; nie sprawdzone na ucho.

## Krok 39 (Claude 2026-11-30): zadanie „Birthday Gift” — intro ojca
- native: drugi bank mowy dla kwestii skryptowych (SpeechBank "ScriptDialogue.lug"): JNI `loadScriptVoices(snds, lutFd, dialogueFd)` = Defs/scriptdialoguesnds.bin + lang/English/ScriptDialogue.lut (229 MB, wypchnięty na telefon) + dialogue.big bank LIPSYNC_ENGLISH_SCRIPT (5310 wpisów). `voiceClip`/`speakActor` szukają najpierw w Dialogue, potem w Script.
- WalkActivity: rozmowa z CREATURE_HERO_FATHER (Brom, TEXT_GUI_NPCNAME_SPECIAL_FATHER_NAME) przy fatherFlag==0 odtwarza TEXT_QST_048_FATHER_INTRO_10/20/30/60/70/80/100 z głosem, lipsync i kamerą rozmowy; po ostatniej kwestii `NativeQuestRules.fatherIntroBoundary(flag,true)` (odzyskana reguła NOVI_LiveFather, bajt +0x52) ustawia flagę 1 → zdarzenie QUEST_START, HUD „Zadanie: Birthday Gift — <OBJECTIVE_01>”. Kolejne rozmowy z ojcem = zwykłe powitania.
- HEURYSTYKA: kolejność kwestii = numeracja bez _90 (_90 „That should be enough…” jest na wypłatę za dobre uczynki); prawdziwa sekwencja skryptu/cutscenki silnika nie jest zdekodowana. Flaga tylko w pamięci (brak zapisu).
- Hook testowy: plik `father_test` w files/ → start obok ojca i jedna rozmowa.
- Huawei: 7 kwestii, długości audio = lipsync (1.05–4.93 s), QUEST_START flag=1, ~60 FPS w ujęciu. verify-device PASS.
- Dalej: dobre uczynki (OBJECTIVE_02: wypłata u ojca, _90), handlarz (OBJECTIVE_03), siostra (OBJECTIVE_04), zapis flagi.

## Krok 40 (Claude 2026-11-30): całe zadanie „Birthday Gift” (Q_NewOakValeIntro)
- native: `CreatureSpawn.script` = ScriptName z .tng; JNI `actorScript(i)`. Role Oakvale (log „actor scripts”): NOVI_LiveFather, NOVI_Theresa, NOVI_BookTrader, NOVI_AffairWife/Man/Woman, NOVI_BarrelMan/BarrelThug, NOVI_Bully/Victim/TeddyGirl, NOVI_Guard×3, NOVI_Villager. UWAGA: OVI_DeadFather (ojciec po ataku) też jest rozstawiony — do ukrycia, gdy będą sekcje PreAttack/PostAttack.
- Java `BirthdayQuest.java` (nowy): maszyna stanów rozmów, wszystkie kwestie TEXT_QST_048_* z głosem (ScriptDialogue). Uczynki: romans (powiedz żonie = dobry; łapówka od męża = zły +1 zł), miś Rosie (dziewczynce = dobry; łobuzowi = zły +1 zł), pilnowanie beczek 20 s w promieniu 6 m (odejście = porażka). Ojciec: wypłata 1 zł za dobry uczynek (+_90 przy ≥3 zł), handlarz: słodycze za 3 zł, Theresa: wręczenie → QUEST_COMPLETE. Cele w HUD z TEXT_QUEST_OAKVALE_INTRO_OBJECTIVE_0x.
- WalkActivity: ogólna kolejka kwestii (`lineQueue`, głos+lipsync+kamera+napis „Mówca: tekst”), pytania Tak/Nie = AlertDialog z oryginalnym tekstem pytania, odpowiedź wraca na wątek renderu (`renderTasks`).
- HEURYSTYKI/ZASTĘPSTWA: przebieg odtworzony z treści kwestii, nie ze skryptu silnika; łobuz odstraszany rozmową (brak walki); miś to flaga (brak obiektu w świecie); NPC nie chodzą (żona nie biegnie do męża itd.); stan tylko w pamięci (brak zapisu).
- Hook testowy `quest_test`: automatyczne przejście 16 kroków (odpowiedzi: nie bierze łapówek, reszta „Tak”). Huawei: komplet zdarzeń FATHER_INTRO_START → … → REWARD paid=3 → SWEETS_BOUGHT → QUEST_COMPLETE; 57 kwestii, wszystkie z audio. verify-device PASS. Log: build/quest-log.txt. Okno Tak/Nie nie klikane ręcznie (test odpowiada automatycznie).
- Dalej: zapis stanu zadania, walka (łobuz, beczki), ruch NPC skryptowych, atak bandytów (THERESA_BANDITS, OVI_DeadFather).

## Krok 41 (Claude 2026-11-30): zapis prototypowy (tydz. 46–47)
- `SaveSlot.java` (nowy): files/save/slot0.json = {version:1, crc:CRC32(body), body}. Zatwierdzanie: zapis .tmp + fsync → stary .json → .json.bak → rename .tmp → .json. Wczytanie: .json, a gdy odrzucony (zły JSON/CRC/wersja) → .json.bak. Własny format SlopPort, NIE fablowy .sav.
- `BirthdayQuest.toJson/fromJson`; trwające pilnowanie beczek nie jest zapisywane (barrel wraca do 0). `state()` zawiera też flagę ojca i met=T(rader)S(ister)B(ully).
- WalkActivity: zapis na wątku renderu, gdy zmienił się stan zadania lub co 15 s (pozycja/yaw bohatera), tylko gdy nie gra kolejka kwestii i nie ma pytania; wczytanie przy starcie (pomijane przy `quest_test`). Log: „save load/restored/written”.
- Huawei: zapis ~10 ms; test: quest_test 200 s → force-stop (bez onPause) → restart odtworzył flag=1 met=TSB good=2 unpaid=2 affair=3 teddy=3 i pozycję; potem ojciec wypłacił 2 zł (REWARD paid=2). Uszkodzony slot0.json („garbage”) → odrzucony, wczytany .bak. verify-device PASS.
- Otwarte: wiele slotów/UI zapisu, zapis drzwi/świata, test przerwania w trakcie rename.

## Krok 42 (Claude 2026-11-30): pierwsza walka — cios bohatera i reakcje NPC
- native: `CreatureSpawn.react/reactStart` + `Scene::reacts` (klipy wczytywane raz po nazwie, wiązane per mesh przy pierwszym rysowaniu); JNI `actorReact(graphicsFd, i, clip)` odtwarza jednorazowy klip zamiast idle, zwraca czas trwania.
- WalkActivity: przycisk „Uderz” → ANIM_HERO_UNARMED_STRIKE_RIGHT_2_1 (HERO_CLIPS[3], 0.83 s, bez ruchu w trakcie); w 40% klipu trafienie najbliższego NPC w zasięgu 1.8 m i ±60° od kierunku bohatera. Reakcja: ANIM_VILLAGER_BOY_GET_HIT_NORMAL_BACK_01 (dzieci/łobuz/siostra), ANIM_VILLAGER_FEMALE_GET_HIT_BACK_01, ANIM_VILLAGER_MALE_GET_HIT_BACK_01; zwierzęta bez reakcji. Zasięg/kąt/moment = wartości wybrane, nie dane walki silnika.
- BirthdayQuest.onHit: łobuz — 3 ciosy (GET_OFF_10, GET_OFF_20, GOING_AWAY) → BULLY_BEATEN (zastępstwo rozmową z kroku 40 usunięte; rozmowa z łobuzem = tylko GET_LOST_10..40). Uderzenie ofiary = zły uczynek (raz). Pozostali: kwestie ON_HIT/DONT_HIT/TEMPER. Brak HP, obrażeń, kontrataku.
- Hooki: `hit_test` (3 ciosy w łobuza, potem rozmowa z ofiarą), `quest_test` ma teraz kroki HIT_NOVI_Bully×3.
- Huawei: hit_test → 3× trafienie (dist 1.2 m, klip reakcji 1.77 s) → BULLY_BEATEN → GOT_TEDDY. Pełny quest_test (log build/quest-full.txt): FATHER_INTRO_START → … → BULLY_HIT×3 → BULLY_BEATEN → GOT_TEDDY → … → QUEST_COMPLETE. verify-device PASS. Uwaga: logcat -d po >5 min gubi wpisy — logować strumieniowo do pliku.
- Otwarte: obrażenia/HP, kontratak, blok, kopnięcia (klipy ANIM_HERO_UNARMED_KICK_* są), niszczenie beczek, straż reagująca na złe uczynki.

## Krok 43 (Claude 2026-11-30): ukryty martwy ojciec, rozbijalne beczki
- native: `CreatureSpawn.hidden` + JNI `setActorHidden(i,b)` (nie rysowany, pomijany w nearestActor). WalkActivity ukrywa OVI_DeadFather (ojciec ze sceny po ataku; prolog używa NOVI_LiveFather).
- native: JNI `breakInstance(x,y,range,definition)` — najbliższa widoczna instancja batcha o danym DefinitionType (np. OBJECT_BARREL_BREAKABLE) zostaje ukryta (batchHidden + batchDirty → ponowny upload) i traci kolizję (walk->off). Zwraca "indeks\tmesh". Brak odłamków/animacji rozbicia; dźwięk = krok WOOD (zastępstwo). Ukrycie ~0.4 ms + re-upload.
- Oakvale ma 14× OBJECT_BARREL_BREAKABLE (log „props”). Cios bez trafionego NPC sprawdza beczkę 0.9 m przed bohaterem (promień 1.3 m).
- BirthdayQuest: pilnowanie beczek liczone przy najbliższej rozbijalnej beczce od robotnika (~18 m od niego; wcześniej od miejsca rozmowy): dojść w 30 s (8 m), potem 20 s w promieniu 8 m. `onBarrelBroken`: podczas pilnowania zły uczynek (raz), chuligan WELLDONE, po czasie robotnik LETDOWN_BROKEN_10..30 zamiast THANKS. Rozbite beczki nie są zapisywane (wracają po restarcie).
- Hooki: `barrel_test` (przysługa → dojście → prawdziwy cios w beczkę); `quest_test` ma krok GOTO_BARRELS.
- Huawei: barrel_test: BARREL_WATCH_ARRIVED → cios → „attack broke 661 MESH_BARREL_SMASHABLE_01” → BAD_DEED_BARREL_SMASH → BARREL_WATCH_BROKEN + 3 kwestie robotnika z głosem. Pełny quest_test (z GOTO_BARRELS → BARREL_WATCH_ARRIVED) → QUEST_COMPLETE; verify-device PASS.
- Otwarte: zawartość beczek (złoto?), odłamki, prawdziwy dźwięk rozbicia, zapis stanu świata.


## Krok 44 (Codex 2026-12-01): trwały stan rozbitych beczek

Sprawdzono aktualny kod i ostatnie wpisy: kroki40–43 wprowadziły prototyp BirthdayQuest, zapis quest/pozycja, pierwsze ciosy i rozbijanie beczek. Wcześniejszy stan rozmowy o trzech instancjach był nieaktualny. Zachowano istniejące heurystyki questa; ten krok nie jest nowym odbiorem zgodności zadania z PC.

Dodano WorldState v1 do istniejącego zapisu SlopPort: mapa i lista broken_barrels jako ciągi UID, bez zależności od indeksu batcha. NativeScene śledzi wyłącznie faktycznie rozbite beczki, oddzielnie od tymczasowego ukrycia drzwi/NPC. Przy odtworzeniu cała lista jest walidowana przed zatwierdzeniem ukrycia oraz wyłączenia kolizji. Ponowne zastosowanie stanu jest idempotentne i addytywne; nowe wczytanie populacji czyści listę. Przebudowa kolizji uwzględnia zapisane UID. WalkActivity dopisuje world przy autosave, śledzi zmianę liczby rozbitych beczek oraz odczytuje sekcję world, jeśli istnieje. Stare zapisy bez tej sekcji nadal przechodzą dawną ścieżkę, przy zgodnej mapie.

Huawei ARM32 i ARM64: PASS. Próba objęła jedną z8 beczek West, zapis/odczyt przez prawdziwy SaveSlot w osobnym katalogu cache, odrzucenie uszkodzonego głównego pliku i odczyt .bak, nową scenę z innym indeksem tej samej beczki, trwałe ukrycie i usunięcie jej powierzchni kolizji. Pięć błędnych stanów (duplikat, częściowo poprawna lista z nieznanym UID, wersja, mapa i liczbowy UID) odrzucono bez częściowej zmiany. Slot0 gracza nie był używany w tej próbie. Pełne testy urządzenia, niezależne porównania tekstur, replay znanej reguły oraz34 testy Python przeszły. ARM64 przywrócony.

APK SHA256:058047f655973db51131b2e4c28d04261d7adbc0df1be97adf144daf10213c05. Dowody: docs/evidence/week-047-world-barrels-{device,textures,replay,summary}.json.

Otwarte: próba force-stop/relaunch WalkActivity z tym stanem; przerwanie zapisu podczas rename; wiele slotów i UI; zapis drzwi/NPC i pozostałego świata. Algorytm SaveSlot nie był zmieniany i ten test nie dowodzi odporności na utratę zasilania. Do załadowania starszego stanu w istniejącej scenie trzeba najpierw ponownie wczytać populację. Cały cel roadmapy do208 pozostaje aktywny.


## Krok 45 (Codex 2026-12-01) — kopia zapasowa po odzyskaniu stanu

SaveSlot waliduje główny plik przed przeniesieniem go do .bak. Uszkodzony plik główny jest usuwany przy zachowaniu istniejącej kopii. Wspólna funkcja readBody sprawdza JSON, wersję i CRC podczas odczytu oraz wyboru kopii. Huawei ARM32 i ARM64 przeszły test odzyskania, kolejnego zapisu, zachowania identycznych bajtów poprawnej kopii i ponownego odzyskania po drugim uszkodzeniu głównego pliku. Pełny verify-device oraz34 testy Python przeszły. Dowód w docs/evidence/week-047-save-backup-recovery.json. Przerwanie zapisu podczas rename i pełny restart WalkActivity pozostają otwarte.


## Krok 46 (Codex 2026-12-01) — odzyskanie zapisu między procesami

SaveRestartChecks i tools/verify-save-process.ps1 uruchamiają trzy fazy w różnych procesach, z force-stop pomiędzy nimi. Seed tworzy poprawną kopię i uszkadza główny plik. Kolejny proces odzyskuje dane, zapisuje ponownie, sprawdza identyczność bajtów kopii i ponownie uszkadza plik główny. Trzeci odzyskuje pierwotny stan oraz pełny UID tekstowy. Huawei ARM32 i ARM64 przeszły wszystkie fazy, przy trzech różnych PID na ABI. Test używa własnego katalogu cache i usuwa swoje pliki. Przywrócono instalację ARM64. Dowód w docs/evidence/week-047-save-process-recovery.json. Próba dotyczy SaveSlot. Pełny restart WalkActivity z odtworzeniem świata i przerwanie podczas rename wymagają dalszej weryfikacji.


## Krok 47 (Codex 2026-12-01) — restart WalkActivity z zapisanym światem

Dodano profil testowy save_restart_probe w katalogu cache i WalkSaveRestartChecks. Próba otwiera rzeczywisty ekran gry, czeka na załadowanie świata, rozbija jedną beczkę i czeka na autosave sekcji world. Skrypt zatrzymuje proces przez force-stop i ponownie uruchamia ekran. Po pełnym ładowaniu NativeScene.brokenBarrelCount wynosi1. Osobna faza sprząta pliki profilu. Huawei ARM32 i ARM64 przeszły seed, recover i cleanup w trzech różnych procesach na ABI. Domyślny profil slot0 ma dotychczasową ścieżkę. Dowód w docs/evidence/week-047-walk-save-restart.json. Przywrócono instalację ARM64.34 testy Python przeszły przed próbą. Kontrola odtworzenia dotyczy jednej rozbitej beczki. Przerwanie zapisu podczas rename, pełny stan drzwi/NPC i pozostałe kryteria roadmapy pozostają otwarte.


## Krok 48 (Codex 2026-12-01) — odzyskanie ze stanu pośredniego zapisu

Próba przygotowuje rzeczywiste pliki SaveSlot w stanie backup + poprawny niezatwierdzony tmp przy braku pliku głównego. Następny proces, po force-stop, odzyskuje wcześniejszy zatwierdzony stan z kopii. Sprawdzany jest pełny tekstowy UID. Huawei ARM32 i ARM64 przeszły obie fazy w różnych procesach. Pliki próby usunięto i przywrócono instalację ARM64. Dowód w docs/evidence/week-047-save-interrupted-commit.json. To sprawdzenie przygotowanego stanu plików. Fizyczne odcięcie zasilania oraz trwałość operacji katalogowych po awarii systemu wymagają dalszej weryfikacji.


## Analiza kolejnego kroku — zapis drzwi

Sprawdzono bieżący loader i toggleDoor. Trwały UID drzwi można odczytać z batch.instances[actorSpawns[i].door].record.uid. Odczyt zapisu wymaga odtworzenia open, końcowej pozy animacji doorStart/doorDur i flagi kolizji. Walidacja drzwi oraz beczek musi poprzedzać zastosowanie obu sekcji, aby błąd jednej nie powodował częściowego odtworzenia świata. Dowód źródłowy w docs/evidence/week-047-door-save-audit.json. Implementacja zapisu drzwi pozostaje otwarta.


## Krok 49 (Codex 2026-12-01) — zapis otwartych drzwi

WorldState v2 zawiera open_doors z trwałymi UID i broken_barrels. Formatv1 nadal odtwarza beczki. NativeScene waliduje wszystkie zapisane drzwi przed zastosowaniem transakcji beczek, następnie ustawia docelowe otwarcie drzwi, końcowy czas animacji i flagę kolizji. WalkActivity uwzględnia zmianę listy drzwi w autosave.

Huawei ARM32 i ARM64 przeszły seed/recover/cleanup po force-stop. Po odtworzeniu ekran gry zgłasza jedną rozbitą beczkę i jedne otwarte drzwi. Niepoprawny UID beczki przy pustej liście drzwi oraz niepoprawny UID drzwi przy poprawnej liście beczek odrzucono bez częściowej zmiany stanu. Dowód w docs/evidence/week-047-door-save-restart.json. Bezpośrednie porównanie obrazu pozy drzwi i pomiar kolizji po odtworzeniu wymagają osobnej próby. Pełny verify-device nowej wersji rozpoczęto, wynik w build/door-save-regression/device.json wymaga sprawdzenia.


## Regresja po zapisie drzwi — 2026-12-01

Pełny verify-device przeszedł na Huawei ARM32 i ARM64. Przeszły również niezależne porównania tekstur, replay znanej reguły i34 testy Python. Dowód w docs/evidence/week-047-door-save-regression.json, raport pełny w build/door-save-regression/device.json. Bezpośrednie sprawdzenie pozy i kolizji drzwi po odtworzeniu nadal wymaga osobnej próby.


## Krok 50 (Codex 2026-12-01) — kolizja drzwi po odtworzeniu

Rozszerzono próbę restartu WalkActivity o243 identyczne ruchy w otoczeniu wybranych drzwi na trzech wysokościach. Zebrano odpowiedzi przy zamknięciu, następnie odtworzono zapisane otwarcie przez WorldState i ponowiono ruchy. Na obu ABI wystąpiły zmienione wyniki kolizji. Próba seed/recover/cleanup po force-stop przeszła na Huawei ARM32 i ARM64, razem z kontrolą zachowania beczki i odrzucania niepoprawnych UID. Dowód w docs/evidence/week-047-restored-door-collision.json. Sprawdzenie obrazu końcowej pozy animacji drzwi pozostaje otwarte.


## Krok 51 (Codex 2026-12-01) — końcowa poza drzwi po odczycie

Renderer i diagnostyka doorPose korzystają ze wspólnego doorAnimationTime. Test po restarcie odczytuje wszystkie macierze kości drzwi, uruchamia zamykanie, sprawdza zmianę pozy, a następnie otwiera drzwi zwykłą animacją i wymaga dokładnej zgodności końcowych macierzy z pozą odtworzoną z zapisu. Huawei ARM32 i ARM64 przeszły próbę wraz z restartem, kontrolą kolizji i odrzucaniem niepoprawnego stanu świata. Dowód w docs/evidence/week-047-restored-door-pose.json. Porównanie dotyczy macierzy kości używanych przez renderer, a porównanie obrazów oraz zgodności z oryginalnym PC wymaga dalszej próby.


## Krok 52 (Codex 2026-12-01) — liczniki walki w zapisie zadania

BirthdayQuest zapisuje bullyHits, victimHits i barrelsBroken oraz uwzględnia je w sygnaturze wyzwalającej autosave. Przy odczycie starszych zapisów liczniki otrzymują wartości domyślne, a pokonany już łobuz zachowuje próg3. Huawei ARM32 i ARM64 przeszły test zdarzeń po serializacji: dwa ciosy w łobuza, zapis/odczyt i trzeci cios kończą potyczkę. Ponowne trafienie ofiary po odczycie zachowuje liczbę złych uczynków1. Sprawdzono zmianę sygnatury autosave po pojedynczym ciosie i domyślne wartości starego formatu. Test używa natychmiastowych callbacków rozmowy i sprawdza istniejący prototyp przebiegu. Dowód w docs/evidence/week-047-quest-save-counters.json. Pełny test akcji przez przycisk walki i restart WalkActivity dla tych liczników pozostaje otwarty.


## Krok 53 (Codex 2026-12-02) — sekcje NPC

CreatureSpawn zachowuje UID i sekcję TNG. Oddzielna flaga sectionActive steruje renderowaniem oraz wyborem rozmówcy, celów ciosu i aktorów prototypu questa. WalkActivity wybiera NULL i Q_NewOakValeIntro_PreAttack przy starcie. Zastąpiono indywidualne ukrycie martwego ojca wyborem sekcji.

Huawei ARM32 i ARM64 przeszły próbę: żywy ojciec jest aktywny w sekcji przed atakiem, martwy w Q__OakValeIntro_PostAttack. Przełączenie sekcji zmienia dostępność celu nearestActor, a powrót wyklucza martwego ojca z wyboru rozmówcy. Przeszła też dotychczasowa próba restartu świata z drzwiami i beczką.34 testy Python przeszły. Dowód w docs/evidence/week-024-creature-sections.json. Automatyczny przebieg ataku, zapis aktywnych sekcji oraz aktywacja statycznych obiektów sekcji pozostają otwarte.


## Krok 54 (Codex 2026-12-02) — sekcje NPC w zapisie

WorldState v3 zapisuje creature_sections, gdy dokonano wyboru sekcji. Odczyt zachowuje obsługę formatówv1/v2. NativeScene waliduje całą listę sekcji przed odtworzeniem beczek i drzwi, a następnie zatwierdza aktywność NPC. Autosave uwzględnia zmianę sekcji.

Huawei ARM32 i ARM64 przeszły zapis sekcji Q__OakValeIntro_PostAttack, force-stop i ponowne uruchomienie WalkActivity. Przed zmianami testowymi w nowym procesie aktywny jest martwy ojciec, a żywy nieaktywny. Zachowane są otwarte drzwi i rozbita beczka. Duplikaty sekcji odrzucono przy zachowaniu wcześniejszych stanów drzwi i beczek. Dowód w docs/evidence/week-047-creature-sections-save.json. Automatyczny przebieg ataku, sekcje statycznych obiektów i zgodność całego zadania z PC pozostają otwarte.


## Kontrola po kroku 54 — 2026-12-02

Pełny verify-device przeszedł na Huawei ARM32 i ARM64 dla APK 8dac84b2ce00dab90d6ef44a70e36a0e2d68075824d0508f4991d23431240da3. Niezależne porównania tekstur i replay sprawdzanych reguł z Windows oraz 34 testy Python również przeszły. Dowód w docs/evidence/week-047-creature-sections-regression.json. To kontrola zakresu istniejącego zestawu testów, nie odbiór całej kampanii.

Inwentaryzacja wszystkich 12 map wskazanych przez WalkActivity jest w docs/evidence/week-024-region-sections-inventory.json. Główne mapy zawierają 9 obiektów sekcji przed atakiem i 44 obiekty sekcji po ataku. Lista początkowych zadań WLD nie określa bezpośrednio aktywacji tych sekcji; zachowanie kontrolera zadań nadal wymaga ustalenia. Obiekty statyczne nie zostały jeszcze objęte wyborem sekcji.


## Krok 55 (Codex 2026-12-02) — zachowanie otwartych drzwi przy odbudowie kolizji

buildWalkCollision odtwarza wyłączenie kolizji otwartych drzwi na podstawie ich bieżącego stanu. Wcześniej odbudowa uwzględniała rozbite beczki, lecz otwarte drzwi odzyskiwały kolizję zamkniętego modelu. Nowa struktura jest zatwierdzana dopiero po sprawdzeniu powiązań drzwi.

Huawei ARM32 i ARM64 przeszły seed/recover/cleanup po force-stop. Po odczycie test porównuje dokładnie 243 odpowiedzi ruchu przy zamkniętych drzwiach i 243 przy otwartych przed odbudową oraz po niej: wszystkie 486 odpowiedzi są identyczne na każdym ABI. Próba nadal sprawdza zapis jednej beczki i jednych drzwi, fazę NPC, 48 wartości pozy drzwi oraz 3 odrzucenia niepoprawnego stanu. Dowód w docs/evidence/week-047-door-collision-rebuild.json. Przywrócono instalację ARM64. APK: db7075475dda695b6c010edd85c9a967371c27d51758f16f3535dca5146d5f7f. Pełna regresja była wykonana dla poprzedniego APK; nowa wersja przeszła rozszerzoną próbę restartu. Kolizja nadal opiera się na geometrii renderowania, a zgodność z oryginalnym systemem fizyki i obsługa sekcji obiektów statycznych pozostają otwarte.


## Krok 56 (Codex 2026-12-02) — wspólne sekcje świata i zapis v4

Wybór sekcji TNG obejmuje teraz NPC, statyczne obiekty i animowane drzwi. staticVisible jest wspólnym warunkiem dla wypiekania geometrii do komórek renderera oraz wyboru obiektu do rozbicia. Kolizja łączy aktywność sekcji z ukryciem zniszczonego obiektu i otwarciem drzwi; zamknięte drzwi zachowują kolizję mimo ukrycia statycznego zastępnika. Przebudowa kolizji stosuje te same reguły. Publiczne API setWorldSections/worldSections zastępuje użycie nazw ograniczonych do NPC, zachowując starsze metody jako aliasy.

WorldState v4 zapisuje world_sections. Odczyt v3 migruje creature_sections do wspólnego wyboru świata; odczyt v1/v2 pozostaje obsługiwany. Autosave uwzględnia wybór sekcji świata.

Huawei ARM32 i ARM64 przeszły seed/recover/cleanup po force-stop. Wczytano wszystkie 44 statyczne instancje po ataku: przy ich aktywacji warunek renderera dopuszcza 44 obiekty, a kolizja zawiera 68773 aktywne trójkąty tej sekcji. Po wyłączeniu sekcji obie liczby wynoszą zero. Sekcja przed atakiem dopuszcza 9 obiektów. Próba sprawdza powrót między fazami, pusty wybór sekcji (również brak wyboru drzwi), odczyt starego v3, odtworzenie fazy po restarcie i dotychczasowe 486 porównań ruchu przy odbudowie kolizji. Przeszły 34 testy Python. Dowód w docs/evidence/week-024-world-sections-save.json. APK: e070c106f38ee611d23c1e041eab66b03200206fe98ab0c127bceb283edbcbe9.

Zakres dowodu obejmuje warunek geometrii renderera i rzeczywistą strukturę kolizji; nie obejmuje porównania zrzutów obrazu z PC. Przełączanie faz w próbie jest jawne. Oryginalny kontroler ataku i automatyczny przebieg kampanii nie są jeszcze odtworzone. Pełny verify-device nowej wersji przeszedł na ARM32 i ARM64. Przeszły niezależne porównania tekstur i replay sprawdzanych reguł Windows. Dowód w docs/evidence/week-024-world-sections-regression.json. Przywrócono instalację ARM64.


## Analiza oryginalnego sterowania sekcjami — 2026-12-02

Lokalna Ghidra przeanalizowała konstruktor 0x00DAAC00 (220 bajtów) i Init 0x00DAADD0 (3306 bajtów) klasy Q_NewOakValeIntro. Init zawiera 42 bezpośrednie odwołania do kluczy tekstów reakcji mieszkańców, ale nie zawiera bezpośrednich argumentów nazw sekcji przed/po ataku. Skan ograniczonego zakresu kodu 0x00DAAC00–0x00DBF000 znalazł 5 kandydatów odwołań do tych nazw, m.in. 0x00DAC170, 0x00DBE0C8 i parę 0x00DBE3C9/0x00DBE3F2. To punkty wejścia dalszej analizy, nie dowód warunków aktywacji ani kolejności zdarzeń. Metadane i sumy w docs/evidence/week-024-original-section-init-audit.json; surowe dekompilacje pozostają w ignorowanym build.


## Krok 57 (Codex 2026-12-02) — oryginalny fragment przejścia po ataku

Przeanalizowano lokalną Ghidrą funkcje 0x00DBDE40 (1172 bajty), 0x00DBE2E0 (212) i 0x00DBE3C0 (285). Pierwsza czeka na wynik zapytania StartOakVale, rozdziela inicjalizację i późniejszą fazę na podstawie bajtu zadania +0x50 i wywołuje 0x00DBE3C0. Znaczenie wszystkich wywołań interfejsu oraz dokładna semantyka flagi nie są jeszcze dowiedzione.

Nowy windows-oakvale-phase-oracle wykonuje 150 bajtów oryginalnego prefiksu 0x00DBE3C0–0x00DBE456 w osobnym procesie x86 Windows, po sprawdzeniu SHA oryginalnego EXE. Własne zastępniki konstruktora/destruktora tekstu i czterech wywołań interfejsu rejestrują argumenty; oryginalne literały pobierane są z pliku przy uruchomieniu. Trzy wykonania dały identyczną kolejność: slot0x450(Q__OakValeIntro_PostAttack), slot0x460(Q_NewOakValeIntro_PreAttack,0), slot0xa18(23.0f), slot0xa40(ENVIRONMENT_OV_POSTATTACK,0). verify-oakvale-phase-oracle.ps1 buduje i sprawdza wynik. Dowód w docs/evidence/week-024-original-phase-prefix.json.

Nie wykonywano oryginalnych ciał metod silnika, dalszego fragmentu ustawiającego cel ani sceny ataku. Próba ustala argumenty i kolejność wywołań prefiksu, a nie pełny przebieg kampanii. APK pozostaje e070c106f38ee611d23c1e041eab66b03200206fe98ab0c127bceb283edbcbe9 z odebranego kroku56. Kolejny zakres to ustalenie metod interfejsu i właściwych warunków wyzwolenia oraz połączenie zmiany sekcji z godziną i środowiskiem, bez wymuszania przebiegu przez heurystykę BirthdayQuest.


## Krok 58 (Codex 2026-12-02) — zapis godziny i środowiska świata

WorldState v5 zapisuje hour i lighting_theme wraz z sekcjami, drzwiami i beczkami. Odczyt v1–v4 pozostaje obsługiwany i zachowuje bieżącą godzinę/środowisko, których te formaty nie zapisywały. Godzina musi być liczbą skończoną, nazwa środowiska tekstem i odnosić się do wcześniej wczytanego zestawu. NativeScene sprawdza te dane przed zmianą świata; zatwierdzenie godziny i środowiska następuje dopiero po walidacji stanu obiektów. Autosave uwzględnia obie wartości.

Silnik przechowuje wczytane zestawy oświetlenia i pozwala je wybierać po nazwie. WalkActivity przygotowuje ENVIRONMENT_OV_POSTATTACK (oryginalny wpis2367 typu ENVIRONMENT_THEME_DAY) oraz dotychczasowe środowisko regionu. Tekstury nieba są zbierane dla obu zestawów przed wczytaniem materiałów.

Huawei ARM32 i ARM64 przeszły seed/recover/cleanup po force-stop. Nowy proces odtwarza godzinę23, ENVIRONMENT_OV_POSTATTACK i wszystkie11 sprawdzanych wartości próbki używanej przez renderer (światło rozproszone, otoczenia, mgła i jej zasięg). Próbka różni się od dziennej. Zachowane są dotychczasowe stany sekcji, drzwi i beczki oraz486 porównań ruchu po odbudowie kolizji. Odczyt v3 nadal przechodzi. Trzy dodatkowe błędne żądania (tekst zamiast godziny, nieznane środowisko, nieznane drzwi przy poprawnej innej godzinie/środowisku) odrzucono bez częściowej zmiany stanu, razem6 odrzuceń. Dowód w docs/evidence/week-047-world-lighting-save.json. Przeszły34 testy Python. APK:351d0b90fc2ac7d7dec8cb92cf571734939f64c6d57de649716b1cb57a1e7c02. Pełny verify-device przeszedł na ARM32 i ARM64, razem z niezależnym porównaniem tekstur i replay sprawdzanych reguł Windows. Dowód w docs/evidence/week-047-world-lighting-regression.json. Przywrócono instalację ARM64.

Próba jawnie wybiera fazę i oświetlenie. Nie jest dowodem automatycznego ataku ani zgodności obrazu z PC. Dotychczasowy model kierunku słońca pozostaje przybliżony. Pierwotne warunki wyzwolenia i połączenie kontrolera zadania z tą zmianą wymagają dalszego odtworzenia.


## Dalsza identyfikacja interfejsu faz — 2026-12-02

Lokalne wpisy vtable oryginalnego EXE potwierdzają adresy metod wskazanych w przypiętym ghidra_out/cgsi_slots_aligned.tsv: slot0x450 ->0x00892E80 ActivateQuest, slot0x460 ->0x00892F00 DeactivateQuest, slot0xa18 ->0x0088FDC0 SetTimeOfDay, slot0xa40 ->0x0088FEE0 TransitionToTheme. Przeanalizowano cztery ciała lokalną Ghidrą. To istotne rozróżnienie: oryginał uruchamia i zatrzymuje zadania, a sam filtr sekcji TNG nie odtwarza całego ich cyklu życia. Kolejny zakres obejmuje ten cykl i wyzwolenie przejścia. Dowód w docs/evidence/week-024-original-phase-api.json.


## Krok 59 (Codex 2026-12-02) — poprawny zakres wręczenia prezentu

Analiza lokalnego EXE potwierdziła powiązanie NOVI_Theresa -> fabryka0x00DAC420 -> vtable0x012D83A4 -> funkcja0x00DB97A0 (7010 bajtów). Funkcja odwołuje się do M_TriggerOutro, CS_OAKVALE_INTRO_THERESA i filmu Data/Video/1_raid_on_oak_vale_comp.xmv. Dopiero po punktach wywołań sceny/filmu występuje zapis1 do bajtu zadania+0x50 (0x00DBB2A7), na który czeka główny kontroler. Semantyka blokowania i ukończenia tych wywołań nadal wymaga weryfikacji. Odtworzono też statycznie pomocnik odległości0x00CBE2FF: ważność obu obiektów i ścisłe porównanie kwadratu odległości XYZ; wywołanie przy outro przekazuje promień2.0. Nie uruchomiono całej funkcji Teresy ani tego pomocnika w tej próbie.

Powtarzalny tools/audit_oakvale_outro.py sprawdza binding, marker (UID18446741874686311111, sekcjaQ_NewOakValeIntro), odwołania do sceny/filmu i instrukcję zapisu flagi. Potwierdza deklaracje AddQuest(...,FALSE) głównego zadania i obu sekcji w FinalAlbion.qst. Dowód w docs/evidence/week-024-oakvale-outro-binding.json. Surowe dekompilacje pozostają w build.

BirthdayQuest przestał ustawiać complete=true po wręczeniu czekoladek; zapisuje etap sweets=2 i cel05, z logiem GIFT_DELIVERED. Format zadania v2 odróżnia ten etap od zakończenia całego prologu. Odczyt starych zapisów usuwa błędne complete=true, zachowując wręczony prezent i pozostałe dane. Wcześniejszy stan complete w tej wersji prototypu pochodził wyłącznie z wręczenia prezentu.

Huawei ARM32 i ARM64 przeszły próby dialogu z natychmiastowymi callbackami, zapisu/odczytu prezentu i korekty starej flagi oraz dotychczasowe próby liczników walki. Przeszedł też restart rzeczywistego WalkActivity z sekcjami, godziną23, środowiskiem, drzwiami i beczką na obu ABI. Przeszły34 testy Python. Dowód w docs/evidence/week-047-gift-progress-save.json. APK:a54633c64b5321b09aa94d0927f0d91f8bc6f4624a47f9ad069cafa3954b877d. Przywrócono instalację ARM64. Pełny verify-device wykonywano dla wcześniejszego APK351d0b90; nowy APK przeszedł wymienione próby ukierunkowane. Kod bibliotek ARM pozostał identyczny.

Automatyczne przejście przez marker, scena Teresy, odtwarzanie filmu XMV i końcowy przebieg prologu pozostają niezaimplementowane. Nie uznano wręczenia prezentu za ukończenie kampanii ani całego zadania.


## Krok 60 (Codex 2026-12-02) — markery świata i oczekujące żądanie outro

Loader populacji zachowuje markery z pozycjami przeliczonymi przez początek WLD każdej mapy. Zapytanie po ScriptName uwzględnia aktywność sekcji, zwraca brak dla nieaktywnego/nieznanego markera i jawnie odrzuca wieloznaczność. Dodano markerPosition i markerWithinRadius. M_TriggerOutro jest w głównej sekcji Q_NewOakValeIntro; wybór początkowych sekcji obejmuje teraz także tę sekcję. Odczyt nieukończonego zadania uzupełnia ją, jeśli stary zapis wybrał jedynie fazę przed/po ataku.

Oryginalny pomocnik0x00CBE2FF wykonano w oddzielnym procesie x86 Windows na64 przypadkach (8 przesunięć przy realnych współrzędnych markera, 4 kombinacje ważności obiektów, precyzja x87 53 i64). Sprawdzono ścisłą granicę promienia2 i wpływ wysokości. Dowód w docs/evidence/week-024-original-marker-distance.json. Implementacja Androida używa pośrednich double i została porównana w tym ograniczonym zakresie; ogólna równoważność wszystkich wartości x87 nie została dowiedziona.

BirthdayQuest v3 zapisuje outroRequested. Po etapie wręczenia prezentu i spełnieniu zapytania markera zgłasza oczekujące żądanie, uwzględnia je w sygnaturze autosave i zachowuje po odczycie. Nie zmienia sekcji na po-ataku ani nie ustawia complete. Host WalkActivity przekazuje bieżące XYZ postaci do zapytania o promień2.

Huawei ARM32 i ARM64 przeszły odczyt markera, dokładne porównanie konwersji współrzędnych, osiem przypadków odległości zgodnych z oryginalnym pomocnikiem, nieaktywność markera przy pustym wyborze sekcji oraz naprawę pominiętej sekcji głównej. Izolowana próba questa z hostem testowym sprawdza brak żądania bez prezentu i poza markerem, zgłoszenie przy obu warunkach i zapis/odczyt oczekiwania. Przeszedł też restart rzeczywistego WalkActivity z dotychczasowym stanem świata. Dowód w docs/evidence/week-024-outro-marker-pending-save.json. APK:aef9813774be1f59964302ccee9be2974fff5595e1c75df563b22b2e238c328c. Przywrócono instalację ARM64.

Pełny verify-device, niezależne tekstury i replay sprawdzanych reguł przeszły dla poprzedzającego poprawkę zgodności zapisów APK93b4f390. Nowy APK przeszedł wymienione próby ukierunkowane; biblioteki ARM są identyczne. Dowód pełnej regresji w docs/evidence/week-024-outro-marker-regression.json. Przeszły34 testy Python. Pakiet testowy przebudowano przed odebraniem rozszerzonych ośmiu przypadków; nie uznano wcześniejszego czteropunktowego pakietu za ten rozszerzony test.

Zinwentaryzowano też definicję CS_OAKVALE_INTRO_THERESA (wpis484 CCutsceneDef). Wszystkie4692 bajty parsują się jako nagłówek i8 tablic tekstowych identyfikowanych tagami CRC: Macro134 polecenia, SkipCond4, SetupCond2, pozostałe puste. tools/audit_oakvale_cutscene.py zapisuje liczby, czasowniki i sumy bez eksportowania oryginalnych poleceń. Dowód w docs/evidence/week-095-oakvale-theresa-arrays.json. Runtime tych tablic i semantyka pominięcia pozostają do odtworzenia.

Nie przeprowadzono fizycznego przejścia postaci przez marker z zakończoną sceną. Konsument żądania outro, kamera i wykonanie134 poleceń, pomijanie oraz film XMV nadal są otwarte. Oczekujące żądanie nie jest ukończeniem prologu.


## Krok 61 (Codex 2026-12-02) — natywny czytnik danych scen

Dodano native/cutscene.hpp i NativeCutscene. Czytnik pełnych rekordów CCutsceneDef sprawdza pięciobajtowy nagłówek, wszystkie8 tagów CRC i ich kolejność, liczbę poleceń, zakończenie tekstów NUL, dozwolone znaki, granice długości i całkowite zużycie rekordu. Zachowuje oryginalną kolejność i tekst poleceń, w tym tabulatory. Nie korzysta z offsetów obiektów donorowego wydania. Prefiksy szablonowe/null i inne klasy nie są obsługiwane jako pełne rekordy scen.

WalkActivity wczytuje CS_OAKVALE_INTRO_THERESA z zewnętrznego CompiledDefs/script.bin i zachowuje wszystkie tablice do przyszłego wykonania. Na autoryzowany telefon skopiowano wymagany oryginalny script.bin użytkownika; nie trafił do APK. README odnotowuje nową wymaganą ścieżkę danych.

Niezależny generator make_cutscene_manifest.py tworzy wyłącznie nazwy, liczby i sumy, bez oryginalnych poleceń. Huawei ARM32 i ARM64 przeszły odczyt4 scen: Theresa, Theresa Meet, Theresa Meet Yes i Arena Round1. Wszystkie32 tablice i245 poleceń dały zgodne liczby i SHA z niezależnym Pythonem. Własny rekord zachował kolejność i tabulator, a14 przypadków uszkodzenia (m.in. błędny prefiks/tag, nadmierna liczba/długość, brak terminatora, niedozwolone znaki i dodatkowe bajty) odrzucono. tools/verify-cutscene-reader.ps1 odbiera oba ABI.

Próba restartu rzeczywistego WalkActivity potwierdziła ponowne wczytanie134 poleceń Macro,4 SkipCond i2 SetupCond oraz dotychczasowe odtworzenie świata na obu ABI. Przeszły34 testy Python. Dowód w docs/evidence/week-095-native-cutscene-reader.json. APK:5c23c53424c43e1e810be34a5c0efcfbe86834c82398e2f67a0bb22ca1868931. Przywrócono instalację ARM64. Wykonano wymienione próby ukierunkowane; nie powtarzano pełnego verify-device dla tego APK.

To odbiór odczytu danych, nie wykonania scen. Kolejka poleceń aktorów, tworzenie/teleporty, kamera, animacje i dialogi tej sceny, znaczenie SetupCond/SkipCond w interpreterze, pomijanie oraz film XMV nadal wymagają odtworzenia. Oczekujące outro nie jest jeszcze konsumowane przez działający interpreter.


## Krok 62 (Codex 2026-12-02) — oryginalna reguła GamePause bez clock

Ustalono istotną różnicę między wariantami GamePause. Wariant clock korzysta z GFGetTime, natomiast domyślny wariant wykonuje najpierw jedną aktualizację, następnie odlicza kroki do przechowywanego float(seconds*15). Pominięcie jest sprawdzane przed dodatkowymi krokami, ale nie przed pierwszym. Każdy krok aktualizuje obsługę dźwięku/licznik sceny; wywołanie NewScriptFrame zależy od osobnej flagi. Dla0 i wartości ujemnej pozostaje pierwszy krok; dla0.5 występuje9 aktualizacji. Nie wyprowadzono z mnożnika15 częstotliwości aktualizacji silnika.

windows-cutscene-pause-oracle wykonuje oryginalny blok0x00CC89F4–0x00CC8A8A w procesie x86 Windows, relokując wskazane globalne pola i stałe oraz zastępując operacje silnika rejestratorami wywołań.84 próby obejmują7 czasów, obie wartości flagi kroku skryptu,3 momenty pominięcia i włączony/wyłączony licznik sceny. Wynik i ograniczenia w docs/evidence/week-095-original-game-pause.json. Oryginalny kod jest czytany przy uruchomieniu z EXE o sprawdzonym SHA i nie jest pakowany do APK.

Natywne CutscenePause oraz NativeCutscenePause przechowują postęp pauzy między wywołaniami. advance zgłasza żądanie logicznej aktualizacji, needsSkipCheck określa moment sprawdzenia pominięcia, a finished kończy oczekiwanie. Obiekt ma jawne zamykanie. API obsługuje czasy skończone z limitem dodatniego progu2^24, powyżej którego licznik float mógłby przestać rosnąć. Nie implementuje wariantu clock ani rzeczywistych ciał operacji dźwięku i harmonogramu.

Huawei ARM32 i ARM64 przeszły84 porównania żądań z oryginalnymi śladami, odrzucenie3 nieobsługiwanych czasów, powtórne zamknięcie i odmowę użycia zamkniętego obiektu. Przeszły też czytnik4 scen (245 poleceń,14 uszkodzeń), restart rzeczywistego WalkActivity i34 testy Python. Dowód w docs/evidence/week-095-native-game-pause.json. APK:779c8c7ba1469387117738bdd918705667cb91f5b536ee794f90232ae23fd021. Przywrócono instalację ARM64. Wykonano wymienione próby ukierunkowane; pełnego verify-device nie powtarzano dla tego APK.

Lokalna vtable i Ghidra potwierdziły NewScriptFrame w slocie0x1c ->0x006E7410 (66 bajtów). Funkcja sprawdza flagę zakończenia korutyny, wywołuje jej wirtualną metodę+8 i aktualizuje dwa pola czasowe. To kolejny punkt analizy sposobu przełączania sterowania; nie jest dowodem konkretnej częstotliwości.

Mechanizm pauzy jest składnikiem przyszłego interpretera. Nie jest jeszcze połączony z wykonaniem wszystkich134 poleceń sceny, rzeczywistymi aktualizacjami audio ani konsumentem outroRequested. Wariant clock, kolejka aktorów, animacje, kamera i pełne pomijanie pozostają otwarte.


## Krok 63 (Codex 2026-12-02) — oddzielna postać sceny z wczytanego modelu

Analiza potwierdziła rozdzielenie istniejącej NOVI_Theresa i tworzonej przez SetupCond postaci Theresa. Zbadano lokalne funkcje rozwiązywania nazwy0x00CBF9DE, wyszukiwania rejestru0x00CD2B86 oraz ścieżkę RegisterActor przez0x004AC860/0x004AC380. Wstawienie nazwy do kolekcji nie dowodzi operacji zmiany nazwy; nie wprowadzono heurystycznego usuwania prefiksu NOVI_. Szczegóły i nierozwiązane kwestie w docs/evidence/week-095-cutscene-actor-audit.json.

CreatureSpawn zachowuje teraz nazwę definicji. Nowe spawnLoadedCreature pozwala utworzyć osobnego aktora z już wczytanego rodzaju i wariantu wyglądu, umieścić go według pozycji/orientacji aktywnego markera i jawnie przypisać nazwę skryptu oraz sekcję. Używa istniejących zasobów modelu, ubrań i animacji. Nie nadpisuje istniejącej postaci. Odrzuca duplikat nazwy, brak markera, brak wczytanego wyglądu i przekroczenie limitu aktorów. Przydziela identyfikator runtime lokalny dla sceny.

Huawei ARM32 i ARM64 przeszły utworzenie Theresa z CREATURE_YOUNG_SISTER przy MK_OIF_THERESA w rzeczywistym WalkActivity. Nowy aktor jest aktywny, ma oddzielną nazwę i dokładną pozycję markera; oryginalna NOVI_Theresa zachowuje pozycję. Odrzucono3 błędne żądania. Aktora próby ukryto po sprawdzeniu. Próba restartu świata, czytnik4 scen (245 poleceń,14 uszkodzeń),84 porównania pauzy i34 testy Python również przeszły. Dowód w docs/evidence/week-095-runtime-creature-cache.json. APK:079e5116179ce78b189e0a7f8ad72be32896c8ea8116c70381d155c5c63e9471. Przywrócono instalację ARM64. Wykonano wymienione próby ukierunkowane; pełnego verify-device nie powtarzano dla tego APK.

Zakres odbioru to utworzenie obiektu sceny i kontrola jego danych, nie porównanie obrazu z PC. Dla ogólnego przypadku wybierany jest pierwszy wczytany wygląd danej definicji; odtworzenie generowania wyglądu pozostaje otwarte. Pełne polecenie Create, jego flagi, AI, rejestracja i własność skryptowa oraz zapis/odczyt aktorów runtime nie są jeszcze wdrożone. W obu procesach próby tworzono nowego aktora; nie uznano tego za jego odtworzenie z zapisu. Cała scena Teresy nadal nie jest wykonywana.


## Krok 64 (Codex 2026-12-03) — rzeczywiste predykaty flag scen i reguły Create

Lokalna analiza i wykonanie oryginalnego kodu wykazały, że0x00CBEDBA porównuje słowo true, a0x00CBEE0C słowo false. Nie oparto implementacji na mylących nazwach IsFalse/IsTrue w dekompilacji. Import pod0x00BFEBA8/IAT0x014400EC rozpoznano lokalnie jako _stricmp. Predykaty nie traktują automatycznie0/1 ani pustego tekstu jako wartości logicznych i nie usuwają białych znaków.

windows-cutscene-bool-oracle wykonał oba82-bajtowe pomocniki na17 reprezentacjach wejścia, w tym trzech wielkościach liter true/false,0,1, pustym tekście, odstępach, innych słowach i poprawnym pustym CCharString. Konstrukcję/przechowywanie tekstu zastąpiły własne obiekty, a porównanie wykonało to samo API CRT dla ASCII; nie testowano internowania, oryginalnej biblioteki DLL ani zachowania lokalizacji poza ASCII. Dowód34 wyników w docs/evidence/week-095-original-boolean-words.json.

Statycznie odtworzono gałęzie po udanym CreateCreature: czwarty argument powoduje dodanie obiektu do lokalnej kolekcji przy true lub pustym tekście, natomiast siódmy pomija ścieżkę kontrolera skryptowego tylko przy false.0 i1 nie są synonimami tych słów. To nie jest jeszcze dowód sposobu usuwania obiektu przy końcu sceny. Adresy, bajty i ograniczenia w docs/evidence/week-095-create-flag-branches.json.

Nowy cutscene-flags.hpp oraz NativeCutscene.tokenFlags/createFlags implementują rozpoznawanie już wyodrębnionych tokenów i te reguły domyślne. Nie parsują jeszcze całej linii Create, nie tworzą AI ani nie rejestrują kontrolera w świecie. JNI null reprezentuje pominięty/pusty argument, nie niepoprawny wskaźnik oryginalnego obiektu.

Huawei ARM32 i ARM64 przeszły34 porównania predykatów z oryginalnym x86 oraz289 par argumentów polityki Create opartej na odtworzonych gałęziach. Sama cała gałąź Create nie była wykonywana w tej próbie. Raport potwierdza też faktyczną architekturę procesu. Przeszły84 próby pauzy, czytnik4 scen (245 poleceń,14 uszkodzeń), restart rzeczywistego WalkActivity z dotychczasowym stanem świata i tworzeniem aktora oraz34 testy Python. Dowód w docs/evidence/week-095-native-create-flags.json. APK:ebf522344e54543e06f884863c053fb2de9e11160ad8f4f1cea5eb4d77a8455b. Przywrócono instalację ARM64. Wykonano wymienione próby ukierunkowane; pełnego verify-device nie powtarzano dla tego APK.

Kolejny zakres to rzeczywiste dołączenie kontrolera, rejestracja i obsługa lokalnej kolekcji tworzonych obiektów. Całe Create, usuwanie i zapis aktorów runtime oraz wykonanie sceny Teresy nadal pozostają otwarte.


## Krok 65 (Codex 2026-12-03) — aktorzy runtime w zapisie świata

WorldState v6 zawiera runtime_actors: tekstowy licznik przydziału identyfikatorów i rekordy utworzonych aktorów. Rekord zachowuje UID runtime, UID źródłowej postaci wyglądu, definicję, nazwę skryptu, sekcję,16 wartości modelu i flagę ukrycia. Wygląd jest odtwarzany przez źródłowy UID, bez zapisywania chwilowego indeksu rodzaju/modelu. Formaty1–5 nadal są odczytywane; nie zawierają i nie odtwarzają listy runtime.

NativeScene przygotowuje nową listę aktorów przed modyfikacją świata. Sprawdza kształt i limity tablic, kanoniczny licznik i UID, unikalność tożsamości/nazw, źródło wyglądu i definicję oraz skończoną afiniczną macierz. Cała walidacja poprzedza zatwierdzenie beczek, drzwi, sekcji, godziny, środowiska i aktorów. Drzwi przy zatwierdzeniu są odnajdywane po UID. Pusta lista runtime usuwa bieżące instancje runtime z odtwarzanego zestawu; licznik przydziału nie cofa się w ramach procesu.

Autosave używa lekkiej rewizji stanu runtime zamiast serializowania wszystkich aktorów w każdej klatce. Tworzenie, zmiana ukrycia, obrót przez faceActor i odtworzenie aktorów aktualizują rewizję. Pełne dane są pobierane dopiero podczas zapisu.

Huawei ARM32 i ARM64 przeszły seed/recover/cleanup po force-stop. Seed tworzy dwie oddzielne postacie Theresa i TheresaHidden, z których jedna jest ukryta. W nowym procesie odtworzono obie bez ponownego tworzenia ich przez próbę: UID, źródło, definicję, nazwę, sekcję, widoczność i wszystkie32 wartości macierzy zgodnie z rzeczywistym plikiem zapisu. Sprawdzono dalszy przydział runtime:3 oraz odtworzenie starszego zestawu bez ponownego użycia licznika. Pięć błędnych żądań (nieznane źródło, duplikat UID, tekst w macierzy, inna definicja, kolizja nazwy z postacią bazową) odrzucono przy zachowaniu rewizji, aktorów, drzwi, godziny i środowiska. Dowód w docs/evidence/week-047-runtime-actors-save.json.

Pełny verify-device przeszedł na obu ABI, razem z niezależnym porównaniem tekstur i replay sprawdzanych reguł Windows. Przeszły34 testy Python. Dowód w docs/evidence/week-047-runtime-actors-regression.json. APK:a27e8aaffc24e335ddd9e59447e12debf3c00080d910214eac9e271c95c33f93. Przywrócono instalację ARM64.

Zakres zapisu to instancje wyglądu dostępnego już w wczytanej scenie. AI, zasoby kontrolera skryptowego, kolejki poleceń, bieżące animacje/audio i zmiany wyglądu niezależne od źródła nie są zapisane. Nie uznano tego za pełny stan sceny ani odtworzenie aktora po zmianie regionu, w którym brakuje źródłowej postaci. Pełne Create, rejestracja i cykl życia kontrolera oraz wykonanie sceny Teresy pozostają otwarte.


## Krok 66 (Codex 2026-12-03) — odwołania do aktorów przez UID

NativeScene udostępnia UID aktora oraz wyszukiwanie po UID niezależne od aktywności i ukrycia. Odczyt pozycji, sprawdzenie aktywności i zmiana ukrycia przez UID rozwiązują tożsamość i wykonują operację pod tą samą blokadą co odtworzenie świata. Chwilowy indeks tablicy nie powinien być przechowywany jako trwała tożsamość sceny. Brak aktora daje -1 w wyszukiwaniu i false w sprawdzeniu aktywności, a operacje pozycji/ukrycia zgłaszają błąd. Puste, null i zbyt długie UID są odrzucane; niejednoznaczne UID zgłasza błąd.

Huawei ARM32 i ARM64 przeszły rozszerzoną próbę seed/recover/cleanup po force-stop. Po odtworzeniu zamienionej kolejności rekordów runtime indeks runtime:1 zmienił się, ale UID nadal wskazywał tę samą pozycję i umożliwiał zmianę widoczności. Następnie usunięto tę instancję przez odtworzenie zestawu bez niej i utworzono nową Theresa z UID runtime:4 na ponownie użytym indeksie. Stare runtime:1 nie wskazało nowej postaci; próby odczytu pozycji i ukrycia starego UID zostały odrzucone bez ukrywania zamiennika. Ponowne odtworzenie przywróciło runtime:1, zachowując licznik4. Zachowano wcześniejsze sprawdzenia zapisu obu postaci,32 wartości macierzy i5 atomowych odrzuceń. Trzy niepoprawne zapytania UID również odrzucono.

Przeszły34 testy Python. Dowód: docs/evidence/week-095-actor-uid-references.json. APK:48cebaafb6c4f3a0d209cfe0dc5a1e8d6113da5347e31556d728ffd12eebaa36. Przywrócono instalację ARM64. Dla tej zmiany wykonano próbę ukierunkowaną; pełnego verify-device nie powtarzano. Poprzedni pełny odbiór regresji dotyczy APK kroku65.

UID jest lokalne dla bieżącej sceny; nie stanowi jeszcze globalnego uchwytu między regionami. Istniejące operacje indeksowe pozostają dostępne. Pełny rejestr aktorów skryptu, kontrolery i ich cykl życia oraz wykonanie sceny Teresy nadal pozostają otwarte. Kolejność wykonywania SetupCond wobec Macro wymaga potwierdzenia w oryginalnym kodzie; nie przyjęto jej na podstawie samej nazwy pola.


## Krok 67 (Codex 2026-12-03) — rzeczywisty wybór SetupCond i Macro

Odtworzono lokalną ścieżkę rejestracji CCutsceneDef: nazwa pod0x012FB758, fabryka0x00F2A0D0, konstruktor0x00F29D00, vtable0x012FB6E0 i metoda transferu ze slotu18 pod0x00F2A1D0. Wykonana metoda transferu z własną funkcją rejestrującą argumenty podała osiem adresów pól w kolejności0x3c,0x48,0x6c,0x54,0x60,0x78,0x84,0x90. Korelacja z wcześniej niezależnie odczytaną kolejnością tagów pliku wskazuje odpowiednio Macro,SkipCond,SetupCond,Lights,LightScene,Sound,Answer0,Answer1. Nie użyto offsetów struktury dawcy. Sam oryginalny deserializer tekstów został zastąpiony rejestrującą funkcją; nie jest to próba pełnego ładowania definicji przez Windows.

Nowy windows-cutscene-selection-oracle wykonuje oryginalny wybór tablicy0x00CBFD95–0x00CBFDCE i blok przejścia0x00CD17FD–0x00CD1844 z własnymi zastępnikami kopiowania, czyszczenia i preloadu. Dla bajtu trybu równego dokładnie1 początkowym źródłem jest pole0x6c (SetupCond); dla0,2,255 pole0x3c (Macro). Po wykonaniu ostatniej pozycji tablicy w trybie1 blok czyści aktywną tablicę, wybiera Macro, wywołuje preload, ustawia indeks-1 i zeruje tryb. Inne pozycje/tryby nie przechodzą tą ścieżką. Przeszły4 początkowe wybory,48 kombinacji trybu/liczby pozycji/indeksu i8 adresów transferu.

Prolog rzeczywistego RunCutsceneMacro_Func0x00CBFB7D lokuje EBP względem wejściowego ESP; sprawdzany bajt EBP+0x78 jest trzecim argumentem na stosie. Wywołanie CS_OAKVALE_INTRO_THERESA pod0x00DBB238 przekazuje cztery argumenty stosu0,0,0,1. To wywołanie rozpoczyna więc Macro, bez automatycznego poprzedzania go SetupCond. Jest to korekta kierunku implementacji: wcześniejsze utworzenie oddzielnej Theresa z danych SetupCond pozostaje próbą funkcji tworzenia/zapisu, a nie odtworzeniem normalnego uruchomienia tej sceny. Nie wynika z tego brak innych ścieżek tworzenia lub rejestrowania aktorów w oryginale.

Dowód: docs/evidence/week-095-original-cutscene-selection.json. Przeszły też34 testy Python. Nie zmieniano kodu aplikacji ani APK i nie powtarzano testów urządzenia; ostatnie zaakceptowane APK i próby ARM32/ARM64 pochodzą z kroku66. Pełne wykonanie sceny, znaczenie pozostałych argumentów oraz rozwiązywanie nazw Theresa/NOVI_Theresa pozostają otwarte. Następna praca powinna wyjaśnić rejestrację i rozwiązywanie nazw w normalnej ścieżce Macro, zanim zostanie połączona z kontrolerem sceny.


## Krok 68 (Codex 2026-12-03) — wejściowa mapa aktorów i rozdzielenie RegisterActor

Kod procedury Teresy przed wywołaniem sceny tworzy wpisy mapy pod kluczami HERO (literał0x01255174) i Theresa (0x012D97E0), przez0x00CD3D2E oraz przypisanie zasobu0x008ABD10. Theresa jest wiązana z zasobem skryptowym przechowywanym w lokalnej zmiennej procedury. Następnie adres tej mapy jest przekazywany w EDX do RunCutsceneMacro_Func. Interpreter zachowuje go pod EBP+0x24 i przekazuje resolverowi0x00CBF9DE. To jest rzeczywiste źródło aliasu Theresa w normalnej ścieżce Macro; nie należy wywodzić go przez usunięcie prefiksu NOVI_. Pełne utworzenie i własność kontrolera nadal wymagają osobnego odbioru.

RegisterActor pod0x00CC667D–0x00CC66A5 wstawia nazwę do innej, lokalnej kolekcji EBP-0xbb8. Ta kolekcja jest przeszukiwana podczas RemoveExtras pod0x00CC6D79–0x00CC6DBB. Nie jest wejściową mapą rozwiązywania aliasów. Nie wdrożono błędnej interpretacji RegisterActor jako zmiany nazwy albo automatycznego wiązania Theresa z NOVI_Theresa.

Nowy windows-cutscene-actor-oracle wykonuje pełną oryginalną funkcję resolvera0x00CBF9DE–0x00CBFAB8, rzeczywiste porównanie znaków0x00411570 i predykat obecności zasobu0x00CD23B9. Własne zastępniki reprezentują wyszukiwanie mapy, świat, bohatera, dostęp do aktora zasobu oraz kopiowanie/niszczenie uchwytów. Przeszły33 próby: osiem nazw, dwa klucze mapy, obecność/brak zasobu i dodatkowy poprawny pusty CCharString z null węzłem. Dokładne HERO jest rozpoznawane z pierwszeństwem nawet nad wpisem mapy HERO. hero i Hero nie przechodzą ścieżką bohatera. Dostępny zasób wpisu mapy jest używany przed światem; brak wpisu lub zerowe pole zasobu+8 prowadzi do wyszukiwania światowego. Pusta nazwa nie jest automatycznie bohaterem. Predykat zasobu nie oznacza widoczności ani zdrowia postaci.

Dowód: docs/evidence/week-095-original-actor-resolution.json. Zastępnik mapy używa własnego dokładnego porównania; nie uznano oryginalnej struktury drzewa i jej porównywania za wykonane. Zastępnik świata zwraca własną postać niezależnie od nazwy, więc test nie dowodzi reguł wyszukiwania światowego. Zarządzanie pamięcią i referencjami nie było oryginalne. Przeszły34 testy Python. Nie zmieniano aplikacji/APK ani nie wykonywano nowych prób ADB; ostatni odbiór urządzenia pozostaje z kroku66.

Kolejny zakres to mapa wiązań dla natywnej sceny, zachowująca UID oraz oddzielną kolekcję nazw wyłączonych z RemoveExtras. Pełne polecenia, kontrolery i normalne odtworzenie sceny Teresy pozostają otwarte. W szczególności nie należy zastępować dostępności zasobu warunkiem actorActive, który w prototypie zależy od widoczności i sekcji.


## Krok 69 (Codex 2026-12-03) — mapa zasobów aktorów sceny na Androidzie

Dodano CutsceneActors<T>: mapa aliasów zasobów, osobna kolekcja nazw RegisterActor i interfejs obsługi bohatera/wyszukiwania świata. Dokładne HERO ma pierwszeństwo. Wpis mapy jest używany po dwóch sprawdzeniach dostępności zasobu, zgodnie z oryginalnym resolverem; przy braku wpisu lub zasobu wybór przechodzi do obsługi świata. Dostępność ustala interfejs Resource, nie actorActive ani ukrycie modelu. Wynik może być UID, dzięki czemu mapa nie przechowuje chwilowego indeksu tablicy. RegisterActor nie tworzy ani nie zmienia aliasu. Wprowadzono limity4096 wpisów i256 znaków ASCII dla nazw wejściowych. To komponent przyszłego interpretera; nie zastępuje jeszcze kontrolera skryptowego i nie jest podłączony do wykonywania sceny w WalkActivity.

Rozszerzono Windows oracle: obok resolvera wykonywane są rzeczywiste wyszukiwanie drzewa0x00CD2B86, porównanie kluczy0x0042AAB3 i porządek tekstu0x00429950. Drzewo ma własny pojedynczy węzeł; nie wykonuje alokacji, balansowania ani zarządzania kontrolerem.33 przypadki potwierdzają teraz również zachowanie rzeczywistego wyszukiwania dla badanych nazw, w tym rozróżnianie wielkości liter. Zastępniki świata, obiektów i zarządzania uchwytami pozostają własne. Oryginalny raport jest generowany podczas budowania pakietu prób i dostarczany na telefon jako metadane bez kodu lub danych gry.

Huawei ARM32 i ARM64 przeszły33 porównania wyboru aktora z nowymi wynikami oryginału. Sprawdzono osobną rejestrację nazw, liczbę sprawdzeń dostępności oraz dodatkowy własny przypadek utraty dostępności między pierwszym a drugim sprawdzeniem. Rozszerzona próba rzeczywistego WalkActivity po restarcie przeszła na obu ABI: alias przez UID przetrwał zmianę kolejności i ukrycie aktora; jawne oznaczenie zasobu jako niedostępnego przełączyło wybór na własną funkcję wyszukiwania świata. Po odtworzeniu świata i ponownym oznaczeniu zasobu jako dostępnego alias wrócił do tego samego UID. Dostępność i wyszukiwanie świata tej próby są sterowane przez test, nie przez odtworzony oryginalny kontroler. Nie uznano tego za zapis lub odtworzenie kontrolera.

Zachowano wcześniejsze próby świata, drzwi, sekcji,32 wartości macierzy aktorów i odrzucania błędnych zapisów. Przeszły34 testy Python. Dowód: docs/evidence/week-095-android-actor-bindings.json. APK:2388dd39ca9a4a6480a7610e4f68e770965cb045b09c7d1cd23c3b5a9aa4d41a. Przywrócono instalację ARM64. Wykonano wymienione próby ukierunkowane; pełnego verify-device nie powtarzano.

Kolejny zakres to wyodrębnianie poleceń i argumentów oraz połączenie ich wykonania z potwierdzonymi tablicami i mapą aktorów. StartScriptingEntity, własność zasobów, rzeczywiste wyszukiwanie świata i wykonanie134 poleceń sceny Teresy pozostają otwarte.


## Krok 70 (Codex 2026-12-03) — stanowy parser poleceń scen w C++

Odtworzono etap leksykalny oryginalnego interpretera0x00CC0216–0x00CC03B5. Rozpoznanie aktora zależy od położenia pierwszej kropki i pierwszej zwykłej spacji; bez spacji nazwa z kropką nie przechodzi tą ścieżką. Dla aktora tekst dispatch zachowuje kropkę i dalszą część linii; dla polecenia globalnego obejmuje tekst do pierwszej spacji. Apostrofy przełączają cytowanie i nie trafiają do argumentu. Przecinek dzieli argumenty poza cytowaniem; zwykłe spacje poza cytowaniem są pomijane, tabulator pozostaje znakiem danych. Brak zamykającego apostrofu nie jest automatycznie błędem oryginału.

Potwierdzono nietypowy stan oryginału: przed linią czyszczone jest pierwszych10 z12 argumentów, a pola11/12 zachowują poprzednią treść i mogą być dalej dopisywane. Po przecinku przekraczającym12 pól indeks zawija do pierwszego argumentu bez jego czyszczenia. Własne przypadki obejmują ten stan przez kilka linii, zawinięcie, puste pola, różne położenia kropki/spacji, cytowanie przecinków/spacji i tabulator.

windows-cutscene-lexer-oracle wykonuje oryginalny blok sterowania z własnymi operacjami przechowywania, wyszukiwania, podciągu i dopisywania CCharString. Pomocniki FindCharPos0x0099E5A0 i GetSubString0x0099EC70 sprawdzono statycznie; ich ciała alokacji/internowania nie są wykonywane w próbie.164 obserwacje obejmują24 własne linie i140 linii ze wszystkich tablic CS_OAKVALE_INTRO_THERESA. Przy rozpoczęciu oryginalnej sceny stan jest świeży. W opublikowanym raporcie i APK oryginalne wyniki są reprezentowane przez metadane i skróty14 pól, bez oryginalnego tekstu poleceń.

Nowy cutscene-lexer.hpp i NativeCutsceneLexer implementują stanowy etap leksykalny. Native parse zwraca aktora, tekst dispatch i12 argumentów. Limity wejścia32768 bajtów ASCII/tabulator oraz65536 bajtów skumulowanego argumentu ograniczają dane spoza sprawdzonego zakresu; odrzucenie nie zmienia stanu C++ argumentów. Uchwyt ma jawne zamknięcie i kontrolę użycia po zamknięciu. Podstawianie zmiennych, dopasowanie prefiksów czasowników i wykonanie nie są częścią tego parsera.

Huawei ARM32 i ARM64 przeszły dokładne porównania164 wyników z Windows, pięć odrzuceń (null, nowa linia, znak spoza ASCII, za długa linia, przekroczenie skumulowanego argumentu), zachowanie stanu po odrzuceniu i kontrolę zamkniętego uchwytu. Na obu ABI przeszły również33 porównania wiązań aktorów oraz dotychczasowy czytnik4 scen (245 poleceń,14 uszkodzeń). Przeszły34 testy Python. Dowód: docs/evidence/week-095-native-cutscene-lexer.json. APK:3241dc8eef1db38344f10070f11bc68fd78eb098fd341f7703519050c5dac0b7. Przywrócono instalację ARM64.

Wykonano wymienione próby ukierunkowane. Nie powtarzano pełnego verify-device ani restartu świata dla tego APK; ostatnia próba restartu dotyczy kroku69. To odbiór parsera, nie wykonania sceny. Kolejny zakres to podstawianie zmiennych/dopasowanie czasowników oraz wykonywanie poleceń przez kontroler z zachowaniem potwierdzonej mapy aktorów i wyboru tablic.


## Krok 71 (Codex 2026-12-03) — rozpoznawanie prefiksów184 znanych czasowników

Zweryfikowano184 znane nazwy z przypiętego FableDecomp3a03a83 względem rzeczywistego Fable.exe. Każda nazwa ma dokładnie jeden blok porównania w RunCutsceneMacro_Func: konstrukcja CCharString, pobranie długości i wskaźników oraz strncmp. Wszystkie miejsca porównań zachowują kolejność tabeli dawcy. Raport przechowuje adresy, cele wywołań i skróty bloków; nie zawiera ich bajtów. Wygenerowany cutscene-verbs.hpp zawiera nazwy API i tę sprawdzoną kolejność, bez oryginalnych ciał poleceń.

windows-cutscene-verbs-oracle wykonuje wszystkie184 oryginalne bloki porównania, z własnym przechowywaniem CCharString i funkcją strncmp CRT. Każdy blok kończy się przed przejściem do właściwej obsługi polecenia. W1070 obserwacjach sprawdzono930 własnych zapytań (wszystkie nazwy, dodatkowy sufiks, skrócenie, małe litery, początkowa spacja i przypadki szczególne) oraz140 tekstów dispatch z tablic Teresy wyodrębnionych przez oryginalny etap leksykalny. Oryginalny tekst tych zapytań pozostaje w ignorowanym build; raport/APK przechowują dla nich metadane położenia i rozpoznaną nazwę API.

Nowe NativeCutscene.firstVerbPrefix zwraca pierwszy pasujący znany prefiks w sprawdzonej kolejności albo pusty tekst. Nie wymusza granicy słowa ani nie zmienia wielkości liter. Przypadki obejmują DoScriptFrame1, RemoveThing, .PlayLoopingAnimation, .DialogSpeakSpeak i błędne GamePAuse/Fadeout. To narzędzie rozpoznawania prefiksu, nie pełny wybór wykonywanych operacji: oryginał ma warunki zasobu/aktora i grupy sterowania po porównaniach. Nie przyjęto założenia, że całe wykonanie każdej linii można zastąpić jednym wywołaniem z tej tabeli. Dyrektywy ALL:/ALLDEF:, podstawianie zmiennych i ciała poleceń pozostają poza tym komponentem.

Huawei ARM32 i ARM64 przeszły1070 porównań z Windows i cztery odrzucenia danych spoza obsługiwanego zakresu (null, nowa linia, znak spoza ASCII, tekst dłuższy niż32768 bajtów). Na obu ABI przeszły również164 wyniki parsera i jego pięć odrzuceń,84 próby pauzy oraz czytnik4 scen (245 poleceń,14 uszkodzeń). Przeszły34 testy Python. Dowód: docs/evidence/week-095-native-verb-prefixes.json. APK:bdec557fe1fd3c0ed45e89cc23ad0eb1714b7a5abd3523f84200fcd7e39300cf. Przywrócono instalację ARM64.

Wykonano wymienione próby ukierunkowane; pełnego verify-device ani restartu świata dla tego APK nie powtarzano. Pełny interpreter, kontrolery i odtworzenie sceny Teresy nadal pozostają otwarte. Kolejny zakres to rzeczywisty przebieg sterowania i wykonywanie poleceń z potwierdzonymi warunkami, zamiast uznania samego rozpoznania nazwy za ich implementację.


## Krok 72 (Codex 2026-12-03) — konwersja liczb i logiczne żądania DoScriptFrame

Sprawdzono dalszy przepływ oryginału: po wstawieniu RegisterActor skok0x00CC66A0 prowadzi do grupy0x00CC7081; ciało DoScriptFrame kończy się przed kolejnym porównaniem ScriptFrame pod0x00CC7122. Nie należy traktować pierwszego rozpoznanego prefiksu jako dowodu zakończenia całej obsługi linii. Pełny przebieg RemoveExtras oraz innych grup nie został jeszcze odebrany.

Oryginalny GFCharStringToInt0x0099E7F0 nie jest atoi. Zbiera cyfry, pomija inne znaki, zatrzymuje się na pierwszej kropce, zapamiętuje minus znaleziony przed kropką i liczy z zawijaniem32-bitowym. Przykładowo1e2 i a1b2 dają12,0x10 daje10,1-2 daje-12, a2147483648 daje INT32_MIN. Pusty CCharString daje0. Rozpoznano wywołanie isdigit przez thunk0x00BFEDA6 i rzeczywisty import IAT. Test obejmuje ASCII; zachowanie innych lokalizacji/znaków pozostaje poza zakresem.

windows-cutscene-frames-oracle wykonał oryginalną konwersję na31 własnych tokenach, w tym brak węzła CCharString, pusty tekst, znaki mieszane, tabulator, kropki i przepełnienia. Następnie wykonał ciało DoScriptFrame0x00CC70D5–0x00CC7122 na80 kombinacjach tokenu, flagi ScriptFrame oraz początkowego timecode-2,-1,0,INT32_MAX. Pusty/pominięty argument polecenia oznacza1, choć sam konwerter zwraca0. Wartości niedodatnie nie powodują kroków. Każda iteracja żąda obsługi dźwięku/timecode niezależnie od flagi, a wywołanie ScriptFrame zależy od flagi. Licznik czasu zwiększa się po dźwięku tylko gdy nie jest-1; obejmuje to przepełnienie oraz dojście z-2 do zatrzymanego-1. Ciała funkcji klatki i dźwięku są własnymi zastępnikami. Z badanego ciała nie wywnioskowano częstotliwości zegara ani ogólnej obsługi anulowania korutyny.

Dodano cutscene-frames.hpp, NativeCutscene.integerToken oraz NativeCutsceneFrames. Konwersja używa jawnej arytmetyki modulo32-bitowej. Stan DoScriptFrame przechowuje pozostałą liczbę kroków i emituje po jednym logicznym żądaniu przez advance, dzięki czemu dodatni INT32_MAX nie uruchamia blokującej pętli w JNI. Stan nie wywołuje jeszcze rzeczywistego planisty, odtwarzacza audio ani GL. Obsługa ScriptFrame/timecode pozostaje po stronie przyszłego kontrolera. To składnik wykonania polecenia, nie pełne wykonanie sceny w WalkActivity.

Huawei ARM32 i ARM64 przeszły31 konwersji,31 inicjalizacji liczników i80 porównań z oryginalnymi przebiegami. Dodatkowo sprawdzono pojedynczy krok dużego licznika, odmowę operacji po zamknięciu i trzy błędne wejścia odrzucane przez oba API (nowa linia, znak spoza ASCII, przekroczenie32768 bajtów). Na obu ABI przeszły regresje84 pauz,164 wyników parsera z jego kontrolą błędów oraz1070 prefiksów. Przeszły34 testy Python. Dowód: docs/evidence/week-095-native-script-frames.json. APK:01ed6b4a7f3dd6e18dae84a55a2efd8d27232203ae2c4d01304ed4db8a34751e. Przywrócono instalację ARM64.

Wykonano wymienione próby ukierunkowane; pełnego verify-device ani restartu świata dla tego APK nie powtarzano. Połączenie kroków z rzeczywistym planistą, konwersja pozostałych typów argumentów, sterownik scen i cała scena Teresy nadal pozostają otwarte.


## Krok 73 (Codex 2026-12-03) — wspólny sterownik kroków sceny

Dodano CutscenePump łączący NativeCutsceneFrames i NativeCutscenePause z utrzymywanym stanem ScriptFrame i timecode. Stan zaczyna od włączonych kroków skryptu i timecode-1. ScriptFrame wyłącza kroki tylko dla słowa false według potwierdzonego predykatu;0, pusty argument i inne słowa nie są jego synonimami. StartTimeCode ustawia0. Wyemitowane żądanie wykonuje kolejno obsługę kroku skryptu (jeżeli włączona), obsługę dźwięku z bieżącym timecode i dopiero zwiększenie licznika, jeśli nie jest-1. Pauza sprawdza pominięcie tylko w potwierdzonych miejscach; DoScriptFrame go lokalnie nie odpytuje. Obsługa jest krokowa, bez wyboru częstotliwości zegara.

Sterownik przyjmuje już rozdzielone, typowane operacje. Nie wybiera ciał przez sam pierwszy prefiks i nie interpretuje jeszcze całego tekstu sceny. Host dostarcza faktyczną pracę silnika; obecne próby korzystają z obserwujących wywołań zastępczych. CutscenePump nie jest jeszcze połączony z rzeczywistym planistą, odtwarzaczem audio ani wykonaniem sceny w WalkActivity. Nie obsługuje clock-mode GamePause, pełnego przejścia do SkipCond, checkpointu sceny ani modyfikacji stanu przez reentrantne wywołania silnika.

windows-cutscene-pump-oracle wykonał oryginalne ciała ScriptFrame0x00CC7173–0x00CC7189, StartTimeCode0x00CD13C3–0x00CD13CA, DoScriptFrame i nie-zegarowego GamePause we wspólnych sekwencjach stanu. Użył też oryginalnego predykatu false i konwersji liczb. Początkowe włączenie ScriptFrame potwierdza bajtowy zapis pod0x00CBFC65.34 sekwencje obejmują17 reprezentacji flagi i dwa momenty pominięcia końcowej pauzy. Każda zawiera11 operacji, w tym kroki przed i po zmianie flagi, zerowanie licznika, pauzę0.5, zerową liczbę kroków, konwersję1e2, ujemną pauzę i końcową pomijaną pauzę. Obserwacje obejmują pełną kolejność F/S(timecode), a nie wyłącznie ich sumy. Wykonano374 ciała poleceń. Wybór tych ciał był jawny przez próbę; nie uznano tego za cały przebieg oryginalnego interpretera.

Huawei ARM32 i ARM64 przeszły wszystkie34 sekwencje i374 porównania kolejności/stanu. W wywołaniu obsługi dźwięku sprawdzono, że odczyt sterownika nadal zwraca przekazany stary licznik. Dodatkowe własne próby odrzucają trzy polecenia podczas aktywnego oczekiwania bez zmiany stanu, nie zatwierdzają niepoprawnej pauzy, zamykają sterownik po błędzie funkcji hosta i blokują pracę po zamknięciu. Są to zachowania cyklu życia nowego API; nie odebrano oryginalnej polityki wyjątków lub anulowania silnika.

Na obu ABI przeszły regresje31 konwersji/31 inicjalizacji/80 przebiegów DoScriptFrame oraz84 pauz. Przeszły34 testy Python. Dowód: docs/evidence/week-095-sequential-scene-pump.json. APK:1e173c13450738aa17de561248c55bdfd6868557b71e6ef00ae56d148f795aa0. Przywrócono instalację ARM64. Wykonano wymienione próby ukierunkowane; pełnego verify-device ani restartu świata dla tego APK nie powtarzano.

Kolejny zakres to podłączenie typowanych operacji do rzeczywistego przebiegu sceny i obsługi silnika, w tym zgodne odczytanie argumentu float dla GamePause. Pełny interpreter, zapis jego stanu i cała scena Teresy nadal pozostają otwarte.


## Krok 74 (Codex 2026-12-03) — argument float i wejście GamePause z parsera

Odtworzono GFCharStringToFloat0x0099E690–0x0099E744 oraz jego zapis float32 w GamePause pod0x00CC893D. To inny algorytm niż strtof/Float.parseFloat: minus zapamiętuje znak, kropki przełączają część ułamkową, a pozostałe znaki wnoszą wartość kodu znaku pomniejszoną o kod0. Przykładowo1e2 daje632, a+2 daje-48. Mianownik części ułamkowej jest aktualizowany jako float32; akumulatory używają precyzji x87. Brak argumentu jest sprawdzany przed konwersją: skok0x00CC892F pomija polecenie. Jawne0 przechodzi natomiast do ciała nie-zegarowej pauzy i jego początkowego kroku.

Windows oracle wykonał oryginalną funkcję z precyzją znaczącej24,53 i64 bity oraz zaokrąglaniem do najbliższej.855 obserwacji obejmuje285 form: własne przypadki brzegowe, mieszane znaki, ujemne zero, długie wartości/przepełnienia, deterministyczne przypadki losowe i formy z gry.49 form wykazuje zależność końcowego float32 od precyzji; nie przyjęto więc jednego modelu jako dowodu rzeczywistego trybu FPU oryginalnego procesu.

Niezależna inwentaryzacja595 definicji CCutsceneDef oraz wykonanie oryginalnego etapu leksykalnego objęły3424 linie GamePause,87 różnych dosłownych form czasu i brak linii z pominiętym czasem. Wszystkie87 form daje identyczne bity float32 przy24/53/64 bitach znaczącej w badanym trybie zaokrąglania. Jedna linia używa trybu clock: CS_OAKVALEINTRO_HESDEADJIM, Macro, indeks17. Odczytano całą inwentaryzację na hoście; nie uznano tego za odtworzenie595 scen na Androidzie ani wykonanie ich poleceń.

Dodano cutscene-float.hpp i jawnie nazwane NativeCutscene.floatToken53. Model wykorzystuje53-bitową arytmetykę z osobnym wykładnikiem, dzięki czemu nie zależy od typu long double ARM i nie przepełnia pośrednio tak jak zwykły double o mniejszym zakresie wykładnika. Wynik float32 jest składany z bitów z zaokrąglaniem ties-to-even, w tym dla liczb subnormalnych, nieskończoności, NaN i znaku zera. Zachowano oryginalny float32 mianownika. Model porównuje wartości przy PC53; nie emuluje całego środowiska/flag wyjątków x87 i nie ustala rzeczywistego trybu FPU gry. Zastosowanie do dosłownych czasów GamePause opiera się dodatkowo na udowodnionej niezmienności wszystkich87 form w badanych trybach precyzji.

CutscenePump.beginPauseToken53 przyjmuje już wyodrębniony argument wybranego nie-zegarowego GamePause. Brak/pusty argument nie rozpoczyna oczekiwania; pozostały tekst jest konwertowany i trafia do istniejącego stanu pauzy. Clock-mode, rozgałęzienia pełnego interpretera i planista gry pozostają poza tym wejściem. Siedem własnych prób łączy rzeczywisty parser C++, rozpoznanie prefiksu i sterownik; obejmują brak argumentu, jawne0,0.5,0.1,-1, pozorny sufiks GamePause0.5 i.5.

Podczas inwentaryzacji znaleziono NULLDEF_CCutsceneDef:69 bajtów, zerowy pięciobajtowy nagłówek i osiem pustych tablic z poprawnymi tagami. Parser przyjmuje teraz ten wariant wyłącznie z pustymi tablicami, pozostawiając odrzucanie nieznanych nagłówków i niepustej postaci zerowego wariantu. Nie uznano odczytu pustej definicji za jej wykonanie.

Huawei ARM32 i ARM64 przeszły porównania bitów modelu PC53 dla285 form referencyjnych, w tym202 własnych oraz87 form odczytanych z plików telefonu (cztery formy wspólne). Sprawdzono tożsamość script.bin, trzy błędne wejścia, siedem ciągów parser→prefiks→pauza i rzeczywisty odczyt NULLDEF. Na obu ABI przeszły regresje czytnika4 scen (245 poleceń,14 uszkodzeń) oraz34 sekwencji/374 ciał wspólnego sterownika. Przeszły34 testy Python. Dowód: docs/evidence/week-095-native-pause-durations.json. APK:783d302cbe130bcfe15a5aa97d9051419c654b2887bb0f71dbb9f2f220b0a834. Przywrócono instalację ARM64.

Wykonano wymienione próby ukierunkowane; pełnego verify-device ani restartu świata dla tego APK nie powtarzano. Następny zakres obejmuje pozostały tryb clock oraz dalsze połączenie sterownika z rzeczywistym silnikiem i przebiegiem sceny. Pełne wykonanie i zapis sceny Teresy nadal pozostają otwarte.


## Krok 75 (Codex 2026-12-03) — zegarowy rdzeń GamePause i wybór trybu

Odtworzono ciało clock-mode GamePause0x00CC8987–0x00CC89F4. Najpierw pobiera czas startu, dodaje wcześniej odczytany float32 czasu trwania i zapisuje termin jako double. Przed każdą iteracją pobiera czas i sprawdza ścisłe now<deadline. Dopiero potem sprawdza pominięcie, wykonuje warunkowy krok skryptu, obsługę dźwięku i zmianę timecode. Na końcu iteracji odczytuje obecność/flagę zakończenia korutyny. Przy równym lub przekroczonym terminie nie ma kroku ani sprawdzenia pominięcia. Nie ma obowiązkowego początkowego kroku, charakterystycznego dla wariantu nie-zegarowego. Ustawiona przed iteracją flaga zakończenia nie jest w tym ciele sprawdzana przed pierwszym krokiem. Nie wprowadzono założenia, że czas jest niemalejący.

windows-cutscene-clock-oracle wykonał oryginalne ciało z podstawionym zegarem zwracającym jawne wartości double, flagą pominięcia, wskaźnikiem/flagą korutyny i obserwującymi wywołaniami skryptu/dźwięku.1920 przebiegów tworzy960 sparowanych przypadków przy PC53/64; w tych przypadkach terminy i sekwencje są identyczne. Osiem kształtów zegara obejmuje dokładną granicę, wartość tuż poniżej niej, zerowy/ujemny czas, cofnięcie zegara, duży czas bazowy oraz najmniejszy dodatni float32. Kombinacje obejmują flagę ScriptFrame, cztery początkowe timecode, pominięcie i brak/obecność/zakończenie korutyny. Pełne ślady T/K/F/S sprawdzają kolejność odczytów i skutków. Dodatkowo oryginalny blok porównania trybu potwierdził osiem reprezentacji słowa clock; nie jest ono przycinane ani interpretowane jako zwykła wartość logiczna.

Dodano NativeCutsceneClockPause w C++ oraz ClockHost i wariant zegarowy w CutscenePump. Zegar dostarcza host; sterownik zachowuje kolejność zapytań i może zakończyć oczekiwanie po terminie, pominięciu lub końcowym sprawdzeniu flagi. NativeCutscene.clockToken i przeciążone beginPauseToken53(duration,mode) wybierają wariant po konwersji argumentu, przy zachowaniu pominięcia całego polecenia dla pustego czasu. API ma kontrakt skończonych wartości double/float; odrzucanie NaN/nieskończoności jest ochroną tego API, nie odebranym zachowaniem oryginalnego timera na danych niepoprawnych. Brak ClockHost nie jest zastępowany arbitralnym zegarem telefonu.

Huawei ARM32 i ARM64 przeszły960 przypadków, osiem słów trybu, porównanie terminów i pełnych sekwencji odczytów/wywołań. Stany początkowego timecode prób są jawnie wstrzykiwane w kodzie testu, tak jak w Windows oracle; nie uznano tego za naturalny przebieg całego silnika. Własne próby sprawdziły pięć odrzuceń danych niefinitych, zamknięcie/anulowanie uchwytu, brak zegara dla niepustej pauzy, pominięcie pustej pauzy bez wymaganego zegara i terminalne zamknięcie sterownika po błędnym odczycie czasu. To zachowania nowego API, odrębne od oryginalnego zarządzania błędami korutyny.

Test odczytał rzeczywistą linię CS_OAKVALEINTRO_HESDEADJIM/Macro17 z plików telefonu, wyodrębnił argumenty parserem C++ i skierował ją do wariantu clock. Użyto własnego zegara100,100,101.5; potwierdzono wybór czasu1.5 i jeden krok. Nie był to pomiar rzeczywistego odczekania1.5 sekundy ani wykonanie całej tej sceny. Oryginalny GFGetTime i planista nie zostały uruchomione/odtworzone w tych próbach. Pierwotne źródło czasu może mieć rozszerzone pośrednie wyniki x87; rzeczywisty tryb FPU procesu nadal nie jest odebrany. Sparowane przypadki PC53/64 nie dowodzą uniwersalnej równoważności wszystkich wartości/precyzji.

Naprawiono budowanie testów: d8.bat przekroczył limit długości polecenia cmd.exe. Wszystkie skompilowane klasy testów są teraz najpierw umieszczane w jednym JAR, przekazywanym do D8; nie pominięto testów. Pakiet został ponownie zbudowany i uruchomiony na obu ABI.

Na obu ABI przeszły regresje34 sekwencji/374 ciał wspólnego sterownika oraz konwersji czasu (285 form referencyjnych,87 form z danych i siedem ciągów parser→pauza, wraz z pustą definicją). Przeszły34 testy Python. Dowód: docs/evidence/week-095-native-clock-pause.json. APK:1b964cf274545e4bab2e24440bac705d7a4afa23217b7b5008cdeb9a9900394f. Przywrócono instalację ARM64. Wykonano wymienione próby ukierunkowane; pełnego verify-device ani restartu świata dla tego APK nie powtarzano.

Dalsze połączenie sterownika z rzeczywistym źródłem czasu/planistą, obsługa pełnych przejść interpretera, checkpoint i wykonanie sceny Teresy pozostają otwarte.


## Krok 76 (Codex 2026-12-04) — cztery grupy porównań poleceń

Odtworzono cztery kolejne grupy porównań prefiksów w oryginalnym interpreterze: 79, 1, 19 i 85 nazw. Nowe NativeCutscene.verbGroups zwraca pierwsze dopasowanie osobno dla każdej grupy. Dotychczasowe firstVerbPrefix pozostaje zapytaniem o pierwszy prefiks. Nie zastępuje ono przepływu całego interpretera.

Audyt normalnych powrotów obejmuje granice grup, skoki i 19 kolizji prefiksów. W 16 kolizjach wewnątrz grupy krótsze porównanie nie jest osiągalne po dopasowaniu dłuższego. Trzy kolizje między grupami dotyczą RemoveExtras, RemoveAllThings i RemoveAll, po których późniejsza grupa może dopasować Remove. Analiza zakłada normalny powrót wywołań i brak nadpisania lokalnego tekstu przez callback; nie dowodzi wykonania skutków ani zachowania przy anulowaniu/wyjątku.

Windows reference wykonał oryginalne porównania wraz z epilogami konwersji wyniku logicznego dla 1070 zapytań: 930 własnych i 140 linii sceny Teresy. Dziesięć zapytań dopasowuje więcej niż jedną grupę. Na Huawei ARM32 i ARM64 przeszły identyczne porównania oraz cztery odrzucenia błędnych wejść. Na obu ABI przeszły także regresje pierwszego prefiksu i sterownika (34 sekwencje, 374 ciała). Przeszły 34 testy Python. Dowód: docs/evidence/week-095-native-command-groups.json. APK: afa586be286c4223584167939a9296a203e812f2342530ab3b52dad0953d9749. Skrypty zakończyły przywróceniem ARM64.

Pełnego verify-device ani restartu świata dla tego APK nie powtarzano. Warunki wejścia do obsługi poleceń, skutki dla świata, pełne przejścia sceny i checkpoint nadal pozostają otwarte. Kolejny zakres to połączenie kolejności grup z wykonywaniem obsługiwanych poleceń, z jawnym zatrzymaniem na nieobsługiwanym poleceniu.


## Krok 77 (Codex 2026-12-04) — wznawialna kolejka poleceń

Dodano CutsceneCommandStream: posiada stanowy parser C++, kopię wybranej tablicy poleceń, pozycję linii/grupy oraz CutscenePump. Każde advance obsługuje najwyżej jedną grupę porównań albo jeden logiczny krok oczekiwania. Kolejne polecenie nie rusza przed zakończeniem oczekiwania. Wbudowane trasy DoScriptFrame, ScriptFrame, GamePause i StartTimeCode wykorzystują wcześniej odebrane konwersje i sterownik; GamePause wybiera także tryb clock. Nie jest to pełny cykl RunCutsceneMacro ani automatyczny wybór Setup/Macro/Skip.

Pozostałe dopasowania trafiają do jawnego synchronicznego handlera hosta. Brak obsługi zatrzymuje kolejkę w stanie BLOCKED, zachowując dokładną linię i grupę; ponowienie nie odtwarza poprzednich grup. Handler otrzymuje kopię pól, a nie stan parsera. Nieznana linia również wymaga jawnego przyjęcia przez hosta. Wyjątek zamyka kolejkę i uchwyty oczekiwań; blokowane jest ponowne wejście w mutacje z callbacków. Zakończenie tablicy oznacza zakończenie tego etapu, nie całej sceny i jej skutków.

Na Huawei ARM32 i ARM64 przeszło osiem własnych scenariuszy, w tym kolejność RemoveExtras→Remove z blokadą i wznowieniem, zegar na ścisłej granicy, brak argumentu czasu, snapshot wejścia i błąd callbacka. Dodatkowo 34 sekwencje/374 działania oryginalnego Windows reference przekształcono we własne linie poleceń i przepuszczono przez parser→grupy→kolejkę→sterownik. Po każdym poleceniu porównano flagę ScriptFrame, timecode, liczniki i kolejność wywołań. Referencja wykonuje pierwotne ciała typowanych poleceń, nie cały oryginalny interpreter. Próba odczytała scenę Teresy z plików telefonu i potwierdziła blokadę na pierwszym niezaimplementowanym RegisterActor, bez skutków hosta. Nie uznano tego za odtworzenie sceny.

Naprawiono ten sam limit długości cmd.exe także w głównym build-android.ps1: D8 otrzymuje jedno archiwum wszystkich klas aplikacji. APK został zbudowany, podpisany i przeszedł audyt ZIP/DEX/ELF; obie biblioteki natywne zachowały poprzednie skróty. Przeszły 34 testy Python. Dowód: docs/evidence/week-095-ordered-command-stream.json. APK: 46131742c1401e0f4d99313051a5aefb79b0f4e07b1f6302853b4dd0162af8e5. Przywrócono instalację ARM64. Pełnego verify-device ani restartu świata dla tego APK nie powtarzano.

Następny zakres to rzeczywiste handlery aktorów/świata oraz integracja z przebiegiem sceny. Brak sterowania kamerą, pełnego audio, przejść i checkpointu oznacza, że pakiet 95 pozostaje nieodebrany w całości.


## Krok 78 (Codex 2026-12-04) — rejestracja i polecenie otwarcia rzeczywistej bramy

Dodano LoadedCutsceneCommands, łączące kolejkę z istniejącym CutsceneActors i NativeScene. RegisterActor zachowuje nazwę w osobnym zbiorze, bez tworzenia, przemianowania ani wiązania zasobu aktora. Pusty argument jest pomijany. SetDoorOpen z niepustym celem zamyka wyłącznie dla słowa false według oryginalnego porównania; inne reprezentacje, w tym brak drugiego argumentu, wybierają otwarcie. Pusty cel pomija ciało. Nie wykorzystuje mapy wejściowych aliasów aktorów, gdyż oryginalne ciało wybiera HERO/świat bezpośrednio.

Windows reference wykonał oryginalne ciało0xCC8AE0–0xCC8C11, porównanie nazw, OpenDoor0x895DB0, CloseDoor0x895DE0, sprawdzenie komponentu i setter0x7305D0.408 przypadków (cztery nazwy,17 reprezentacji argumentu, trzy rodzaje celu, dwa stany początkowe) wykonano dwukrotnie. Zweryfikowano rozróżnienie dokładnego HERO i świata, brak działania przy pustej nazwie, jawny stan oraz pojedyncze zgłoszenie zmiany przy dwóch jednakowych poleceniach. Wyszukiwanie świata/komponentu, przechowywanie/zwalnianie napisów i odbiór powiadomień są własnymi granicami próby. Statyczny audyt potwierdza sloty425/426 tabeli0x1260F0C i zapis tabeli w konstruktorze. To nie jest obserwacja całego oryginalnego procesu.

NativeScene.setLoadedDoorOpen rozwiązuje unikalną aktywną nazwę załadowanych drzwi, ustawia żądany stan bez przełączania go ponownie i aktualizuje istniejącą animację/kolizję. Brak reprezentowanego celu i HERO zwracają brak obsługi, więc kolejka pozostaje BLOCKED; nie uznano tego za ogólne odtworzenie oryginalnego braku celu lub celu niebędącego drzwiami. Niejednoznaczność jest błędem API. Załadowane drzwi zachowują teraz ScriptName i DefinitionType z placementu.

Próba świata ujawniła pomijaną bramę regionu: dotychczasowe tworzenie nazwy szukało ANIM_REGION_TRANSITION_GATE_DOOR_01_OPEN. W banku istnieje ANIM_REGION_TRANSITION_GATE_DOOR_OPEN_01 (ID3369), a mesh ma ID4076. Loader sprawdza obydwa faktycznie występujące układy nazw, przed dekodowaniem wybranego zasobu. Nie zastępuje błędu dekodowania dostępnego klipu innym klipem. Brama NOVI_BlockingGate, UID18446741874686324985, jest teraz reprezentowana w świecie jako drzwi. Zapisano skróty metadanych i payloadów bez kopiowania zasobów do APK lub dowodów. Istniejący renderer nadal zamyka drzwi przez odwrócenie OPEN; osobny CLOSE i pełna zgodność animacji oryginalnego kontrolera pozostają otwarte.

Na Huawei ARM32 i ARM64 odczytano scenę Teresy z plików telefonu. Pierwsze RegisterActor zapisało NOVI_Theresa, po czym pełna kolejka zatrzymała się na nieobsługiwanym CameraPause. Osobno uruchomiono rzeczywistą linię Macro4 SetDoorOpen na NOVI_BlockingGate: stan otwarcia i skończona poza animacji zmieniły się.34 przypadki nazwanego celu z408 referencyjnych przypadków Windows (17 argumentów × dwa stany) porównano z rzeczywistymi drzwiami Androida, wykonując każde polecenie dwa razy. Nie uznano pozostałych374 przypadków za wykonane na Androidzie. Z243 tras kolizji14 zmienia wynik po otwarciu, a zamknięcie przywraca wyniki początkowe również po przebudowie kolizji. Próby działają w oddzielnym profilu cache, usuwanym po teście.

Na obu ABI przeszła regresja kolejki (34 sekwencje/374 działania i osiem własnych prób) oraz istniejąca próba seed/recover/cleanup po wymuszonym restarcie procesu: stan świata i32 wartości macierzy dwóch aktorów runtime zostały odtworzone. Ta regresja nie jest odrębnym dowodem restartu akurat bramy. Przeszły34 testy Python. Dowód: docs/evidence/week-095-loaded-world-commands.json. APK: 4fe55e8cd6463cc5321c52621cac34f75314e5b4dcbaabd1a97908c6989a3006. Przywrócono instalację ARM64. Pełnego verify-device nie powtarzano.

Pozostają rzeczywiste handlery kamery, fade, teleportacji i pozostałych skutków, pełny planista/host sceny, przejścia i checkpoint. Pakiet95 oraz cały cel portu nie są ukończone.


## Krok 79 (Codex 2026-12-04) — stan wygaszania obrazu i początek sceny

Dodano CutsceneScreenFade i CutsceneFadeView. Model przechowuje aktywność, fazę zaciemniania/odsłaniania, oba czasy, postęp, kolor i blokadę czarnego wygaszenia. Handler obsługuje globalne FadeOut/FadeIn, domyślne czasy0.5, kolory black/white/red/fire i czwarty argument override według statycznie odczytanego przepływu oryginalnego interpretera. Puste lub dokładne black trafia do odrębnej funkcji czarnego wygaszenia; nieznany kolor pozostaje czarny, ale korzysta z wariantu kolorowego. Słowa są porównywane bez przycinania. Konwersja czasu jest jawnie PC53.

Windows reference wykonał oryginalny interfejs żądań0x890820, czarny wrapper0x8907E0, wrapper0x6E7370, inicjalizację0x434C00, FadeIn0x88E4C0/0x6E7270/0x434C90, aktualizację0x434870 i odczyt pokrycia0x4348D0.256 sekwencji obejmuje osiem wartości każdego czasu, w tym zero, liczby ujemne, subnormalne, próg0.0001 i duże wartości, dwa ustawienia polityki zastępowania i wariant czarny/kolorowy. Każda ma16 działań.8192 obserwacje to256×16×dwie precyzje x87 PC53/64; pary mają zgodne bity stanów i pokrycia w tym korpusie.

Porównanie wykazało dwie istotne reguły: wrapper przekazuje czasy odwrotnie do wewnętrznego stanu, więc pierwszy argument interfejsu zasila czas odsłaniania, drugi czas zaciemniania. Czarny wrapper po przyjęciu żądania ustawia blokadę. Nawet przy dopuszczeniu aktywnego żądania przez zewnętrzną politykę wewnętrzny stan z blokadą nie jest zastępowany. FadeIn najpierw zwalnia tę blokadę. Model zachowuje te reguły, etap pełnego pokrycia i próg czasu z porównaniem >=. Nie emuluje globalnego przerwania efektu ani wszystkich innych ścieżek ekranu. Politykę zastępowania podaje host; dla WalkActivity wybrano false bez uznawania tego za dowód początkowej flagi oryginalnego silnika.

Kolejka przechowuje CameraPause, początkowo true; oryginalna inicjalizacja i setter zostały odczytane statycznie, a wspólne porównanie false korzysta z wcześniej odebranego API. Rzeczywista linia CameraPause FALSE została wykonana na telefonie. Nie oznacza to zatrzymania ruchu kamery. Obsługa UseCamera i zależnego od flagi kroku pozostaje otwarta.

WalkActivity ma warstwę View nad światem i pod prototypowym HUD. Jej stan aktualizuje istniejący renderer własnym ograniczonym delta-time, a nie odtworzonym planistą oryginału. Na Huawei ARM32 i ARM64 przeszło4096 obserwacji stanów na ABI, siedem własnych reprezentacji kolorów i trzy odrzucenia niepoprawnego delta. Trzy próby pikseli Bitmap potwierdzają przezroczystość oraz pełne black/white tej warstwy. To test jej rysowania, nie porównanie całych ekranów ani pośredniego mieszania pikseli z oryginałem.

Próba załadowanego świata odczytała scenę Teresy z telefonu i połączyła RegisterActor, CameraPause, FadeOut, GamePause oraz SetDoorOpen. Wykonała prefix Macro0–4 i zatrzymała się na RemoveExtras w Macro5. GamePause wywołał dziewięć własnych obserwujących callbacków skryptu/dźwięku; nie były to rzeczywiste kroki AI ani audio silnika. Efekt był aktualizowany przez renderer aktywnego WalkActivity. Osobno wybrano rzeczywistą linię FadeIn z tej sceny. Odczyt rysowania warstwy do Bitmap potwierdził czarny wynik po wygaszeniu i brak pokrycia po odsłonięciu. Nadal nie wykonano całej sceny Teresy.

Na obu ABI przeszła regresja bramy (34 stany referencyjne, zmiana pozy animacji,14 zmienionych tras z243 i powrót kolizji po zamknięciu), jak również kolejki (34 sekwencje/374 działania i osiem własnych prób). Przeszły34 testy Python. Dowód: docs/evidence/week-095-screen-fade.json. APK: 7af616dba7a2e3138bdfacadb1b1ee32f25e06990194a63a22c2f153d2d8eb08. Biblioteki natywne zachowały skróty z kroku78. Przywrócono instalację ARM64. Pełnego verify-device ani restartu procesu dla tego APK nie powtarzano.

Dalszy zakres obejmuje RemoveExtras i odtwarzanie jego skutków, rzeczywistą kamerę/teleportację, pełny host skryptu/dźwięku, przejścia i checkpoint. Pakiet95 oraz cały cel portu pozostają nieukończone.


## Krok 80 (Codex 2026-12-04) — protokół RemoveExtras z porównaniem oryginalnego ciała

Dodano CutsceneExtras<T,P>, posiadające stan jednego wywołania interpretera. Host dostarcza populację bez bohatera lub zapytanie obszaru, metadane/tożsamość/żywotność oraz odłączone snapshoty pozy i operacje drawable, limbo i teleportacji. W tym kroku host jest kontrolowaną próbą; nie podłączono handlera do prawdziwej populacji NativeScene.

Oryginalny RemoveExtras nie jest prostym trwałym usuwaniem ani samym dotychczasowym hidden. Pierwsze wywołanie wybiera populację, wyklucza dokładne definicje CREATURE_DEMON_DOOR_FACE_01 i CREATURE_NW_DEMON_DOOR_FACE_01 oraz dokładne nazwy RegisterActor, sprawdza żywotność, zachowuje grupę i początkowe pozy. Kolejne wywołania używają tej grupy mimo później dodanych postaci albo późniejszej rejestracji nazwy. Pierwszy argument false wybiera pokazanie/wyjście z limbo; inne reprezentacje wybierają niewidoczność/wejście do limbo. W trybie zwykłym wykonywane jest EntitySetAsDrawable, a limbo używa odrębnego interfejsu. Nie utożsamiono tego z istniejącym flagowym ukrywaniem wyłączającym także interakcję.

Drugi argument rozpoznaje limbo, return i null bez przycinania oraz bez uwzględniania wielkości liter. Oryginalny helper pod0xCBEE5E porównuje słowo null; nie jest to IsFalse z0xCBEE0C. Dlatego false w drugim argumencie jest potencjalną nazwą celu. Cel rozwiązuje istniejące CutsceneActors z zachowaniem wcześniejszego kontraktu zasobów. Przy ukrywaniu żywy cel powoduje przeniesienie grupy; kolejne wywołanie false,return przywraca początkowe pozy. false bez return nie przywraca pozy. Pierwszy return nie wywołuje teleportacji, zgodnie z osobną gałęzią początkową. Oryginał przy kolejnych relokacjach dopisuje pozy na końcu wektorów, lecz return indeksuje nadal pierwszy zapisany prefiks; nowy stan zachowuje ten początkowy snapshot i odczyty bieżącej pozy, bez nieużywanego ogona. To model zachowania, nie zgodność układu pamięci lub formatu zapisu oryginału.

Windows reference wykonał całe ciało0xCC6B21–0xCC7081 z oryginalnymi rozgałęzieniami, predykatami false/null, porównaniem wykluczonych definicji i oryginalną konwersją promienia. Enumeracja świata, wyszukiwanie zarejestrowanych nazw, zasoby/pozy i mutacje są własnymi granicami.408 sekwencji obejmuje17 form pierwszego argumentu,12 form drugiego i wybór zapytania całej populacji/obszaru. Sześć poleceń w sekwencji daje2448 obserwacji. Próby zmieniają rejestrację, dostępność nowej postaci oraz żywotność wybranego obiektu po pierwszym wywołaniu. Własny aktor o nazwie false pozwala wykryć błędne utożsamienie null z false. Statycznie potwierdzono przypisania odpowiednich slotów CGSI do funkcji retail.

Na Huawei ARM32 i ARM64 zgadzają się2448 obserwacje poleceń na ABI: wielkość wybranej grupy, pełna kolejność i payloady drawable/limbo/teleport oraz flagi i bity pozy dziewięciu kontrolowanych obiektów. Osobna próba sprawdza terminalną niedostępność nowego stanu po błędzie hosta. Rzeczywista linia Macro5 sceny Teresy jest odczytywana z telefonu, parsowana i wykonywana na własnych obiektach i własnej pozie celu. Po grupie RemoveExtras kolejka dochodzi do późniejszego Remove i zatrzymuje się tam; ponowienie nie odtwarza skutków wcześniejszej grupy. Nie uznano tej próby za zmianę prawdziwych mieszkańców świata ani pełne wykonanie linii/sceny.

Na obu ABI przeszła regresja kolejki (34 sekwencje/374 działania i osiem własnych prób). Przeszły34 testy Python. Dowód: docs/evidence/week-095-remove-extras-protocol.json. APK: de6159d5edcca23f8e6393b448b187e194a58112813225288794e29e2a1ca240. Biblioteki natywne zachowały skróty z kroku78. Przywrócono instalację ARM64. Pełnego verify-device, próby świata po restarcie i checkpointu dla tego APK nie powtarzano.

Następny zakres to rzeczywisty host na stabilnych UID: osobna flaga drawable, limbo, właściwa poza/teleportacja i serializacja ich skutków, a także późniejsza grupa Remove. Żywy przebieg WalkActivity nadal zatrzymuje się na Macro5. Pakiet95 oraz cały cel portu pozostają nieukończone.


## Krok 81 (Codex 2026-12-04) — stan rysowania/limbo i zapis transformacji stworzeń v7

NativeScene rozdziela teraz drawable, limbo, dotychczasowe hidden i aktywność sekcji. Drawable wyłącza tylko rysowanie w tym rendererze; nie wpływa na UID, odczyt modelu ani wybór najbliższej postaci do interakcji. Limbo wyłącza rysowanie i interakcję załadowanej reprezentacji, pozostawiając UID oraz niezależną flagę drawable. Nie jest to odtworzenie całych oryginalnych powiadomień komponentów, AI, nawigacji czy fizyki. To potrzebna podstawa prawdziwego hosta RemoveExtras, który nadal nie jest podłączony do sceny.

Dodano zsynchronizowane operacje po UID: odczyt/zmiana drawable, limbo i modelu16float. Rozwiązanie UID i użycie obiektu odbywa się pod monitorem NativeScene również po przebudowie świata. Setter modelu przyjmuje wyłącznie16 skończonych wartości macierzy afinicznej; jest operacją własnej reprezentacji geometrycznej, nie dowodem oryginalnego Teleport lub jego matematyki kąta/sterowników. Nowe zmiany statycznych i runtime stworzeń zwiększają istniejący licznik rewizji, dzięki czemu autosave dostrzega także zmiany statycznej postaci. Powtórzenie niezmienionego stanu przez nowe settery nie zwiększa rewizji.

WorldState v7 zawiera creature_state dla całej załadowanej grupy stworzeń bez drzwi, także nieaktywnych sekcji. Każdy rekord ma UID, model, drawable, limbo i hidden. Runtime_actors pozostaje nośnikiem tożsamości i źródła wyglądu z v6. Przed zastosowaniem v7 odbudowywana jest przyszła grupa runtime, a creature_state musi mieć dokładnie zbiór UID przyszłych stworzeń: brakujące, obce i powielone ID są odrzucane. Zduplikowane modele/hidden stworzeń runtime muszą być zgodne z runtime_actors. Wszystkie nowe dane są sprawdzane na kopii przed zmianą beczek, drzwi, sekcji, oświetlenia i aktorów. Snapshot świata jest odczytywany pod wspólnym monitorem NativeScene.

Dodatkowa próba wykazała utratę znaku zera przy odczycie modelu zapisanego wyłącznie jako liczby JSON. Naprawiono to przez model_bits:16 podpisanych liczb int32 z surowymi bitami binary32 obok czytelnego model. Odczyt sprawdza typ, zakres, skończoność i zgodność obu reprezentacji; znak zera odtwarza z bitów. V7 wymaga tego pola w creature_state, a runtime_actors rozpoznaje je opcjonalnie, zachowując możliwość odczytu starych v6. Starego znaku zera, który już utracono w pliku bez bitów, nie da się z takiego pliku odtworzyć.

Na Huawei ARM32 i ARM64 wykonano seed/recover/cleanup w osobnych wymuszonych procesach i własnym profilu cache. Po restarcie zgodne są flagi i512 bitowo porównanych wartości macierzy32 stworzeń, w tym zmienione położenie statycznej postaci i stworzenia runtime. Znany znacznik ujemnego zera został jawnie wstawiony przed zapisem i sprawdzony po restarcie, poza zwykłym porównaniem odczytanego JSON. Zachowano też wcześniejsze32 wartości dwóch runtime. Niewidoczna postać pozostaje aktywna i wybieralna; limbo uniemożliwia wybór/interakcję bez utraty UID, a jego wyłączenie nie zmienia drawable.

Cztery rodzaje wadliwego bezpośredniego modelu nie zmieniły obiektu ani rewizji. Piętnaście wadliwych zapisów v7 obejmuje obcy/powielony/brakujący UID, zły model/flagę/afiniczność, konflikt runtime oraz brak, zły typ/zakres/kształt, NaN lub niezgodność surowych bitów. Odrzucono je bez częściowej zmiany stanu świata. Osobno odczytano v6 bez creature_state i model_bits, sprawdzono domyślne drawable=true/limbo=false, po czym przywrócono pełne v7. Przeszła też dotychczasowa migracja sekcji v3. Nie jest to dowód wszystkich historycznych formatów w każdej kombinacji.

Na obu ABI przeszła regresja załadowanego świata: rzeczywisty prefix sceny Macro0–4 na dotychczasowym hoście z własnymi krokami skryptu/dźwięku, wygaszenie/odsłonięcie, brama i jej kolizja. Przeszło także408 sekwencji/2448 obserwacji protokołu RemoveExtras na własnych obiektach. Przeszły34 testy Python. Dowód: docs/evidence/week-095-creature-world-state-v7.json. APK: 3c8be79a4a2ab3f58ab2b7a9e6b3309eb6a865ba0f35e8cf106e16a79547f649. Przywrócono instalację ARM64. Pełnego verify-device, pełnego przebiegu sceny i pomiarów po rozgrzaniu dla tego APK nie powtarzano.

Dalszy zakres pozostaje bez zawężenia: rzeczywisty host RemoveExtras po UID, rozpoznawanie celu/markera i prawidłowa teleportacja, późniejszy Remove oraz checkpoint kursora i zapamiętanej grupy/pozy sceny. Aktualny zapis świata nie jest pełnym checkpointem interpretera. Żywy przebieg nadal zatrzymuje się na Macro5. Pakiet95 oraz cały cel portu nie są ukończone.

## Krok 82 (Codex 2026-12-04) — matematyka orientacji postaci

Dodano native/cutscene-facing.hpp, jawne etapy obliczeń binary32 i API NativeCutscene.facingRhs/facingAngles. Kąty są ułamkami pełnego obrotu; zerowy kierunek wskazuje +Y. Konstrukcja zachowuje kolejność zapisów float oryginału oraz wcześniej zweryfikowaną tablicę przybliżenia odwrotnego pierwiastka. Odczyt yaw/pitch/roll korzysta z osobnej normalizacji z dokładnym pierwiastkiem. Generator odrzuca inną tożsamość EXE. Dane 976 orientacji placementów są odczytywane na nowo z lokalnego WAD/WLD, bez polegania na starym cache i bez pakowania zasobów gry do APK.

Referencja Windows wykonuje oryginalną konstrukcję 0xA229E0, odczyty 0x723B30/0x723B90/0xA22CA0 i normalizację 0xA14440. Własne granice CRT zachowują argumenty w rejestrach x87: acos używa biblioteki hosta, a modulo ma jawnie ograniczony zakres skończonych wyników atan2 w obrotach. Korpus obejmuje 1000 własnych kombinacji yaw/pitch/roll i976 orientacji prologu, każdą w PC53 i PC64:3952 obserwacje.16 przypadków ma różnice między precyzjami oryginału; zachowano obie referencje. Odczyty trzech kątów są bitowo zgodne z nowym modelem. Maksymalna różnica konstrukcji na Windows wynosi7.11e-15, przy progu odbioru1e-12; nie jest to dowód uniwersalnej zgodności wszystkich wejść i bibliotek matematycznych.

Na Huawei ARM32 i ARM64 przeszło na każde ABI3952 bitowych porównań odczytu kątów,2000 porównań konstrukcji z obiema referencjami i10 odrzuceń wadliwych wejść: brak/zły rozmiar, NaN/nieskończoność oraz zerowe/równoległe osie. Przeszła regresja załadowanego świata na obu ABI, w tym prefix Macro0–4, wygaszanie, brama i powrót kolizji. Przeszły34 testy Python. Dowód: docs/evidence/week-095-facing-math.json. APK:4186e3c620bf24195c3f7307a53e2aed49cfc1068bfcadb0a0c25aa95ca3aa0f. Przywrócono instalację ARM64.

Nie podłączono jeszcze tej matematyki do teleportacji świata ani rzeczywistego hosta RemoveExtras. Pozostają niezależna skala i poza fizyki, rozpoznawanie celu/markera, skutki kontrolerów, późniejszy Remove oraz pełny checkpoint. Nie powtarzano restartu zapisu, pełnego verify-device ani pomiarów wydajności dla tego APK. Pakiet95 i cały cel pozostają nieukończone.

## Krok 83 (Codex 2026-12-04) — rozpoznawanie załadowanych celów sceny

Dodano NativeScene.findLoadedThing i odłączone metadane NativeWorldThing: UID, ScriptName, definicja, sekcja, typ, położenie oraz surowe Up/Forward dla zorientowanego markera. Wyszukiwanie jest dokładne i obejmuje tylko aktywne sekcje załadowanego świata. Rysowanie, legacy hidden i limbo nie usuwają reprezentacji z wyszukiwania. Drzwi i ich statyczny proxy o zgodnym UID/metadanych stanowią jeden cel. Różne pasujące obiekty powodują błąd niejednoznaczności. To własny kontrakt dla obecnego załadowanego świata, bez dowodu kolejności/zakresu oryginalnej globalnej bazy encji, stanu zdrowia lub kontrolerów zasobów. HERO pozostaje osobną odpowiedzialnością hosta skryptu.

loadedCreatureUids zwraca aktywne NPC bez drzwi i bez osobnej reprezentacji bohatera; parametr jawnie wybiera uwzględnienie limbo. Hidden/drawable nie filtrują tej kolekcji. Nie uznano tego wyboru za odtworzenie całej oryginalnej enumeracji GetAllCreatures. Odczyty wykonują się pod monitorem NativeScene, tak jak odtworzenie świata. Zwrócone tablice metadanych są kopiami, a trwałą tożsamością pozostaje UID, nie indeks.

Na Huawei ARM32 i ARM64 przeszło po16 prób: Teresa i jej definicja, oba markery sceny, UID i sześć surowych wartości orientacji MK_OVI_ID_GIRL, brama wraz z proxy, brak/pusta nazwa/dokładna wielkość liter/HERO, odłączenie tablic, populacja bez drzwi/duplikatów, niewidoczność i limbo, wyłączenie wszystkich sekcji i odtworzenie świata, runtime UID/pozycja, konflikt nazwy markera z nowym stworzeniem, usunięcie runtime po restore oraz trzy wadliwe nazwy. Konflikt jest rzeczywiście tworzony i odrzucany na telefonie. Pierwszy przebieg ujawnił błędny oczekiwany typ wyjątku w tej próbie; test poprawiono na istniejący IllegalStateException sceny, usunięto profil próby i powtórzono oba ABI.

Przeszła dotychczasowa regresja prefixu Macro0–4, wygaszania, bramy/kolizji oraz matematyki orientacji:3952 odczyty kątów,2000 porównań konstrukcji i10 odrzuceń na ABI. Przeszły34 testy Python. Świat próby przywrócono, profil cache usunięto, a instalację przełączono z powrotem na ARM64. Dowód: docs/evidence/week-095-loaded-thing-lookup.json. APK:5415d2f2c6a89b5333bc2e2709ffd9eeaff448023d02c60318a2a2a3a5b730b0.

Skala pozostaje obecnie zaszyta w macierzy modelu. Następny zakres to niezależna trwała poza fizyki/skala, jej zapis i aktualizacje przed rzeczywistą teleportacją i hostem RemoveExtras. Nowe metadane nie są checkpointem sceny. Nie wykonano pełnej sceny, późniejszego Remove, nowego cold-restart save, pełnego verify-device ani pomiarów po rozgrzaniu. Pakiet95 i cały cel pozostają otwarte.

## Krok 84 (Codex 2026-12-04) — niezależna orientacja/skala i zapis v8

CreatureSpawn przechowuje teraz niezależne Up/Forward i skalę renderowania oraz informację, czy te dane są znane. Loader zachowuje surową orientację TNG i dotychczasowe modelScale(1,ObjectScale); tworzenie runtime zachowuje orientację markera i dotychczasowy współczynnik0.01. Nie odtworzono tym pełnego oryginalnego skalowania CAppearanceDef ani wymiarów ciała fizyki.

Dodano odczyt/ustawianie placementu po UID (PositionXYZ,UpXYZ,ForwardXYZ,scale) oraz relocateActorByUid. Rdzeń relokacji zmienia pozycję/yaw, odczytując poprzednie pitch/roll przez matematykę z kroku82 i zachowując niezależną skalę. Jeżeli yaw jest równy odczytanemu, zachowuje bieżący RHS. Nie jest to pełne oryginalne Teleport: brak powiadomień kontrolerów, nawigacji, AI, kamery i innych gałęzi bridge. Dotychczasowy pomocniczy faceActor korzysta ze znanej niezależnej skali; dla starej nieznanej reprezentacji zachowuje dotychczasową heurystykę skali i tworzy własną nową orientację. Nie jest dowodem zgodności tej heurystyki z oryginałem.

Dowolna zmiana bazowych kolumn przez własne setActorModel unieważnia zatrzymaną orientację; sama translacja jej nie unieważnia. Relokacja odrzuca nieznaną bazę. Nie wylicza wielokrotnie rozmiaru z już przekształconego modelu. Setter placementu sprawdza skończoność, dodatnią skalę i niezdegenerowany RHS, przed zmianą obiektu/reprezentacji/revizji.

WorldState v8 zapisuje physics_bits: siedem surowych binary32 (Up/Forward i scale) albo jawne null dla nieznanej reprezentacji. Wymaga pola w każdym rekordzie v8. Sprawdza typ/liczbę/zakres bitów, skończoność, skalę, RHS oraz zgodność odtworzonej bazy z macierzą modelu na kopii przyszłego świata. Pozostaje zgodny z v1–7 na poziomie wcześniejszego formatu: pełne odtworzenia v2–7 nie mają tych danych i oznaczają bazę jako nieznaną; v1 odtwarza tylko beczki. Nie deklaruje odzyskania utraconych oryginalnych bitów orientacji ze starej macierzy.

Huawei ARM32 i ARM64: po28 nowych prób obejmuje odłączony odczyt, idempotencję,256 relokacji ze stałą skalą0.017f, zachowanie skali przez faceActor, osiem wadliwych bezpośrednich placementów, dziewięć wadliwych zapisów fizyki bez częściowej zmiany stanu, translację wobec dowolnej zmiany bazy, odmowę relokacji nieznanej bazy, roundtrip null oraz migrację v7 i przywrócenie v8. Zachowano16 prób celów świata, prefix Macro0–4, wygaszanie i bramę/kolizję. Regresja obrotów nadal przechodzi3952 odczyty/2000 konstrukcji i10 odrzuceń na ABI. Przeszły34 testy Python.

Na obu ABI seed/recover/cleanup miały trzy różne PID. Po wymuszonym restarcie32 stworzenia odtworzyły224 surowe wartości orientacji/skali i512 wartości modeli, oprócz dotychczasowych flag i stanu świata. Statyczna Teresa miała przed zapisem jawnie ustawione nachylenie/obrót i skalę0.017f; ta skala jest dodatkowo sprawdzana po restarcie poza samym porównaniem JSON. Zachowano znacznik ujemnego zera modelu,15 wcześniejszych odrzuceń niepoprawnego creature_state i migrację v6. Profile prób usunięto, przywrócono instalację ARM64.

Dowód: docs/evidence/week-095-creature-placement-v8.json. APK:3e1f035238cc9a3e9f6bc8715c934fe6eb94de7ea671a0b36d5f5484f5f6ced3. To trwały własny placement NPC, bez prędkości, pełnego kontrolera, animacji, bohatera czy checkpointu interpretera. Nadal pozostają rzeczywisty host RemoveExtras, późniejszy Remove, kamera i pełny przebieg sceny. Pełnego verify-device i pomiarów po rozgrzaniu nie powtarzano. Pakiet95 i cały cel nie są ukończone.

## Krok 85 (Codex 2026-12-04) — dostępność encji i bufor pozy scenariusza

Przed integracją hosta odczytano dalsze oryginalne granice. CScriptThing pod0x4AB130 sprawdza istniejący obiekt i jego wirtualne +0x12C. W klasie z vtable0x12852CC slot prowadzi do0x8D04B0: obecna encja i wyzerowany bit0 pola+0x91. Nie jest to sprawdzenie zdrowia ani drawable. Dostęp do encji0xA01B50 ma osobną obsługę wygasłych referencji, której nie zastąpiono twierdzeniem o pełnej zgodności własnego UID.

GetAngleXY0x8CFF10 zwraca buforowany float z obiektu skryptowego+0x40. Odczytano inicjalne przypisanie encji0x8CFFE0 i odświeżenie0x8D0190. Odświeżenie najpierw wywołuje zewnętrzną aktualizację metadanych. Tylko dla obecnej, nieusuniętej encji z fizyką kopiuje pozycję+0xC z fizyki do bufora+0x28 i yaw przez getter+0xFC do bufora+0x40. Brak encji, flaga usunięcia lub brak fizyki pozostawia starą pozę. Sam ruch fizyki bez odświeżenia nie zmienia tego bufora. To istotna różnica wobec bezpośredniego odczytu bieżącej macierzy w planowanym hoście RemoveExtras.

Dodano CutsceneEntityState z odłączoną pozą, dostępnością i jawnym odświeżaniem przez host. Funkcja creatureInGlobalList zachowuje odczytany predykat0x52B270: wymagane bity4/8 bajtu+0x91, wyzerowane bity1/0x20 i dolne pięć bitów typu+0x6C równe31. To sam predykat, bez założenia, że własna lista NativeScene odtwarza całą oryginalną bazę lub wyjątek bohatera. Statycznie powiązano SetAsDrawable0x4C8E50 z bazowym slotem+0x70: zmienia odrębny bit1 bajtu+0x92 i ma dalszą propagację komponentów. Limbo0x4C8CF0 zmienia bit0x20 bajtu+0x91; wrapper0x88FD00 ustawia też bit0x40 bajtu+0x92 z dwóch argumentów. Nie portowano w tym kroku wszystkich tych powiadomień.

Referencja Windows wykonała oryginalne0x8D04B0,0x8D0190 i0x52B270. Encja, metadane, getter yaw oraz głowa listy są własnymi kontrolowanymi granicami.1024 sekwencje (256 bajtów flag × obecność encji × obecność fizyki) obejmują sześć obserwacji: refresh, ruch bez refresh, ponowny refresh, usunięcie, brak encji i przywrócenie z fizyką.6144 obserwacje porównują cztery surowe wartości bufora oraz liczniki callbacków. Nie ma osobnej referencyjnej listy kolejności zdarzeń.16384 warianty (256 flag ×64 typy z dodatkowym wysokim bitem) wykonują jednowęzłowe oryginalne przejście listy z wolnym miejscem w wektorze. Nie testują przydziału wektora ani rzeczywistej globalnej bazy.

Na Huawei ARM32 i ARM64 zgadzają się wszystkie6144 bitowe obserwacje pozy/dostępności/liczników oraz16384 wyniki predykatu na ABI. Osobno sprawdzono odłączenie tablic pozy i własną ochronę przed reentrantnym refresh. API hosta ograniczono do stabilnych uchwytów podczas wywołania oraz skończonych danych; dodatkowe walidacje nie stanowią dowodu oryginalnego zachowania dla wadliwego hosta. Przeszła regresja świata z16 próbami celów i28 próbami placementu/zapisu, prefixem Macro0–4, wygaszaniem i bramą/kolizją. Przeszły34 testy Python. Biblioteki natywne zachowały skróty z kroku84. Profil próby świata usunięto, przywrócono instalację ARM64.

Dowód: docs/evidence/week-095-script-entity-cache.json. APK:ed1e33123591ba6663589315ecdf8bfb79e132206aa6bddabe63269e50b635ee. Model nie jest jeszcze połączony z pełnym hostem NativeScene. Dalszy zakres: oryginalne tworzenie/ponowne używanie wrapperów przy world lookup, odświeżanie w cyklu sceny i zakres enumeracji z traktowaniem bohatera, następnie rzeczywisty RemoveExtras i późniejszy Remove. Nie wykonano pełnej sceny, checkpointu tego bufora, nowego cold-restart save, pełnego verify-device ani pomiarów po rozgrzaniu. Pakiet95 i cały cel pozostają otwarte.

## Krok 86 (Codex 2026-12-04) — magazyn obiektów skryptowych i jawna własność

Odczytano powiązanie CGSI+0x120 z0x8A7D60, przejście przez0x4C7E50 i magazyn0x704860. Magazyn porównuje obie32-bitowe części identyfikatora encji. Trafienie odświeża przez wirtualne+0x11C (0x8D0200), zachowuje istniejący obiekt i przekazuje referencję. Ta operacja naprawia wygasłą/usuniętą referencję przez ponowne wyszukanie; dla istniejącej encji nie kopiuje zwykłej pozy. Brak wpisu prowadzi do konstrukcji0x8D0250 i początkowego przypisania0x8CFFE0. Tę ścieżkę odczytano statycznie, bez deklaracji wykonania całej fabryki Windows.

Rozdzielono refreshMetadataOnly, bindPose i dotychczasowe refresh w CutsceneEntityState. bindPose jest częścią przypisania nowej/odnalezionej encji: kopiuje dostępne dane fizyki bez bramki flagi usunięcia. Zwykłe refresh zachowuje bramkę dostępności z kroku85. Pierwsza wersja nowego magazynu wywoływała zwykłe refresh również po utworzeniu; dalszy odczyt0x8CFFE0 ujawnił różnicę. Poprawiono to przed odbiorem: Factory odpowiada za inicjalne przypisanie, a trafienie magazynu wykonuje tylko aktualizację metadanych. Callback metadanych może jawnie zainicjalizować pozę odnalezionej encji, bez reentrantnego pełnego refresh.

Dodano CutsceneEntityRegistry<K>, z kolejnością wstawienia i jawnymi Lease zewnętrznych właścicieli. Zamknięcie Lease nie usuwa wpisu od razu. refresh magazynu najpierw usuwa wpisy bez właścicieli, potem odświeża pozy pozostałych. Odpowiada to odczytanemu0x7047D0: wpisy z niepustym blokiem i licznikiem1 są odłączane, zwalniana jest referencja magazynu, następnie osobna pętla odświeża pozostałe obiekty przez0x8D0190. Znaleziono bezpośrednie wywołanie tej operacji w0x4B44B4. Nie odebrano jeszcze pełnego powiązania czasowego z oryginalnym ScriptFrame ani cyklu całego silnika.

Windows reference wykonał0x7047D0 dla64 kombinacji trzech wpisów z licznikami1–4 i niepustymi blokami referencji. Oryginał odłącza węzły, zmniejsza licznik i prowadzi iterację. Destruktor, zwolnienie bloku/węzła i odświeżenie są własnymi obserwatorami. Sprawdzono rzeczywiste powiązania listy i kolejność D/C/N wszystkich usuniętych wpisów przed R pozostałych. Android porównuje wspólny kontrakt D/R oraz zbiór pozostałych; nie udaje wywołań alokatora Java jako oryginalnego free.

Huawei ARM32 i ARM64: po64 zgodne przebiegi magazynu. Własne dodatkowe próby obejmują ponowne użycie obiektu, zachowanie starej pozy mimo zmiany fizyki, jawne odświeżenie pozy, rozróżnienie górnej części64-bitowego klucza, wielu właścicieli, opóźnione usunięcie, idempotentne zamknięcie, odrzucenie użycia zamkniętego Lease i świeży obiekt po usunięciu. Sprawdzono też rozdzielenie początkowego przypisania od frame refresh dla flagi usunięcia i inicjalizację podczas naprawy metadanych. Te dodatkowe przypadki fabryki/rebind mają odczyt statyczny i własne próby Androida; nie są pełnym porównaniem wykonanego oryginalnego cache-miss.

Zachowano6144 obserwacje bufora i16384 wyniki predykatu z kroku85 na ABI. Przeszła regresja świata:16 prób celów,28 placement/zapis, prefix Macro0–4, wygaszanie i brama/kolizja. Przeszły34 testy Python. Biblioteki natywne zachowały skróty z kroku84. Profil próby usunięto, przywrócono instalację ARM64. Dowód: docs/evidence/week-095-script-wrapper-registry.json. APK:45a9f12f58015168820691a9c1b705d0c06eae9c4453b365d98e555d0369df55.

Magazyn obsługuje jawnie zarządzane referencje przy stabilnych callbackach; nie portuje oryginalnego alokatora, niezarządzanych/null bloków, błędów alokacji, całego kopiowania metadanych ani swobodnych mutacji reentrantnych. Nie jest jeszcze hostem RemoveExtras w NativeScene i nie jest checkpointem magazynu/sceny. Nadal trzeba odwzorować pełną populację/obszar i bohatera, podłączyć właściwe odświeżanie, własność grupy sceny, rzeczywiste RemoveExtras, późniejszy Remove i kamerę. Nowego cold-restart save, pełnego verify-device i pomiarów po rozgrzaniu nie wykonywano. Pakiet95 i cały cel pozostają nieukończone.

## Krok 87 (Codex 2026-12-04) — RemoveExtras na rzeczywistych załadowanych NPC

Dodano LoadedCutsceneEntities i LoadedCutsceneExtras. Backend świata rozwiązuje załadowane NPC oraz zorientowane markery przez stabilne UID, tworzy buforowane obiekty skryptowe i korzysta z magazynu/Lease kroku86. Metadane NPC są odczytywane po UID pod monitorem NativeScene; dodano bezpośrednią definicję i ScriptName po UID, bez opierania definicji na nazwie rendererowego rodzaju. Dostępność oznacza istnienie tej załadowanej reprezentacji, niezależnie od hidden/drawable/limbo; nie jest to dowód pełnego oryginalnego managera encji/zdrowia ani wszystkich flag CThing.

Adapter współdzieli CutsceneActors z RegisterActor/LoadedCutsceneCommands. Populacja pochodzi z bieżących aktywnych, niebędących w limbo NPC NativeScene; bohater nadal jest odrębną reprezentacją. Nie uznano tego za pełną oryginalną globalną listę lub query obszaru. Cele NPC/marker korzystają z bufora pozy/yaw, a nie odczytu bieżącej macierzy w każdej iteracji. Uchwyty celu i niewybranych obiektów są tymczasowe; dla pierwszej wybranej grupy adapter zatrzymuje po jednym Lease do końca wywołania. Zamknięcie zwalnia własność, bez automatycznego pokazania/przeniesienia grupy. Osobny refresh magazynu usuwa nieposiadane wpisy i aktualizuje posiadane pozy.

CutsceneExtras ma domyślną, czystą bramkę możliwości hosta przed pierwszą mutacją oraz odłączony odczyt wybranej grupy dla właściciela Lease. Domyślna bramka nie zmienia wcześniejszego protokołu. Adapter blokuje nieobsługiwane warianty obszaru/HERO i cele z nieodwzorowaną fizyką; nie zastępuje query obszaru własną geometrią. Nieznana niezależna orientacja NPC również uniemożliwia zastosowanie grupy. Istniejące flagi drawable/limbo i rdzeń relocateActor zachowują wcześniejsze ograniczenia: bez pełnej propagacji komponentów, kontrolerów, AI, nawigacji czy kamery oryginalnego Teleport.

Na Huawei ARM32 i ARM64 odczytano scenę Teresy z telefonu i złożono RegisterActor, CameraPause, własny model FadeOut, GamePause, bramę oraz RemoveExtras. Dziewięć własnych kroków skryptu odświeżało magazyn; callbacki dźwięku były obserwatorami, bez audio/AI silnika. Wykonano Macro0–4 i grupę0 Macro5. Kolejka zatrzymała się na późniejszej grupie3 Remove w tej samej linii. Ponowienie nie powtarza już dokonanych zmian. To nadal nie jest ukończenie Macro5 ani pełnej sceny.

Na każdym ABI rzeczywista grupa28 załadowanych NPC stała się niewidoczna i otrzymała dokładną pozycję MK_OVI_ID_GIRL. Zarejestrowana Teresa pozostała drawable. Limbo nie zmieniło się w tym wariancie, a bity niezależnej skali pozostały zgodne. Osobna własna komenda false,return pokazała grupę i odtworzyła wszystkie28 początkowych pozycji XYZ. Nie porównywano bitowo całych macierzy/obrotów RETURN: rdzeń relokacji ponownie konstruuje orientację, zachowując bieżące pitch/roll według poprzedniego modelu. Późniejsze RegisterActor oraz stworzenie nowego NPC nie zmieniły zapamiętanej grupy; nowy NPC nie został przeniesiony.

Własne komendy limbo hide/show zmieniły flagę limbo całej grupy, niezależnie od drawable. Warianty HERO i obszaru zostały zablokowane bez zmiany creature_state lub rewizji. Po zamknięciu wywołania i sweep magazyn miał zero wpisów. Odtworzono pełny snapshot prywatnej próby świata, a jej profil cache usunięto. Nie twierdzi się, że wykonano cold restart w trakcie tej sceny.

Na obu ABI przeszło także408 sekwencji/2448 obserwacji oryginalnego protokołu z kontrolowanym hostem,64 przebiegi magazynu,6144 obserwacje bufora,16384 predykaty enumeracji i wcześniejsza matematyka (3952 odczyty/2000 konstrukcji/10 odrzuceń). Zachowano16 prób celów,28 placement/zapis, bramę i kolizję; wcześniejszy test świata osobno sprawdza realną warstwę fade Activity. Przeszły34 testy Python. Przywrócono instalację ARM64.

Dowód: docs/evidence/week-095-loaded-remove-extras.json. APK:b4ce63be9c5d9a7112148d26ec5b8f049e30b1b0158317796c46ec7e8679fbea. Adapter działa w próbie rzeczywistego świata, bez odebranego automatycznego wyzwalania całej sceny w WalkActivity. Nadal otwarte są pełna populacja/obszar/bohater, oryginalny planista i skutki kontrolerów, późniejszy Remove, UseCamera, teleportacja HERO, cały przebieg sceny oraz checkpoint kursora/grupy/początkowych pozy/magazynu. Pełnego verify-device i pomiarów po rozgrzaniu nie powtarzano. Pakiet95 i cały cel pozostają nieukończone.

## Krok 88 (Codex 2026-12-04) — routing Remove i przejście całego Macro5

Odczytano i wykonano ciało globalnego Remove0xCD016A–0xCD0235, wspólne sprzątanie0xCC864B oraz oryginalny predykat true0xCBEDBA. Pusty pierwszy argument kończy polecenie bez wyszukiwania. Drugi argument równy dead bez uwzględniania wielkości liter (bez przycinania) wybiera odrębne API+0x648 z pierwszym argumentem. Pozostałe warianty rozwiązują pierwszy argument przez istniejący resolver zasobów/HERO/świata, wyznaczają opcję IsTrue z drugiego argumentu, sprawdzają dostępność i tylko dla dostępnego obiektu wywołują API+0x1B0 z opcją oraz końcową flagą1. Brak lub niedostępność zwykłego celu jest poprawnym brakiem skutku, bez operacji usuwania.

Dodano CutsceneRemove z tym routingiem i jawnym wynikiem gotowości hosta. W LoadedCutsceneExtras obsługuje wspólny zakres Lease i CutsceneActors również dla grupy3 Remove. Pusty lub potwierdzony brak zwykłego celu może zakończyć się sukcesem. Usuwanie żywej encji i specjalny wariant dead nadal zwracają BLOCKED; nie zastąpiono ich zmianą hidden/limbo ani deklaracją ukończenia destrukcji. Nieobsługiwane typy i HERO również nie stają się pozornym brakiem celu.

Naprawiono rozróżnienie braku encji od braku reprezentacji renderera. PlacedStaticBatch zachowuje pełne rekordy źródłowe dla pełnego population load, także Thing, pominiętych wyglądów i innych nierenderowanych rodzajów. Przy agregacji dołączane są rekordy map niebędących scenery. NativeScene.loadedScriptNameAbsent sprawdza aktualne aktywne rekordy i runtime NPC; bez kompletnego wykazu nie potwierdza braku. To zakres tej załadowanej populacji, bez dowodu całej oryginalnej bazy obiektów trwałych, nieaktywnych i innych regionów. Poza tym zakresem nie odebrano pełnego globalnego wyszukiwania.

Referencja Windows obejmuje420 obserwacji: siedem postaci pierwszego argumentu,20 postaci drugiego i trzy kontrolowane stany celu (brak/niedostępny/dostępny). Rozwiązanie celu, dostępność, oba API usuwania i obsługa pamięci/łańcuchów są własnymi granicami. Na Huawei ARM32 i ARM64 zgadzają się wszystkie420 obserwacji liczników resolvera/dostępności/remove/dead oraz przekazanych flag. Nie odtworzono cleanup zasobu jako fałszywego destruktora Java i nie wykonano oryginalnej destrukcji całego silnika.

Na obu ABI rzeczywista scena z telefonu wykonuje teraz całe Macro0–5, w tym RemoveExtras i późniejszy Remove tej samej linii. TRUE nie jest nazwą encji w aktywnym pełnym wykazie źródeł próby, więc zwykły Remove ma prawidłowy brak skutku. Kolejka dochodzi do Macro6 i blokuje się na grupie3 UseCamera. Ponowienie nie zmienia rewizji ani nie powtarza relokacji. Poprzednie28 NPC nadal przechodzi próbę przeniesienia, RETURN, limbo i stałości grupy.

Osobno sprawdzono brak i pustą nazwę, blokadę żywej Teresy oraz dead, a także obecność CAM_OIF_SHOT1 w źródłach mimo braku w rendererze: Remove takiej kamery blokuje się, zamiast uznawać ją za nieistniejącą. Żywy zasób o aliasie TRUE również blokuje się; zasób niedostępny przechodzi do rzeczywistego braku nazwy świata. Wszystkie te próby zachowują creature_state i rewizję. W ten sposób Macro5 nie został odblokowany przez bezwarunkowe pominięcie słowa Remove.

Przeszły regresje na obu ABI:2448 obserwacji RemoveExtras,64 przebiegi magazynu,6144 bufora,16384 predykatów,3952 odczyty/2000 konstrukcji obrotów i wcześniejszy świat (16 celów,28 placement/zapis, brama/kolizja, fade). Przeszły34 testy Python. Prywatny snapshot świata odtworzono, profil próby usunięto i przywrócono instalację ARM64. Dowód: docs/evidence/week-095-remove-routing.json. APK:0404f1b86788c3f13f54f325f9c6b4f86379010e1c68d5a4b4d1ea9977a5d596.

Następny zakres to UseCamera i reprezentacja danych kamery; jej rekordy w sourceRecords nadal mają pozycje lokalne map, więc nie są gotowym interfejsem globalnej pozy kamery. Pozostają pełne live/dead Remove i skutki własności/kontrolerów, populacja/obszar/HERO, oryginalny planista, cała scena i jej checkpoint. Nowego cold-restart save, pełnego verify-device i pomiarów po rozgrzaniu nie wykonywano. Pakiet95 oraz cały cel nie są ukończone.

## Krok 89 (Codex 2026-12-05) — dane42 kamer scen prologu i pochodzenie map

PlacementRecord zachowuje teraz pola CTCCameraPointScripted. Dodatkowe/nieobsługiwane, powielone lub nadmierne pola nie przerywają ładowania całej populacji: rekord pozostaje obecny w wykazie źródeł, a typowany odczyt takiej kamery jest odrzucany. Typowany schemat obejmuje25 jawnych pól zaobserwowanych w prologu: osiem flag, FOV/TransitionTime, CoordBase/CoordAxisUp/CoordAxisFwd oraz LookDirection/LookDirectionEnd/StartPos/EndPos. Nie zastosowano domyślnych wartości oryginalnych definicji ani normalizacji wektorów.

SourceRecord zachowuje rekord wraz z origin jego własnej mapy. Przy agregacji regionu pochodzenie każdego rekordu zostaje zachowane. Dodano NativeScriptedCameraPoint oraz zapytania NativeScene po UID i dokładnej aktywnej nazwie, zwracające odłączone dane przez JNI. Własny układ38float obejmuje23 wartości komponentu, lokalną pozycję obiektu, origin mapy, wyliczoną pozycję obiektu w świecie i jego Up/Forward. Osiem flag stanowi własną maskę API, bez twierdzenia o zgodności układu bajtowego z oryginalnym CTC. Tablice wynikowe są kopiami.

CAM_OIF_SHOT1 (UID18446741874686308397) jest typu Thing/CAMERA_POINT_SCRIPTED, z FOV72, TransitionTime0 i jawnymi kierunkami patrzenia różnymi od fizycznego Forward obiektu. Według końcowego WLD origin StartOakValeWest to3456/736, więc pozycja obiektu wynosi3537.48828125,928.9932861328125,14.623254776. To nie jest jeszcze wyliczona pozycja aktywnego kontrolera kamery. CoordBase w komponencie zachowano osobno; nie przyjęto, że zeruje się z obecną pozycją świata lub zastępuje ją. Dalsze reguły względnych współrzędnych i orientacji pozostają do odtworzenia.

Niezależny generator Python czyta na nowo lokalne WAD/WLD, oddzielnie rozpoznaje blok komponentu i wyprowadza1596 wartości binary32 dla42 kamer trzech map. Manifest metadanych i skróty źródeł nie zawierają payloadów TNG. Na Huawei ARM32 i ARM64 wszystkie42 rekordy, ich UID/nazwa/definicja/sekcja, flagi i38 bitowo porównanych wartości na kamerę zgadzają się z manifestem. Sekcje próby obejmują NULL i trzy fazy zawierające kamery; po próbie odtworzono snapshot świata.

Sprawdzono rzeczywisty CAM_OIF_SHOT1 po nazwie i dodatkowo jego wyliczoną pozycję, brak/case-sensitive lookup, nieaktywną sekcję, odłączenie tablic oraz konflikt nazwy z utworzonym NPC przy nadal poprawnym odczycie kamery po UID. Własny fixture parsera potwierdza origin+local, ujemne zero wektora i brak wymyślonej kamery dla zwykłego rekordu.11 odrzuceń obejmuje osiem wadliwych komponentów (NaN, brak pola, bool, arność wektora, duplikat/nieznane pole, niepełny RHS, duplikat komponentu) i trzy wadliwe origin. To walidacja własnego formatu odczytu, bez deklaracji oryginalnego zachowania dla wadliwego TNG.

Statycznie odczytano dalsze ciało UseCamera, wrappery CGSI0x8922F0/0x892380 i interfejsy0x89E190/0x891070 oraz funkcje współrzędnych0x75CCB0/0x75CCF0/0x75CD30/0x75CD90. Własny, początkowo błędnie wyrównany punkt eksploracji Ghidra0x75C8D0 poprawiono w bazie analizy na rzeczywisty początek0x75C670; wejście ustalono z instrukcji EXE. Pliku gry nie zmieniono. Nie wykonano w tym kroku nowego oryginalnego oracle kamery ani nie uznano samej dekompilacji za zgodność renderowania.

Ważne dla następnego kroku: czas opcjonalny UseCamera korzysta z0x9E18B0, a dwa dalsze parametry z0x9E1960; nie należy bez porównania podmieniać ich na wcześniejsze integerToken/floatToken53. Pozostają aktywacja kontrolera, interpretacja układów/FOV, interpolacja, powiązanie z obiektem, CameraPause i właściwe kroki sceny. Odczyt surowych danych nie odblokowuje polecenia.

Na obu ABI nadal przechodzą Macro0–5 i blokada Macro6 UseCamera,28 NPC/RETURN/limbo,420 obserwacji Remove,2448 RemoveExtras,64 magazynu,6144 bufora,16384 predykatów,3952 odczyty/2000 konstrukcji obrotów i wcześniejszy świat/fade/brama/kolizja. Przeszły34 testy Python. Prywatny profil próby usunięto i przywrócono instalację ARM64. Dowód: docs/evidence/week-096-scripted-camera-source.json. APK:c468accdb8491e84e6c28737e5f8f6f4723b5bd85142e4d512e4c0eb2f6fbe54.

Nie wdrożono przełączenia widoku ani nie odebrano projekcji/FOV/obrazu kamery, pełnego harmonogramu/sceny i checkpointu. Nie powtarzano cold-restart save, pełnego verify-device lub pomiarów po rozgrzaniu. Pakiety95/96 i cały cel pozostają nieukończone.

## Krok 90 (Codex 2026-12-05) — przeliczenia wektorów kamery

Odtworzono funkcje orientacji 0x75C280 i współrzędnych 0x75C420, z oryginalnym normalizatorem 0xA14440, obrotem osiowym 0xA13C60 i konstruktorem macierzy 0xA55F90 w ograniczonej referencji Windows. Most x87 do acos jest własną granicą CRT. Rozdzielono niezależne flagi UsingRelativeCoords/UsingRelativeOrientation oraz opcjonalną bazę pozycji i referencyjny Forward. Kierunki są rzutowane na XY przed normalizacją; nie zastąpiono tego pełnym obrotem między układami Up/Forward. Przy braku względnej orientacji kierunek jest kopiowany bez normalizacji. Współrzędne względne odejmują CoordBase, przechodzą przez transformację orientacji, a potem dodają opcjonalną bazę (domyślnie zero).

Dodano native/scripted-camera-math.hpp i JNI NativeCutscene.cameraVectors. API przyjmuje własny układ 15 floatów i zwraca kierunek oraz współrzędne; nie aktywuje kamery ani nie interpretuje FOV. Walidacja własnego adaptera odrzuca niefinitywne dane, nieobsługiwane flagi oraz używane zdegenerowane osie XY; nie jest to deklaracja zachowania oryginału dla błędnych danych.

Referencja obejmuje 1024 deterministyczne, własne przypadki: cztery kombinacje flag, cztery kombinacje opcjonalnej bazy/referencji, kierunki osiowe i ogólne wektory. Wykonanie PC53 i PC64 daje 4096 obserwacji. Wszystkie 12288 składowych modelu Windows są w tym korpusie bitowo zgodne. Nie jest to dowód dla całej przestrzeni binary32 ani zgodności CRT dla wszystkich argumentów.

Huawei ARM32 i ARM64: po 4096 obserwacji zgodnych; gałęzie kopiowania porównano bitowo, gałęzie obliczeniowe z tolerancją bezwzględną 0.00002 ze względu na niezależne implementacje funkcji matematycznych. Manifesty wejść i wyników z faktycznego testowego APK mają skróty zgodne z nową referencją. Przeszły też 42 kamery/1596 wartości źródłowych/11 odrzuceń parsera, wcześniejsze próby świata (Macro0–5, blokada Macro6, RemoveExtras/RETURN/limbo, placement/zapis, brama/kolizja/fade), regresja obrotów na obu ABI oraz 34 testy Python. Zbudowano oba APK, sprawdzono ZIP/DEX/ELF, usunięto prywatny profil próby i przywrócono instalację ARM64.

Dowód: docs/evidence/week-096-scripted-camera-math.json. APK: 37e28519febc2c4d7cbe92298de0f2123d7a009af47835133816a318e07401d0. Biblioteka ARM64: b653495316e2ecd0325fdd7e855cf4cbcdbd1744fcb9e8e58e22d502997af3df; ARM32: ccd30250e8db42bb20b853cc245dcbe034134476b25ce6f32df1082264b2f69c.

Następne: wyprowadzenie inicjalizacji IsCoordBaseRelativeToParent i getterów pozycji/kierunku do aktywnego kontrolera, interpretacja FOV/projekcji i czasu przejścia. Nie podłączono jeszcze UseCamera do renderowania: Macro6 pozostaje jawnie zablokowane. Pozostają HERO/CameraPause, pełne planowanie sceny i checkpoint. Nie powtarzano cold-restart save, pełnego verify-device ani pomiarów po rozgrzaniu. Pakiety 95/96 i cały cel pozostają otwarte.

## Krok 91 (Codex 2026-12-05) — inicjalizacja i cztery gettery kamery

Dodano native/scripted-camera-pose.hpp, JNI NativeCutscene.cameraPose i NativeScriptedCameraPoint.evaluateVectors. Wynik zawiera 15 wartości: zainicjalizowany CoordBase, początkowy/końcowy kierunek i początkową/końcową pozycję. CoordBase jest dodawany do pozycji rodzica z chwili inicjalizacji tylko przy IsCoordBaseRelativeToParent. Gettery pozycji oddzielnie dodają StartPos/EndPos do bieżącej fizycznej pozycji rodzica, z jawnym zaokrągleniem przed dalszymi przeliczeniami względnymi. Te dwa odczyty rodzica nie zostały połączone w jedną stałą. Gettery kierunków używają LookDirection/LookDirectionEnd, a nie fizycznego Forward obiektu.

Nowa ograniczona referencja wykonuje oryginalne 0x75C670 i wywołany wirtualnie inicjalizator CTCCameraPointScripted 0x75D320, następnie 0x75CCB0/0x75CCF0/0x75CD30/0x75CD90 oraz pomocnicze funkcje obrotów. Pola są dostarczane przez własną granicę kompletnego odczytu (tryb0), pozycję rodzica przez kontrolowany callback, a acos przez własny most CRT. Sprawdzono na obserwację osiem wywołań pól bool,14 float, trzy wektory, domyślny ThingUID oraz trzy odczyty pozycji rodzica. Oryginalny inicjalizator zapisuje TransitionTime pod +0x7C; wcześniejszej roboczej hipotezy +0x3C nie należy używać. ThingUID przyjmuje zaobserwowaną domyślną wartość zero; odczytu niezerowego podmiotu i jego rozwiązania nie zaimplementowano.

Korpus obejmuje1024 własne rekordy z wszystkimi kombinacjami ośmiu flag, czterema kombinacjami opcjonalnej bazy/referencji i różnymi pozycjami rodzica przed/po inicjalizacji, a także42 rzeczywiste rekordy kamer prologu. PC53/PC64 daje2132 obserwacje, wszystkie31980 składowych modelu Windows są w tym korpusie bitowo zgodne. Generowanie ponownie odczytuje WAD/WLD, a dowód wiąże jego manifest z plikiem z rzeczywistego testowego APK. To test inicjalizacji i getterów przy kontrolowanych granicach, nie zgodności wszystkich parserów ani całego kontrolera kamery.

Huawei ARM32 i ARM64: po2132 porównania, z bitową zgodnością inicjalizacji i gałęzi bez obrotu oraz tolerancją0.00005 dla gałęzi obrotowych. Bezpośrednio sprawdzono evaluateVectors rzeczywistego CAM_OIF_SHOT1: oba gettery pozycji zwracają pozycję rodzica, a kierunek pozostaje źródłowym LookDirection. Nadal przechodzą4096 obserwacji helperów kroku90,42 kamery/1596 wartości/11 odrzuceń, wcześniejszy świat/Macro0–5 z blokadą Macro6, RemoveExtras/RETURN/limbo, placement/zapis/brama/kolizja/fade oraz regresja obrotów na obu ABI i34 testy Python. Zbudowano oba APK, sprawdzono ZIP/DEX/ELF, usunięto profil próby i przywrócono ARM64.

Dowód: docs/evidence/week-096-scripted-camera-pose.json. APK:3c28222905fcc55b9aa3ef2aadda84c0a7f3d5c1ac7e530faad2861aee59175a. ARM64:c23bdb0ca3a6ab924651a1f7d084ef382610fb3ea6414d6a9ca8e04cc2146bb9; ARM32:59b71296703edf3c5c256dabd8e38967a5984802b1ef0d78fee85fd507b8c05a.

Rozpoczęto statyczny odczyt konstruktorów kontrolera0x852510/0x852D90, inicjalizacji0x851ED0 i aktualizacji0x853580. Ważne sprostowanie interpretacji:0x69C3D0 obsługuje przypisanie współdzielonego uchwytu/własności; samo jego wystąpienie nie dowodzi aktywacji widoku. Lokalne raporty: build/cutscene-camera-controller-output.txt i build/cutscene-camera-controller-state-output.txt. Zdekompilowane wyrażenia wymagają sprawdzenia instrukcji i wykonania ograniczonej referencji przed portowaniem.

Następne pozostają rzeczywista konfiguracja/aktualizacja kontrolera, przekazanie do widoku, FOV/projekcja i czas przejścia. Nie aktywowano UseCamera: Macro6 pozostaje zablokowane. Brakuje podmiotu/HERO, CameraPause, pełnego planisty/sceny i checkpointu. Nie powtarzano cold-restart save, pełnego verify-device ani pomiarów po rozgrzaniu. Pakiety95/96 i cały cel pozostają otwarte.

## Krok 92 (Codex 2026-12-05) — rdzeń aktualizacji kontrolera kamery

Dodano native/scripted-camera-controller.hpp i NativeCameraController z inicjalizacją, pojedynczą aktualizacją i predykatem zakończenia. Kierunki używane przez ten rdzeń są punktami celu w świecie, a nie samymi wektorami LookDirection: statyczny odczyt wywołania0x89E363 wskazuje dodanie pozycji do kierunku przed przekazaniem argumentów konstruktorowi. Podłączenie tej kompozycji w rzeczywistym UseCamera pozostaje do wykonania. API rdzenia przyjmuje start/end target i start/end eye oraz jawny signed32 zegar/czas, FOV w jednostkach kontrolera i SelfTerminate.

Odtworzono różne granice zaokrągleń przyrostu pozycji i celu. Oryginał zachowuje szerszą odwrotność czasu dla przyrostu pozycji, a dla celu zapisuje ją do binary32; różnica X celu także ma inną granicę zapisu niż Y/Z. Aktualizacja przed terminem dodaje jeden przyrost do aktualnej pozycji właściciela, bez mnożenia przez upływ czasu. Cel jest przesuwany o przyrost albo zastępowany pozycją dostępnego, nieusuniętego podmiotu. Po osiągnięciu terminu aktualizacja nie doprowadza pozycji do endpointu. Cel/FOV są nadal kopiowane do właściciela. Predykat kończy wyłącznie niestacjonarne ujęcie z SelfTerminate i dopiero przy now > deadline; przy now == deadline jeszcze nie kończy. Czas <=0 oznacza ujęcie stacjonarne bez samoczynnego zakończenia. Dodawanie deadline zachowuje zawijanie signed32 oryginału.

Wykonano oryginalne0x851ED0/0x853580/0x852090 przy kontrolowanym zegarze, zasobie encji i odczycie pozycji podmiotu.256 własnych przypadków po12 wywołań aktualizacji, każdy przy PC53/PC64, daje6144 obserwacje. Wszystkie116736 składowych float modelu Windows są w tym korpusie bitowo zgodne. Osobno sprawdzono wynik zakończenia, inicjalizację deadline/stationary/FOV oraz liczniki zegara, lookup encji (brak/żywa/usunięta) i odczytu pozycji. Próby obejmują zmianę pozycji właściciela z zewnątrz, ponowione/niemonotoniczne wartości zegara, granicę terminu i zawijanie int32. Nie wykonano oryginalnego zarządzania zasobem, wyszukiwania punktów/fizyki ani rzeczywistego planisty.

Huawei ARM32 i ARM64: po6144 porównania z referencjami PC53/64. Składowe obliczeniowe mają tolerancję bezwzględną0.00002, FOV i wyniki zakończenia są porównywane dokładnie; inicjalizacja signed32 deadline/stationary i odłączenie stateWords również sprawdzone. Nadal przechodzą2132 porównania inicjalizacji/getterów kamery,4096 helperów,42 źródła/1596 wartości/11 odrzuceń, wcześniejszy świat/Macro0–5 z blokadą Macro6, RemoveExtras/RETURN/limbo, placement/zapis/brama/kolizja/fade, obroty na obu ABI i34 testy Python. Zbudowano oba APK, sprawdzono ZIP/DEX/ELF, usunięto profil próby i przywrócono ARM64.

Dowód: docs/evidence/week-096-camera-controller-core.json. APK:0d6eaf64e779758245f23e63d893bdf44b75e479e31849e96d7ee7654f011675. ARM64:d1392cebe1652cb4163c782b1c7fd5c887af8f4637f5801f606347ddc2cee30a; ARM32:6f31b7876ddae1b01b92d4069411386d15776ccda2927df5db410b2bfc1cdfe5.

Ważne ustalenie statyczne dla następnego etapu:0x1238E00 zawiera float32(1/360), a nie przelicznik stopni na radiany. Konfiguracja0x89E287 mnoży przez tę stałą FOV źródłowy, więc FOV72 trafia do kontrolera jako około0.2 obrotu. Wcześniejszą hipotezę o radianach należy odrzucić. Opcjonalny argument float jest w tej funkcji sprawdzany jako potencjalne nadpisanie FOV; wcześniejsze robocze nazwanie go czasem nie stanowi dowodu. Osobno TransitionTime +0x7C mnożony jest przez global0x1375550, następnie konwertowany przez0xBFEA70. Wartość początkowa globalu w EXE wynosi15, lecz nie dowodzi stałej częstotliwości działającego planisty. Te konwersje, parsery argumentów i projekcja wymagają osobnego wykonania/ustalenia. Rdzeń obecnego kroku jedynie zachowuje przekazane FOV i jawny czas.

Statycznie odczytano również0x852040, kopiujące initialEye/target/FOV do właściciela (slot vtable+0x20), oraz0x854340 udostępniające FOV. Nie wykonano ani nie podłączono jeszcze tej ścieżki resetu/wiązania. Nadal brakuje aktywacji i cyklu własności kontrolera, pełnego śledzenia podmiotu/HERO, CameraPause, powiązania zegara/planisty, projekcji, całej sceny i checkpointu. Własne16 słów stanu Java nie jest kompletnym zapisem sceny. Macro6 UseCamera pozostaje jawnie zablokowane. Nie powtarzano cold-restart save, pełnego verify-device ani pomiarów po rozgrzaniu. Pakiety95/96 i cały cel pozostają otwarte.

## Krok 93 (Codex 2026-12-05) — dokładna konfiguracja FOV i czasu kamery

Dodano native/scripted-camera-config.hpp, NativeCameraController.configuration i NativeScriptedCameraPoint.controllerConfiguration. Źródłowy FOV jest mnożony przez oryginalny binary32(1/360); opcjonalny FOV nadpisuje go wyłącznie w otwartym przedziale0 < override <180. Zero,180, wartości spoza zakresu, nieskończoności i NaN opcjonalnego argumentu zachowują FOV źródłowy. Jest to konfiguracja w obrotach, bez wnioskowania o osi FOV/aspekcie projekcji. Rzeczywisty CAM_OIF_SHOT1 daje FOV0.2 obrotu i czas0 dla przekazanego w próbie frequency15/default override; nie przyjęto, że15 jest częstotliwością działającego planisty.

TransitionTime jest mnożony przez jawny signed32 frequency przy zadanej precyzji x87, konwertowany przez truncating int64, a do kontrolera trafia low32. Przepełnienie int32 nie jest nasycane; testowana niepoprawna konwersja int64 daje low32=0 jak oryginalny CRT. Model używa dokładnego iloczynu całkowitych mantys i jawnego zaokrąglenia PC53/PC64, więc ARM32 nie wymaga natywnego long double o precyzji x87. Źródłowe FOV/TransitionTime wymagają finite, a precision musi być53 albo64; są to własne ograniczenia adaptera, bez deklaracji oryginalnego zachowania uszkodzonych danych źródłowych. Kod nie zgaduje częstotliwości ani trybu realnego zegara.

Nowa referencja wykonuje oryginalny blok0x89E279..0x89E2C6 i oryginalną konwersję CRT0xBFEA70..0xBFEAE5. Własny jest tylko most wejściowy/wyjściowy rejestrów/stosu i dostarczona częstotliwość.4096 własnych przypadków obejmuje pełny zakres skończonych bitów wejść, liczby subnormalne, signed zero, granice opcjonalnego FOV, nie-finite override, ujemne/zerowe/duże częstotliwości i przepełnienia. PC53/PC64 daje8192 obserwacje z dokładną zgodnością int32 duration oraz bitów FOV.25 przypadków ma różny czas zależnie od precyzji; obie ścieżki są zachowane i niezależnie porównywane, a nie scalane tolerancją. Testy używają round-to-nearest-even; PC24 i inne ustawienia zaokrąglania nie są odebrane. To korpus, nie dowód dla całej przestrzeni wejść.

Huawei ARM32 i ARM64: po8192 dokładne porównania konfiguracji, w tym25 różnic PC53/64. Sprawdzono także metodę konfiguracji rzeczywistego punktu CAM_OIF_SHOT1. Nadal przechodzą6144 porównania rdzenia kontrolera,2132 inicjalizacji/getterów,4096 helperów,42 źródła/1596 wartości/11 odrzuceń, wcześniejszy świat/Macro0–5 z blokadą Macro6, RemoveExtras/RETURN/limbo, placement/zapis/brama/kolizja/fade, obroty na obu ABI i34 testy Python. Zbudowano oba APK, sprawdzono ZIP/DEX/ELF, usunięto profil próby i przywrócono ARM64.

Dowód: docs/evidence/week-096-camera-config.json. APK:d8bba53626fd642f7fcdb764ce18245ff7d8c02aba798a1527bbc584b793bcff. ARM64:9a520b6911b6c3f170cd31d7421acf474c4d673c934da2e305166dc5bdd3a2f3; ARM32:275b953e4f387d4ba23b02b9096bb8f7bebee18b06bea5e05cd951757557bc5c.

Odczytano statycznie dalszą instalację kamery:0x699E60,0x699B00,0x697E20,0x697C60,0x69DFE0 oraz pomocnicze0x851D30/0x72A4A0. Lokalne raporty: build/cutscene-camera-install-output.txt i build/cutscene-camera-install-state-output.txt. Ścieżka przechowuje uchwyty aktywnego/oczekującego kontrolera i zarządza przejściem; nie wolno utożsamiać jej z samym przypisaniem eye/target. Nie wykonano jeszcze tych funkcji ani resetu0x852040 w nowej referencji. Dalsze istotne wywołania do sprawdzenia:0x84CF80/0x84E110/0x84E420. Wyniki dekompilatora wymagają weryfikacji instrukcji i działania na kontrolowanych granicach.

Następne pozostają reset/binding i instalacja kontrolera, interpretacja projekcji/aspektu, pełne rozpoznanie argumentów UseCamera (odrębne parsery0x9E18B0/0x9E1960), podmiot/HERO, CameraPause oraz powiązanie z zegarem/planistą. Nie aktywowano widoku ani nie odblokowano Macro6. Cała scena/checkpoint, pakiety95/96 i cały cel pozostają otwarte. Nie powtarzano cold-restart save, pełnego verify-device ani pomiarów po rozgrzaniu.

## Krok 94 (Codex 2026-12-05) — reset pól właściciela kontrolera

Dodano NativeCameraController.resetOwner oraz natywny odczyt pól resetu: initialEye, bieżący target i FOV. Reset nie cofa target do wartości z konstruktora, nie zeruje przyrostów ani nie rozpoczyna od nowa deadline. Własne API zwraca odłączoną klatkę pól do zastosowania przez przyszłego właściciela; nie udaje istniejącego powiązania z rendererem. Frame.finished jest osobnym zapytaniem o wcześniej odtworzony predykat przy czasie podanym przez wywołującego, nie skutkiem oryginalnego resetu.

Rozszerzono ograniczoną referencję kontrolera o opcjonalny ślad resetu. Po każdym oryginalnym update przekierowuje ona jawnie pointer właściciela do drugiego bufora ze znacznikami i wykonuje oryginalne0x852040..0x852084. Sprawdza wszystkie bajty kontrolera (brak mutacji), wszystkie niezwiązane bajty właściciela (brak nadpisania) oraz siedem zapisanych pól: eye +0x54..0x5C, target +0x10..0x18 i FOV +0x84. Oryginalny pointer jest odtwarzany przed następnym update. Wyłączenie opcjonalnego śladu zachowuje dotychczasowy format oryginalnej referencji kontrolera. Powiązanie pointera jest kontrolowaną granicą, nie wykonaniem rzeczywistej instalacji wrappera.

Referencja obejmuje6144 resety sparowane z oryginalnymi aktualizacjami PC53/PC64;43008 składowych jest bitowo zgodnych. Relacje do śladu update potwierdzają początkowe eye, aktualny target i FOV, a nie tylko zgodność dwóch kopii modelu. Testowe APK zawiera wejścia, oba sparowane ślady i ich zgodne skróty. Na Huawei ARM32 i ARM64 przeszło po6144 porównania bitowe resetu; dodatkowo własny stan/deadline pozostaje identyczny, wynik finished się nie zmienia, a modyfikacja pobranej tablicy Frame nie zmienia następnego odczytu.

Nadal przechodzą8192 dokładne konfiguracje (w tym25 różnic PC53/PC64),6144 obserwacje update/zakończenia,2132 inicjalizacji/getterów,4096 helperów,42 źródła/1596 wartości/11 odrzuceń, wcześniejszy świat/Macro0–5 z blokadą Macro6, RemoveExtras/RETURN/limbo, placement/zapis/brama/kolizja/fade, obroty na obu ABI i34 testy Python. Zbudowano oba APK, sprawdzono ZIP/DEX/ELF, usunięto profil próby i przywrócono ARM64.

Dowód: docs/evidence/week-096-camera-owner-reset.json. APK:a64320190747aa17c526d700c6c7d3cb23ab0ebfb45457b4a80f97ab95a43ede. ARM64:1f9008b565d2857a32059754c0330308c534a5cf812ec92825c14350eb536b91; ARM32:df03e8eabbe7e766791e2ca3a41be4855ff562e0424b4bbf5a538df31448f34d.

Statycznie odczytano dalszy przebieg widoku.0x84E110 uruchamia wirtualny hook +0x54, którym dla wrappera0x125C58C jest0x87BA90. Ten zachowuje bieżący14-słowowy widok, ustawia powiązania kontrolera +0x38/+0x3C, wywołuje jego reset +0x20, wyprowadza kierunek target-eye z warunkiem epsilon i ustawia view/roll/FOV, a także kopiuje historię widoku. Potem wspólna ścieżka0x84DC10 uruchamia update oraz kolejne przeliczenia/parametry. Odtworzenie samego resetu nie jest więc pełną instalacją ani pierwszą klatką widoku.

Lokalne raporty: build/cutscene-camera-owner-output.txt (0x84CF80/0x84E110/0x84E420), build/cutscene-camera-wrapper-output.txt (0x87BA90/0x87BBF0 i delegacje), build/cutscene-camera-view-math-output.txt (0xA0C2B0/0xA0BED0/0x84CD10 i pomocnicze), build/cutscene-camera-view-apply-output.txt (0x84DC10/0x87BA30/0x87BA60/0x69E040). Sprawdzono instrukcje wrappera i pointAt; nie wykonano całego tego przebiegu ani nie przyjęto dekompilowanych aliasów stosu za poprawne wzory. Kierunek/up widoku i roll wymagają osobnego modelu z oryginalnymi granicami zapisu float; dla epsilon i zdegenerowanych osi trzeba zachować jawne zachowanie oryginału. Następne pozostają te przeliczenia, pełna instalacja/lifetime wrappera, projekcja/aspekt i planista.

Nie podłączono aktywnego widoku ani nie odblokowano Macro6 UseCamera. Pozostają argumenty/podmiot/HERO/CameraPause, pełna scena i checkpoint. Pakiety95/96 i cały cel pozostają otwarte. Nie powtarzano cold-restart save, pełnego verify-device ani pomiarów po rozgrzaniu.

## Krok 95 (Codex 2026-12-05) — osie widoku pointAt i surowy setter FOV

Dodano native/camera-view.hpp oraz NativeCameraView: odłączone operacje na14 słowach wartości widoku (eyeXYZ, UpXYZ, ForwardXYZ i pięć słów metadanych). pointAt wyprowadza Forward z target-eye, z oryginalnym trybem XY wybieranym przez bajt pod +0x25, normalizuje go, wyprowadza Up z projekcji osi Z z jawnymi zapisami binary32 i ponownie normalizuje osie. Pozostałe słowa są zachowane bitowo. Surowy setter FOV kopiuje dostarczone bity FOV/auxiliary i ustawia mode1 lub3 według porównania auxiliary >0. Nie dodano własnych domyślnych widoków, walidacji użytkowego FOV ani interpretacji projekcji/aspektu.

Dla tego surowego jądra nie zastosowano wcześniejszego cutsceneUnit odrzucającego zdegenerowaną oś. Oryginał normalizuje także przypadki zerowe/pionowe i może wyprowadzać NaN; nowy model zachowuje takie wyniki, bez wymyślania kierunku zastępczego. Nie gwarantuje przez to użytecznej bazy dla niepoprawnego celu. Oryginalna normalizacja poprzedniego Up, której wynik jest następnie nadpisywany, ma możliwe skutki w rejestrach wyjątków x87; tych skutków nie odwzorowano, ponieważ obecny zakres obejmuje wynikową wartość widoku, nie stan FPU.

Nowa ograniczona referencja wykonuje oryginalne0xA0C2B0,0xA14440 i0xA0BED0 bez mostu CRT dla matematyki.2048 własnych przypadków × PC53/PC64 daje4096 obserwacji i57344 porównania słów. Korpus obejmuje zwykły/XY-only widok, cel zbieżny z eye, pionowe i subnormalne kierunki oraz surowe słowa z infinity/NaN. Wszystkie skończone wyniki, znaki zer, nieskończoności i zachowane/kopiowane metadane wymagają zgodnych bitów. Wyjątkiem jest1344 porównań wyliczonych NaN: wymagana jest klasa NaN, bez deklaracji przenośności znaku/payloadu. Zachowane NaN w metadanych nadal wymagają zgodnych bitów. Nie użyto tolerancji dla wyników skończonych. W modelu Windows57090 wszystkich słów jest bitowo identycznych; pozostałe różnice dotyczą wyłącznie dopuszczonych payloadów wyliczonych NaN. To korpus, nie dowód dla całej przestrzeni bitów.

Huawei ARM32 i ARM64: po4096 zgodnych porównań z tym samym ścisłym kryterium; sprawdzono też niezmienność wejściowych tablic i odłączenie wyników. Nadal przechodzą6144 resety,8192 konfiguracje (25 różnic PC53/PC64),6144 obserwacje update/zakończenia,2132 inicjalizacji/getterów,4096 helperów,42 źródła/1596 wartości/11 odrzuceń, wcześniejszy świat/Macro0–5 z blokadą Macro6, RemoveExtras/RETURN/limbo, placement/zapis/brama/kolizja/fade, obroty na obu ABI i34 testy Python. Zbudowano oba APK, sprawdzono ZIP/DEX/ELF, usunięto profil próby i przywrócono ARM64.

Dowód: docs/evidence/week-096-camera-view-axes.json. APK:29e26bf701c7f2a2db76e5dd7e53bf23c29887ec339e4a869be42a56faa2a0e5. ARM64:a5d4f81b5608825cad6757389e1a96c480a3f291bd2f0c20856884f2eaeedc25; ARM32:09d6ad400e47f9ce02195155fadfd5603016db1a6a37dc2fda976ba59c851221.

Następne przeliczenie to roll0x84CD10: odczytane instrukcje normalizują wyprowadzony Up, obracają go wokół Forward przez0xA13C60/0xA55F90, następnie0xA0BE30 kopiuje i ponownie normalizuje Up/Forward. Trzeba zachować zapisy float w ogólnym konstruktorze macierzy, a nie użyć tylko wcześniejszego obrotu wokół Z. To odrębne od już sprawdzonych Eulerów postaci. Późniejsze pozostają bramka epsilon, pełna instalacja/lifetime wrappera i historia widoku, wspólne apply/update, projekcja/aspekt i planista.

Nie podłączono aktywnego widoku ani nie odblokowano Macro6 UseCamera. Pozostają argumenty/podmiot/HERO/CameraPause, pełna scena i checkpoint. Pakiety95/96 i cały cel pozostają otwarte. Nie powtarzano cold-restart save, pełnego verify-device ani pomiarów po rozgrzaniu.

## Krok 96 (Codex 2026-12-05) — sekwencja pointAt → roll widoku

Dodano NativeCameraView.pointAtRoll: najpierw wcześniej odtworzone pointAt, potem obrót Up wokół wynikowego Forward i końcową normalizację Up/Forward. Zgadza się to z kolejnością0x87BB6B/0x87BB77 w wrapperze, gdy jego bramka odległości pozwala ustawić kierunek. Bramka epsilon i pełny wrapper nie są jeszcze wdrożone. API nie eksportuje bezpośredniego roll na dowolnej surowej osi. Nie jest to obrót tylko wokół Z ani ponowne użycie Eulerów postaci.

Ogólny konstruktor macierzy0xA55F90 odtworzono przez generator77 etapowanych równań, zachowujący oryginalne zapisy binary32 i kolejność operacji. Generator weryfikuje tożsamość EXE i ma tryb --check; sprawdzono odtwarzalność include.0x84CD10 wyprowadza Up z Forward, wybierając gałąź według bezwzględnych X/Y, normalizuje go, obraca przez0xA13C60/0xA55F90, a0xA0BE30 kopiuje i ponownie normalizuje obie osie. Model zachowuje NaN dla zdegenerowanego kierunku; nie dodano kierunku zastępczego. Dla próbkowanego skończonego argumentu poza zakresem redukcji x87 zachowano oryginalne pozostawienie argumentu przez FSIN/FCOS. Niespróbkowane duże skończone kąty w zakresie redukcji pozostają poza odebranym zakresem zgodności trygonometrii.

Referencja wykonuje oryginalne pointAt, roll, obrót osiowy, konstruktor macierzy, kopiowanie bazy i normalizatory, bez mostu CRT trygonometrii.2048 własnych przypadków PC53/PC64 daje4096 obserwacji i57344 porównania słów. Kąty obejmują zero/ujemne zero, ćwierć/pół obrotu,±1,1024, losowe[-1,1], infinity/NaN i kąt poza zakresem x87. Wejścia obejmują też XY-only, pionowe i zbieżne cele, subnormalne/non-finite słowa. Maksymalny zmierzony błąd skończony modelu Windows:2.465190328815662e-32. Granica odbioru obliczonych osi wynosi1e-12; wyliczone NaN porównywane są klasą, nie payloadem/znakiem. Zachowane/kopiowane pola pozostają sprawdzane bitowo.

Zachowano również negatywny eksperyment szerszego, bezpośredniego roll na dowolnym nienormalizowanym Forward. Daje15 niezgodnych składowych w8 obserwacjach dla ogromnych osi, wskutek nierozwiązanego znoszenia przy rozszerzonej precyzji i wynikach trygonometrii. To nie jest zgodność odebrana ani powód do twierdzenia, że samodzielny surowy roll jest gotowy. Wrapper w badanej ścieżce wywołuje roll po pointAt, które wcześniej wyprowadza Forward; publiczne JNI realizuje tę sekwencję. Ten zakres został wybrany na podstawie instrukcji rzeczywistego wywołującego, a nie przez usunięcie niezgodnych prób: szersza diagnostyka jest nadal uruchamiana i zapisywana ze statusem unsupported_direct_raw_domain. Wewnętrznego etapu roll nie należy stosować poza jego kontraktem po pointAt.

Huawei ARM32 i ARM64: po4096 zgodnych porównań sekwencji z granicą1e-12; tablice wejściowe pozostają niezmienione, wyniki są odłączone. Nadal przechodzą4096 wcześniejszych osi/FOV,6144 resety,8192 konfiguracje (25 różnic PC53/PC64),6144 obserwacje update/zakończenia,2132 inicjalizacji/getterów,4096 helperów,42 źródła/1596 wartości/11 odrzuceń, wcześniejszy świat/Macro0–5 z blokadą Macro6, RemoveExtras/RETURN/limbo, placement/zapis/brama/kolizja/fade, obroty na obu ABI i34 testy Python. Zbudowano oba APK, sprawdzono ZIP/DEX/ELF, usunięto profil próby i przywrócono ARM64.

Dowód: docs/evidence/week-096-camera-view-roll.json (zawiera także jawnie niezgodną szerszą diagnostykę). APK:8b0c460c36360a5c6b4c810974effbbb7bc796d26bda7de57203160f1bd2865a. ARM64:43852455f929673b057b09e05091b5a26a8f0bab7e6261c27425df1436080a9a; ARM32:a4fa1be91374f09fa0e7db3c29b014e2b6127791e12e6c36c90d367604db5ae2.

Następne pozostają bramka epsilon i etapowanie target-eye/znormalizowany target+eye w wrapperze, jego pełna instalacja/lifetime i historia widoku, wspólne apply/update, projekcja/aspekt i planista. Nie podłączono aktywnego widoku ani nie odblokowano Macro6 UseCamera. Pozostają argumenty/podmiot/HERO/CameraPause, pełna scena i checkpoint. Pakiety95/96 i cały cel pozostają otwarte. Nie powtarzano cold-restart save, pełnego verify-device ani pomiarów po rozgrzaniu.

## Krok 97 (Claude 2026-12-05): przegląd zmian Codexa, chodzący NPC, naprawa kodowania
- Przegląd: kroki 44–96 (Codex) — WorldState v1–v8 (beczki, drzwi, sekcje NPC/świata, godzina, transformacje), sekcje PreAttack, marker outro, silnik poleceń cutscenek i kamera (oracle). Na Huawei po przebudowie: quest_test → … → GIFT_DELIVERED (Codex świadomie nie ustawia już complete po wręczeniu), verify-device PASS, 43–59 FPS. Drzwi: 8 (doszła brama REGION_TRANSITION_GATE_DOOR_01).
- REGRESJA NAPRAWIONA: WalkActivity.java miał 11 linii z polskimi znakami zapisanymi podwójnie (UTF-8 odczytany jako cp1250 i zapisany ponownie → HUD „obiektĂłw”, „â€””). Naprawione przez odwrócenie cp1250→UTF-8 linia po linii; kopia sprzed naprawy: build/WalkActivity.before-encoding-fix.java. Pozostałe pliki .java/.hpp/.cpp czyste. UWAGA dla wszystkich agentów: zapisywać źródła jako UTF-8 (PowerShell 5.1 Set-Content bez -Encoding utf8 psuje znaki).
- native: `CreatureSpawn.reactLoop` + JNI `actorLoop(gfd,i,clip)` (zapętlony klip zamiast idle, "" wyłącza; zwraca prędkość root motion m/s) i `moveActor(i,x,y,z,fx,fy)` (przez setCreaturePlacement jak faceActor — zgodne z placementRhs/runtimeRevision Codexa, więc pozycja trafia do zapisu świata).
- Java `NpcWalker.java` (nowy): ruch po prostej z prędkością klipu, z = groundHeight, kierunek ruchu; klipy wg typu ciała (HEURYSTYKA nazw): ANIM_BIPED_GENERIC_MAN_WALK / ANIM_VILLAGER_MALE_RUN_01, ANIM_VILLAGER_FEMALE_WALK_STANDARD_01 / _WALK_FAST_01, ANIM_VILLAGER_BOY_WALK_NORMAL_01 / _RUN. Brak nawigacji i kolizji z obiektami (CTCPhysicsNavigator nie zdekodowany).
- BirthdayQuest (Host: walkTo/position/marker): po powiedzeniu żonie — AFFAIR_WIFE_RUNNING_TO_HUBBY, żona idzie szybko do męża, kłótnia (WHATS_THIS_10/20 ↔ IN_TROUBLE_10/40), kochanka ucieka do prawdziwego markera AffairWomanRunOffPoint. Pilnowanie beczek: robotnik po dojściu bohatera odchodzi 14 m, przed THANKS/LETDOWN wraca do bohatera. Cele/czasy wybrane, nie ze skryptu silnika.
- Huawei: quest_test: npc walk żona (FEMALE_WALK_FAST, 1.91 m/s) → arrived → AFFAIR_CONFRONTATION, kochanka → marker, robotnik (GENERIC_MAN_WALK, 2.3 m/s) odchodzi/wraca → GOOD_DEED_BARREL_WATCHED → … → GIFT_DELIVERED. verify-device PASS (po naprawie kodowania).
- Otwarte: omijanie przeszkód, powrót NPC na miejsca, harmonogram dnia, straż podchodząca po złym uczynku.

## Krok 98 (Claude 2026-12-05): NPC wracają na miejsca, naprawa „wiecznego chodu”
- BŁĄD z kroku 97 naprawiony: przy współrzędnych ~3500 m float zostawiał NPC 1.3000721 m od celu przy stopAt=1.3, więc `npc arrived` nigdy nie padało (żona dreptała w miejscu, AFFAIR_CONFRONTATION nie odpalało). NpcWalker: przybycie przy d <= stopAt+0.05.
- NpcWalker: pierwsza `walkTo` zapamiętuje pozycję startową (dom). `goHome(actor,delay)` — po delay s NPC idzie spacerem do domu (log `npc home in`, `npc home`). Co 3 s log `npc walking ... left=` (diagnostyka).
- Host.goHome; BirthdayQuest: po kłótni (nowe zdarzenie AFFAIR_ARGUMENT_DONE) żona wraca po 6 s, kochanka po 25 s; robotnik po THANKS/LETDOWN po 4 s. Opóźnienia wybrane, nie z danych gry.
- Huawei quest_test: żona arrived → AFFAIR_CONFRONTATION → kochanka do AffairWomanRunOffPoint → AFFAIR_ARGUMENT_DONE → żona/kochanka/robotnik `npc home` → GIFT_DELIVERED. verify-device PASS.
- Otwarte: omijanie przeszkód, harmonogram dnia, straż.

## Krok 99 (Codex 2026-12-05) — przegląd kroków97/98 i inicjalizacja wrappera kamery

Po informacji użytkownika o zmianach ponownie sprawdzono bieżące źródła i HANDOFF_CLAUDE. Zachowano dodane przez Claude actorLoop/reactLoop/moveActor, NpcWalker, powroty do domu i callbacki BirthdayQuest oraz poprawkę UTF-8. Te ruchy, dobór klipów, cele i opóźnienia pozostają opisanymi w krokach97/98 heurystykami prototypu; nie odebrano oryginalnego Navigatora/kolizji/harmonogramu ani pełnego stanu ruchu w checkpointach. W aktualnych źródłach Java nie znaleziono sprawdzanych podwójnie zakodowanych fragmentów; w kopii sprzed naprawy występowały, w bieżącym WalkActivity nie występują.

Naprawiono rzeczywisty błąd NpcWalker: lista zakończonych marszów mogła zawierać stary Walk drugiego NPC, podczas gdy callback pierwszego NPC zdążył już podmienić go na nowy marsz. Bez sprawdzenia tożsamości stary wpis usuwał nową trasę i uruchamiał nieaktualny callback. Dodano warunek walks.get(actor)==w przed obsłużeniem zakończenia. Próba wykonuje rzeczywisty NpcWalker.java na własnych granicach sceny/klipu/pliku/logu: stara wersja bez warunku reprodukuje błąd, obecna przechodzi zastąpienie callbacka, pojedyncze dojście nowej trasy, timer/powrót do domu i tolerancję dojścia przy współrzędnych3500. Nie jest to dowód oryginalnej nawigacji ani nowy pełny quest_test na Androidzie.

Kontynuacja kamery: dodano camera-view-install.hpp, NativeCameraView.stageShot, odłączony NativeCameraShot oraz NativeCameraController.stageShot łączący reset ze stagingiem widoku. Wykonano cały oryginalny hook0x87BA90 razem z oryginalnymi getView/reset/normalizacją/pointAt/roll/FOV/historią i routingiem pomiaru. Jawnie sprawdzono połączenie kontrolera z właścicielem/managerem oraz brak innych mutacji kontrolera. Granice authored to lookup zasobu encji i zwrócony pomiar; liczniki pointAt/roll/FOV są przezroczystymi observerami. Nie wykonano konstruktora/kolejki managera, realnego lifetime ani następującego później wspólnego apply/update.

Zachowanie hooka: savedView otrzymuje stary widok przed resetem. Eye jest ustawiane zawsze. Szerokie target-eye służy do porównania (z²+x²)+y² z epsilon²; dopiero kopia binary32 jest normalizowana i dodawana do eye z kolejnym zapisem przed pointAt/roll. Przy zbyt małym lub nieporównywalnym dystansie stare osie pozostają, ale eye/FOV/historia nadal się zmieniają. Historia managera otrzymuje już nowy currentView, a nie stary savedView. Flagę inicjalizacji i pomiar ustawiono w oryginalnej kolejności wartości. Publiczne API zwraca te wartości i jawne liczniki na stabilnym snapshotcie encji; nie udaje zainstalowanego renderera ani prawdziwych referencji zasobów.

2048 własnych przypadków PC53/PC64 daje4096 obserwacji i192512 porównań słów.2858 obserwacji ustawia kierunek,1238 zachowuje osie. Są próby poniżej/na/powyżej epsilon, duże współrzędne z małą różnicą, cele zbieżne/pionowe/NaN/infinity, XY-only i gałęzie pomiaru brak/usunięty/nie-creature/creature. Skończony błąd modelu Windows wynosi0 dla tego korpusu; odbiór osi ma granicę1e-12 i klasyfikuje computed NaN, a reszta pól/historia/flagi/liczniki jest sprawdzana bitowo. Na Androidzie sprawdzono też połączenie resetu rzeczywistego NativeCameraController ze stageShot dla skończonych wejść, przy niezmienionym stanie kontrolera i odłączonych tablicach wyniku.

W czasie pracy inna kompilacja zastąpiła build/android/SlopPort.apk: prowizoryczny raport kamery wskazywał04ece3..., a aktualny plik miał714df9.... Nie użyto tego raportu do odebrania bieżącego stanu. Przebudowano wspólne źródła po zmianach NPC, odłożono osobną parę APK/app-classes i dodano opcjonalny ApkDirectory do weryfikatorów świata/obrotów/verify-device. Zachowano dotychczasową kolejność parametrów pozycyjnych pełnego weryfikatora.392 skróty źródeł były stabilne w trakcie kompilacji i prób; po nich zmieniły się jedynie metadane numeru kroku w narzędziu dowodu i kolejność opcjonalnego parametru weryfikatora. Skompilowane źródła Android/native/testów pozostały identyczne. Skróty faktycznie zainstalowanych APK sprawdzono na Huawei i są zgodne z odłożoną parą.

Huawei ARM32/ARM64, nowy wspólny build: po4096 obserwacji hooka oraz wcześniejsze kamery (roll/axes/reset/config/controller/getters/helpers/42 źródła), świat/Macro0–5 z blokadą Macro6, RemoveExtras/RETURN/limbo, placement/zapis/brama/kolizja/fade i obroty przeszły. Przeszedł również pełny verify-device na obu ABI i34 testy Python. Profile prób posprzątano, przywrócono ARM64. Pełny pakiet obejmuje bazowe metryki/lifecycle i render populacji: load894/633 ms oraz offscreen frame p50 35.27/29.91 ms dla ARM32/64; to pomiar tego testu populacji, nie nowej cutscenki lub rozgrzanego ruchu NPC. Nie powtarzano pełnego quest_test ani cold-restart save w tym przeglądzie.

Dowody: docs/evidence/week-096-camera-wrapper-initialization.json oraz docs/evidence/week-096-shared-state-review.json. APK:e489b45f467b4ca7539bc5658f50f1a722bddb377c03de9176c30e0824154956. ARM64:410b5fe7f113c7ced0588549fd024ccb9e4bb6121f2df506afd8ad9daaef16e3; ARM32:6aa5b1a114c913a053219d9870c40d84bc5afd19880ccadfcc5193172b0d6e2b. Pełny aktualny raport: build/device-checks/shared-state.json; odłożone artefakty: build/shared-state-apks.

Następne: prawdziwe kolejki/wiązanie/lifetime managera, common apply/update0x84E110/0x84DC10, projekcja/aspekt i powiązanie zegara. Dalsze ustalenie statyczne: pomiar0x661AA0 korzysta z punktu EYE_SET_L i odległości od pozycji encji, a w razie braku punktu zwraca1. Nie należy zastępować nierozpoznanego Hero stałą1 ani uznawać prototypowego ModelScale za ten pomiar. Podmiot/HERO, CameraPause, pełna scena/checkpoint i Macro6 UseCamera pozostają otwarte. Pakiety95/96 i cały cel nie są ukończone.

## Krok 100 (Codex 2026-12-05) — dane bohatera dla wspólnej aktualizacji kamery

Ponownie sprawdzono0x84DC10 i odczytano pomocnicze0x84D910/0x84DB30/0x84D7E0/0x84D2F0/0x84CDF0 (lokalny raport build/cutscene-camera-common-helpers-output.txt). Pełny common update nie jest prostym wywołaniem wcześniej sprawdzonego update kontrolera: oprócz tego wygładza trzy parametry (3×poprzedni+nowy)×0.25, uwzględnia wagę/parametry zasobu, korekty postaci/przeszkód, wysokość względem Hero i dalsze przeliczenie kierunku przed zapisem widoku. Dekompilator nadal ma błędne aliasy stosu; odczyt instrukcji jest podstawą dalszego portowania, nie same jego wyrażenia.

Dodano native/camera-hero.hpp i NativeCameraHero.geometry dla dwóch rzeczywistych zależności tej ścieżki: korekty wysokości kamery0x84D7E0 oraz pomiaru EYE_SET_L–root0x661AA0. Pierwsza zachowuje X/Y oka i wyprowadza Z z odległości poziomej od Hero, punktu kotwiczącego, tanh i wykładniczego wygaszania. Kwadrat odległości i różnica wysokości punktu mają jawne zapisy binary32; dodatek wysokości jest oryginalnym float0.28. Import0xBFECE2 wskazuje _CItanh, a nie dowolnie dobraną funkcję wygaszania. Druga operacja wylicza pełną odległość3D punktu EYE_SET_L od pozycji encji; brak potwierdzonego punktu daje oryginalne1. Nie zastępuje to nierozpoznanego lub nieobecnego Hero.

API przyjmuje jawny12-float snapshot: root, światowy EYE_SET_L, światowy punkt kotwiczący zwracany przez0x4C1060 i wejściowe eye kamery. Zwraca skorygowane eyeXYZ i pomiar. Rozwiązanie żywej encji oraz aktualnych animowanych punktów pozostaje po stronie przyszłego adaptera, bez zgadywania ModelScale. Własny adapter odrzuca non-finite wejścia i wymaga właściwego kształtu tablicy; nie jest to deklaracja zachowania oryginału dla uszkodzonych danych.

Wykonano oryginalne ciała0x84D7E0..0x84D8A1 i0x661AA0..0x661B31. Po początkowym błędnym ucięciu własnego bloku referencji poprawiono jego granicę do końca całej instrukcji ret4; pliku EXE nie modyfikowano. Odczyty encji/root/punktów oraz cykl życia lokalnego stringa są kontrolowanymi granicami. Zweryfikowano literal EYE_SET_L, flagi/fraction1 zapytań i liczniki: dwa lookup encji, jeden odczyt kotwicy i punktu, utworzenie/zniszczenie stringa, root raz lub dwa zależnie od istnienia EYE_SET_L. _CItanh ma własny most x87 do hostowego std::tanh; oryginalna inline sekwencja exp wykonuje się w referencji. Nie odebrano zgodności implementacji CRT ani oryginalnego zarządzania stringami/zasobami.

2048 własnych skończonych próbek PC53/PC64 daje4096 obserwacji i16384 składowe; model Windows jest w tym korpusie bitowo zgodny. Próbki obejmują bliski/daleki dystans, duże współrzędne świata, różne wysokości i dostępny/brakujący EYE_SET_L. Na Huawei ARM32 i ARM64 przeszło po4096 porównań: X/Y bitowo, Z/pomiar z granicą jednej reprezentowalnej jednostki binary32 (1 ULP). Tablica wejściowa pozostaje niezmieniona. To nie jest dowód dla wszystkich wejść ani test rzeczywistych punktów animowanego Hero.

Nadal przechodzą wcześniejsze hook/staging/roll/axes/reset/config/controller/getters/helpers/42 źródła, świat/Macro0–5 z blokadą Macro6, RemoveExtras/RETURN/limbo, placement/zapis/brama/kolizja/fade, obroty na obu ABI i34 testy Python. App/test APK odłożono osobno; źródła kompilacji, ich zbiór i archiwum klas są stabilne. Sprawdzono skróty zainstalowanych pakietów względem odłożonej pary. Profile prób posprzątano, przywrócono ARM64. W tym kroku nie powtarzano pełnego verify-device, całego quest_test, cold-restart ani pomiarów po rozgrzaniu; ostatni pełny przegląd dotyczy poprzedniego APK e489b45f z kroku99.

Dowód: docs/evidence/week-096-camera-hero-geometry.json. APK:07f5b083c56e13f688b32561eca883da024bdebe8c39427ced97c9debe4a01d0. ARM64:9ea77b0d7ac1f88be057df6238232169a4efd5cfa805da581e410cb32b24c1eb; ARM32:73297ed7a5f44124cb8cc6900fe3969b2f939563c6d6c1f50282f85c21f1a427. Odłożone artefakty: build/camera-hero-apks.

Następne pozostają pełny model wspólnego0x84DC10 wraz z dispatch/vtable, korektami i zapisem widoku, pobieranie rzeczywistych punktów Hero/4C1060/EYE_SET_L, manager/kolejka/lifetime, projekcja/aspekt i powiązanie zegara. Nie podłączono aktywnego widoku ani nie odblokowano Macro6 UseCamera. Podmiot/HERO/CameraPause, pełna scena/checkpoint, pakiety95/96 i cały cel pozostają otwarte. Zachowano wcześniejsze zmiany NPC i poprawkę callbacków kroku99.

## Krok 101 (Codex 2026-12-05) — wspólna aktualizacja kamery na kontrolowanych granicach

Dodano native/camera-common.hpp: model całego ciała0x84DC10..0x84DFD6 oraz ogranicznika pochylenia0x84CDF0..0x84CF33. Model zachowuje kolejność update/postUpdate/getterów, wygładzanie trzech parametrów, wagę poprzedniego celu, korekty lokalnego oka/celu, warunek przeszkody, ograniczenie kierunku, pointAt/roll/FOV i wyzerowanie czterech pól przejściowych. Uwzględnia zapisy binary32 oraz niezapisany jeszcze do float trzeci parametr używany przy wysokości celu. Zmiany lokalnego oka nie nadpisują pola oka kontrolera.

Ważna zależność: wysokość jest obliczana zawsze, ale jej kandydat trafia do widoku wyłącznie w gałęzi włączonej obsługi przeszkody. Kierunek powstaje przed późniejszą korektą oka. Nie wolno więc bezwarunkowo dopinać samego helpera wysokości z kroku100. Ogranicznik pochylenia pracuje na kierunku jednostkowym; pionowe/zerowe przypadki mogą dawać NaN, bez wymyślonej zastępczej osi.

Referencja wykonuje oryginalne całe ciała wspólnej aktualizacji i ogranicznika oraz matematykę widoku. Wirtualne wywołania, korekta postaci/oka, wysokość, trace i root mają własne kontrolowane implementacje z niezerowymi efektami. Sprawdzane są argumenty pomiędzy etapami, wynik i kolejność zdarzeń. To nie jest implementacja tych zależności w rzeczywistym świecie. 1024 własne wejścia obejmują wszystkie16 kombinacji warunków skrzyżowane z oboma trybami XY/3D, przypadki współbieżnych/pionowych punktów i wagę−1. PC53/PC64 daje2048 obserwacji i106496 porównań; model Windows jest w tym korpusie bitowo zgodny. Odbiór dopuszcza1e−12 dla wybranych obliczanych pól i klasę NaN zamiast payloadu; pozostałe pola/zdarzenia są bitowe. Brak dowodu dla całej dziedziny/FPU/CRT.

Huawei: po2048 obserwacji wspólnego modelu na ARM32 i ARM64 PASS, wcześniejsze testy świata/kamer oraz osobne obroty obu ABI PASS,34 testy Python PASS. Nowe jądro jest kompilowane do osobnej biblioteki testowej libslopport_checks.so; nie jest jeszcze podłączone do produkcyjnego APK. Własne callbacki testowe nie trafiają do biblioteki produkcyjnej. APK aplikacji pozostaje07f5b083c56e13f688b32561eca883da024bdebe8c39427ced97c9debe4a01d0 z kroku100; nowy test APK:2302cc6d50513b8213a1ad3ebc377c3f14daea13896d7d1e67471a1d8082785b. Para odłożona w build/camera-common-apks, dowód docs/evidence/week-096-camera-common-update.json. Zweryfikowano biblioteki ELF32/64, dane referencji w paczce, stabilność źródeł i skróty zainstalowanych pakietów. Profil prób posprzątano, ARM64 przywrócono.

Pierwsza budowa przerwała się na brakującym katalogu assets i pozostawiła stary test APK. Próba na urządzeniu odrzuciła brak nowych obserwacji; nie uznano jej za odbiór. Dodano tworzenie katalogu, zbudowano świeży pakiet, sprawdzono jego zawartość i po usunięciu wyłącznie izolowanego profilu prób wykonano ponowne, poprawne testy obu ABI. Nie powtarzano pełnego verify-device, całego quest_test, cold-restart ani wydajności po rozgrzaniu; ostatni pełny przegląd dotyczy APK e489b45f kroku99.

Następne: rzeczywiste zależności korekty postaci0x84D910 i przeszkód0x84DB30/0x84D2F0, animowane punkty Hero, dispatch/gettery zasobu, manager/kolejka/lifetime, projekcja/aspekt i zegar. Macro6 UseCamera pozostaje zablokowane; podmiot/HERO/CameraPause, pełna scena/checkpoint, pakiety95/96 i cały cel pozostają otwarte. Nie zmieniono odbioru wcześniejszych prototypów NPC.

## Krok 102 (Codex 2026-12-05) — korekta kamery względem postaci

Poprzedni krok jest postępem: dodał i zweryfikował jądro wspólnej aktualizacji, bez deklaracji aktywacji widoku. Ponownie odczytano bieżące źródła i funkcję0x84D910; następnie dodano native/camera-character.hpp, odtwarzający korektę lokalnego oka i celu. Zachowano trzy warunki wykonania: virtual+20, typ encji+10 równy2 i predykat0x487520 po0x4C7A10. Niespełniony warunek pozostawia oba wektory bitowo bez zmian. Rozwiązanie żywej encji oraz znaczenia właściwości pozostaje granicą adaptera.

Wejście modelu ma jawne root/eye/target oraz wartości z zasobu+60, funkcji0x664BA0, zasobu+5C i virtual+3C. Nie utożsamiono ich z jedną wymyśloną skalą modelu. Różnice względem root i kierunek target−eye mają oryginalne zapisy binary32. Zasięg poziomy jest pomniejszany o wynik0x664BA0 i ograniczany do0; kwadrat tej wartości z czynnikiem−0.01 steruje oryginalnym wykładniczym wygaszaniem. Oko otrzymuje osobne przeskalowanie poziome i pionowe, a cel jest przesuwany tak, by zachować wcześniej zapisany kierunek. Zachowano również pozornie zbędne mnożenie współczynnika przez0 i zapis do float przed dodaniem rootZ, zamiast upraszczać kolejność obliczeń.

Referencja wykonuje całe oryginalne ciało0x84D910..0x84DB2E, z oryginalną inline sekwencją x87 exp. Własne granice getterów/root/predykatów są kontrolowane; sprawdzane są liczby wywołań, w tym0/1/2/4 lookup encji zależnie od ścieżki. Nie wykonuje się rzeczywistych zasobów/refcount ani animowanej postaci. 2048 własnych skończonych snapshotów z dodatnimi wartościami zasobu/getterów obejmuje wszystkie8 kombinacji warunków, bliskie/dalekie odległości, zerową odległość poziomą i ilorazy1. PC53/PC64 daje4096 obserwacji, w tym2304 aktywne korekty; wszystkie24576 wynikowych słów modelu Windows są bitowo zgodne. Nie odebrano domeny zerowych/uszkodzonych mianowników, całej implementacji CRT ani statusu FPU.

Huawei ARM32 i ARM64: po4096 porównań nowej korekty PASS. Nieaktywna ścieżka zachowuje wejścia bitowo; obliczane wyjścia porównuje się do1 ULP binary32, NaN według klasy. Nadal przechodzą po2048 wspólne aktualizacje kamery i wcześniejsze kamery/świat/Macro0–5, blokada Macro6 oraz osobne obroty obu ABI. 34 testy Python PASS. Nowe jądro jest w osobnej bibliotece testowej ARM, bez aktywacji w produkcyjnym APK. APK aplikacji pozostaje07f5b083c56e13f688b32561eca883da024bdebe8c39427ced97c9debe4a01d0; test APK:6ea5991e7b2fedc200a2e12d62c8ba03cefb5ae25e67fa1ad31e96d6b371c895. Odłożono parę build/camera-character-apks, zweryfikowano dane referencji/biblioteki, stabilność źródeł i zgodność skrótów instalacji. Profil prób posprzątano i ARM64 przywrócono. Dowód: docs/evidence/week-096-camera-character-correction.json.

Następne: odtworzenie obsługi przeszkód0x84DB30/0x84D2F0 oraz rzeczywistego pobierania danych postaci, a następnie spięcie adaptera wspólnej kamery. Odczyt instrukcji0x84DB30 potwierdza wyzerowanie flagi przeszkody na początku, pobranie punktu przy fraction1 i najwyżej dwa kolejne wywołania trace; nie zastąpiono ich istniejącą, nieudowodnioną dla tej funkcji kolizją gracza. Manager/kolejka/lifetime, projekcja/aspekt/zegar, Macro6, podmiot/HERO/CameraPause, checkpoint i pełny cel pozostają otwarte. Nie powtarzano pełnego verify-device, quest_test, cold-restart ani pomiarów po rozgrzaniu.

## Krok 103 (Codex 2026-12-05) — sekwencja zapytań przeszkód kamery

Poprzedni krok jest postępem: dostarczył sprawdzoną korektę postaci na jawnych danych. Bieżące źródła i dowody ponownie odczytano. Dodano native/camera-obstacle.hpp dla całych0x84D2F0..0x84D78D i0x84DB30..0x84DC04, razem z przeliczeniem punktu0x84CCC0. To port kolejności zapytań i korekty, nie gotowego silnika kolizji świata.

Trace odrzuca odcinek o kwadracie długości większym od10000 bez zmiany wyjścia. Buduje dwa prostopadłe kierunki, zależnie od poziomej składowej przekraczającej epsilon; pionowy/zerowy układ wyłącza dodatkowe zapytania. Po podstawowym zapytaniu z maską15 może wykonać do czterech zapytań z maską9, od pierwotnego końca do końców odsuniętych o±0.225 w obu kierunkach. Pierwsza odpowiedź false kończy korektę wynikiem point+normal×offset; zachowano oryginalne zapisy binary32 i szerszy iloczyn składowej X. Nie przemianowano jeszcze booleana na domyślną semantykę trafienia bez odbioru zależności świata.

Wrapper zeruje flagę przeszkody przed swoim warunkiem wykonania. Pobiera punkt kotwiczący przy fraction1, a następnie wywołuje trace do wejściowego oka. Pierwsza udana korekta zmienia oko i ustawia flagę; drugi trace startuje z tej samej kotwicy do już poprawionego oka. Flaga pozostaje ustawiona także przy nieudanym drugim trace. Maksymalnie daje to10 zapytań świata. Brak korekty zachowuje odpowiednie wyjście.

Referencja wykonuje całe oryginalne ciała obu funkcji, oryginalne normalizatory i0x84CCC0. Własne kontrolowane granice obejmują entity/anchor i0x877C40. Odpowiedzi query zależą od numeru wywołania, aby sprawdzić użycie właściwego punktu/wektora/odstępu/pola pomocniczego. Kontrolowane odpowiedzi nie są fizyką oryginału. Pole nazwane roboczo flags jest tylko nieinterpretowanym32-bit wyjściem; późniejszy odczyt0x877840 wskazuje związek z encją, więc nie należy traktować go jako ustalonego kontraktu flag.

2048 własnych skończonych wejść PC53/PC64 daje4096 obserwacji. Objęto wszystkie8 kombinacji trybu/warunku/fan, oba warianty prostopadłych osi, pionową degenerację, długości wokół100, maski9/15 i liczby zapytań od0 do10. Wyniki, argumenty wszystkich wywołanych query, ich wejściowy odstęp i pomocnicze słowo oraz nieużyte pola dają434176 porównań; cały model Windows w tym korpusie jest bitowo zgodny. Nie jest to dowód dla całej dziedziny/FPU ani dla rzeczywistych raycastów.

Huawei ARM32/64: po4096 obserwacji przeszkód PASS, obliczane pozycje do1 ULP binary32, protokół/liczniki/niezmienione pola bitowo. Nadal przechodzą wcześniejsze4096 korekt postaci,2048 wspólne aktualizacje kamery i pozostałe kamery/świat/Macro0–5 z blokadą Macro6; osobne obroty obu ABI i34 testy Python PASS. Nowe jądro jest w testowej bibliotece ARM. Produkcyjny APK pozostaje07f5b083c56e13f688b32561eca883da024bdebe8c39427ced97c9debe4a01d0; test APK:a8c92a71ef2c2a68b3155c9ee271ffbc611b4881737f3317e7f88f8dae22e466. Odłożono parę build/camera-obstacle-apks; źródła, biblioteki/dane i tożsamość zainstalowanych pakietów zweryfikowane. Profil prób posprzątano i ARM64 przywrócono. Dowód docs/evidence/week-096-camera-obstacle-correction.json.

Odczytano dalsze zależności0x877C40 (215 bajtów) i0x877840 (1023 bajty), lokalne raporty build/camera-world-query-output.txt i build/camera-world-collision-output.txt. Pierwsza zbiera dostępne encje z listy pomijanych obiektów z użyciem flagi91 bit1 i deleguje dalej; druga wybiera wyniki kilku kategorii geometrii. To analiza, nie odebrany port tych funkcji; trzeba potwierdzić instrukcje, kontrakty wyjść i prawdziwe zapytania kategorii0x8771A0/0x8754A0/0x875550. Nie zastąpiono ich kolizją gracza.

Następne: odtworzenie rzeczywistego query świata i danych postaci, spięcie wspólnej kamery, manager/kolejka/lifetime, projekcja/aspekt/zegar. Macro6, podmiot/HERO/CameraPause, pełny checkpoint, pakiety95/96 i pełny cel pozostają otwarte. Bez nowego pełnego verify-device, quest_test, cold-restart i pomiarów po rozgrzaniu.

## Krok 104 (Codex 2026-12-05) — wybór wyniku zapytania świata

Poprzedni krok jest postępem: dodał i sprawdził sekwencję przeszkód na kontrolowanych odpowiedziach świata. Ponownie odczytano bieżący stan i instrukcje0x877840. Dodano native/camera-world-query.hpp dla całego0x877840..0x877C3F: warunek bardzo krótkiego odcinka, kolejność kategorii według maski, wybór bliższego punktu, wybór odstępu korekty i wyjściowego identyfikatora encji. Oryginalny boolean true oznacza brak korekty/krótki odcinek; przy wybranym wyniku zwraca false. Tej funkcji nadal dostarcza się własne wyniki kategorii, bez udawania geometrii oryginału.

Kategorie są wywoływane kolejno dla mask&9, mask&4 (selector1), mask&16 (selector0) i mask&2. Odstępy z manager+10/+14/+18/+1C pozostają jawne; alternatywny pierwszy odstęp wymaga jednocześnie bitu8 encji+6C i maski8. Poprzedni dystans Z jest zapisywany do binary32 przed porównaniem kwadratów odległości, w odróżnieniu od dystansu nowego kandydata. Nie uproszczono tego do symetrycznej funkcji dystansu: nawet jednakowe punkty z różnymi wektorami mogą ujawnić tę różnicę zaokrągleń.

Zachowano identyfikator pierwszej kategorii również wtedy, gdy później inna kategoria wygrywa punkt/wektor. Gdy nie było pierwszego trafienia encji, poprawny wynik innej kategorii daje identyfikator0. Bez trafienia albo przy krótkim odcinku wszystkie pola wejściowego wyniku pozostają bez zmian. Pole CameraRayValues.flags przemianowano na entity; wcześniejsze testy przeszkód przeszły ponownie po tej zmianie. Nie jest ono zestawem flag.

Referencja wykonuje całe oryginalne0x877840. Własne niezerowe granice0x8771A0/0x8754A0/0x875550 kontrolują dostarczone punkty/wektory, tryby i istnienie trafień. Sprawdzane są końce odcinka, identyfikacja listy wykluczeń, selector/mode i kolejność wywołań. Własny wskaźnik encji z procesu Windows jest normalizowany do stabilnego nieinterpretowanego tokenu, bez próby przenoszenia rzeczywistych adresów lub lifetime.

8192 własne skończone próbki dają16384 obserwacje PC53/PC64 i163840 porównań pól. Wszystkie32 maski,16 kombinacji trafień i oba stany bitu encji są skrzyżowane; występują cztery tryby, krótkie/zerowe odcinki, jednakowe punkty z różnymi wektorami i czułe na zaokrąglenie różnice Z. Wszystkie wyniki modelu Windows są bitowo zgodne. 1780 obserwacji zachowuje identyfikator encji przy wektorze innej kategorii. To nie jest dowód dla całej dziedziny/FPU ani dla samych przecięć geometrii.

Huawei ARM32/64: po16384 porównania wyboru kolizji bitowo PASS. Nadal przechodzą wcześniejsze4096 przeszkód,4096 korekt postaci,2048 wspólne aktualizacje kamery i wcześniejsze kamery/świat/Macro0–5 z blokadą Macro6; obroty obu ABI i34 testy Python PASS. Nowe jądro jest w osobnej bibliotece testowej ARM. Produkcyjny APK pozostaje07f5b083c56e13f688b32561eca883da024bdebe8c39427ced97c9debe4a01d0; test APK:af9f2cdd4b66a7a4d6c7a072c6b6699a285a42a04118a344d4b4860d8fbe0958. Odłożono parę build/camera-world-apks, zweryfikowano dane/biblioteki, stabilność źródeł i zgodność skrótów instalacji. Profil prób posprzątano i ARM64 przywrócono. Dowód docs/evidence/week-096-camera-world-query.json.

Odczytano0x8771A0 (1258 bajtów),0x8754A0 (167) i0x875550 (197), a następnie0x8751D0 (704) i callbacki0x874EE0/0x874F10/0x874F80. Raporty lokalne build/camera-world-categories-output.txt i build/camera-terrain-query-output.txt są materiałem analizy, nie odbiorem tych funkcji. Dekompilator nadal błędnie rozpoznaje część parametrów/stosu; przed portem konieczne są instrukcje i pełne kontrakty.

Następne: prawdziwe zapytania kategorii oraz lista wykluczonych encji0x877C40, rzeczywiste dane postaci, spięcie wspólnej kamery i manager/lifetime/kolejka/projekcja/zegar. Macro6, podmiot/HERO/CameraPause, checkpoint, pakiety95/96 i cały cel pozostają otwarte. Bez nowego pełnego verify-device, quest_test, cold-restart i pomiarów po rozgrzaniu.

## Krok 105 (Codex 2026-12-05) — oryginalne próbkowanie wysokości w aplikacji

Poprzedni krok jest postępem: dał sprawdzony wybór wyników kategorii. Dalszy odczyt0x8751D0/0x875550 i zależności0x63A300/0x63A420/0x63AB10 doprowadził do0x81EA50. Stwierdzono konkretną różnicę w działającym porcie: NativeScene.groundHeight interpolował biliniowo, podczas gdy PC używa naprzemiennych przekątnych siatki. Zamiast utrzymywać tę niezgodność, odtworzono sampler i podłączono go do istniejącego zapytania o wysokość podłoża.

Dodano native/terrain-height.hpp dla całego0x81EA50..0x81EBD7. Wybór komórki zachowuje zapis coordinate+0.5 do binary32, zaokrąglenie nearest-even, odjęcie1 i ograniczenie indeksu do prawidłowej komórki. Sama pozycja nie jest przy tym ograniczana, tak jak w oryginalnym jądrze; publiczne groundHeight zachowuje dotychczasowe wybieranie mapy i odrzucanie pozycji poza mapami. Wysokość jest liczona z odpowiedniego trójkąta zależnie od parzystości ix+iy i położenia względem przekątnej. Nie zmieniono odczytu wysokości wierzchołków LEV, wyboru mapy, pochodzenia map ani istniejącej siatki renderowania/LOD.

Referencja wykonuje całe oryginalne0x81EA50 na własnych obiektach siatki runtime. 4096 własnych siatek/pozycji obejmuje parzystość, wszystkie regiony przekątnych, pozycje całkowite i ich bliskie sąsiedztwo, brzegi i ograniczanie indeksów. Dodatkowe384 punkty z trzech map StartOakVale używają czterech narożników odczytanych niezależnym parserem z przypiętego upstream. Prywatne próby dopasowują parzystość i dokładne ułamki współrzędnych do własnej siatki oryginalnej funkcji; oryginalny runtime loader/lookup map nie jest wykonywany. W test APK są własne losowe siatki oraz metadane XY/obliczonego Z i skróty źródeł, bez oryginalnych siatek narożników lub plików gry.

PC53/PC64:8192 własne i768 próby na narożnikach map, łącznie8960 wyników modelu Windows bitowo zgodnych. Kryterium przenośne wynosi1 ULP binary32. Diagnostyczne porównanie z biliniowym wzorem różni się w340 z384 punktów; nie jest to licznik odczytów starego APK. Bezpośrednia próba negatywna na Huawei ze zweryfikowanym poprzednim APK07f5b083 wykazała realną różnicę już w punkcie retail/0:12.889085 zamiast12.891581. Ta sama nowa paczka testów została następnie użyta do odbioru poprawionego APK. Izolowany profil próby negatywnej posprzątano i przywrócono nową parę.

Huawei ARM32/64: po8192 własne porównania samplera i384 wywołania produkcyjnego NativeScene.groundHeight na rzeczywiście załadowanych trzech mapach PASS do1 ULP. Nadal przechodzą wcześniejsze kamery/korekty/przeszkody/wybór kategorii i świat/Macro0–5 z blokadą Macro6. W tym kroku wykonano świeży pełny verify-device na obu ABI — PASS; osobne obroty obu ABI i34 testy Python również PASS. To jest nowy produkcyjny APK, nie tylko biblioteka testowa.

APK:79c3a4b1716f24a10aa2713f8bb97d3c1d67288c940cc1a246875f8cac78f833. Test APK:2205a65db9f4abe54b9dc64c0970a2040055981c7d07837415797ad430d71d84. Biblioteka ARM32:59399eec0b1208420746962874e754e71ac9c049861b0a7ef1787468bee17acc; ARM64:7b380a1575dbebdcf8e255a56def92ce0010d9eb2bb22d324cccdd00ca1169aa. Odłożona para build/terrain-height-apks. Źródła, paczki/dane i zgodność skrótów zainstalowanych pakietów zweryfikowano. Profile prób posprzątano, ARM64 przywrócono. Dowód docs/evidence/week-096-terrain-height-sampling.json; pełny raport build/device-checks/terrain-height.json dotyczy właśnie tego APK.

Nie odebrano oryginalnej triangulacji renderowania/LOD, normali podłoża, pełnego loadera runtime ani zapytań wszystkich kategorii geometrii.0x8751D0 wymaga odtworzenia marszu z krokiem początkowym0.5, zmniejszanym dziesięciokrotnie przy korekcie, callbacków i normalnej0x81F6C0; znaleziono jej powiązanie ze wcześniej odtworzoną tablicą odwrotnego pierwiastka. Odczytane flagi komórek0x81F3D0/0x81F460 nie zostały jeszcze powiązane z parserem danych. To pozostaje analizą, nie gotową kolizją kamery.

Następne: normalna i prawdziwe zapytania podłoża/kategorii, lista pomijanych encji0x877C40, rzeczywiste dane postaci, spięcie wspólnej kamery i manager/lifetime/kolejka/projekcja/zegar. Macro6, podmiot/HERO/CameraPause, checkpoint, pakiety95/96 i cały cel pozostają otwarte. Bez nowego pełnego quest_test, cold-restart i odbioru wydajności rozgrywki po rozgrzaniu.

## Krok 106 (Codex 2026-12-06) — normalna podłoża dostępna z produkcyjnego świata

Poprzedni krok jest postępem: poprawił faktycznie wywoływane próbkowanie wysokości i przeszedł świeży pełny przegląd obu ABI. Po ponownym odczycie źródeł odtworzono native/terrain-normal.hpp dla całego0x81F6C0..0x81F8E6. Normalna używa odpowiedniego trójkąta naprzemiennej siatki, z oryginalnym ścisłym porównaniem na przekątnej. Różnice wysokości są liczone szerzej przed zapisem składowych do binary32. Zachowano dodatki/mnożenia przez0, kolejność sum kwadratów, wybór z tablicy128 przybliżeń i oryginalne doprecyzowanie odwrotnego pierwiastka. Nie zastąpiono ich zwykłym std::sqrt ani ponowną normalizacją wyniku.

Referencja wykonuje całe oryginalne0x81F6C0, oryginalny konwerter CRT0xBFEA70 i oryginalny inicjalizator tablicy. Wszystkie128 wpisów są sprawdzane z istniejącym przenośnym generatorem. 4096 własnych siatek/pozycji obejmuje płaskie, płaszczyznowe i losowe wysokości, punkty całkowite, obie parzystości oraz regiony przekątnych. Dalsze384 próby używają narożników trzech map odczytanych niezależnym parserem. PC53/PC64 daje8192 własne i768 próby na narożnikach map, łącznie26880 składowych modelu Windows bitowo zgodnych. Kryterium ARM wynosi1 ULP binary32. Brak dowodu dla całej dziedziny ekstremalnych/nonfinite wysokości lub statusu FPU.

Dodano produkcyjne NativeScene.groundNormal(worldX,worldY), odczytujące rzeczywiste Terrain i pochodzenie aktualnie załadowanej mapy. API zwraca trzy składowe normalnej tylko wewnątrz prawidłowych komórek; górne krawędzie siatki są wyłączne, ponieważ jądro czyta następny narożnik. Poza załadowanymi komórkami lub dla nonfinite współrzędnych zwraca trzy NaN. To jawny kontrakt odczytu załadowanej siatki, nie zaimplementowany fallback oryginalnego lookup0x63AB10. Brakująca mapa nie jest zamieniana na pozornie poprawną normalną0,0,1. Poprawiono także przestarzałe komentarze mówiące o biliniowym groundHeight.

Huawei ARM32/64: po8192 własne porównania normalnej i384 wywołania produkcyjnego API na trzech rzeczywiście załadowanych mapach PASS do1 ULP. Przy każdym zapytaniu sprawdzano niezmienioną wysokość podłoża przed/po; cztery brakujące/nonfinite pozycje zwracają trzy NaN. Ponownie przechodzą wcześniejsze8192 własne i384 rzeczywiste zapytania wysokości, kamery/korekty/przeszkody/wybór kategorii i świat/Macro0–5 z blokadą Macro6. Osobne obroty obu ABI i34 testy Python PASS.

APK:fb1786755c227377bac00f0aa4657bb37b31a41f93ecec4d151b06484e20df5f. Test APK:9abab0fea42a76acc4bedfb5f72ab487a0bc916fc796604fdb3eb1618a9c1a8b. Biblioteka ARM32:160886decaac5c85a807384df4761dbb17a5441eace0ce6a6efd3b2ef1f8821c; ARM64:5fce2ad1600749ee867ce70d57ae4cd562b9643a37c38a73bda92880e342232c. Odłożona para build/terrain-normal-apks. Źródła i ich zbiór, paczki/dane oraz zgodność skrótów instalacji zweryfikowane. Profil prób posprzątano i ARM64 przywrócono. Dowód docs/evidence/week-096-terrain-normal-sampling.json.

Nie powtarzano pełnego verify-device: ostatni pełny przegląd nadal dotyczy APK79c3a4b1 z kroku105. Bieżące odbiory dotyczą nowego czytającego API oraz ponowionych testów świata/kamer/wysokości/obrotów, bez całej rozgrywki, cold-restart i odbioru wydajności po rozgrzaniu. Normalna nie jest jeszcze używana przez aktywną kamerę lub renderowanie podłoża.

Następne:0x8751D0 — marsz z krokiem0.5, zmniejszanym dziesięciokrotnie przy korekcie, callbacki i pobieranie normalnej przez0x63AB10. Pełny ciągły blok kończy się dopiero0x875499; liczba704 adresów podawana przez Ghidrę pomija wyrównanie i ucięłaby epilog/ret18. Zapisy binary32 produktu Z kroku oraz sumy Z punktu środkowego i warunki100 iteracji/4 korekt rozpoznano w instrukcjach; notatka robocza build/terrain-march-port-notes.txt nie jest odebranym modelem. Dalej rzeczywiste query kategorii, flagi komórek, lista pomijanych encji, dane postaci i spięcie wspólnej kamery. Manager/lifetime/kolejka/projekcja/zegar, Macro6, podmiot/HERO/CameraPause, checkpoint, pakiety95/96 i pełny cel pozostają otwarte.

## Krok 107 (Codex 2026-12-06) — pełny przebieg próbkowania odcinka

Poprzedni krok jest postępem: dostarczył produkcyjny odczyt normalnej i jego próby na rzeczywiście załadowanych mapach. Ponownie odczytano bieżące źródła i instrukcje. Dodano native/terrain-march.hpp dla całego0x8751D0..0x875499. Zachowano odczyt właściciela podłoża przed warunkiem krótkiego odcinka, próg kwadratu długości1e−4 (nie epsilon²), zapis różnicy Y do binary32 przed wyliczeniem długości i zapisy składowych jednostkowego kierunku. Kierunek nie jest przeliczany po korektach.

Próbki startują z krokiem0.5. X/Y kandydata zachowują szerszy iloczyn przed dodaniem punktu bieżącego; produkt Z jest wcześniej zapisywany do binary32. Przy odpowiedzi true krok maleje dziesięciokrotnie, granica staje się kandydatem, a wynik jest środkiem bieżącego punktu i granicy. Suma Z środka ma dodatkowy zapis do float. Przy false punkt bieżący przesuwa się do kandydata; warunek zakończenia używa oryginalnego wektora start−end i postępu względem aktualnej granicy. Nie dodano przycinania kandydata do pierwotnego końca odcinka. Maksimum100 prób/czterech korekt i zachowanie wyjść przy wyniku false odtworzono bez zastępczych punktów/normali.

Referencja wykonuje cały ciągły blok713 bajtów, oryginalne0x81F6C0, konwerter CRT i sprawdzony oryginalny inicjalizator tablicy128 przybliżeń. Odczyt właściciela/predykat/map-lookup są kontrolowanymi granicami. Sprawdzono tożsamość komponentu wywołania wirtualnego, właściciela callbacka, kontekst i właściciela normalnej. Oryginalny lookup0x63AB10 zastępuje jawny most do oryginalnego jądra normalnej na własnej siatce runtime, bez twierdzenia o zgodności lifetime/map/resource fallback.

1024 własne skończone przypadki PC53/PC64 dają2048 obserwacji i1273856 porównań pól. Osiem własnych predykatów obejmuje brak/stałe korekty, odpowiedzi według numeru próbki, półprzestrzeń, wysokość własnej siatki i parzystość kafli. To dane wejściowe protokołu, nie odtworzone flagi komórek gry. Siatka129×129 jest własną funkcją analityczną; w oryginalnym obiekcie runtime i przenośnym modelu ma te same wysokości. Rejestrowane są wszystkie pary current/candidate, punkty pobrania normalnej, wyniki i liczniki. Korpus obejmuje zerową liczbę prób i limit100 oraz zakończenia z0/3/4 pobraniami normalnej; nie jest to dowód wszystkich możliwych wejść. Wszystkie pola modelu Windows są w nim bitowo zgodne.

Huawei ARM32/64: po2048 porównań całego przebiegu PASS, obliczane pozycje/normale do1 ULP binary32, protokół/liczniki i niezmienione wyjścia false bitowo. Nadal przechodzą wcześniejsze rzeczywiste384 odczyty wysokości i384 normalne na trzech mapach, własne siatki, kamery/świat/Macro0–5 z blokadą Macro6. Osobne obroty obu ABI i34 testy Python PASS. Nowe jądro jest kompilowane w testowej bibliotece ARM; produkcyjne źródła kroku106 i APKfb1786755c227377bac00f0aa4657bb37b31a41f93ecec4d151b06484e20df5f pozostają bez zmian. Test APK:6137e83de59b002baad8943762a2b320f72eb9148e2777cb4666c9aa96433d59.

Odłożona para build/terrain-march-apks, dowód docs/evidence/week-096-terrain-march.json. Źródła i ich zbiór, dane/biblioteki oraz skróty zainstalowanych pakietów zweryfikowano. Profil prób posprzątano i ARM64 przywrócono. Nie powtarzano pełnego verify-device (ostatni pełny przegląd dotyczy kroku105/APK79c3a4b1), cold-restart, całego quest_test ani odbioru wydajności rozgrywki po rozgrzaniu.

Dalsza analiza flag: potwierdzono getter bitu1 w runtime cell+9 (0x81F3D0), setter0x81F410 i getter bitu3 z dodatkowym wywołaniem globalnym0x81F460. Nie utożsamiono tych bitów z byte+15 edytowalnej komórki LEV bez odtworzenia konwersji. Odczyt sąsiedztwa0x81EDDF pokazuje przypisanie właściciela grid+1A7C po wywołaniu0x8F63C0 i zwolnienie poprzedniego obiektu; właściciel funkcji i pełny łańcuch ładowania wymagają dalszej identyfikacji. Inne surowe kandydatury odwołań są tylko w roboczych raportach build/terrain-flag-*-candidates.json i build/terrain-grid-owner-write-candidates.json, nie są odebranym mapowaniem danych.

Następne: prawdziwe predykaty0x874EE0/0x874F10/0x874F80, mapowanie flag/lookup/fallback0x63AB10, wrappery kategorii i spięcie z załadowanym światem. Dalej lista pomijanych encji, dane postaci, wspólna kamera i manager/lifetime/kolejka/projekcja/zegar. Macro6, podmiot/HERO/CameraPause, checkpoint, pakiety95/96 i pełny cel pozostają otwarte.

## Krok 108 (Codex 2026-12-06) — flagi komórek z rzeczywiście załadowanej mapy

Poprzedni krok jest postępem: odtworzył cały marsz odcinka na kontrolowanych predykatach, bez uznawania ich za geometrię gry. Bieżące źródła i instrukcje ponownie odczytano. Zidentyfikowano konstrukcję siatki0x8F63C0 po wywołaniu0x81ED90 i inicjalizator0x8F6050. Rekord siatki runtime ma12 bajtów, wysokość w+0 i flagi w+9. Dane trafiają do niego w loaderze0x821A80 po czytniku0x8275B0. Kluczowy blok0x821FE3..0x822089 odczytuje wysokość z pola+5 rekordu źródłowego i skaluje ją przez2048, a następnie mapuje cztery pola bajtowe na bity runtime.

Dodano native/terrain-cell-flags.hpp: byte15->bit1, byte16->bit3, byte19->bit2, byte20->bit4. Kopiowany jest dosłownie najmłodszy bit bajtu, nie warunek nonzero. Po ustawieniu pierwszych dwóch pól loader wymusza bit3, gdy bit1 jest ustawiony; pozostałe bity wcześniejszego bajtu są zachowane. To reguła konwersji przy ładowaniu, nie zastępczy setter dynamicznych flag. Późniejsze operacje runtime i globalne wywołanie gettera0x81F460 nie zostały przez to odtworzone.

Przenośny Terrain przechowuje odzyskane bity1..4 dla bieżących rekordów21-bajtowych w wersji7. Inne rekordy są oznaczane jako niedostępne dla flag (-1), bez dodawania zgadywanych wartości; istniejący odczyt wysokości zachowuje swój kontrakt. Nowe NativeScene.groundCellFlags(worldX,worldY) czyta te dane z załadowanych map, w dziedzinie prawidłowych komórek z wyłącznymi górnymi krawędziami, i zwraca-1 poza nimi/dla nonfinite współrzędnych. Nie jest pełnym lookup/klasyfikatorem0x4FCC40/0x4FCD60 i nie aktywuje kolizji kamery.

Referencja wykonuje oryginalny blok konwersji po czytniku, z własnym stanem rejestrów/stosu/siatki i dopisanym ret. Obejmuje rzeczywiste idiv współrzędnych, odwrócenie wiersza runtime, wysokość i wszystkie zapisy flag. Dla każdej próby kontrolowane są wszystkie300 bajtów siatki4×4 komórek/5×5 próbek, w tym nietknięte rekordy i pola. 4096 własnych przypadków PC53/PC64 daje8192 obserwacje i16384 słowa wysokości/flag bitowo zgodne. Każde z czterech źródłowych pól i poprzedni bajt flag obejmują wszystkie256 wartości; występuje wszystkich16 kombinacji ich najmłodszych bitów. Cały czytnik0x8275B0 i duży loader0x821A80 nie są wykonywane w referencji; analizowano ich bieżącą ścieżkę wersji7, bez odbioru starszych wersji/resource lifetime.

Niezależny przypięty parser potwierdził rekord21/version7 we wszystkich50947 komórkach trzech map: West29025, MemorialGarden9409, East12513. Potwierdzono również flagę nagłówka map równą1, odpowiadającą pełnej siatce z brzegiem. Złożenie odwrócenia wiersza loadera i wcześniejszego odczytu height/normal z runtime potwierdza użyty kierunek+Y w danych. Nie jest to wykonanie pełnego pipeline ładowania przez oryginalny silnik.

Huawei ARM32/64: po8192 porównania konwersji i384 produkcyjne odczyty flag na trzech rzeczywiście załadowanych mapach PASS bitowo. Cztery brakujące/nonfinite pozycje zwracają-1, a wysokość przed/po odczycie flag pozostaje niezmieniona. Ponownie przechodzą wcześniejsze rzeczywiste wysokości i normalne, marsz, kamery/świat/Macro0–5 z blokadą Macro6. Wykonano świeży pełny verify-device obu ABI — PASS; osobne obroty obu ABI i34 testy Python również PASS.

APK:d5e7986a1a28f20dc0a8bd3f73df1b8995d5153d0f95fa8efa9f1990375cb89c. Test APK:39e428215764c85ed4eaea0f2bc8c911558bd36ce8758d7aa24dcb24baf59229. Biblioteka ARM32:70dca51e9b5828c6fd2a62de2a9d165b64839f694d298916e3c185703d931ff1; ARM64:21fa5fdea85a130513828fe74d7b4a590613cea64b4f9d804c98aaf465526781. Odłożona para build/terrain-flags-apks. Źródła i ich zbiór, dane/biblioteki oraz skróty zainstalowanych pakietów sprawdzono. Profil prób posprzątano i ARM64 przywrócono. Dowód docs/evidence/week-096-terrain-cell-flags.json; pełny raport build/device-checks/terrain-flags.json dotyczy właśnie tego APK. Publiczne próby zawierają własne rekordy i pochodne metadane flag/XY, bez oryginalnych komórek/map w APK.

Dalsza analiza0x81FCC0 wskazuje mieszanie wartości pola+6C zasobów tematów podłoża, używane przez dodatkową wysokość0x63A420. Nie przyjęto bez dowodu, że oznacza to wodę lub stałą wysokość. Odczyty predykatów0x874EE0/0x874F10 potwierdzają oba zapytania punktów, mimo że o wyniku decyduje drugie; dla0x874F80 potrzebne są właściwe walidacje map i wysokości, nie same flagi. Te funkcje nadal wymagają portu/odbioru.

Następne: połączyć rzeczywiste predykaty i lookup z flagami/mapami, następnie wrappery kategorii, listę pomijanych encji, dane postaci i wspólną kamerę. Manager/lifetime/kolejka/projekcja/zegar, Macro6, podmiot/HERO/CameraPause, pełny checkpoint, pakiety95/96 i cały cel pozostają otwarte. Bez nowego pełnego quest_test, cold-restart i odbioru wydajności rozgrywki po rozgrzaniu.

## Krok 109 (Codex 2026-12-06) — predykaty flag i zapytanie granicy załadowanego podłoża

Poprzedni krok jest postępem: odzyskał rzeczywiste flagi komórek i przeszedł świeży pełny przegląd. Ponownie odczytano bieżące źródła, predykaty oraz lookup4FCC40/4FCD60/4FC600. Dodano native/terrain-boundary.hpp dla dwóch predykatów0x874EE0/0x874F10 i wrappera kategorii0x8754A0..0x875547, składającego je z wcześniejszym marszem0x8751D0 i normalną. Predykat zawsze wywołuje odczyt current i candidate, mimo że zwraca negację dopiero drugiej flagi. Wrapper sprawdza długość poziomą względem epsilon² i rozróżnia selector przez najmłodszy bajt, zachowując niezmienione wyjścia przy false.

Referencja wykonuje całe oryginalne ciała obu predykatów/wrappera, marszu i normalnej, z oryginalnym CRT oraz inicjalizatorem tablicy. Odczyty flag i map/root lookup są jawnymi mostami do snapshotu danych, bez wykonywania całych4FCC40/4FCD60 lub globalnego wywołania81F460. Sprawdzany jest porządkowy hash odczytanych całkowitych współrzędnych komórek, wyboru bitu i wartości flagi, obok liczników oraz wyniku. Nie uznano tych mostów za oryginalną obsługę lifetime/odświeżania mapy.

1024 własne przypadki obejmują różne kierunki, guard poziomy, krótkie odcinki, zachowanie wyjść i surowe wartości selector o różnym najmłodszym bajcie. Dalsze384 odcinki korzystają z niezależnie odczytanych pełnych siatek wysokości/flag trzech map; prywatne oryginalne siatki pozostają poza APK. PC53/PC64 daje2048 własne i768 próby na danych map, łącznie30976 pól modelu Windows bitowo zgodnych. Oryginał wyznacza128 korekt w384 odcinkach map:96 dla selector0 i32 dla selector1. Pozostałe256 są wolne od tej kategorii granicy. Kryterium przenośne wynosi1 ULP dla obliczanych punktów/normali i dokładność bitową dla protokołu, liczników, hasha oraz niezmienionych wyjść.

Dodano produkcyjne NativeScene.loadedTerrainBoundary: odczytuje faktycznie załadowane snapshoty Terrain, bity1/3 i odzyskaną normalną, a nie własne predykaty testowe. Zwraca7 wartości: status i pointXYZ/normalXYZ. Status1 oznacza korektę,0 brak granicy tej kategorii,−1 niedostępne wymagane dane lub nonfinite wejście. Przy status0/−1 wektory są NaN; częściowy wynik po nieudanym odczycie nie jest publikowany. Odczyt obu punktów zachowano także wtedy, gdy pierwszy nie wpływa na wartość bool. Dziedzina jest jawnie ograniczona do odczytów możliwych z załadowanych danych; to nie zastępuje brakującego oryginalnego globalnego lookup/fallback ani aktualizacji dynamicznych flag. Nie jest to ogólny raycast wszystkich typów geometrii.

Huawei ARM32/64: po2048 własne porównania całego łańcucha oraz384 zapytania produkcyjnego API na trzech rzeczywiście załadowanych mapach PASS. Zgadzają się128 korekt i256 wyników clear, punkty i normalne do1 ULP. Cztery pozycje niedostępne/nonfinite zwracają−1 bez geometrii; nieprawidłowy kształt tablicy jest odrzucany przez publiczne API Java. Wysokość podłoża przed/po każdym zapytaniu pozostaje niezmieniona. Ponownie przechodzą wcześniejsze rzeczywiste flagi/wysokości/normalne, marsz, kamery i świat/Macro0–5 z blokadą Macro6. Osobne obroty obu ABI i34 testy Python PASS.

APK:86476823a010372e3f371c9aa8927fe0a2445bb8afb55b6763226bea02439232. Test APK:bb24ca2039c6bb540ee4fd5cc43698beef80db763970a506c86d60837a673a70. Odłożona para build/terrain-boundary-apks; dowód docs/evidence/week-096-terrain-boundary-query.json. Źródła i ich zbiór, dane/biblioteki oraz skróty zainstalowanych pakietów zweryfikowano. Profil prób posprzątano i ARM64 przywrócono. Nie powtarzano pełnego verify-device: ostatni pełny przegląd dotyczy kroku108/APKd5e7986a. Bez nowego cold-restart, całego quest_test i odbioru wydajności rozgrywki po rozgrzaniu.

Odczyt0x874F80/0x874F40 potwierdza osobny predykat przejścia nad/pod wysokością, z walidacjami obu map oraz opcjonalną dodatkową wysokością0x63A420. Nie zastąpiono jej samą bazową wysokością ani stałą. Nadal trzeba odtworzyć pełne lookup/globale/dynamiczne flagi, kategorię wysokości i geometrię encji. Zapytanie snapshotu nie jest jeszcze używane przez aktywną kamerę.

Następne: pełna walidacja/lookup i predykat wysokości, pozostałe kategorie świata, lista pomijanych encji, rzeczywiste dane postaci i spięcie wspólnej kamery. Manager/lifetime/kolejka/projekcja/zegar, Macro6, podmiot/HERO/CameraPause, pełny checkpoint, pakiety95/96 i cały cel pozostają otwarte.


## Krok 110 (Codex 2026-12-06) — predykat i kategoria wysokości, potwierdzenie pól wody

Sprawdzono poprzedni etap109 i jego odłożone artefakty; produkcyjny APK pozostaje dokładnie86476823a010372e3f371c9aa8927fe0a2445bb8afb55b6763226bea02439232. Dodano native/terrain-surface.hpp: wybór wysokości0x874F40, predykat0x874F80 i kategorię0x875550 składającą go z marszem0x8751D0. To odtworzony moduł z jawnym dostawcą danych, na Androidzie obecnie podłączony tylko do prób. Nie dodano produkcyjnego zapytania powierzchni ani aktywacji kamery.

Zachowano najmłodszy bajt mode, spill bazowej i pierwszej wysokości do float32, szeroką drugą wysokość, ścisłe uporządkowane porównania oraz odrzucanie dodatkowej NaN przy wyborze. Predykat waliduje kolejno oba punkty i mapy; oryginalne wyjścia true po nieudanej walidacji pozostają w module, lecz nie są uznane za kontrakt brakujących danych produkcyjnego snapshotu. Obie wysokości są pobierane przed porównaniem Z. Kategoria najpierw pobiera root i może natychmiast skorygować punkt już pod powierzchnią; przy przejściu do marszu root pobierany jest ponownie. False zachowuje wszystkie wyjścia.

Nowa referencja wykonuje całe oryginalne874F40/874F80/875550/8751D0. Walidacje, lookup, wysokości i normalna są własnymi, jawnymi mostami; normalna tej próby wynosi(0,0,1), nie wykonuje63AB10.4096 własnych przypadków w PC53/PC64 daje8192 obserwacje i122880 pól bez różnic bitowych. Sprawdzane są punkty/normalne, wynik, liczniki i porządkowy hash zdarzeń ze współrzędnymi.7014 obserwacji daje hit,1178 clear;4618 ma natychmiastową korektę/root1,3574 przechodzi przez root2. Własne wysokości są snapshotami binary64; nie jest to dowód dowolnej precyzji x87 całego oryginalnego dostawcy dodatkowej wysokości.

Huawei ARM32 i ARM64: po8192 porównania tej nowej próby, wszystkie15 pól bitowo zgodne z referencją, PASS. Wcześniejsze próby świata, wysokości/normalnych/flag/granic rzeczywistych załadowanych map, marszu, kamer i Macro0–5 przechodzą; Macro6 pozostaje zablokowane. Osobne obroty obu ABI i34 testy Python PASS. Test APK:2eb5996f4c2937beeb2014f69e38b8b82491f4b784a4b60b49e26c40c6e05b12. Odłożona para build/terrain-surface-apks. Źródła kompilacji i ich zbiór, dane testowe, obie biblioteki ELF oraz skróty zainstalowanych pakietów zweryfikowano. Profil prób posprzątano ponownie przez instrumentację; ARM64 przywrócono. Dowód docs/evidence/week-096-terrain-surface-kernel.json. Nie wykonywano nowego pełnego verify-device, cold-restart, całego quest_test ani odbioru wydajności po rozgrzaniu; ostatni pełny przegląd nadal dotyczy kroku108.

Analiza definicji: rejestracja ENGINE_THEME wskazuje fabrykę462AE9, vtable1235194 i serializer45979B. Niezależny audyt tools/audit_terrain_theme_fields.py wiąże kolejność25 offsetów odczytanych z instrukcji PC ze schematem przypiętego upstream3a03a83e oraz sprawdza CRC25 nazw pól we wszystkich462 zwykłych definicjach ENGINE_THEME, z osobną identyfikacją NULLDEF. Potwierdzono float+6C=WaterHeight (indeks serializacji22), enum+70=WaterType (indeks23). To już potwierdzone powiązanie pól, nie wcześniejsze przypuszczenie. Raport build/terrain-theme-field-binding.json jest dołączony do dowodu. Pełny loader/lookup/lifetime, obliczanie dodatkowej wysokości63A420/81FEC0/81FCC0/81FB00 i renderowanie wody nie są przez ten audyt odebrane.

Następne: wykorzystać potwierdzone WaterHeight/WaterType do odtworzenia dostawcy dodatkowej wysokości, a następnie związać kategorię powierzchni z rzeczywistymi mapami. Nadal otwarte: lookup/global refresh/dynamiczne flagi, geometria/lista pomijanych encji, rzeczywiste dane postaci i wspólna kamera, manager/lifetime/kolejka/projekcja/zegar, Macro6, HERO/CameraPause, pełny checkpoint, pakiety95/96 i cały cel roadmapy. Nie zaliczono kolejnego tygodnia na podstawie samego modułu.


## Krok 111 (Codex 2026-12-06) — rzeczywisty dostawca dodatkowej wysokości/wody

Krok110 jest postępem: jego odtworzony predykat/kategoria i potwierdzone pola WaterHeight/WaterType stanowią podstawę dalszej pracy. Dodano native/terrain-water.hpp dla całych funkcji81FB00 (kwalifikacja tematów),81FCC0 (mieszanie przyrostu),81FEC0 (średnia narożników z wysokością gruntu) i63A420 (warunki kategorii świata). To rzeczywista logika tych funkcji, z jawnymi zależnościami od map/zasobów.

Tematy są zagnieżdżone: nieprawidłowy pierwszy ID zatrzymuje sprawdzanie następnych; WaterType0 i8 nie kwalifikują wody. Wagi nie wyłączają sprawdzania typu warstwy. Jeśli którakolwiek dostępna warstwa kwalifikuje wodę, do mieszania wchodzą wysokości także suchych warstw. Waga trzecia zawija się do uint8(255−w0−w1), bez clamp; mnożnik to oryginalny float1/255, po każdej sumie następuje spill float32. Narożniki sprawdzane są w kolejności00,10,01,11. Tylko przyrost>0.05f wchodzi do średniej, z dodaną wysokością gruntu i kolejnymi spillami float32; ułamki XY nie ważą narożników. Wynik dzielony jest szeroko przez liczbę wybranych narożników.63A420 sprawdza punkt i dwóch całkowitych sąsiadów, zgodność trzech ID mapy oraz valid, następnie lokalny wynik i ponownie próg>0.05f. Nie zastąpiono tego interpolacją ani stałym poziomem wody.

Dodano native/terrain-water-definition.hpp: ścisły odczyt210-bajtowego ENGINE_THEME z kontrolą prefiksu, wszystkich25 CRC pól i końcowego Passable. readTerrainThemes zachowuje globalne ID, WaterHeight/WaterType oraz osobne surowe indeksy/wagi komórek; nie korzysta z renderującego clamp trzeciej wagi. Niedostępny/nieobsługiwany rekord pozostaje oznaczony jako niedostępny. Nowe NativeScene.loadedTerrainWaterHeight korzysta z faktycznie załadowanych map i tych definicji, wykonując cały odtworzony łańcuch.0 oznacza znany wynik zerowy; NaN oznacza niedostępne wymagane dane, nonfinite wejście lub wyjście poza bezpieczną dziedzinę konwersji int. Adapter snapshotu nie udaje pełnego oryginalnego globalnego lookup/streamingu i nie wytwarza zera w miejsce nieznanych danych. Jego lease dotyczy niezmiennych cached wartości, a nie oryginalnego intrusive lifetime.

Nowa referencja wykonuje całe oryginalne81FB00/81FCC0/81FEC0/63A420 wraz z CRT. Rozwiązywanie tematów/destruktory, walidacje/lookup/transform map są jawnymi mostami.4096 własnych przypadków×PC53/PC64 daje8192 obserwacje i155648 pól bitowo zgodnych. Sprawdzane są obecność, mieszany przyrost, średnia, wynik świata, liczniki, refcounty12 zasobów i porządkowy hash acquire/destructor oraz zapytań map. Własne przypadki obejmują zera/ujemne ID, typy0/8, pozostałe i ujemne typy, NaN, progi, sumy wag>255, duplikaty ID, ścieżki walidacji oraz zero/jeden początkowych refcountów. Nie uznano mostów za pełny oryginalny manager zasobów ani tych prób za wyczerpujący dowód całej arytmetyki x87.

Dodatkowe384 niezależnie odczytane próbki z trzech map prologu uruchomiono jako prywatne czteronarożnikowe proxy na całym oryginalnym łańcuchu. PC53/PC64:768 obserwacji i14592 pola bitowo zgodne,190 niezerowych wyników. Oryginalne komórki i wartości definicji pozostają poza APK; pakowane są własne dane oraz pochodne światowe XY/wyniki/hash źródeł. Huawei ARM32/64: po8192 własne porównania wszystkich19 pól i384 rzeczywiste zapytania API bitowo zgodne z PC, z190 niezerowymi i194 zerowymi wynikami. Pięć niedostępnych/nonfinite/poza dziedziną int zapytań daje NaN. Wysokość bazowa przed/po każdym zapytaniu pozostaje niezmieniona.

Ponownie przechodzą wcześniejsze rzeczywiste wysokości/normalne/flagi/granice, marsz, moduł powierzchni, świat/Macro0–5, kamery i osobne obroty obu ABI.34 testy Python PASS. Wykonano świeży pełny verify-device dla nowej odłożonej pary, oba ABI PASS z przywróceniem ARM64; raport build/device-checks/terrain-water.json. APK:45dbe1c7e07cb8fb55448e325ae62c50c2a5544f767d379c32c0e579f1a26891. Test APK:0e78629b37f3f770fd3bd9d5e7690590dc3ac2d3c10afffc939d2f53d4e2a16f. Odłożona para build/terrain-water-apks; dowód docs/evidence/week-096-terrain-water-height.json. Źródła kompilacji i ich zbiór, zapakowane dane, ELF i faktyczne skróty zainstalowanych pakietów zweryfikowano. Profil prób posprzątano dodatkowym sprawdzeniem instrumentacji, ARM64 przywrócono. Bez nowego całego quest_test, cold-save restart i odbioru wydajności rozgrywki po rozgrzaniu.

Następne: połączyć tego dostawcę z predykatem/kategorią powierzchni110 i rzeczywistymi mapami. Wewnętrzny wynik średniej musi pozostać szeroki; nie należy prowadzić tego połączenia przez publiczny float JNI. Niedostępność dostawcy powinna przerwać loaded-only query, nie zostać potraktowana jako prawidłowe NaN wysokości odrzucane przez874F40. Prawidłowe zero ma znaczenie: przy mode1 i ujemnym bazowym gruncie oryginalny wybór max może wybrać0. Aktywna kamera i renderowanie wody nie są tu uruchomione. Nadal wymagane pełny lookup/lifetime/streaming/dynamiczne flagi, geometria/lista pomijanych encji, prawdziwe dane postaci, wspólna kamera/manager/kolejka/projekcja/zegar, HERO/CameraPause, Macro6, checkpoint i odbiory pakietów95/96 oraz pozostałych tygodni. Cel całości pozostaje otwarty.

## Krok 112 (Claude 2026-12-06): przegląd kroków 99–111, NPC omijają przeszkody (A*)
- Przegląd: kroki 99–111 (Codex) — kamera (wrapper, aktualizacja, korekta, zapytania przeszkód) i teren (wysokości, normalne, flagi komórek, granice, woda). Na Huawei po przebudowie: pełny quest_test → GIFT_DELIVERED, NPC z kroku 98 chodzą i wracają, 46–60 FPS. Bez regresji.
- Problem: z kolizją (collideMove) żona utykała zawsze w tym samym miejscu (3534.7,847.3; ok. 58 m przed mężem, długa przeszkoda), kochanka podobnie; lokalne objazdy ±35..160° (68 prób) nie pomagały.
- native: JNI `blockedGrid(x0,y0,cell,w,h,radius)` — siatka zajętości jednym wywołaniem; ten sam test blocked co collideMove (trójkąty kolizji / pudełka) na wysokości terenu, brak terenu = zablokowane.
- NpcWalker: przy walkTo `plan()` — A* 8-sąsiedzki (oktylna heurystyka, bez ścinania narożników) na siatce 0.75 m wokół start/cel +12 m, wygładzanie linią widoczności; cel i 3×3 wokół niego odblokowane. Ruch po waypointach przez collideMove (r=0.35 m). Fallbacki: brak ścieżki → prosto z objazdami; utknięcie >4 s na ścieżce → prosto; >12 s → `npc blocked` i koniec jak przybycie.
- Huawei quest_test: ścieżki 1–8 waypointów, siatki 1.7–8.8 tys. komórek, planowanie 10–166 ms (jednorazowy przycinek na wątku renderu — do przeniesienia w tło). Wszystkie przejścia dochodzą, 0 objazdów, 0 blocked → GIFT_DELIVERED. verify-device PASS.
- To NIE jest nawigacja silnika (CTCPhysicsNavigator/siatka nawigacyjna Fable nie zdekodowane). NPC nie omijają się nawzajem ani bohatera.

## Krok 113 (Claude 2026-12-06): planowanie ścieżek NPC bez przycinki
- Pomiar: z 200 ms planu 168 ms to blockedGrid (~19 µs/komórkę na Huawei, pod blokadą NativeScene), A* ~30 ms.
- NpcWalker: siatka budowana pasmami po 4 wiersze przez kilka klatek (budżet 3 ms/klatkę, ten sam JNI blockedGrid z przesuniętym y0), potem A* na wątku tła `SlopPortNpcPath` (czysta Java, bez dostępu do sceny). NPC stoi (idle) aż plan gotowy, potem rusza klip chodu (`start()`); log `npc path ... grid_ms= total_ms=`.
- Huawei quest_test: plany gotowe po 64–587 ms od polecenia, wszystkie przejścia dochodzą → GIFT_DELIVERED; p99 klatki ~33 ms jak bez chodzenia (wcześniej jednorazowo do ~200 ms). verify-device PASS.
- Otwarte: cache siatki (powtarzane plany liczą ją od nowa), NPC nie omijają siebie ani bohatera, siatka nie wie o drzwiach otwartych po zaplanowaniu.

## Krok 114 (Claude 2026-12-06): NPC omijają bohatera i inne postacie
- native: JNI `actorPositions()` — x,y wszystkich spawnów jednym wywołaniem (NaN gdy ukryty lub sekcja nieaktywna).
- NpcWalker.avoid (lokalne omijanie, nie planowanie): przeszkoda (bohater z `setHero`, inni aktorzy) w promieniu 1.6 m przed NPC odpycha kierunek w bok (strona zapamiętana do minięcia, log `npc dodge`); przeszkoda <0.7 m na wprost → NPC czeka (`npc yield`), po ~1 s przeciska się z prędkością 0.6. Czekanie nie liczy się do liczników utknięcia. Przeszkody w promieniu 1.2 m od celu pomijane (żona dochodzi do męża). Działa we wszystkich trzech gałęziach ruchu (waypointy, objazd, prosto).
- Hook `block_test`: przy starcie każdego chodu bohater teleportowany ~4 m na trasę NPC (NpcWalker.startListener). Psuje dalszy przebieg questa (teleporty) — tylko do testu omijania.
- Huawei block_test: żona omija bohatera (dodge left), kochanka omija żonę (r=0.78) i bohatera, robotnik dodge → yield ×2 → przecisnął się; wszystkie przejścia arrived, 0 blocked. Zwykły quest_test: AFFAIR_CONFRONTATION, BARREL_WATCHED, GIFT_DELIVERED, 7× arrived, 0 blocked.
- Otwarte: bohater nie jest odpychany przez NPC (może przez nich przejść), NPC stojące nie robią miejsca, cache siatki.

## Krok 115 (Claude 2026-12-06): kolizja bohatera z NPC
- WalkActivity.pushOutOfActors: po collideMove krok bohatera kończący się bliżej niż 0.65 m (0.35 bohater + 0.30 NPC) od widocznego aktora i zbliżający się do niego jest rzutowany na okrąg 0.65 m (ślizg wokół postaci); oddalanie z nakładki zawsze dozwolone. Dane z JNI actorPositions (krok 114). Log `hero bump actor= def=` przy pierwszym kontakcie. Nie fizyka stworzeń silnika.
- Hook `bump_test`: po 8 s bohater stawiany 4 m na wschód od NOVI_Theresa, idzie na nią 4 s (moveY=-1, yaw=π), log najmniejszej odległości.
- Huawei bump_test: `hero bump actor=12 def=CREATURE_YOUNG_SISTER`, min_dist=0.6499 (wcześniej przechodził przez nią). quest_test → GIFT_DELIVERED, 7× npc arrived, 0 hero bump (hooki rozmów stawiają bohatera ≥1.2 m). verify-device PASS.
- Otwarte: NPC nie są odpychane przez bohatera, stojące NPC nie robią miejsca, cache siatki ścieżek.

## Krok 116 (Claude 2026-12-06): NPC robią miejsce bohaterowi
- WalkActivity.makeRoom: gdy bohater napiera na tego samego stojącego NPC ≥0.4 s (kontakt z pushOutOfActors, krok 115), NPC odchodzi ~1.3 m w bok (prostopadle do kierunku podejścia, +0.3 m dalej; strona, której próbka collideMove r=0.3 jest wolna) przez NpcWalker, a po dojściu `goHome(5 s)`. Pominięte, gdy trwa dialog lub NPC już idzie. Log `npc make room actor= side=`. Własne zachowanie, nie silnika.
- bump_test wydłużony do 8 s.
- Huawei bump_test: bump CREATURE_YOUNG_SISTER (Theresa) → make room side=1 → chód (ANIM_VILLAGER_BOY_WALK_NORMAL_01, 0.49 m/s — wolny klip dziecka) → arrived → bohater przechodzi (36.7 m dalej po 8 s) → po 5 s wraca (npc home). quest_test → GIFT_DELIVERED, 7× arrived, 0 make room. verify-device PASS.
- Otwarte: dobór szybszego klipu chodu dla dzieci, cache siatki ścieżek.

## Krok 117 (Claude 2026-12-06): szybszy klip chodu dzieci
- Klipy chodu/biegu dzieci w graphics.big (grep nazw): ANIM_VILLAGER_BOY_WALK_NORMAL_01/HAPPY_01/BORED_01, AWE_WALK, FEAR_WALK_*, ANIM_BIPED_BOY_01_WALK_01/_WALK_02M/_SLOW_WALK3, biegi ANIM_VILLAGER_BOY_RUN/_RUN_02, FEAR_RUN_01, ANIM_BIPED_BOY_01_RUN/_RUN_02JH.
- NpcWalker.clipFor może zwrócić alternatywy "A|B|C"; start() próbuje kolejno actorLoop i bierze pierwszy klip o wiarygodnej prędkości root motion (chód 0.9–2.5, bieg 2.5–6 m/s), inaczej pierwszy próbowany. Log `npc clip pick X from A=v B=v ...`. Dzieci: chód NORMAL_01 → HAPPY_01 → BIPED_BOY_01_WALK_01 → BORED_01; bieg VILLAGER_BOY_RUN → RUN_02 → BIPED_BOY_01_RUN.
- Huawei bump_test: NORMAL_01=0.494, HAPPY_01=0.503, BIPED_BOY_01_WALK_01=1.055 m/s → Theresa chodzi BIPED_BOY_01_WALK_01 (1.05 m/s zamiast 0.49). Wygląd klipu na modelu Theresy NIE sprawdzony wizualnie (szkielet bohatera-dziecka; brak błędów). quest_test → GIFT_DELIVERED, 7× arrived, klipy dorosłych bez zmian. verify-device PASS.
- Uwaga: w Java split("|") trzeba cytować — użyto Pattern.quote("|") (python-heredoc gubił podwójny backslash).

## Krok 118 (Claude 2026-12-06): KOREKTA kroku 117 — dzieci bez klipów bohatera
- Zrzut ekranu z Huawei (build/shots/theresa-walk-1.png): ANIM_BIPED_BOY_01_WALK_01 na Theresie daje zepsutą pozę (skręcony tułów, spódnica płasko przy ziemi) — to klipy bohatera-dziecka, inny szkielet. Krok 117 był błędny.
- Wniosek: ~0.5 m/s klipów ANIM_VILLAGER_BOY_WALK_* to ich własne tempo (root motion zgodny z kadencją kroków); przyspieszanie dałoby ślizganie stóp.
- NpcWalker.clipFor dzieci: chód NORMAL_01|HAPPY_01, bieg ANIM_VILLAGER_BOY_RUN|RUN_02 (bez ANIM_BIPED_BOY_01_*); dolny próg chodu 0.4 m/s. makeRoom (krok 116) używa teraz biegu — Theresa odbiega w bok ANIM_VILLAGER_BOY_RUN 2.97 m/s, wraca chodem 0.49 m/s.
- Zrzut build/shots/theresa-run-1.png: poprawna poza biegu. quest_test → GIFT_DELIVERED, 7× arrived; verify-device PASS.
- Mechanizm alternatyw "A|B" i log `npc clip pick` zostają. Nauczka: nowe klipy na innym typie ciała sprawdzać zrzutem ekranu.

## Krok 119 (Claude 2026-12-06): cache siatki ścieżek NPC
- native: JNI `collisionRevision()` — FNV-1a po walk->off (otwarte drzwi, rozbite beczki, nieaktywne sekcje; 0 bez kolizji trójkątowej). Zmienia się przy każdej zmianie dynamicznej kolizji, także z WorldState Codexa.
- NpcWalker: siatka planera wyrównana do globalnej kraty 0.75 m; komórki blockedGrid w kafelkach 32×32 (HashMap, 2 = nieznana); `fillRow` pyta natywnie tylko o nieznane odcinki wiersza. Przy oczekującym planie sprawdzany collisionRevision — zmiana czyści cały cache (log `npc grid cache dropped`). Log planu ma `cache_hits/misses` (narastająco).
- Siatka planera liczona z promieniem 0.45 m (ruch 0.35): po wyrównaniu do kraty waypointy wypadały zbyt blisko ścian (`npc path blocked ... direct` ×2); margines 0.1 m to usunął.
- Huawei quest_test: pierwszy plan grid 194 ms, kolejne powtórne 0–2 ms (total 15–47 ms od polecenia), 0 path blocked, 7× arrived → GIFT_DELIVERED. barrel_test: rozbicie beczki → `grid cache dropped tiles=6` → nowy plan od zera. verify-device PASS.

## Krok 120 (Claude 2026-12-06): prawdziwy dźwięk rozbicia beczki
- Ingame.lug zawiera tagi dźwięków efektów cząsteczkowych: CS_CREATE_PARTICLE_SMASH_BARREL_OUTSIDE_01 (też SMASH_CRATE_01, SMASH_DOOR_01, SMASH_LOGS_01). To dźwięk silnika przypięty do efektu rozbicia beczki.
- SoundBoard: `smash` — warianty z soundTag(ingame,"CS_CREATE_PARTICLE_SMASH_BARREL_OUTSIDE_01") dekodowane przy starcie; `smash(vol)` gra losowy. WalkActivity przy rozbiciu beczki gra smash zamiast kroku WOOD (krok WOOD zostaje jako fallback). Log `barrel smash sound=`.
- Huawei: `sounds clips=145 smash=9`; barrel_test: attack broke 661 MESH_BARREL_SMASHABLE_01 → `barrel smash sound=SMASH_BARREL`. Brzmienie NIE sprawdzone na ucho. quest_test → GIFT_DELIVERED, 7× arrived; verify-device PASS.
- Otwarte: sam efekt cząsteczkowy PARTICLE_SMASH_BARREL_OUTSIDE_01 (odłamki), zawartość beczek.

## Krok 121 (Claude 2026-12-06/07): odłamki rozbitej beczki, siatki kind 4, naprawa testu Codexa
- Siatki odłamków w graphics.big: MESH_WOOD_SPLINTER_01, MESH_WOOD_PLANK_01 — MBANK kind 4 (152 siatek tego typu: liście, odłamki, MESH_BARREL_WOOD_*). Tagi efektów w Ingame.lug: PARTICLE_SMASH_BARREL_OUTSIDE_01 / _CRATE_01 / _DOOR_01 / _LOGS_01.
- native/mesh.hpp: kind 4 akceptowany w loadStaticMesh (ten sam kontener; pozycje/normalne float, stride 36 obsługiwany). Prymitywy z reps>1 (niesk.): vb=stride·vc·reps, ib=2·ic·reps, trójkąty = lista tc od 0 (jak reference fable_core `emit(tc,0,False)`); `StaticPrimitive.repeat`.
- native: JNI `loadDebris(fd,name)` (jak loadHero: po populacji, przed materiałami → tekstury z textures.big); debrisGpu: tylko PIERWSZA kopia (trójkąty o indeksach < n/repeat), wyśrodkowana i przeskalowana do 0.45 m najdłuższego boku (jednostki kind 4 nieustalone; bez tego odłamki miały kilka metrów, a wszystkie kopie ×10 dawały ~200 tys. trójkątów). Symulacja: 10 kawałków z breakInstance, rozrzut 1.2–3.4 m/s, wyrzut 1.5–4 m/s w górę, grawitacja, obrót, lądowanie na wysokości beczki, znikanie (skalowanie) po 2.5–4 s. Własna prosta symulacja, NIE efekt cząsteczkowy silnika.
- Zrzuty: build/shots/debris-2.png (beczka znikła, odłamek przy stopach bohatera); debris-3.png — kamera rozmowy, odłamki poza kadrem. Wygląd tylko częściowo zweryfikowany.
- Codex tools/check_npc_walker_callbacks.py nie kompilował się od kroku 112 (stub NativeScene bez collideMove/blockedGrid/actorPositions/collisionRevision) i zakładał synchroniczny start chodu (od 113 plan jest asynchroniczny). Uzupełniono stub, dodano NpcWalker.planning() i settle() w teście → PASS. Uruchomienie: python -I tools/check_npc_walker_callbacks.py "C:/Program Files/Eclipse Adoptium/jdk-21.0.13.9-hotspot/bin/javac.exe".
- Huawei: barrel_test — debris załadowane, beczka rozbita; quest_test → GIFT_DELIVERED, 7× arrived, 37–60 FPS; verify-device PASS.
- Otwarte: dokładny wygląd/ilość odłamków jak w oryginale (parametry efektu nieodczytane), przycinek przy ponownym uploadzie batcha po rozbiciu (istniał od kroku 43).

## Krok 122 (Claude, 2026-12-07): bez przycinki po rozbiciu beczki + zapis co klatkę
- native/scene-jni.cpp: budowa geometrii batcha wydzielona do buildBatchGroups(only); StaticGroup pamięta komórkę 64 m (cx,cy). Nowe hideInstance(i): gdy tekstury batcha są już na GPU, rozbicie beczki oznacza tylko jej komórkę (batchCellsDirty) i draw() woła rebuildBatchCells() — usuwa i odbudowuje grupy tej komórki. Wcześniej breakInstance ustawiało batchDirty → pełny uploadBatch (ponowne tekstury, bohater, aktorzy, odłamki, i teren) — przycinka od kroku 43. Log: "batch cell rebuild cells=1 groups=213->213 ms=18.2" na Huawei. restoreBrokenBarrels / sekcje świata nadal robią pełny upload (do zrobienia: applyWorldSections też można by robić per komórka).
- WalkActivity: zapis stanu był wykonywany CO KLATKĘ podczas chodzenia NPC (scene.runtimeActorRevision rośnie przy każdym ruchu aktora od kroku 112) — ~15 ms w wątku GL na klatkę, 777 zapisów w 90 s testu. Teraz runtime revision nie jest częścią klucza stanu: zmiana questu/beczek/drzwi/sekcji/godziny = zapis od razu, sam ruch NPC = najwyżej co 2 s, plus stary zapis co 15 s.
- Huawei: barrel_test OK (1 komórka, 18 ms); quest_test → GIFT_DELIVERED, 18 zapisów zamiast setek, 8× arrived, 42–58 FPS; verify-device PASS. Uwaga: quest_test potrzebuje >200 s logcatu (użyj ~340 s).

## Rozpoznanie 123 (Claude, 2026-12-07): zawartość beczki — tylko analiza, bez kodu
- OBJECT_BARREL_BREAKABLE (global 3684): Health 1.0, MinHealth -0.1, OnDeathObject=0 (brak obiektu po śmierci), Damageable/IsVulnerableToMelee, GroupDef 7439, Material 2771, GameStatePersisted.
- 8 triplet referencji (hash, idx, cls): idx 9132/9134/9135 cls 285, 9164 cls 302, 9270–9273 cls 348. Indeksy > 8887 (ostatni globalny w names.bin) → wskazują poza zwykłą tablicę definicji (prawdopodobnie bloki komponentów / CTC). 9 rekordów komponentów (po 9 B) nadal nieodczytanych.
- Wniosek: ewentualny łup beczki siedzi w komponentach/referencjach — wymaga RE wiązania referencji (tools/object_definition.py: "Reference triplets and component records remain opaque"). Nie zgadywano łupu.
- Odrzucone: per-komórkowa przebudowa dla applyWorldSections — w quest_test sekcje nie zmieniają się ani razu, zysk zerowy na teraz.

## Rozpoznanie 124 (Claude, 2026-12-07): komponenty beczki odczytane — beczka nie ma łupu
- Triplety referencji obiektu = (tag(nazwa klasy komponentu), globalny indeks definicji komponentu, ?). game.bin ma 14761 wpisów; names.bin nazywa tylko 8888 — indeksy >8887 to NIENAZWANE definicje komponentów (te same payloady 0x010001 + [tag(pole), wartość]...).
- Technika: wyciągnąć identyfikatory ASCII z Fable.exe (32180), policzyć tools.make_engine_policy_fixtures.tag() i dopasować 4-bajtowe słowa w payloadzie. Klasy komponentów znajdują się w 100%, nazwy pól komponentów tylko częściowo (większości nie ma jako napisów w exe).
- OBJECT_BARREL_BREAKABLE: CVillageMemberDef→9273, CPhysicsDef→9164 (ma AirResistance), CTargetingDef→9270, CHitLocationsDef→9134, CActionUseDef→9132, CSmashableDef→9272, CEntitySoundDef→9135 (FIRE_DEFAULT), COccupiableDef→9271.
- CSmashableDef 9272: [tag 0x355df23f]=1 (bool), ReplacementObject=0, [tag 0x2530ac2f]=224 (224 to NIE jest referencja do definicji — global 224 = NULLDEF_CCombatAbility…; prawdopodobnie enum/id efektu).
- Wniosek: beczka nie ma obiektu zastępczego ani OnDeathObject → w tej wersji nic z niej nie wypada. Port robi to samo (nic nie wypada) — zgodne z danymi, brak zmian w kodzie.

## Krok 125 (Claude, 2026-12-07): łańcuch ciosów bez broni
- WalkActivity: HERO_CLIPS 4/5 = ANIM_HERO_UNARMED_STRIKE_LEFT_2_2 (0.7 s), ANIM_HERO_UNARMED_STRIKE_RIGHT_2_3 (0.83 s); w graphics.big są też _2_1.._2_3 dla obu stron, kopnięcia KICK_* i BLOCK_*. Nazewnictwo _2_1/_2_2/_2_3 potraktowane jako kolejne ciosy kombinacji — ZAŁOŻENIE, tabele COMBAT_SEQUENCE silnika nieodczytane.
- attackClip (3..5) + comboQueued: kliknięcie „Uderz” po klatce trafienia (40%) bieżącego ciosu kolejkuje następny; po końcu klipu startuje 3→4→5→3. Kliknięcie przed trafieniem jest ignorowane, bez klikania wraca do idle jak dawniej.
- Hook combo_test: bohater przy NOVI_Bully, start ciosu i klikanie w trakcie (ignoruje talkBusy, bo reakcja łobuza mówi). Huawei: "attack combo …LEFT_2_2", "…RIGHT_2_3", 3 trafienia, "combo_test reached third strike"; zrzuty build/shots/combo-strip.png (pozy poprawne).
- Otwarte: kopnięcie (osobny przycisk/gest), blok, HP i kontratak łobuza.
- verify-device: 1. próba FAIL (arm64 instrumentation: "Separate metric window for selected FPS" — test RuntimeMetrics, niezwiązany z walką, wygląda na niestabilny), 2. próba PASS. check_npc_walker_callbacks PASS.

## Krok 126 (Claude, 2026-12-07): kopnięcie
- WalkActivity: HERO_CLIPS[6] = ANIM_HERO_UNARMED_KICK_RIGHT_2_1 (1.03 s). Przycisk „Kopnij” nad „Uderz” (margines dół 480). Ten sam attackFrame/strike (trafienie przy 40% klipu, zasięg 1.8 m, ±60°), bez kombinacji (combo tylko dla 3..5). Log "kick start"/"kick hit".
- Hook kick_test (dzieli ścieżkę z combo_test): bohater przy łobuzie, jedno kopnięcie. Huawei: "kick hit actor=26 … NOVI_Bully"; zrzuty build/shots/kick-strip.png (przycisk widoczny; sama poza kopnięcia nie trafiła w zrzut).
- Otwarte: moc/odrzut kopnięcia vs cios (silnik ma osobne dane walki — nieodczytane), blok, HP, kontratak.

## Krok 127 (Claude, 2026-12-07): blok (przytrzymanie)
- WalkActivity: HERO_CLIPS[7] = ANIM_HERO_UNARMED_COMBAT_BLOCK_IDLE_01 (1.17 s, pętla). Przycisk „Blok” nad „Kopnij” (margines 608), OnTouchListener: DOWN → blockHeld, UP/CANCEL → puszczenie. W bloku: brak ruchu (gs=0, stick=0), klip 7 zapętlony (wyłączony z przycinania klipów ataku 3..6), atak/kopnięcie w trakcie bloku nadal możliwe (blok wraca po ataku).
- Hook block_hold_test: blok trzymany cały czas. Huawei: zrzut build/shots/block-1.png — postawa gardy poprawna, 44.6 FPS.
- Blok jeszcze niczego nie chroni — brak HP i ataków NPC na bohatera (następny krok: kontratak łobuza + HP, blok redukuje obrażenia).

## Krok 128 (Claude, 2026-12-07): łobuz oddaje, HP bohatera, blok chroni
- WalkActivity.bullyFrame: po pierwszym trafieniu łobuza (quest.bullyHits>=1, !bullyScared), gdy bohater ≤1.8 m i nie trwa rozmowa, co 1.5–2.5 s po końcu klipu łobuz gra ANIM_VILLAGER_BOY_PUNCH_ANOTHER_BOY_RIGHT_01 (1.63 s, actorReact + faceActor). Przy 45% klipu: jeśli bohater ≤2.2 m — z blokiem: ANIM_HERO_UNARMED_COMBAT_BLOCK_RIGHT_01 (klip 9), bez obrażeń; bez bloku: −15 HP, ANIM_HERO_FRONT_HIT (klip 8, 0.7 s), przerywa atak bohatera.
- HP 100, regeneracja 5/s po 3 s bez ciosu, minimum 1 (dziecko w prologu nie ginie — ZAŁOŻENIE). HUD pokazuje "HP n" gdy < 100. Czasy/obrażenia/zasięgi WYBRANE, tabele COMBAT_* silnika nieodczytane. HP nie jest zapisywane w save.
- Hook fight_test: cios w łobuza, 10 s bez bloku, 8 s z blokiem, potem bez. Huawei: 85→74 (trafienia), 3× "blocked" (HP rośnie z regeneracji), potem do 1 i trzyma 1. Zrzuty build/shots/fight-strip.png — łobuz z wyciągniętą ręką, HP w HUD.
- Regresja: quest_test → BULLY_BEATEN (łobuz trafił bohatera 1×) i GIFT_DELIVERED, 43–58 FPS; verify-device PASS.

## Krok 129 (Claude, 2026-12-07): powalenie bohatera zamiast podłogi HP
- WalkActivity.bullyFrame: cios, po którym HP spadłoby poniżej 1, powala bohatera: ANIM_HERO_BACK_KNOCKDOWN_GETHIT_1_1 (klip 10, 0.63 s) → ANIM_HERO_BACK_KNOCKED_OUT_IDLE_01 (klip 12, pętla, 1.5 s leżenia) → ANIM_HERO_BACK_KNOCKDOWN_RECOVER_1_1 (klip 11, 1.47 s). HP ustawiane na 30, łobuz odczekuje 6 s. Podczas całej sekwencji brak ruchu/ataku (mechanizm hurtLeft/hurtClip z kroku 128).
- Huawei fight_test: dwa powalenia w ~80 s ("hero knocked down", "hero get up"); zrzuty build/shots/knock-strip.png — bohater leży, łobuz stoi nad nim; potem wstaje. verify-device PASS.
- Wartości (HP 30 po wstaniu, 1.5 s leżenia, 6 s przerwy) WYBRANE.

## Krok 130 (Claude, 2026-12-07): dźwięki walki z Ingame.lug
- SoundBoard.FX + fx(name,vol): tagi kryteriów silnika: swing=SI_HERO_CHILD;SE_UNARMED_SWING (7 wariantów), kick=SI_HERO_CHILD;SE_KICK (9), impact=SE_COLLISION;MATERIAL_FLESH_HUMAN;MATERIAL_FLESH_HUMAN (11), block=SE_COLLISION;MATERIAL_FLESH_HUMAN_DEFENSE (11), hurt=SI_HERO_CHILD;SE_HIT (10), fall=SI_HERO_CHILD;SE_FALL_TO_GROUND (4). Tagi znalezione grepem w data/Sound/Ingame.lug.
- WalkActivity: swing przy starcie ciosu (też w kombinacji), kick przy kopnięciu, impact przy trafieniu NPC przez bohatera i przy ciosie łobuza, hurt (50% szans) przy trafieniu bohatera, block przy zablokowanym ciosie, impact+fall przy powaleniu. Dobór zdarzeń→tagów to ZAŁOŻENIE (silnik wiąże dźwięki przez dane animacji/combat, nieodczytane).
- Huawei fight_test: "sounds clips=197 swing=7 kick=9 impact=11 block=11 hurt=10 fall=4", bez błędów odtwarzania; wczytanie dźwięków 4.0→5.3 s (wątek ładowania). Odsłuch NIEZWERYFIKOWANY. verify-device PASS.

## Krok 131 (Claude, 2026-12-07): odrzut trafionego NPC
- WalkActivity.knocks/knockFrame: trafiony NPC (z klipem reakcji, nie zwierzęta) jest odsuwany od bohatera: cios 0.35 m, kopnięcie 0.8 m, w 0.3 s, collideMove (r 0.35) + groundHeight, twarzą do bohatera. Log "knockback done". Odległości WYBRANE.
- Huawei: kick_test — łobuz odsunięty po kopnięciu; quest_test → BULLY_BEATEN, GOT_TEDDY, GIFT_DELIVERED, 3 odrzuty, 42–57 FPS; verify-device PASS.
- Uwaga: po kopnięciu łobuz bywa >1.8 m od bohatera, więc nie oddaje, dopóki bohater nie podejdzie (zamierzone).

## Krok 132 (Claude, 2026-12-07): menu pauzy (roadmapa tydz. 48)
- WalkActivity: przycisk „II” (prawy górny róg) i systemowy Wstecz → setPaused(true): GLSurfaceView RENDERMODE_WHEN_DIRTY (brak klatek = symulacja, NPC, zadanie stoją), pauza ambientu i głosu, półprzezroczysta nakładka „Pauza” z Wznów / Zapisz / Wyjdź. Wznów: RENDERMODE_CONTINUOUSLY + resumeClock (dt po wznowieniu = 0, bez skoku). Zapisz: forceSave + requestRender → zapis w jednej klatce z dt=0 (log "save forced (pause menu)"). Wyjdź: wymuszony zapis i finish() po 300 ms → MainActivity. Wstecz w pauzie = Wznów.
- Huawei (tapy adb): pause on → save forced → pause off → pause on → exit → MainActivity wznowione; zrzut build/shots/pause-1.png. verify-device PASS.
- Ograniczenie: timery oparte na System.nanoTime (scriptNextAt, subtitleUntil, talkCamUntil, bullyNextAt…) biegną w czasie pauzy — po długiej pauzie bieżąca kwestia dialogu może zostać od razu zakończona. Do poprawy: przesunięcie tych timerów o czas pauzy.

## Krok 133 (Claude, 2026-12-07): zegar gry zatrzymuje się w pauzie
- WalkActivity.gameClock() = System.nanoTime() − pausedTotal − (trwająca pauza). Klatka używa now=gameClock(), więc wszystkie timery oparte na now (kwestie dialogu, napisy, kamera rozmowy, ciosy łobuza, pilnowanie beczek) stoją w pauzie. setPaused zapisuje pausedSince / dolicza pausedTotal; onCreate domyka pauzę przerwaną wyjściem. BirthdayQuest.watchStart (callback poza klatką) też używa gameClock() zamiast System.nanoTime().
- Huawei: pauza 12.8 s w trakcie TEXT_QST_048_FATHER_INTRO_10 (1.05 s audio + 0.5 s) — następna kwestia 0.25 s po wznowieniu (łącznie 1.55 s czasu gry, jak bez pauzy). Usuwa ograniczenie z kroku 132.
- Regresja: quest_test → BARREL_WATCH_ARRIVED, GOOD_DEED_BARREL_WATCHED (gameClock w watchStart działa), GIFT_DELIVERED, 43–58 FPS; verify-device PASS.

## Krok 134 (Claude, 2026-12-07): import danych gry bez ADB (roadmapa tydz. 50)
- MainActivity: REQUIRED = 17 plików, których używa spacer (graphics/pc/frontend.big, textures.big, graphics.big, Levels/FinalAlbion.wad/.wld, CompiledDefs/names|game|script.bin, LightingTable/lighting_colours.tga, lang/English/text.big, Dialogue.lut, dialogue.big, ScriptDialogue.lut, Defs/dialoguesnds.bin, scriptdialoguesnds.bin, Sound/village.lug, Ingame.lug; ~1.4 GB). Przycisk „Importuj dane: wybierz folder Fable” (ACTION_OPEN_DOCUMENT_TREE) → importTree: akceptuje katalog instalacji (szuka podfolderu data) lub sam data, nazwy bez rozróżniania wielkości liter, pomija pliki o tym samym rozmiarze, sprawdza wolne miejsce (+200 MiB zapasu), kopiuje do .part i zmienia nazwę po weryfikacji rozmiaru, postęp co 32 MiB. Na starcie menu pokazuje stan danych, „Spacer” jest wyłączony, dopóki brakuje plików. Zapamiętany folder nie jest już skanowany przy starcie.
- Huawei: dane skopiowane na kartę SD (/storage/SDCARD-ID/FableImport, potem usunięte), z aplikacji usunięto 2 pliki → menu: Spacer wyłączony → wybór folderu w DocumentsUI (Karta SD → FableImport → Zezwól) → "import lighting_colours.tga 12014", "import village.lug 3615140", "missing=0", Spacer włączony (build/shots/import-3.png). verify-device PASS.
- Niezweryfikowane: pełny import 1.4 GB od zera (czas, przerwanie w trakcie — .part zostaje i jest nadpisywany przy następnej próbie).

## Krok 135 (Claude, 2026-12-07): pełny import od zera + przerwanie — zweryfikowane
- Huawei: dane (1.4 GB) skopiowane na kartę SD /storage/SDCARD-ID/FableImport, folder Fable/data aplikacji usunięty w całości. Import przez DocumentsUI, force-stop po ~25 s: frontend.big kompletny, textures.big.part 515 MB. Ponowne uruchomienie: menu „Brak danych”, ponowny import → 16 plików skopiowanych (frontend.big pominięty), textures.big.part nadpisany, "import done missing=0", 0 plików .part, 78 s (~18–20 MB/s z karty SD).
- Na świeżo zaimportowanych danych: quest_test → GIFT_DELIVERED, 43–58 FPS. Folder testowy z karty SD usunięty.
- Uwaga: wznowienie zaczyna przerwany plik od zera (bez dopisywania do .part).

## Krok 136 (Claude, 2026-12-07): 3 kolejne przejścia + profil wąskiego gardła (roadmapa tydz. 51)
- 3× quest_test pod rząd (świeży save): każde → GIFT_DELIVERED, 0 FATAL. FPS okien: 57.9–58.3 / 46.4–47.5 / ~51 / ~52 / ~49.5 / ~50 / ~54 / 42.5–43.4 / ~51 / ~57 — powtarzalne co do 1 FPS.
- WalkActivity: profil per okno perf (log "prof frames=… walker= quest= draw= tri= draw_calls= culled="), CPU wątku GL mierzone nanoTime wokół walker.tick, questFrame, scene.draw.
- Wynik: walker ≤0.29 ms, quest ≤0.75 ms — pomijalne. Wąskie gardło = scene.draw: najwolniejsze okno (42.5 FPS, pilnowanie beczek / kłótnia przy rynku) 19.7 ms, 341 535 trójkątów, 388 draw calli, tylko 75 odciętych; szybkie okna 120–165 tys. trójkątów, 130–163 draw calli, 14.5–16 ms. Koszt rośnie z liczbą widocznych trójkątów/wywołań (GPU Mali + submit).
- Następny krok (propozycja): odcinanie odległościowe per obiekt wg RenderFadeDistance z definicji (beczka 45 m) — dziś batch grupuje komórki 64 m, więc drobne obiekty z daleka są rysowane razem z budynkami.

## Krok 137 (Claude, 2026-12-07): odcinanie odległościowe wg RenderFadeDistance — rynek 42.5 → 57.9 FPS
- native: object-definition.hpp objectFadeDistance(); PlacedStaticBatch::Instance.fade = RenderFadeDistance definicji OBJECT (BUILDING = 0, nigdy). buildBatchGroups: klucz grupy + fade (zaokrąglony, 0 gdy ≤0 lub ≥150 m) + podkomórka 16 m dla obiektów z fade (komórka 64 m zostaje do przebudowy po rozbiciu beczki). Rysowanie: grupa z fade pomijana, gdy odległość od cameraEye do jej sfery (minus promień) > fade. Log "batch groups=430 fading=407 fades=26m:129 45m:185 64m:90 110m:3" (było 213 grup).
- Huawei quest_test (profil z kroku 136), przed → po: najwolniejsze okno 42.5 → 57.9 FPS (341 tys. → 192 tys. trójkątów, 388 → 276 draw calli), wszystkie okna 57.6–59.2 FPS, draw 14.0–14.7 ms; GIFT_DELIVERED. verify-device PASS.
- Wizualnie (build/shots/fade-strip.png): budynki, płoty, NPC w oddali obecne. Twarde odcięcie (bez przenikania alfą jak prawdopodobnie w oryginale) — możliwe „wyskakiwanie” drobnych obiektów na 26/45 m; niezweryfikowane w ruchu.
- Poprawka po verify-device: testy Codexa (NativePlacedSceneChecks) wymagają, by zwykłe odcinanie nie zmieniało obrazu i by batch miał mniej draw calli niż instancji. Dlatego odcinanie wg fade jest OPT-IN: NativeScene.setFadeCulling(boolean) (JNI, zmiana → batchDirty), domyślnie false; podział na fade/podkomórki 16 m tylko gdy włączone. WalkActivity włącza je przed pierwszym draw. verify-device PASS (wcześniej jednorazowo niestabilny "Separate metric window for selected FPS").
- Końcowo (opt-in): quest_test → GIFT_DELIVERED, wszystkie okna 57.6–59.4 FPS, batch groups=430 fading=407.

## Krok 138 (Claude, 2026-12-07): płynne zanikanie (dithering) zamiast wyskakiwania
- native materialProgram: uniform `keep` (0..1); gdy <1, piksel odrzucany wg hasza gl_FragCoord (screen-door). W pętli batcha: d = odległość kamery do sfery grupy − promień; w paśmie ostatnich max(3 m, 15% fade) keep = (fade−d)/pasmo, poza fade grupa odcięta jak w kroku 137. keep ustawiany tylko przy zmianie, resetowany do 1 przed/po pętli i po linkowaniu (inne ścieżki rysują z keep=1). Bez blendingu/sortowania; discard już był w shaderze (cutout), więc bez nowej utraty early-Z.
- Huawei quest_test: wszystkie okna 57.2–59.2 FPS, draw 14.0–14.8 ms (jak w 137), GIFT_DELIVERED; verify-device PASS. Zrzuty build/shots/dither-1.png / dither-zoom.png — przy renderze 640×360 przejście niewidoczne na pojedynczym zrzucie; efekt w ruchu NIEZWERYFIKOWANY wzrokowo. Przybliżenie, nie oryginalny mechanizm zanikania silnika (nieodczytany).

## Krok 139 (Claude, 2026-12-07): odbiór tygodnia 52 — start, przerwanie, wznowienie z zapisu, ukończenie
- WalkActivity: hook quest_resume — wczytuje save (quest_test go pomija) i prowadzi ten sam plan przejścia.
- Huawei: quest_test od zera, force-stop po ~125 s (zdarzenia: FATHER_INTRO_START QUEST_START TRADER_MET THERESA_MET AFFAIR_WIFE_ASKS), ponowne uruchomienie z quest_resume: "save load .json:ok", kontynuacja od AFFAIR_WIFE_ASKS (powtórna rozmowa z żoną emituje zdarzenie jeszcze raz, ale stan affair=1 bez zmian) → … REWARD (1×, gold=3) → SWEETS_BOUGHT → GIFT_DELIVERED.
- Razem z krokami 134–138: import danych bez ADB, menu pauzy/zapisu, 3 kolejne przejścia, profil i 57–59 FPS — kryteria tygodni 48–52 roadmapy dla prologu Oakvale spełnione na Huawei (automatycznie; ręczne przejście dotykiem przez człowieka nadal do potwierdzenia).

## Krok 140 (Claude, 2026-12-08): uproszczone odtwarzanie outro CS_OAKVALE_INTRO_THERESA

- Nowy `OutroPlayer.java`. Gdy `quest.outroRequested && !complete`, WalkActivity wykonuje tablicę Macro sceny (134 polecenia ze `script.bin` użytkownika).
- Obsługiwane polecenia:
  - FadeOut/FadeIn (CutsceneScreenFade)
  - GamePause (czas)
  - InteractiveSpeak: głos, napis i lipsync Theresy; pozostali mówią bez lipsync, a log zawiera "lipsync failed: Invalid actor index" (nieszkodliwe)
  - WaitActiveDialog
  - Teleport HERO/Theresa na markery MK_OIF_*
- Pozostałe polecenia są pomijane i liczone: Create bandytów i wieśniaków, UseCamera, animacje, RunTo/WalkTo, PlayMusic, SetDoorOpen i inne. To wciąż luka względem oryginalnego interpretera.
- Po zakończeniu sceny: `complete=true`, wymuszony zapis, napis „Koniec prologu…”, a HUD pokazuje „Prolog ukończony”. Film XMV nie jest odtwarzany.
- Hook testowy: plan quest_test/quest_resume kończy się krokiem `GOTO_OUTRO` (teleport do M_TriggerOutro, gdy sweets==2).
- Huawei (quest_resume z zapisu po GIFT_DELIVERED):
  - OUTRO_REQUESTED, potem OUTRO_START commands=134, potem `OUTRO_DONE executed=47 skipped=87 total=134` (około 30 s).
  - Wszystkie markery MK_OIF_* się rozwiązały.
  - Po restarcie aplikacji outro się nie powtarza, a HUD pokazuje „Prolog ukończony”. FPS 56–60.
- Uwaga: na tym PC jest podpięte drugie urządzenie adb (DEVICE_SERIAL), więc używaj `ANDROID_SERIAL=DEVICE_SERIAL`.
- Nie uruchomiono ponownie verify-device: zmiana dotyczy tylko warstwy Java walk/quest.
- Następne kroki: Create/RunTo dla bandytów (aktorzy runtime), UseCamera CAM_OIF_*, animacje CS_* bohatera.

## Krok 141 (Claude, 2026-12-08): outro — tworzenie postaci (bandyci, wieśniacy), ruch i usuwanie

- `native/creatures.hpp`:
  - Wczytywanie rodzaju stworzenia wydzielono do lambdy `kindFor(definition)`.
  - Nowy parametr `templates`: dla definicji bez spawnu w poziomie dodawany jest ukryty spawn-wzorzec `template:<DEF>` (limbo=true, drawable=false). Dzięki niemu `spawnLoadedCreature` ma wygląd do skopiowania.
- `scene-jni.cpp`: pole `Scene::creatureTemplates` i JNI `setCreatureTemplates("A;B;…")`. Wywołanie musi nastąpić przed `loadCreatures`.
- WalkActivity ustawia wzorce: CREATURE_BANDIT_GRUNT, CREATURE_BANDIT_ARCHER, CREATURE_BS_VILLAGER_MALE i CREATURE_BS_VILLAGER_FEMALE. Liczba tekstur rośnie z 284 do 303, a wczytywanie stworzeń trwa około 2,2 s.
- OutroPlayer obsługuje:
  - Create: `spawnLoadedCreature` w sekcji Q_NewOakValeIntro; mapa tag → aktor runtime.
  - Remove: ukrycie aktora.
  - RemoveExtras FALSE: ukrycie wszystkich stworzonych aktorów.
  - RunTo/WalkTo: NpcWalker do markera.
  - Teleport i InteractiveSpeak dla stworzonych aktorów, więc lipsync działa też u bandytów i wieśniaków.
- Huawei, pełny quest_test od zera:
  - Wszystkie 9 Create się udało (SCARED, ARCHER, LADY, BANB1–4, BAN1, BAN2).
  - `OUTRO_DONE executed=82 skipped=52 total=134` (krok 140: 47).
  - 50 FPS w trakcie napadu.
  - Restart po outro wczytuje zapis z ukrytymi aktorami runtime bez błędu, a outro się nie powtarza.
- Ograniczenie: kamera dalej podąża za bohaterem, więc napad za płotem słabo widać.
- Pozostałe pominięte polecenia: UseCamera/NoLoadUseCamera (CAM_OIF_*), animacje (PlayAnimation/PlayLoopingAnim/PlayCombatAnim), PlayMusic, SetDoorOpen, ClearCommands, SetPushable.
- Następne kroki: kamera skryptowa CAM_OIF_* (Codex ma NativeScriptedCameraPoint i wyrocznie kamery), potem animacje CS_*.

## Krok 142 (Claude, 2026-12-08): outro — kamera skryptowa CAM_OIF_*

- OutroPlayer obsługuje UseCamera i NoLoadUseCamera.
- Host w WalkActivity:
  - `scene.scriptedCameraPoint(name)` → `evaluateVectors(parentWorldPosition, null, null)`.
  - Wynik ma 15 wartości (CoordBase, kierunki start/koniec, pozycje start/koniec) plus TransitionTime.
  - W pętli renderu nadpisuje oko i cel kamery: interpolacja start→koniec ze smoothstep, cel = oko + kierunek × 5 m. Działa po kamerze rozmowy, więc ma pierwszeństwo.
  - Po OUTRO_DONE kamera wraca do bohatera.
- Kamera nie przejmuje jeszcze FOV: wszystkie ujęcia mają 72°, a walk używa własnego.
- Wszystkie ujęcia mają flags=40 (BASE_RELATIVE_TO_PARENT|SELF_TERMINATE) i t=0, czyli są statyczne.
- Nowy hook `outro_test`: po wczytaniu zapisu z sweets==2 ustawia `complete=false` i `outroRequested=true`, więc outro startuje od razu (zamiast około 6 min quest_test).
- Huawei:
  - Działa 8 z 11 ujęć (SHOT1, 2NEW, 4NEW, 4CNEW, 5NEW, 7NEW, 9, 10).
  - SHOT3, SHOT6 i SHOT8 nie zwracają punktu (`scriptedCameraPoint`==null), prawdopodobnie przez nieaktywną sekcję lub inną nazwę. Do sprawdzenia.
  - `OUTRO_DONE executed=90 skipped=44`. FPS 30–60 (chwilowo 30 przy bliskich ujęciach z dużą liczbą postaci).
  - Zrzuty: `docs/evidence/week-142-outro-cameras.png`.
- Znane problemy:
  - Bohater stoi i zasłania późne ujęcia (brak animacji CS_*: kucanie, skok przez płot, chowanie się).
  - HUD i przyciski są widoczne w trakcie sceny.
  - Brak FOV z kamery.
- Następne kroki: ukrycie HUD w scenie, animacje PlayAnimation/PlayLoopingAnim/PlayCombatAnim dla bohatera i NPC, brakujące 3 kamery.

## Krok 143 (Claude, 2026-12-08): outro — ukryty HUD, blokada sterowania, animacje scen

- **Tryb kinowy.** `cinematic(true)` przy OUTRO_START ustawia alpha=0 dla wszystkich widoków root poza GLSurfaceView, napisami i warstwą fade. `endCamera()` przywraca ten stan. W trakcie outro `onTouch` ignoruje dotyk.
- **Animacje.** PlayAnimation, WaitPlayAnimation, PlayCombatAnim(ation) → `animate(tag,name,false)`; PlayLoopingAnim(ation) → loop.
- **Resolver aliasów** (nazwy w scenie to aliasy, a bank graphics.big ma pełne nazwy). Typ postaci:
  - HERO → YOUNG_HERO
  - Theresa → YOUNG_SISTER
  - inni według actorName: BANDIT, VILLAGER_FEMALE albo VILLAGER_MALE
- **Kandydaci** na pełną nazwę:
  - `CS_OAKVALE_x` → `CS_OAKVALE_INTROFEET_<T>_x` lub `..._x_BEHIND`
  - `CS_x` → `CS_OAKVALE_INTROFEET_<T>_x` lub `...x V`
  - `ST_x` → `ANIM_<T>_x` lub `ANIM_<T>_x_01`
  - dla bohatera dodatkowo `ANIM_HERO_x`, potem sama nazwa
- **Wykonanie.**
  - NPC: `actorReact`/`actorLoop` (graphics.big otwierany przy wywołaniu).
  - Bohater: `loadHeroAnimation` z cache. Pola `heroOv`/`heroOvTime` nadpisują klip bohatera po normalnym wyborze animacji. Pętla działa modulo, klip jednorazowy zatrzymuje się na końcu.
- **Huawei (`outro_test`).**
  - Rozwiązano 21 animacji.
  - Nierozwiązane: HERO `CS_LOOKS_AT_VILLAGER_SCARED_JUMP`, `ST_DEAD`, `STANDARD_DEAD`, `ST_OPINION_FEAR_IDLE_COWERING`, `TURNING_C90`, `STRIKE_LONG_FRONT`, `SCRIPT_SHOUT`.
  - `OUTRO_DONE executed=109 skipped=25 total=134`.
  - Zrzuty: `docs/evidence/week-143-outro-animations.png` (bohater przy płocie, Theresa, bandyci w tle, bez HUD).
- **Pozostało (25 poleceń):** 3 kamery (SHOT3/6/8), 7 animacji powyżej, PlayMusic, SetDoorOpen, ClearCommands, SetPushable, CameraPause/DoCameraPreloading/DoScriptFrame/StartTimeCode/EnableSounds i RegisterActor.

## Krok 144 (Claude, 2026-12-08): outro — kamery spline, zastępcze animacje, muzyka, brama

- **Kamery spline.**
  - CAM_OIF_SHOT3, SHOT6 i SHOT8 to `CAMERA_POINT_SCRIPTED_SPLINE`. Loader obsługiwał tylko `CAMERA_POINT_SCRIPTED`.
  - Uwaga: SHOT8 ma spline o tej nazwie (16 klatek kluczowych), obok osobnego punktu `CAM_OIF_SHOT8TEMP`.
  - `placements.hpp` zbiera pola `CTCCameraPointScriptedSpline` do `PlacementRecord::splineFields`.
  - Nowy JNI `NativeScene.splineCamera(script)` zwraca `{world xyz, TimeToPlay, n, n×(pos offset xyz, LookDirection xyz, Duration, PauseTime)}`.
  - Pozycje klatek to przesunięcia od pozycji obiektu (UsingRelativeCoords FALSE).
  - WalkActivity: Catmull-Rom po pozycjach i kierunkach; klatka i trwa PauseTime+Duration. Tension, FOV (0.2) i RollAngle są ignorowane.
- **Zastępcze animacje** dla aliasów bez klipu o tej nazwie w banku. To wybór wizualny, nie mapowanie silnika (do zweryfikowania w CAnimationDef/aliasach):
  - `LOOKS_AT_VILLAGER_SCARED_JUMP` → `..._SCARED_SURPRISED`
  - `DEAD`/`STANDARD_DEAD` → `ANIM_<T>_DECAPITATED_DEAD_POSE_01` lub `ANIM_<T>_DECAPITATED_03` (nazwy kończące się na DEAD grają w pętli)
  - `OPINION_FEAR_IDLE_COWERING` → `FEAR_IDLE_01`
  - `TURNING_C90` → `TURN_90_RIGHT_01`
  - `STRIKE_LONG_FRONT` → `ATTACK_RIGHT_1`
  - `SCRIPT_SHOUT` → `TAUNTING_01`
- **Muzyka.** PlayMusic `MUSIC_SET_CUTSCENE_X` odtwarza opcjonalny `Data/Sound/CUTSCENE-X.ogg` przez MediaPlayer. Mapowanie nazwy jest heurystyczne. Muzyka zatrzymuje się w onDestroy.
  - Na Huawei wgrano `CUTSCENE-Feet.ogg` (534 KB, oryginalny plik użytkownika). Nie ma go na liście REQUIRED w MainActivity, więc import SAF go nie kopiuje. Bez pliku polecenie jest pomijane.
- **Brama.** SetDoorOpen używa `scene.setLoadedDoorOpen(name,open)`. NOVI_BlockingGate otwiera się i zostaje otwarta w zapisie (doors=[184…]).
- **Huawei (`outro_test`):**
  - Wszystkie animacje i wszystkie 11 kamer rozwiązane, muzyka gra.
  - `OUTRO_DONE executed=121 skipped=13 total=134`.
  - Pominięte są tylko polecenia techniczne: CameraPause, DoCameraPreloading, DoScriptFrame×3, StartTimeCode, EnableSounds, ClearCommands×3, SetPushable, RegisterActor, RemoveExtras TRUE.
  - Zrzuty: `docs/evidence/week-144-outro-spline-cameras.png`.
- **Następne kroki:** dodać CUTSCENE-Feet.ogg jako opcjonalny plik importu, przejść do części po outro (sekcja po ataku / film XMV), uruchomić verify-device.

## Krok 145 (Claude, 2026-12-08): opcjonalne pliki importu i regresja po krokach 140–144

- MainActivity: nowa lista `OPTIONAL={"Sound/CUTSCENE-Feet.ogg"}`.
  - „Importuj dane” kopiuje te pliki, jeśli są w wybranym folderze. Gdy ich brak, w logu importu pojawia się „brak (opcjonalny)” i import idzie dalej.
  - `missingLocal()` i licznik plików na ekranie nadal liczą tylko REQUIRED (17).
- Regresja na Huawei (ANDROID_SERIAL=DEVICE_SERIAL, bo podłączone jest też urządzenie DEVICE_SERIAL):
  - `build-device-tests.ps1` OK; jedyny komunikat to notatka javac o niesprawdzonych operacjach.
  - `verify-device.ps1` rc=0: „PASS: production JNI ran on Huawei in both ARM32 and ARM64 processes”.
  - Zmiany natywne z kroków 141 (szablony stworzeń, lambda kindFor) i 144 (pola spline, JNI splineCamera) nie psują istniejących prób.

## Krok 146 (Claude, 2026-12-08): przejście po outro do Oakvale po ataku

- `WalkActivity.enterPostAttack()` jest wywoływane po OUTRO_DONE, przed `complete=true` i wymuszonym zapisem. Wykonuje to, co ustalił oryginalny prefiks fazy z kroku 57 (wyrocznia 0x00DBE3C0):
  - aktywuje Q__OakValeIntro_PostAttack,
  - dezaktywuje Q_NewOakValeIntro_PreAttack (Q_NewOakValeIntro zostaje),
  - `setWorldHour(23)`,
  - `selectWorldLighting("ENVIRONMENT_OV_POSTATTACK")`.
- Huawei (`outro_test`):
  - `POST_ATTACK sections=[NULL, Q_NewOakValeIntro, Q__OakValeIntro_PostAttack] hour=23.0 lighting=ENVIRONMENT_OV_POSTATTACK`.
  - Scena jest nocna, wieśniacy z sekcji przed atakiem zniknęli (najbliższy NPC 57 m), FPS około 55.
  - Po force-stop i ponownym uruchomieniu zapis (WorldState) odtwarza te same sekcje, godzinę i oświetlenie, a otwarta brama zostaje otwarta.
  - Zrzut: `docs/evidence/week-146-post-attack.png`.
- Uwaga dla testów: obecny zapis na Huawei jest po ataku. `outro_test` nie przywraca sekcji przed atakiem, więc do pełnego testu outro użyj `quest_test` (od zera, około 6 min) albo usuń `files/save/slot0.json`.
- Nie zrobione:
  - film XMV `1_raid_on_oak_vale_comp.xmv` (format Xbox; wymaga konwersji lub dekodera),
  - dalszy cel z oryginału (fragment po prefiksie 0x00DBE456 nie został przeanalizowany),
  - aktorzy sekcji po ataku (np. OVI_DeadFather) nie byli sprawdzani wizualnie.

## Krok 147 (Claude, 2026-12-08): film o napadzie po outro (WMV → MP4)

- **Dane.** Wersja PC ma `Data/Video/1_raid_on_oak_vale_comp.wmv` (WMV/WMA, 21 MB, 98 s), a nie XMV. Android nie dekoduje WMV.
- **Konwersja.** Nowy `tools/transcode-video.ps1 -InputPath <wmv> -OutputPath <mp4> [-Height 480]` używa wbudowanego w Windows 10 WinRT MediaTranscoder (Media Foundation), bez ffmpeg.
  - Wynik: MP4 H.264/AAC (profil Wvga), 800×480, 30 fps, około 54 MB; konwersja trwa około 7 s.
  - Plik należy do danych użytkownika: nie trafia do repo ani do APK.
- **Telefon.** Na Huawei wgrano `files/Fable/data/Video/1_raid_on_oak_vale_comp.mp4` i oryginalny `1_Raid_On_Oak_Vale_Comp.txt`.
- **Import.** MainActivity OPTIONAL obejmuje teraz mp4 i txt, ale import skopiuje mp4 tylko wtedy, gdy użytkownik wcześniej przekonwertował plik do folderu data/Video.
- **Odtwarzanie (WalkActivity.playMovie).**
  - Po OUTRO_DONE, po `enterPostAttack()` i `complete=true` (zapis jest wymuszony przed filmem, więc film się nie powtarza).
  - Pełnoekranowy VideoView (`setZOrderMediaOverlay`) na czarnym tle, w trybie kinowym.
  - Napisy z .txt: `TEXT_KEY m:ss.ff m:ss.ff`, tekst z text.big przez `textOf`, odświeżanie co 100 ms. Część po kropce traktowana jest jako ułamek sekundy, co jest przybliżeniem.
  - Dotknięcie pomija film. Gdy pliku brak, pokazywany jest dawny napis „Koniec prologu…”.
- **Huawei:**
  - MOVIE_START cues=8, film odtworzył się do końca, potem MOVIE_DONE.
  - Napisy FRESCO_2 („Evil had come to Oakvale…”) zgadzają się z obrazem.
  - Zrzut: `docs/evidence/week-147-raid-movie.png`.
  - Czarne tło marginesów dodano po zrzucie; skompilowane, ale nie oglądane.
- **Uwaga:** ten test szedł z zapisu po ataku, więc `executed=114` (sekcja PreAttack nieaktywna); patrz uwaga w kroku 146.

## Krok 148 (Claude, 2026-12-08): scena przy martwym ojcu (CS_OAKVALEINTRO_HESDEADJIM), Maze, sprzątanie aktorów

- **Scena.** Po filmie (`quest.complete && !deadDadDone`, bez filmu w trakcie) podejście na 4 m do OVI_DeadFather uruchamia `CS_OAKVALEINTRO_HESDEADJIM` (89 poleceń) tym samym OutroPlayerem:
  - bandyta i Maze (CREATURE_RIVAL_HERO_MAZE dodany do szablonów stworzeń), muzyka CUTSCENE-DeadDad.ogg, kamery CAM_OVID_*, kwestie Maze z napisami i głosem;
  - po zakończeniu `deadDadDone=true` (BirthdayQuest JSON), zapis, ukrycie postaci i napis „Koniec prologu — Maze zabiera bohatera do Gildii Bohaterów.”;
  - HUD: przed sceną „Zadanie: podejdź do ojca”, po niej „Prolog ukończony”.
- **Martwy ojciec.** Gdy aktywna jest sekcja Q__OakValeIntro_PostAttack, OVI_DeadFather gra w pętli `CS_OAKVALE_DEAD_DAD_MALE_VILAGER_DEAD_DAD` (literówka VILAGER pochodzi z oryginału). Wcześniej stał w zwykłej pozie bezczynności.
- **Resolver animacji:**
  - prefiksy scen to pętla po `CS_OAKVALE_INTROFEET_` i `CS_OAKVALE_DEAD_DAD_`; typ MAZE; zastępniki `ANIM_<T>_DEAD_POSE`, `MAZE_SPELL_CAST` → `..._MAZE_SPELL_ZAP_GLOW` i `CS_OAKVALE_TELEPORT` → `..._TAKES_HAND_AND_TELEPORTS_01`;
  - nowy natywny `NativeScene.animationNames(fd,prefix)` (`MeshBankIndex::each`) zwraca 3328 nazw animacji. Jeśli dokładna nazwa nie istnieje, resolver bierze najkrótszą nazwę z tym prefiksem dłuższą o najwyżej 3 znaki (sufiksy edytora typu `5K` lub `M`).
- **Inne zmiany:**
  - MUSIC_SET_NULL zatrzymuje muzykę. Nazwa pliku muzyki powstaje w CamelCase (`DEAD_DAD` → `CUTSCENE-DeadDad.ogg`).
  - GamePause przyjmuje `1.5,CLOCK`.
  - OPTIONAL obejmuje `Sound/CUTSCENE-DeadDad.ogg`.
- **Naprawiony błąd: przybywanie aktorów runtime.** WorldState zapisywał ukrytych statystów z outro, więc każde powtórzenie dokładało 9 kolejnych (na Huawei było ich już ponad 30).
  - Nowy natywny `removeRuntimeActors(prefix)` usuwa aktorów runtime ze ScriptName `OUTRO_*`.
  - Wywołanie następuje zaraz po wczytaniu zapisu (przed walkerem). Indeksy za usuniętymi się przesuwają, dlatego nie wolno go wołać w trakcie sceny.
- **Incydent: utrata zapisu.**
  - Przy pierwszym uruchomieniu tej wersji zapis po ataku zastąpił świeży stan (oba pliku: slot0.json i .bak). Przyczyny nie ustalono, bo logcat (256 KiB) został nadpisany.
  - Zabezpieczenie: przy wyjątku odczytu `SaveSlot.keepFailed()` kopiuje zapis do `slot0.failed-<czas>.json`, a log zawiera pełny stack trace.
  - Zapis odtworzono pełnym quest_test (GIFT_DELIVERED, OUTRO_DONE 121/134, POST_ATTACK, film).
- **Hook `deaddad_test`.** Po wczytaniu kasuje `deadDadDone` i stawia bohatera 3 m od ojca.
- **Huawei:**
  - `OUTRO_DONE executed=74 skipped=15 total=89`, potem DEADDAD_DONE.
  - Zrzuty: `docs/evidence/week-148-dead-dad-scene.png` i `docs/evidence/week-148-dead-father-pose.png`.
- **Nieobsługiwane:** CreateEffect (teleport Maze), LookToThing, Actor.FadeOut/FadeIn, WaitForCamera, PreloadAnim, StayFadedOut.

## Krok 149 (Claude, 2026-12-08): zanikanie postaci, LookToThing, regresja

- **Poprawka w OutroPlayer.** `Actor.FadeOut [czas][,TAG2]` i `Actor.FadeIn` z prefiksem aktora działały wcześniej jak globalne FadeOut/FadeIn ekranu, co było błędem. Teraz:
  - FadeOut ukrywa aktora (i opcjonalnie TAG2, np. `MAZE.FadeOut 1.0,HERO`), potem czeka podany czas;
  - FadeIn go pokazuje.
  - Bohater ukrywany jest flagą `heroHiddenByScene` w `setHero`; `endCamera` ją kasuje.
- **LookToThing.** `LookToThing TAG|HERO[,FOREVER]` → `scene.faceActor` jednorazowo; tryb FOREVER nie jest śledzony.
- **Huawei (`deaddad_test`):** `OUTRO_DONE executed=75 skipped=14 total=89`, potem DEADDAD_DONE. Pozostałe pominięte polecenia to techniczne oraz CreateEffect, WaitForCamera i PreloadAnim.
- **Regresja po krokach 146–149** (w tym natywne `removeRuntimeActors` i `animationNames`):
  - `verify-device.ps1` rc=0: „PASS: production JNI ran on Huawei in both ARM32 and ARM64 processes”.
  - `build-device-tests.ps1` kończy się kodem 1 tylko przez notatkę javac na stderr (PowerShell NativeCommandError); kompilacja przechodzi.

## Krok 150 (Claude, 2026-12-08): drugi region — podgląd Gildii Bohaterów

- **WalkActivity sparametryzowane regionem.** LEVEL, START_DEFINITION i THEME_SET są teraz polami instancji. Stałe Oakvale nazywają się OAKVALE_LEVEL, OAKVALE_START i OAKVALE_THEME.
- **Wybór Gildii.** Intent extra `region="guild"` albo hook-plik `guild_test` przełącza na region 44 z FinalAlbion.wld:
  - mapy: HeroGuildComplexInside.lev, a jako tło (`~`) HeroGuild_Filler_01..06 i GuildWoods;
  - motyw REGION_HERO_GUILD_COMPLEX_INSIDE;
  - sekcje NULL, Q_GuildTraining i Q_GuildTrainingPreMelee (inwentarz TNG: Q_GuildTraining zawiera TheRealGuildmaster, AppleGirl, ApprenticeSpeedTest, SpeedFriend, PreMeleeMaze i PreMeleeWhisper);
  - start w środku ciężkości instancji, na zewnątrz.
- **Zapis Gildii.** Osobny slot `save/guild0.json`. Sprawdzono, że slot0 z Oakvale po ataku zostaje nietknięty.
- **Interfejs.** Etykieta HUD pokazuje „Gildia:” lub „Oakvale:”. W menu MainActivity jest nowy przycisk „Gildia Bohaterów (podgląd regionu)”.
- **Huawei:**
  - 679/679 obiektów, 311 tekstur, 24 spawny stworzeń, 1 drzwi, 60 FPS na zewnątrz;
  - przy Mistrzu Gildii (wnętrze) 49 FPS, ale kamera trzecioosobowa wpada w meble (zrzut kontrolny pokazał blat zasłaniający ekran), dlatego start pozostał na zewnątrz;
  - zrzut: `docs/evidence/week-150-guild-region.png`.
- **To jest podgląd, nie rozgrywka.** BirthdayQuest działa dalej, ale nie ma w Gildii celów. Nie ma przejścia z końca prologu do Gildii, zadań Gildii (Q_GuildTraining) ani dopasowanej kamery we wnętrzach.
- **Następne kroki:**
  - przejście DEADDAD_DONE → Gildia (film „CUTSCENE-GuildArrival” lub scena przybycia);
  - kamera we wnętrzach (bliżej, niżej, lepsze kolizje);
  - pierwsza scena/zadanie Gildii z Mistrzem.

## Step 151 – camera in cramped spots (Guild)
- WalkActivity: indoor detection (segmentClear 2.2→8 m above feet, every 250 ms, log `camera indoor/outdoor`); indoors CAM_BACK_IN=2.0 m and lower camera. When collision squeezes the camera (k<1) it rises `(1-k)*0.9 m` above the head instead of cutting through it.
- Test hook `guild_inside` (files/): hero 1.6 m from TheRealGuildmaster (first free direction). Launch: monkey, then tap 540 960 (button "Gildia Bohaterów"); WalkActivity is not exported, so `am start` does not work.
- Huawei result: TheRealGuildmaster actually stands OUTDOORS (grass/sky, no indoor log). Before: camera in the hero's head (screen covered). After: over-shoulder view from above, 50–57 FPS. Evidence: docs/evidence/week-151-guild-indoor.png. Still open: view looks down too steeply in cramped spots; a proper building interior has not been tested.

## Step 152 – flatter shoulder camera in cramped spots
- WalkActivity line ~185: when collision squeezes the camera (sq=1-k), it rises only 0.55*sq m, moves 0.4*sq m to the right (over the shoulder), and the aim point tz goes up by 0.5*sq (flatter pitch).
- Huawei (guild_inside, 60 FPS): hall with carpet and NPCs visible over the hero's shoulder, no longer looking down at the floor. Evidence: docs/evidence/week-152-guild-shoulder.png.
- Note: this spot looks like an interior (carpet), yet there was no `camera indoor` log, so the ceiling test 2.2→8 m probably misses it (high roof / no collision mesh). To check next.

## Step 153 – indoor detection fixed
- Cause: native segmentClear tests rays against whole-mesh AABB boxes (collidersFor) and ignores a hit at t0=0, so a ray starting INSIDE a building box never hits it. That made the upward ray (2.2→8 m) and the horizontal rays (2/8 walls) blind indoors.
- Fix (WalkActivity): ray from above, feet+40 m down to feet+2.2 m. If it hits, there is a roof/box over the head → indoor. Fallback: >=6/8 horizontal 7 m rays (log `camera probe walls=N/8` when the value changes).
- Huawei guild_inside: `camera indoor` logged, 57–60 FPS, camera 2.0 m + shoulder. Evidence: docs/evidence/week-153-guild-indoor-detect.png.
- Still open: the AABB box of a large building can also cover a porch or the space beside it (false indoor). Test outdoors in Oakvale, around houses.

## Step 154 – no false indoor in Oakvale
- Huawei test of the post-attack Oakvale save, standing between houses: the horizontal fallback from step 153 gave `camera probe walls=6/8` and a false `camera indoor` outdoors (evidence: docs/evidence/week-154-oakvale-outdoor.png, taken before the fix).
- Fix: the horizontal-ray fallback is removed; only the ray from above (feet+40 → feet+2.2 m) is left.
- Retest: Oakvale with 8 walking swipes, no `camera indoor`. Guild (guild_inside): still `camera indoor`.

## Step 155 – talking in the Guild
- Huawei test (guild_inside → tap "Porozmawiaj" 1740 965): the nearest NPC is actor 4, CREATURE_GUILDKEEPER (not TheRealGuildmaster). He replies "All right, lad?" (voice AM2, lipsync 0.77 s), FIRST_TALK, 60 FPS.
- Fix: the subtitle said "pierwsza rozmowa w Oakvale" in the Guild too; it is now `w Gildii` / `w Oakvale` depending on the `guild` field (WalkActivity line ~200).
- Evidence: docs/evidence/week-155-guildmaster-talk.png.
- Still open: TheRealGuildmaster's own dialogue / the Q_GuildTraining script (quest intro) is not implemented.

## Step 156 – Guildmaster intro (pre-melee)
- Actor with script `TheRealGuildmaster` is def CREATURE_GUILDKEEPER (so the subtitle says "Guildkeeper"). In the Guild, the first talk to him (flag `gmIntroDone`, not saved yet) plays TEXT_CS_028_PREMELEE_INTRO_10/20/45/50 through questHost.say.
- Speaker routing: a line whose speakerOf contains "Maze" goes to the first actor whose script contains "Maze" and does not start with GTDI (actor 8, PreMeleeMaze); the rest go to the Guildmaster.
- Huawei: 4 lines with Xbox ADPCM voice and lipsync — Maze: "I have a new student for you." / "Put him in the dorm upstairs with the girl.", Guildmaster: "Well, follow me then." / "You don't look much like Hero material…". 60 FPS. Evidence: docs/evidence/week-156-guildmaster-intro.png.
- Still open: actual CS_028 cutscene playback (macro, camera, walk to the training ground), saving gmIntroDone, and the INTRO_123 line (unknown speaker).

## Step 157 – the Guildmaster intro is saved
- The intro is played only when files/guild0.gmintro does not exist; the file is created at the first intro. Delete that file to replay the intro.
- Huawei, 2 launches: run 1 plays the intro (Maze INTRO_10/20…), run 2 gives the normal greeting "All right, lad?". The marker file exists.

## Step 158 – CS_GUILD_PREMELEE_INTRO through OutroPlayer
- WalkActivity: gmIntroScene = NativeCutscene.load(...,"CS_GUILD_PREMELEE_INTRO") (55 Macro commands; the full list is logged at GMINTRO_START). The first talk to TheRealGuildmaster runs OutroPlayer `gmIntro` (falls back to the step-156 lines when the scene fails to load). Cleanup: removeAll + fadeIn, log GMINTRO_DONE.
- Bug found: running the gmIntro block BEFORE the line queue in questFrame blocked it in WaitActiveDialog (talkBusy never cleared). It now runs after the queue, next to deadDad.
- tagActor in the Guild: MAZE→PreMeleeMaze, MASTER→TheRealGuildmaster, WHISPER→PreMeleeWhisper (via questHost.actor(script)).
- OutroPlayer: InteractiveSpeak also speaks the 4th argument (reply line); new verb `Speak` (blocking, waitTalk).
- Huawei: INTRO_10/20 (Maze, actor 8), INTRO_50/45 (Guildmaster, actor 4) with voice and lipsync; OUTRO_DONE executed=32 skipped=23/55; FPS 48.8→58. Evidence (scene screenshot from step 158 a, end screenshot): docs/evidence/week-158-guild-intro-scene.png.
- Skipped verbs (23): KeepEntityMap, GiveHero, ClearCommands, EntitySetMaxWalkingSpeed, Drawable, DoScriptFrame, DoCameraPreloading, LookInDirection, …; the Guildmaster and the hero end on the same marker MK_GTPI_GM2 (NPC 0.0 m) — needs an offset.

## Step 159 – actors no longer overlap after a scene; Drawable
- outroHost.teleport: the `markerUser` map (marker→tag, cleared in removeAll). A second actor on an occupied marker gets +1.3 m in X (log `outro teleport X offset 1.3 m`).
- OutroPlayer: verb `Drawable TRUE/FALSE` → actorVisible (WHISPER hidden at scene start).
- Huawei: at the end of CS_GUILD_PREMELEE_INTRO the hero is 1.3 m from the Guildmaster (HUD "NPC 1.3 m"), OUTRO_DONE executed=33 skipped=22/55, 52 FPS. Evidence: docs/evidence/week-159-guild-intro-end.png.
- Note: WHISPER stays hidden after the scene (as in the original until her own scene); to check against Q_GuildTrainingPreMelee.

## Step 160 – LookInDirection and no-op verbs
- OutroPlayer: `LookInDirection deg` → Host.faceDirection (new; hero sets heroFace, NPC uses faceActor on a point 2 m away). Assumption: degrees measured from +X counter-clockwise — not checked against the original.
- Verbs counted as executed without an effect: ClearCommands, KeepEntityMap, DoScriptFrame, DoCameraPreloading, EntitySetMaxWalkingSpeed.
- Huawei CS_GUILD_PREMELEE_INTRO: OUTRO_DONE executed=46 skipped=9/55 (was 33/22). Shot: the Guildmaster facing the camera with the "Hero material" subtitle. Evidence: docs/evidence/week-160-guild-intro-look.png.

## Step 161 – hero walks and looks during scenes
- OutroPlayer: the OUTRO_DONE log now has `unhandled=[...]` (verbs with no handler).
- Host.lookAt("HERO",target): the hero turns (heroFace) toward the tagged actor.
- Host.moveTo("HERO",marker): sets `heroGoal`; questFrame moves the hero to it at 1.4 m/s (RunTo 3.2 m/s) — per frame, assuming 60 FPS (step 0.016 s; to change to real dt).
- Huawei CS_GUILD_PREMELEE_INTRO: OUTRO_DONE executed=52 skipped=3/55 unhandled=[GiveHero]. Evidence: docs/evidence/week-161-hero-walk.png.
- Still open: the camera shot during the INTRO_10 line is badly framed (Maze at the bottom edge, the Guildmaster's shoulder over half the screen) — likely the talk close-up (talkCamActor) mixing with UseCamera; GiveHero (money bag).

## Step 162 – talk close-up off during a scene camera; hero walk by dt
- The line queue sets talkCamActor only when neither outroCam nor outroSpline is active (no close-up over a scripted shot).
- heroGoal: the step is speed × real dt (heroGoalAt, max 0.1 s), no longer a fixed 0.016 s.
- Huawei: the shot during INTRO_10 did not change (docs/evidence/week-162-scene-framing.png) → it is CAM_GTPI_SHOT2 itself: the camera is at the Guildmaster's shoulder (MK_GTPI_GM1, z=21.36 on the dais) looking down at Maze (z≈20.0). Possibly faithful to the original; compare with a PC recording before changing anything. OUTRO_DONE 52/3.

## Step 163 – CS_GUILD_PREMELEE_INTRO 55/55
- OutroPlayer: verb `GiveHero OBJ,n` → Host.giveHero; WalkActivity keeps `heroItems` (TreeMap, log `give hero ...`; NOT saved, no HUD yet).
- OutroPlayer: the OUTRO_DONE log also has `skippedCmds=[...]` (full text of the commands that failed).
- tagActor in the Guild: when questHost.actor(script) gives -1 (it only counts active actors), it also searches inactive ones → WHISPER (PreMeleeWhisper, inactive) gets Teleport + Drawable FALSE.
- Huawei: OUTRO_DONE executed=55 skipped=0 total=55, give hero OBJECT_HERO_MONEY_BAG x1, 49 FPS during the scene.

## Step 164 – hero items are saved
- WalkActivity: heroItems are written to files/guild0.items (Oakvale: slot0.items) as `OBJECT=count` lines, saved after each GiveHero, loaded lazily (loadItems; log `items loaded`).
- After GiveHero a 4 s subtitle shows "Otrzymano: <name>" (pretty(OBJECT_HERO_… without the prefix)).
- Huawei: 2 launches with the intro → OBJECT_HERO_MONEY_BAG=1, then =2 after a restart; file content `OBJECT_HERO_MONEY_BAG=2`. Evidence: docs/evidence/week-164-item-given.png ("Otrzymano: Money bag" during the opening shot of the scene).
- Note: the intro normally plays once (guild0.gmintro), so in the game the bag is received once; the item has no effect (gold) yet.

## Step 165 – CS_GUILD_ARRIVE (diagnosis)
- Guild-related scenes in script.bin (week-095): CS_GUILD_ARRIVE (98 commands), CS_GUILD_PREMELEE_INTRO/ALARM/BOOHOO, CS_GUILD_CEREMONY.
- First try: ARRIVE on the first guild entry → 6 Maze lines with voice (TEXT_CS_028_ARRIVAL_10..60), but 52/98 commands failed: no CAM_GTA_* and no MK_GTA_* markers.
- Cause: the MK_GTA_* markers are in FinalAlbion.wad → Data\Levels\FinalAlbion\LookoutPoint.tng (offset 520192, size 197526), while MK_GTPI_* are in HeroGuildComplexInside.tng. The arrival takes place in the **Lookout Point** region, not in the Guild.
- WalkActivity: the trigger stays in the code but is switched off (`ARRIVE_IN_GUILD=false`). Unhandled verbs to add: RegisterActor, SetTime, EntitySetMaxRunningSpeed, AnimationPause, CameraPath.
- Next: a new Lookout Point region (LEVEL/sections/theme like the Guild), play ARRIVE there, then move to the Guild.
- Tip: wad directory entries are `u32 size, u32 offset, u32 0, u32 pathLen, path` (path "Data\Levels\FinalAlbion\X.tng").

## Step 166 – Lookout Point region + CS_GUILD_ARRIVE
- New region: extra `region=lookout` (MainActivity button "Lookout Point (przybycie do Gildii)") or the test file files/lookout_test. Variant of guild mode (`guild=true`, `lookout=true`): LOOKOUT_LEVEL = LookoutPoint.lev + 7 fillers, theme REGION_LOOKOUT_POINT, sections NULL + Q_GuildTraining, save slot lookout0, HUD "Lookout Point:".
- Why Q_GuildTraining: the markers MK_GTA_HERO1/MAZE0/HERO2/HERO3… are in LookoutPoint.tng in section Q_GuildTraining (only HERO2A is in NULL). NOTE: sections come back from the save (save/lookout0.json) — after changing the list, delete the save.
- CS_GUILD_ARRIVE runs on the first entry (files/lookout0.arrived). New verb RegisterActor: in Lookout, `CutsceneMaze` spawns CREATURE_RIVAL_HERO_MAZE on MK_GTA_MAZE0 as tag MAZE (there is no placed Maze).
- Huawei: Lookout renders (villagers, beggar, traders), cameras CAM_GTA_*, hero on the markers, Maze created (actor 12), Maze's lines ARRIVAL_10…60 with voice. OUTRO_DONE executed=62 skipped=36/98. Evidence: docs/evidence/week-166-lookout-arrive.png.
- Still open: CS_* animations (CS_PUKE, CS_SAD_LOOP, CS_MAZE_TALK_DOWN…), SetTime 20.4, CameraPath, AnimationPause, EntitySetMaxRunningSpeed, PlayMusic MUSIC_SET_CUTSCENE_GUILD_ARRIVAL, then the move to the Guild region.

## Step 167 – arrival: animations, evening, music
- Animation candidates: new prefix `CS_ARRIVAL_AT_TELEPORT_` (+ `<TYPE>_core`, `core`, `core_LOOPU`, `<TYPE>_INTO_core`); the bank has e.g. CS_ARRIVAL_AT_TELEPORT_YOUNG_HERO_PUKE(_CYCLE), …_RESIST_MAZE, …_SAD_LOOP, …_MAZE_TALK_DOWN_LOOPU / _BREAKOFF_01..04.
- OutroPlayer: verb `SetTime h` → Host.setTime → scene.setWorldHour (log `outro set time`).
- Music: CUTSCENE-GuildArrival.ogg (pushed to files/Fable/data/Sound; added to MainActivity OPTIONAL).
- Huawei: executed=75 skipped=23/98 (was 62/36); evening sky at 20.4, hero puke animation, music `outro music CUTSCENE-GuildArrival.ogg`. Evidence: docs/evidence/week-167-lookout-puke.png.
- Still open: MAZE.PlayAnimation CS_MAZE_TALK_DOWN (×~13) fails even though the clip …_MAZE_TALK_DOWN_LOOPU exists — probably the bank/binding of the Maze spawned from the template; also RemoveExtras TRUE, LookToThing on a marker, CameraPath, AnimationPause, EntitySetMaxRunningSpeed.

## Step 168 – Maze's talk gesture in the arrival
- The bank clip is `CS_ARRIVAL_AT_TELEPORT_MAZE_TALK_DOWN_LOOP` (the "U" seen with grep was the next byte of the binary). Candidate `core+"_LOOP"` (instead of `_LOOPU`).
- Diagnostics: an unresolved animation logs `tried=[...]` and `bank~=` (bank names containing the last 6 characters of the name).
- Huawei: 13× `CS_MAZE_TALK_DOWN -> …_LOOP`; OUTRO_DONE executed=88 skipped=10/98. Evidence (sad hero, Maze's line "Save your energy, boy…"): docs/evidence/week-168-maze-talk.png.
- Still skipped: RemoveExtras TRUE, MAZE.LookToThing on a marker, EntitySetMaxRunningSpeed, AnimationPause, CameraPath (SHOT3), WalkTo MK_GTA_MAZE5/HERO5 and the cameras CAM_GTA_SHOT5STARTB/SHOT5B (probably in another section/level — to check).

## Step 169 – arrival 94/98
- OutroPlayer: `CameraPath camA,mkA,camB,mkB,dur` approximated as UseCamera(camA) and a cut to camB after dur (pendingCam; no smooth path yet). AnimationPause and EntitySetMaxRunningSpeed are no-ops. `RemoveExtras TRUE` is a no-op (it must not hide MAZE created just before by RegisterActor); FALSE still calls removeAll.
- Host.lookAt on a marker (`MK_*`): hero/NPC faces the marker position.
- The remaining 4 commands (MAZE/HERO.WalkTo MK_GTA_MAZE5/HERO5, CAM_GTA_SHOT5STARTB/SHOT5B) are in **GuildExterior.tng** (section NULL) — the end of the scene happens in the next region (in front of the Guild), not in Lookout Point.
- Huawei: OUTRO_DONE executed=94 skipped=4/98 unhandled=[]; FPS 44.6 → 57 → 59.6.

## Step 170 – CS_GUILD_ARRIVE 98/98 (Lookout Point + GuildExterior)
- LOOKOUT_LEVEL also loads FinalAlbion\GuildExterior.lev (markers MK_GTA_MAZE5/HERO5 and cameras CAM_GTA_SHOT5STARTB/SHOT5B, section NULL). The region is still called "Lookout Point" in the HUD.
- Huawei: OUTRO_DONE executed=98 skipped=0 total=98 unhandled=[]; ARRIVE_DONE; after the scene the hero stands at the Guild gate in the evening (209 objects, 222 textures, 60 FPS; 44 FPS only for the first 30 s with loading). Evidence: docs/evidence/week-170-guild-exterior.png.
- Next: going through the gate → switch to the guild region (HeroGuildComplexInside) and CS_GUILD_PREMELEE_INTRO.

## Step 171 – Lookout Point → Guild without a break
- After ARRIVE_DONE in Lookout: startActivity(WalkActivity, region=guild, autoIntro=true) + finish() (log `lookout -> guild`).
- The guild with autoIntro=true and no guild0.gmintro starts CS_GUILD_PREMELEE_INTRO itself right after loading (log `GMINTRO_START auto (from Lookout)`); the marker file is created at the start.
- Test file lookout_test now only works when the intent has no `region` (otherwise the move into the Guild would bring Lookout back).
- Huawei, whole chain in one run (~2.5 min): region lookout → ARRIVE 98/98 → region guild → GMINTRO 55/55 → give hero MONEY_BAG → GMINTRO_DONE. Evidence: docs/evidence/week-171-lookout-to-guild.png.

## Step 172 – Oakvale → Lookout Point after the dead-father scene
- WalkActivity: 4 s after DEADDAD_DONE (the "Koniec prologu…" subtitle) startActivity(region=lookout) + finish() (log `oakvale -> lookout`). Only once (`lookoutLaunched`).
- Full chain now: Oakvale prologue → outro → raid movie → dead father → Lookout Point (CS_GUILD_ARRIVE 98/98) → Guild (CS_GUILD_PREMELEE_INTRO 55/55).
- Huawei: slot0 with deadDadDone=false (set for the test, backup removed afterwards) + deaddad_test → DEADDAD_START 89 → DEADDAD_DONE → oakvale -> lookout → ARRIVE_START. Afterwards slot0 has deadDadDone=true again (forceSave).
- Note: after the prologue is finished, "Spacer po Oakvale" from the menu starts Oakvale as before (no automatic jump, because deadDadDone is already true).

## Step 173 – regression after steps 151–172
- `verify-device.ps1` on the Huawei: rc=0, "PASS: production JNI ran on Huawei in both ARM32 and ARM64 processes" (report build/device-checks/latest.json). The main APK was installed again afterwards.

## Step 174 – Guild training flow + CS_GUILD_PREMELEE_BOOHOO
- Order of the TEXT_CS_028_PREMELEE_* lines (text.big; the text comes BEFORE the key in UTF-16LE): INTRO → BOOHOO (dorm; INTRO_123 "For now you should get some sleep…" is the Guildmaster's) → WAKEUP (Whisper wakes the hero) → PUNCH (hit the dummy) → STICK ("Here, try with this") → PASSED (experience orb) → ALARM/OUTRO.
- WalkActivity: after GMINTRO_DONE, CS_GUILD_PREMELEE_BOOHOO (46 commands) starts right away; log BOOHOO_START/BOOHOO_DONE.
- Animations: prefix `CS_SOBBING_ON_BED_<TYPE>_` (CRY_SIT→PRELOOP, CRY_INTO→INTO, CRY_ON_BED). OutroPlayer: LookAtNothing = no-op.
- Huawei: INTRO 55/55 → BOOHOO 46/46 (3 Guildmaster lines with voice, hero crying on the bed, SetTime 2 → 7 the next morning). Evidence after the scene: docs/evidence/week-174-boohoo.png (morning, HUD back).
- MENU CHANGE: the "Lookout Point" button moved "Gildia Bohaterów" → tap **540 1080** (was 960). Lookout = 540 960.
- Still open: after BOOHOO the camera does not show the hero (he ends on M_MeleeTeacherStand / the camera stays behind a wall?), and next the WAKEUP scene (no CS_GUILD_PREMELEE_WAKEUP in week-095 — look for the scene name).

## Step 175 – CS_GUILD_PREMELEE_WAKEUP (Whisper)
- Guild scenes from names.bin (CS_GUILD_*): …PREMELEE_ALARM/BOOHOO/INTRO/OUTRO/PASSED/PASSED_SETUP/PUNCH/STICK/WAKEUP, MELEE_*, SKILL_*, WILL_*, SEAL_*, CEREMONY, DEPARTURE_MELEE_* and others.
- WalkActivity: WAKEUP (59 commands) runs straight after BOOHOO (WAKEUP_START/WAKEUP_DONE).
- OutroPlayer: `LookAt` = LookToThing; new `TeleportThing script,marker` → Host.teleportScript.
- Huawei, chain INTRO 55/55 → BOOHOO 46/46 → WAKEUP 58/59: all 9 Whisper lines with voice ("It's time to wake up!" … "He's probably at the training grounds across the river. Let's go!"), the dorm upstairs at 11:00. FPS 46–60. Evidence: docs/evidence/week-175-wakeup.png (dorm).
- Still open: HERO CS_TIRED (missing clip name); after BOOHOO the camera did not show the hero (step 174) — under WAKEUP this is hidden because the scene follows right after; next scene: CS_GUILD_PREMELEE_PUNCH (training ground with the dummy).

## Step 176 – CS_GUILD_PREMELEE_PUNCH (training ring)
- WalkActivity: PUNCH (18 commands) runs straight after WAKEUP (PUNCH_START/PUNCH_DONE).
- tagActor in the Guild: TEACHER → TheRealGuildmaster (the Guildmaster is the trainer; BOOHOO already sends him to M_MeleeTeacherStand).
- Animations: `STANDARD_X` for the hero → `ANIM_HERO_X` (STANDARD_HEAD_SCRATCH → ANIM_HERO_HEAD_SCRATCH).
- Huawei, chain INTRO 55/55 → BOOHOO 46/46 → WAKEUP 58/59 → PUNCH 18/18; the Guildmaster (actor 4) says PUNCH_10/20/30 with voice and lipsync. After the scene the hero stands in the ring next to the straw dummies, 60 FPS. Evidence: docs/evidence/week-176-punch.png.
- Next (gameplay): hitting the dummy ("Uderz" button) → after N hits CS_GUILD_PREMELEE_STICK, then PASSED_SETUP/PASSED (experience orb). Check what kind of object the dummies are (actor/prop/breakable).

## Step 177 – training with the dummy (PUNCH → STICK → PASSED)
- Dummies in HeroGuildComplexInside.tng: OBJECT_STRAW_DUMMY_01 (MeleePractice ×6, SkillTarget ×3, WillDummy ×3 in NULL) and **PreMeleeDummy** in section Q_GuildTraining.
- WalkActivity: after PUNCH_DONE `startDummy()` (findLoadedThing("PreMeleeDummy"), log `dummy at`). strike() first calls `dummyStrike`: hit within 2.2 m of the dummy. Phase 1: 5 hits ("Trening: uderz manekina n/5") → CS_GUILD_PREMELEE_STICK (GiveHero OBJECT_HERO_STICK). Phase 2: 3 hits → breakInstance(OBJECT_STRAW_DUMMY_01) → PASSED_SETUP + PASSED queued (chainQueue/playChain, log CHAIN_START/CHAIN_DONE).
- OutroPlayer: HideBodies, PutUpYourSwords = no-op.
- Test hook files/dummy_test: in the Guild starts the dummy phase right away and puts the hero 1.2 m from the dummy. "Uderz" button = tap 1797 662.
- Huawei: 5 hits → STICK 18/18 ("Not making much of an impact…", "Here, try with this.") → 3 hits → `dummy destroyed 566 MESH_GUILD_STRAW_DUMMY_01` → PASSED_SETUP 10/12 + PASSED 12/13 (5 Guildmaster lines about experience orbs). Evidence: docs/evidence/week-177-dummy.png, week-177-passed.png.
- Still open: the stick is not visible in the hero's hand, no experience orb (pickup) after the dummy, then ALARM/OUTRO.

## Step 178 – experience orb + CS_GUILD_PREMELEE_OUTRO + ALARM
- WalkActivity: after the PASSED chain (dummyPhase 0) `orbWaiting` = the orb at the broken dummy's position ("Trening: zbierz kulę doświadczenia"). Within 1.5 m → giveHero OBJECT_EXPERIENCE_ORB, log `orb collected` → queue OUTRO + ALARM (chainQueue). With dummy_test the hero is moved onto the orb automatically.
- OutroPlayer: DialogadSpeak = Speak; WaitTask, PlaySound = no-op (SND_GUILDALARM_01 not played yet).
- Huawei: orb collected → OUTRO 18/18 (Maze: "Tired already, are you?…", "Strength, Skill and Will…") → ALARM 24/25 (Guildmaster: "Well done, lad…", "That's the Guild alarm!…", "This is a good opportunity to test your spirit.", …). Evidence: docs/evidence/week-178-alarm.png.
- Still open: the orb mesh is not drawn (it is only a point), alarm sound, CS_LOOK_LEFT, stick in hand. The full child pre-melee training (INTRO→…→ALARM) is done; next: Guild Woods / the beetle quest after the alarm (CS_GUILD_WILL_WOODS_INTRO?).

## Step 179 – cutscene PlaySound (Guild alarm)
- OutroPlayer: `PlaySound <marker>,<tag>` → Host.playSound(tag) → SoundBoard.tag(): first scene.soundTag(ingame, tag); if empty, the SND_IDS map (name → id in Ingame.lug).
- SND_GUILDALARM_01 is not a criteria tag; the clip is GuildAlarm_01.wav = **id 566** in Ingame.met (u32 id right before the u32 path length and the `C:\Documents and Settings\rshaw\...\GuildAlarm_01.wav` path).
- Huawei (dummy_test): `outro sound SND_GUILDALARM_01 ok=true`, ALARM 24/25 (only HERO CS_LOOK_LEFT left).
- Positional sound (marker M_MeleeOpponentStand) is ignored; it plays at full volume.

## Step 180 – Guild sections after the alarm + CS_GUILD_MELEE_INTRO
- Sections in FinalAlbion.wad: HeroGuildComplexInside.tng has Q_GuildTraining/Departure/Melee/PreMelee/Will; **GuildWoods.tng** (offset 52883456, size 180260) has Q_GuildTraining (ScorpionSpawn ×2), Q_GuildTrainingWoodsDeparture, Q_GuildTrainingWoodsWill (WillBandit ×3, CAM_GTWW_*). FrescoDome.tng also has Q_GuildTraining/Departure.
- Offset → .tng mapping: wad directory record `u32 size,u32 offset,...` before `Data\Levels\FinalAlbion\X.tng` (script tngof.py in the scratchpad; in Python use a file instead of a heredoc because of the backslashes).
- WalkActivity: after ALARM, CS_GUILD_MELEE_INTRO joins chainQueue (next morning, Whisper in the dorm).
- Huawei (dummy_test): MELEE_INTRO 20/21, Whisper: "We were supposed to meet the Guildmaster on the other side of the river." / "But that was an hour ago!" / "Race you there!". Skipped: RegisterActor MeleeOpponent (actor in section Q_GuildTrainingMelee, not loaded). Evidence: docs/evidence/week-180-melee-intro.png.
- Next: the race to the ring (MK_/HeroMeleeStart), section Q_GuildTrainingMelee (MeleeOpponent), CS_GUILD_MELEE_BATTLE/BLOCK/CONTINUE.

## Step 181 – melee training: MeleeOpponent = Whisper, CS_GUILD_MELEE_ATTACK
- MeleeOpponent is not a placed creature (only marker M_MeleeOpponentStand). In CS_GUILD_MELEE_CONTINUE Whisper goes onto that marker, so `registerActor("MeleeOpponent")` → PreMeleeWhisper. Guild sections + Q_GuildTrainingMelee (delete save/guild0* after the change).
- Dumped commands (log `DUMP`, step 181 dump in WalkActivity) of BATTLE (Thunder vs Teacher, later), BLOCK, CONTINUE, ATTACK, REPEAT, BATTLE_LOST ($GRADE). Order chosen: INTRO → ATTACK → (sparring with Whisper) → BLOCK → CONTINUE; BATTLE/THUNDER is the later fight.
- chainQueue after ALARM: MELEE_INTRO 21/21 → MELEE_ATTACK 23/24 (GiveHero OBJECT_IRON_LONGSWORD; Guildmaster: "You can put that old stick away…", Whisper: "Come on then. Let's see what you've got, farmboy."). Sheathe = no-op.
- Evidence: docs/evidence/week-181-melee.png. Next: sparring with Whisper (hits on the WHISPER actor) → BLOCK → CONTINUE.

## Step 182 – sparring with Whisper → CS_GUILD_MELEE_BLOCK + CONTINUE
- WalkActivity: playChain remembers lastChainScene. After MELEE_ATTACK finishes → dummyPhase=3 ("Sparing: traf Whisper n/5", log `spar start`). sparStrike(): "Uderz" within 2.5 m of PreMeleeWhisper = a hit (impact sound). 5 hits → BLOCK + CONTINUE in chainQueue. dummy_test puts the hero 1.2 m from Whisper.
- Huawei: spar hit 1..5 → BLOCK 18/18 (4 Guildmaster lines about blocking) → CONTINUE 8/8 ("Then meet me by the archery range to continue your training."). Evidence: docs/evidence/week-182-spar.png.
- Simplification: Whisper does not attack back and blocking is not tested (BLOCK only explains it). Next: archery range → Skill training (CS_GUILD_SKILL_START, section Q_GuildTraining… / SkillTarget dummies).

## Step 183 – Skill training (archery): CS_GUILD_SKILL_START → shots → SKILL_WON_START
- Dumped SKILL_START/MOVE/CONTINUE/WON_START/DISQUALIFIED (DUMP log; list in step 181 dump replaced).
- chainQueue after CONTINUE: SKILL_START (GiveHero OBJECT_YEW_LONGBOW). After it → dummyPhase=4 "Łucznictwo: strzel do celu n/3". **Simplification:** every "Uderz" = one shot (swing sound), no arrow/aiming/SkillTarget hits/the circle. 3 shots → SKILL_WON_START.
- Huawei: SKILL_START 23/24 (Guildmaster: "Let's continue our training with the bow." … "But make sure you stay within the circle."), archery shot 1..3, WON_START 17/17. `TEACHER.Speak TEACHER,$GRADE` does not pick a grade line yet (no sound). Evidence: docs/evidence/week-183-skill.png.
- To do: real shooting (arrow, SkillTarget hit test), $GRADE (TEXT_CS_028_*_GRADE_A..F), CS_HERO_LISTEN3. Next: Will training (CS_GUILD_WILL_TEST, section Q_GuildTrainingWill).

## Step 184 – Will training: CS_GUILD_WILL_TEST → casts → WILL_CONTINUE + WILL_WON
- Dumped WILL_TEST/LIGHTNING/CONTINUE/WON_START/WON (DUMP). Chain: SKILL_WON_START → WILL_TEST (29) → dummyPhase=5 "Wola: rzuć błyskawicę w manekina n/3" (**simplification:** each "Uderz" = a cast, no lightning/mana/WillDummy hits) → WILL_CONTINUE + WILL_WON.
- Huawei (dummy_test, full chain takes ~10 min, so it has to run in the background): WILL_TEST 28/29 (4 Guildmaster lines: half a minute, facing the centre of the island, mana), will cast 1..3, WILL_CONTINUE 8/8 ("Very good, lad. You have learnt the three Hero disciplines." … "Whisper is about to go into the Guild Woods…"), WILL_WON 14/14 ($GRADE not spoken). Evidence: docs/evidence/week-184-will.png.
- The three child disciplines are done as a playable cutscene chain. Next: Guild Woods with Whisper (GuildWoods.tng, Q_GuildTrainingWoodsWill/WILL_WOODS_INTRO) or the final test, which leads to growing up.

## Step 185 – scene_test hook + CS_GUILD_DEPARTURE_INTRO
- New test hook: file `files/scene_test` holding a cutscene name → in the Guild it plays that scene straight away through playChain (helper `loadScene(name)` opens names.bin + script.bin). Saves you the 10-minute chain. Example: `adb shell "echo CS_GUILD_DEPARTURE_INTRO > $F/scene_test"`, delete it after the test.
- No CS_* names for growing up/montage in names.bin; the next stage is CS_GUILD_DEPARTURE_* (INTRO, MAZE_START/WIN, GM_DONE, MELEE/SKILL/WILL_TEST_*, EXIT_WOODS).
- Huawei (scene_test): DEPARTURE_INTRO 18/19, Whisper: "There you are! I've been waiting for ages!" / "…until I've beaten you in the melee ring." / "I hope you're ready to lose! Come on!". Skipped RegisterActor MeleeApprentice. Evidence: docs/evidence/week-185-departure.png.
- Chain: after WILL_WON → DEPARTURE_INTRO; Guild sections + Q_GuildTrainingDeparture (save/guild0* deleted).
- Open: the hero is still the child model (growing up = swapping to the adult model, the original does this between INTRO and the duel); MeleeApprentice; the duel with Whisper → DEPARTURE_MELEE_TEST_*.

## Step 186 – adult hero (MESH_HERO)
- graphics.big has the adult base body **MESH_HERO** (19 primitives, 77 bones). The ANIM_HERO_* clips (idle/walk/run/strike/kick/block/hit) are compatible. Native scale is 1 for both models (MESH_YOUNGHERO_02 is also ~200 units tall; the difference comes from the skeleton).
- WalkActivity: `heroMesh()` → MESH_HERO when guild && (marker `guild0.adult` or test file `adult_test`). The guild0.adult marker is written when DEPARTURE_INTRO is queued (after WILL_WON). The model swap happens on the next level load (no live swap).
- Huawei: adult_test + dummy_test on the training ring: an adult, correctly animated hero, 58 FPS. Evidence: docs/evidence/week-186-adult.png. In the tight interior (guild_inside) the camera ends up in the back — CAM_BACK_IN tuned for the child.
- Open: clothes are separate meshes (MESH_HERO_APPRENTICE_SHIRT_01/TROUSERS_01/BOOT_L/R_01/GLOVE_L/R_01) — the hero is in underwear; they need to be drawn on the same skeleton. Then the duel with Whisper.

## Step 187 – apprentice clothes on the adult hero (geometry)
- Native `NativeScene.addHeroPart(fd,name)` (scene-jni.cpp): loads a part mesh, appends its materials to the hero asset (primitive.material += base) and remaps per-vertex joint slots from the part's skeleton to the hero's by bone name. JSON: part/primitives/bones/matched/mats[[name,id,maps0,maps1,maps2]].
- WalkActivity: with adultHero() loads MESH_HERO_APPRENTICE_SHIRT_01, TROUSERS_01, BOOT_L/R_01, GLOVE_L/R_01. Huawei: every part has matched==bones (19/11/10/10/30/30), the clothes follow the skeleton (hood, shirt, trousers, boots, gloves), 58–60 FPS. Evidence: docs/evidence/week-187-clothes.png.
- **Open: clothes are white.** Part materials have maps[0]=0 (no diffuse); only maps[1]=804–808. Swapping maps1→maps0 changed nothing (texture count stays 314). Most likely the diffuse/colour comes from the clothing definition in game.bin (OBJECT_APPRENTICE_* / dye), not from the mesh. Next: find the clothing definition and its texture.

## Step 188 – apprentice clothes textured (fix for step 187)
- Cause of the white clothes: primitives choose materials via **per-triangle `triangleMaterials`** (materials.hpp), not only via `primitive.material`. addHeroPart shifted only `material`, so the clothes drew with the hero's skin materials. Fix: `triangleMaterials[i] += base`.
- **Correction to step 187:** the guess that the texture comes from game.bin/dye was wrong — the mesh materials are enough (textures 314 → 318).
- Huawei (adult_test + dummy_test): white-and-blue apprentice outfit with hood, leather gloves, trousers, boots; 60 FPS. Evidence: docs/evidence/week-188-clothes.png.
- Next: the duel with Whisper after DEPARTURE_INTRO (CS_GUILD_DEPARTURE_MELEE_TEST_*).

## Step 189 – duel with Whisper (DEPARTURE melee test) → grade → GM_DONE
- Dumped DEPARTURE_MELEE_TEST_OVER/END/A, GM_DONE, MAZE_START. Tags ME and GM → TheRealGuildmaster.
- Chain: DEPARTURE_INTRO → MELEE_TEST_OVER (= `duelSetup`) → dummyPhase=6 "Pojedynek: pokonaj Whisper n/6" (duelStrike: "Uderz" within 2.5 m of Whisper; **simplification**: Whisper does not attack, grade is always A) → MELEE_TEST_END + MELEE_TEST_A + GM_DONE. RemoveHeroWeapons = no-op. scene_test with MELEE_TEST_OVER sets duelSetup; dummy_test moves the hero next to Whisper.
- Huawei (scene_test + adult_test): OVER 6/6, duel hit 1..6, END 10/10 ("All right, you can stop now."), A 1/1 ("Almost perfect. That's an A."), GM_DONE 15/16 ("Before you can graduate, there is one final test… Enter the Guild Woods and go to the log at the top of the hill." … "Good luck."). Evidence: docs/evidence/week-189-duel.png.
- Next: the final test in Guild Woods (GuildWoods.tng, CS_GUILD_DEPARTURE_MAZE_START at the log, Maze).

## Step 190 – Guild Woods region (GuildWoods.lev)
- WalkActivity: flag `woods` (intent region=woods or test file **woods_test**, also works with the Guild button) → guild=true, lookout=false; LEVEL = `FinalAlbion\GuildWoods.lev`, THEME_SET REGION_HERO_GUILD_WOODS, sections {NULL, Q_GuildTraining, Q_GuildTrainingWoodsDeparture}, slot woods0. Guild triggers (auto intro) are gated by `&&!woods`.
- Note: a backslash in Java strings written via Python/sed got lost again → fix with Edit (`"FinalAlbion\GuildWoods.lev"`).
- Huawei (woods_test + adult_test): region woods, 111/111 objects, 165 textures in 490 ms, 58–60 FPS; adult hero in apprentice clothes on the hillside among rocks and a fence. Evidence: docs/evidence/week-190-woods.png.
- Next: no menu button and no transition after GM_DONE; the log at the top of the hill → CS_GUILD_DEPARTURE_MAZE_START (Maze, MazeCreationMarker, MK_GTD_MAZES_HERO_1/2).

## Step 191 – Guild → Guild Woods + CS_GUILD_DEPARTURE_MAZE_START
- WalkActivity: once GM_DONE finishes (gmDoneScene) → `guild -> woods`: new WalkActivity with region=woods, finish().
- In woods: quest "Test końcowy: idź do kłody na szczycie wzgórza"; within 6 m of MK_GTD_MAZES_HERO_1 → create CREATURE_RIVAL_HERO_MAZE at MazeCreationMarker (tag MAZE) + CS_GUILD_DEPARTURE_MAZE_START. dummy_test teleports the hero to the log.
- Huawei (woods_test + adult_test + dummy_test): woods has 25 spawns (bandit archers, Whisper teen apprentice …), Maze created (actor 25), MAZE_START 24/26: "I suppose you are wondering how you pass the final test then?" / "…You must defeat me, using all you have learnt in your years of training." / "We'll begin with your sword. Hit me, if you can." Skipped: CreateEffect MAZE_TELEPORT_IN_01, CS_MAZE_TALK_HAPPY_LOOP. Evidence: docs/evidence/week-191-maze.png.
- Next: the test against Maze (sword → bow → Will): scenes CS_GUILD_DEPARTURE_SKILL_TEST_HIGH / WILL_TEST_HIGH / MAZE_WIN, then EXIT_WOODS (graduation).

## Step 192 – final test against Maze → MAZE_WIN → EXIT_WOODS
- Dumped SKILL/WILL_TEST_HIGH (only an ME line), MAZE_WIN, EXIT_WOODS (markers MK_GTM_WD_* are in the Guild, not the woods).
- WalkActivity (woods): after MAZE_START → re-create Maze (the chain's removeAll() removes it; `mazeIdx` remembers the index from create(), because actorName does not contain "MAZE") → dummyPhase=7, 9 taps of "Uderz": 3 sword hits within 3 m of Maze, 3 "bow shots", 3 "Will casts" (**simplification**, Maze does not fight back) → CS_GUILD_DEPARTURE_MAZE_WIN → `woods -> guild exit` (intent region=guild, exitWoods=true; woods_test is ignored then) → in the Guild CS_GUILD_DEPARTURE_EXIT_WOODS + marker guild0.graduated.
- Huawei (woods_test + adult_test + dummy_test): maze test 1..9, MAZE_WIN 22/22 ("That's enough. Yes, quite impressive, for a novice." … "you have passed your final test, and you are ready to receive your Guild Seal"), EXIT_WOODS 21/21 (Guildmaster: "Well. This is the day, lad." … "The graduation ceremony will take place in the Chamber of Fate…"). Evidence: docs/evidence/week-192-exit.png.
- Next: graduation ceremony in the Chamber of Fate — CS_GUILD_CEREMONY / SEAL_GIVE / SEAL_RECEIVE (probably FrescoDome.tng).

## Step 193 – graduation ceremony (FrescoDome, CS_GUILD_CEREMONY)
- CS_GUILD_SEAL_GIVE/RECEIVE are not scenes ("Missing selected definition") — they are animations inside CS_GUILD_CEREMONY (85 commands). Markers MK_GTC_* are in **FrescoDome.tng** (section NULL).
- WalkActivity: region `dome` (intent region=dome or test file dome_test): LEVEL `FinalAlbion\FrescoDome.lev`, THEME REGION_FRESCO_DOME, sections NULL/Q_GuildTraining/Q_GuildTrainingDeparture, slot dome0. After EXIT_WOODS → `guild -> dome`. In dome: creature templates + GUILDKEEPER, WHISPER_TEEN_APPRENTICE, THUNDER, MAZE_CUTSCENE, GUILD_APPRENTICE_M/F (without them: "Creature appearance is not loaded"); create GM at MK_GTC_GMSTART and WHIS at MK_GTC_WHISSTART, then CS_GUILD_CEREMONY → CEREMONY_DONE, quest "Absolwent Gildii".
- Huawei (dome_test + adult_test): GM=13, WHIS=14, THUNDER=15, MAZE=16; CEREMONY 70/85, all 8 Guildmaster lines with lipsync ("Let the apprentices approach." … "Now take your Guild Seals, and venture forth as Heroes!"), 56–60 FPS. Unhandled: Crowd* (apprentice crowd), NoDialogCam, StartTimeCode, WaitForCamera, EnableSounds.
- **Open:** the FrescoDome interior renders almost empty/dark (flat ground, a few steps) — a level problem (lighting/geometry/sky of the dome, probably no cave/interior theme). Evidence: docs/evidence/week-193-ceremony.png.

## Step 194 – FrescoDome diagnosis (dome not visible) — IN PROGRESS
- In dome: setFadeCulling(false) + setBatchCulling(false) → HUD "25 draw, 0 culled" (previously 19 culled), but the walls are still invisible: the hero stands on a flat, dark plane (terrain 96×96, z=76.8) under the sky.
- Population (debug log `population …` in dome, step 194 debug): all 25 instances load, positions are correct (dome origin 4685.35,4301.46,76.9; frescoes on a ring of ~27 m; MK_GTC_* markers in the same frame). Assets: MESH_GUILD_FRESCO_DOME_INT_01 (8063 tri, 10 materials), DOME_ROOF_01 (3874 tri, z 23–29 m), PILLAR_01 ×7, frescoes ×13 (16 tri), door, Sword of Aeons, Jack's shield.
- **Suspicious:** bounds of DOME_INT_01 [-2760,-3091,-5 … 231,231,2687] (×0.01 = from −27.6 to +2.3 m) — only one quadrant around the origin; PILLAR_01 z from −4.6 to 0 m (hangs downward). Hypotheses: (1) the mesh is quadrant-symmetric (kind-4 `repeat` copies / mirror helpers not applied), (2) wrong winding/back-face culling for the interior faces, (3) building lighting (ENVIRONMENT_THEME1, night 21:00) makes it black against the dark sky. Next: draw DOME_INT without GL_CULL_FACE and with fixed bright lighting to tell (2)/(3) from (1).
- Evidence: docs/evidence/week-194-dome-free.png, week-194-dome-look.png.
- **Step 194 result:** new native `NativeScene.setNoCull(boolean)` (flag `noCull` in scene-jni.cpp: GL_CULL_FACE stays off for batch draws). In dome it is on → the stepped dome geometry becomes visible (right side of the frame, docs/evidence/week-194-dome-nocull.png). So hypothesis (2) partly confirmed: the interior was back-face culled (probably the winding of mirrored instances / det<0 is not handled for DOME_INT). The dome still looks incomplete (one quadrant) → next check hypothesis (1): kind-4 `repeat` copies / mirroring of DOME_INT_01, and the dark lighting at 21:00.
- **Step 194, cont.:** cause (1) confirmed — the dome consists of 6 segments MESH_GUILD_FRESCO_DOME_INT_01..06 (each ~60°, bounds in the log) + CAVE_01 + TUNNEL_01; resolveStaticObject for BUILDING_GUILD_FRESCO_DOME_01 returns only INT_01. New native `NativeScene.addMeshLike(fd,mesh,definition)` adds a mesh as an extra instance with the model matrix of an existing instance of `definition` (call before loadBatchMaterials). In dome: INT_02..06, CAVE_01, TUNNEL_01 → 53 draws, 72773 tri, textures 158, 60 FPS; the dome walls go all the way round. Evidence: docs/evidence/week-194-dome-parts.png.
- Still open: very dark (21:00 + ENVIRONMENT_THEME1, no MARKER_LIGHT ×18 lights from the tng), the generic grass terrain is visible as the floor (FrescoDome.lev has a flat terrain at z=76.8 — probably to hide/skip it in dome). Proper fix: read the building's part list from game.bin instead of the hard-coded list.

## Step 195 – dome: no terrain, brighter
- Native: flag `hideTerrain` (scene-jni.cpp, set together with setNoCull) skips drawing terrainGroups — the flat grass of FrescoDome.lev is gone, the stone floor of the dome shows.
- WalkActivity.setTime: in dome the hour is forced to 13:00 (CEREMONY sets SetTime 21; without interior lights MARKER_LIGHT everything was black). Temporary until local lights from the tng are supported.
- Huawei (dome_test + adult_test): ceremony with subtitles ("These are dark times…"), visibly brighter, no grass. Evidence: docs/evidence/week-195-dome.png.
- Open: the scripted ceremony camera sees CAVE_01 walls (that mesh spans ±85 m and probably is the cave backdrop around the dome — check whether its placement needs another transform/helper) and one black wall (material without a texture?). Next: placement of CAVE/TUNNEL, the part list from game.bin instead of the hard-coded one, MARKER_LIGHT.

## Step 196 – Chamber of Fate interior correct (no CAVE/TUNNEL)
- MESH_GUILD_FRESCO_DOME_CAVE_01 (±85 m) and TUNNEL_01 do NOT belong to BUILDING_GUILD_FRESCO_DOME_01 — they covered the ceremony cameras. Removed from the addMeshLike list; only INT_02..06 remain (with INT_01 from the resolver).
- Huawei (dome_test + adult_test): during CS_GUILD_CEREMONY the full Chamber of Fate interior shows — arches, stained glass, round windows, the central glass mosaic, stone floor; subtitles of the Guildmaster's lines. Evidence: docs/evidence/week-196-dome.png.
- The step 195 black wall was part of CAVE — gone. Still to do: the part list from game.bin instead of the INT_02..06 constants; MARKER_LIGHT instead of forcing 13:00; the apprentice crowd (Crowd*). Next in the story: after CEREMONY_DONE the hero leaves the Guild as a Hero (Guild Seal) — the adult open-world quest.

## Step 197 – full woods → Guild → dome chain verified on Huawei
- One run (woods_test + adult_test + dummy_test, 10× "Uderz"): region woods → MAZE_START 24/26 → maze test 1..9 → MAZE_WIN 22/22 (ANIM_RIVAL_HERO_MAZE_TELEPORT_OUT) → `woods -> guild exit` → EXIT_WOODS 21/21 → `guild -> dome` → region dome → GM/WHIS/THUNDER/MAZE created → CEREMONY 70/85 with the CS_GUILD_SEAL_GIVE (GM, 3.93 s) and CS_GUILD_SEAL_RECEIVE (HERO) animations → CEREMONY_DONE. Evidence: docs/evidence/week-197-chain.png.
- The transitions from steps 191–193 (until now only tested with shortcuts) work end to end.

## Step 198 – apprentice crowd at the ceremony (CrowdCreateMixed)
- FrescoDome.tng: crowd markers GCC1..GCC5, 24–25 MARKER_BASIC each under the same name (one per apprentice; CrowdTeleport GCC,GCCn moves the crowd between sets). activeMarker() throws "Ambiguous" for them.
- Native `NativeScene.markerPositions(name)` → flat x,y,z of all active markers with that name. Host.crowd(defA,defB,marker): up to 12 apprentices (alternating CREATURE_GUILD_APPRENTICE_MALE/FEMALE) on the GCC1 markers (spawn at MK_GTC_HEROSTART + relocateActorByUid). CrowdTeleport/CrowdAnimate/NoDialogCam/StartTimeCode/WaitForCamera/EnableSounds = no-op.
- Huawei (dome_test + adult_test): `outro crowd 12/25 at GCC1`, CEREMONY 82/85 (left: PlayMusic, CS_HERO_LISTEN4, a WHIS animation), 56–60 FPS (one p99 spike of 217 ms while spawning). Evidence: docs/evidence/week-198-crowd.png (stained-glass frame, subtitles).
- Open: moving the crowd between GCC2..5 and cheering (SCRIPT_CHEER_3); a limit of 12 because of spawn cost.

## Step 199 – crowd moves between sets (CrowdTeleport)
- WalkActivity keeps `crowdUids` (crowd actor UIDs); Host.crowdTeleport(marker) moves them onto the markers of the given set (relocateActorByUid). OutroPlayer: `CrowdTeleport GCC,GCCn` → crowdTeleport(arg 1).
- Huawei (dome_test + adult_test): `outro crowd 12/25 at GCC1` → teleports to GCC5, GCC2, GCC4, GCC3 (12 each), CEREMONY 82/85. Evidence: docs/evidence/week-199-crowd.png.
- Still open: CrowdAnimate (cheering), ceremony music MUSIC_SET_CUTSCENE_GUILD_CEREMONY, CS_HERO_LISTEN4.

## Step 200 – ceremony music
- Cause of the skipped `PlayMusic MUSIC_SET_CUTSCENE_GUILD_CEREMONY`: the file `Fable/data/Sound/CUTSCENE-GuildCeremony.ogg` was missing on the phone (the code was fine). Pushed all 28 missing `data/Sound/CUTSCENE-*.ogg` (≈20 MB total; 3.6 GB free on the phone).
- Huawei: `outro music CUTSCENE-GuildCeremony.ogg`, CEREMONY 83/85 (remaining: HERO CS_HERO_LISTEN4, WHIS ST_OPINION_APPROVAL_WAVING_AT_DISTANCE — clips missing from the hero/Whisper banks).
- Note for setting up a new device: the music for later cutscenes is now on the phone too.

## Step 201 – last ceremony commands: 85/85
- CORRECTION to step 200: the "listen" clip was NOT missing. graphics.big has CS_HERO_LISTEN01..05 (zero-padded), the script says CS_HERO_LISTEN4. candidates() now also tries a zero-padded single digit for CS_* names.
- WHIS ST_OPINION_APPROVAL_WAVING_AT_DISTANCE: no clip of that name in the bank → SUBSTITUTE ANIM_VILLAGER_MALE_INTERACT_WAVE_PEOPLE_IN_STREET_01 (visual choice, not the engine's mapping).
- CORRECTION to steps 198–200: CrowdAnimate was counted as "executed" although it did nothing. It now plays cheering clips (VILLAGER_MALE_CHEER_LOOP_01/02, VILLAGER_FEMALE_CHEERING_JUMPING_01: substitutes; the script's timing arguments are ignored). STILL no-ops counted as executed: NoDialogCam, StartTimeCode, WaitForCamera, EnableSounds. So "85/85" does not mean full fidelity.

## Step 202 – scripted extras were invisible in the Guild regions (fixed)
- CORRECTION to steps 193–200: the logs reported GM/WHIS/THUNDER/MAZE/crowd as created, but NONE of them was drawn, and the hero stood under the dome floor. I had judged by logs (and did not open the step 197/199 screenshots). Always check the picture; quick check: `prof draw_calls` must change when actors appear.
- Cause 1: OutroPlayer Host.create() and crowd() spawned into section Q_NewOakValeIntro, inactive in guild regions (active: NULL, Q_GuildTraining, Q_GuildTrainingDeparture) and inactive sections are skipped by the renderer. Now extraSection() = Q_GuildTraining when guild. This also affects create() in guild/woods/lookout scenes (MAZE in the woods etc.) — those have NOT been re-checked visually yet.
- Cause 2: buildWalkCollision() ran before addMeshLike, so INT_02..06 had no floor. Moved before it: 7383 → 27239 collision triangles.
- Cause 3: hero height fell back to the hidden terrain (76.8). teleport(HERO) in dome uses the marker z; startHeight() probes the floor from terrain+4 m when heroZ is NaN.
- Also: crowd actors were saved in dome0 and 12 more were added each run (36 found). Crowd scripts are now CROWD_<k> and reused after a load. Test save dome0* deleted from the phone.
- Huawei: GM with Thunder and Maze on the podium, crowd of apprentices, hero walks on the floor afterwards; 54–60 FPS, up to 124 draws / 83k tri; p99 spike ~290 ms during the scene. Evidence: week-202-ceremony.png, week-202-floor.png.
- Open: after the scene the camera sits close to the hero's side; crowd facing is fixed (yaw 0); re-check woods/guild scenes visually; lights; part list from game.bin; then leaving the Guild.

## Step 203 – visual re-check of the woods and Guild scenes after step 202
- Huawei run woods → dome, judged by SCREENSHOTS: Maze visible in MAZE_START, during the maze test and in MAZE_WIN; Guildmaster visible in EXIT_WOODS; then the dome ceremony starts. Evidence: docs/evidence/week-203-woods.png. NOT re-checked visually: the lookout scene and the earlier training scenes.
- Seen: during the maze test Maze stands right against the hero (both on the log marker) and does not fight back (simplified test).
- MAZE_START is 24/26: CreateEffect MAZE_TELEPORT_IN_01 and one MAZE animation are still skipped.
- The loading text now names the region instead of always "Oakvale".

## Step 204 – visual check of training + lookout; grades; child hero at the lookout
- ONE uninterrupted Huawei run from the dummy (dummy_test + guild_inside, only "Uderz" taps) through PASSED, wake-up, melee, archery, Will, departure, woods, maze test, EXIT_WOODS into the dome ceremony (the log ended during the ceremony). Characters visible in all captured shots: week-204-training.png. Lookout arrival with Maze: week-204-lookout.png.
- FIX $GRADE: the subtitle showed the literal "$GRADE" with no voice. Host.speak maps it to TEXT_QST_028_GUILDMASTER_SKILL_GRADE_A / WILL_GRADE_A (voice + lipsync play). Always A: the simplified tests cannot be failed and measure nothing.
- FIX: with the guild0.adult marker left from an earlier playthrough the lookout arrival (childhood) showed the ADULT hero. adultHero() is now false in lookout. Same risk remains for replaying the Guild training after graduating: the marker is global; a real "new game" must clear guild0.* and save/*.
- Evidence of both fixes: week-204-fixes.png. How to launch: main screen button Lookout = tap 540 956 (lookout0.arrived must be absent).
- Open: CS_LOOK_LEFT clip, RegisterActor MeleeApprentice, CreateEffect; speaker label "Teen_whisper"/"Apprentice_female" in subtitles; dome lights; leaving the Guild.

## Step 205 – "Nowa gra" and readable speaker names
- MainActivity button "Nowa gra (od początku)" (tap 540 1204; Lookout 956 and Guild 1080 unchanged) with a confirm dialog. newGame() moves save/ and the (slot|guild|lookout|woods|dome)0.* files to save_backup/ (ONE backup, the previous one is replaced), then starts Oakvale. Files go through save_backup.new and are put back on failure or after an interrupted attempt (these failure paths are NOT tested). No UI to restore the backup yet.
- Huawei: 5 items moved, slot0.json in the backup has the same md5, Oakvale started with no save and the child hero. Afterwards the phone's previous progress was restored (same md5). Evidence: week-205-newgame-dialog.png, week-205-newgame.png.
- Subtitle speakers: teen_whisper → Whisper, apprentice_female → Apprentice. Built, NOT checked on screen yet.

## Step 206 – leaving the Guild: dome → Guild → Lookout Point → Guild
- DATA: FinalAlbion.wad holds 139 REGION_EXIT_POINT (Active, Radius, MessageRadius, EntranceConnectedToUID) and 187 REGION_ENTRANCE_POINT. The wad directory entry precedes the name: name-28 = size, name-24 = offset (u32). EntranceConnectedToUID does not match any entrance UID in wad/wld/gtg (encoding unknown), so pairs were taken from geometry. HeroGuildComplexInside exits: (160.1,9.9) south gate → Lookout, (226.5,120.7) → Woods, (97.0,152.5) → dome.
- CEREMONY_DONE now writes guild0.ceremony (= graduate), and the hero leaves the dome to the Guild entrance at (97.0,150.0). graduate() enables checkExits(): south gate r=3 → Lookout, and back. The player must open the south gate first ("Otwórz drzwi"). Intent extras spawnX/spawnY/spawnYaw/hour override the saved position and hour.
- CHOSEN, not data: the return trigger at (3382.43,3577.46) r=1.5, where the hero is stopped by the Guild gate from outside; whether the original shows any scene between the ceremony and the Guild was not established.
- adultHero() in lookout = ceremony done AND arrival scene played.
- Huawei: ceremony 85/85 → Guild; gate opened → Lookout; back → Guild; hour 11 carried over; 46–60 FPS. Evidence: week-206-exit.png, week-206-return.png. Tests used exit_test (spawns the hero at the south gate); the walk from the dome door to the gate was NOT tested. Phone progress restored afterwards.
- BUG open: the HUD hint "Absolwent Gildii: wyjdź…" does not show (questText gets cleared somewhere). Also open: Guild ↔ Woods and Guild → dome for graduates; Lookout's other exits (70.9,33.9) and (35.4,86.5); camera very close to the hero at the gate.

## Step 207 – exit hint, spawn height, walk from the dome door to the south gate
- HUD hint: the birthday quest overwrote questText every frame in ALL regions, so the training hints (step 180+) were hidden too. It is now written only when !guild. "Absolwent Gildii: wyjdź przez południową bramę" is visible; the training hints were NOT re-checked on screen.
- Region spawns carry z (spawnZ): the dome entrance is in the library, floor 20.62 vs terrain 20.00; with heroZ=NaN the hero sank in and was stuck.
- The dome entrance point (97.0,150.0) lies inside a bookcase (maybe moved by a script in the original; not established). If the spawn is blocked the hero is moved forward along its facing to the first free spot (here 0.5 m).
- New native blockedHere(x,y,feet,r). Note: collideMove lets a BLOCKED start move anywhere, so path searches must check blockedHere; blockedGrid is terrain-based and unusable on raised floors.
- files/walk_test: BFS (0.5 m, 15 s on the Huawei, freezes the game: test only) + stick input. Huawei: ceremony → library → courtyard → south gate, 468 cells, finished at (4736.0,3569.2); 46–60 FPS. Evidence: week-207-walk.png. The earlier blocked runs were faults of the test search, except the sinking and the bookcase.
- Open: pairing key of EntranceConnectedToUID; next regions from Lookout Point (70.9,33.9) and (35.4,86.5); Guild ↔ Woods for graduates.

## Step 208 – first open-world regions: Picnic Area and Greatwood Entrance
- DATA (inferred, consistent for all pairs checked): exits leading to the same map share the HIGH 32 bits of EntranceConnectedToUID. Picnic and Greatwood_1 share 0x027a8900 = LookoutPoint; BowerstoneBridge, BowerstonePosh and Warehouses share 0x001642c9.. = BowerstoneSlums_v2. With the region neighbours in the .wld this gives the pairs. Lookout W exit → Picnic Area, S exit → Greatwood_1; BowerstoneBridge (part of the Lookout region) (79.0,92.7) → Bowerstone South (203.9,64.2). Tool: `python -I tools/region_graph.py`.
- WalkActivity: table WILDS (key, title, level list, theme) – a region runs as the lookout variant (no Guild scenes) with its own save slot <key>0. ContainsMap maps in full, some SeesMap as "~" background. Exits in checkExits(); positions from the data. "Nowa gra" also moves picnic0.*/greatwood0.* files. Test hook: files/place_test "x y yaw" (Lookout only).
- Huawei: Lookout → Picnic → Lookout and Lookout → Greatwood → Lookout; 257 and 500 objects, all textures loaded, 58–60 FPS. Evidence: week-208-regions.png.
- Open: NO creatures appear in either region (NPC -1.0 m; sections/quests not activated, enemies not implemented); time is frozen at the saved hour (20.4, dark); further exits of Greatwood; Bowerstone; inventory (.items) is separate per region and should be shared.

## Step 209 – one inventory for the Guild part, visible in the pause menu
- Step 208 fix: tools/region_graph.py crashed (`\b` lost in the regex); now runs, 315 entries.
- itemsFile(): every guild-mode region (Guild, dome, woods, Lookout, picnic, greatwood) uses guild0.items; childhood Oakvale keeps slot0.items. Old per-region files (dome0/woods0/lookout0/picnic0/greatwood0.items) are merged into guild0.items on first load and deleted (log "items merged from ...").
- The items code lives in the anonymous outroHost; the outer class reaches it through Runnable loadItemsHook (Java: no casting to an anonymous type). Access is synchronized on heroItems (render vs UI thread).
- Pause menu shows "Ekwipunek" with counts (gold and experience orbs named in Polish, other items by their object name, e.g. "Iron longsword"). Huawei: picnic0.items with STICK=2 + guild0.items STICK=13 → 15, shown in the pause menu and written back (first try lost the merge: guild0.items was read with put() after the merge; now merge()). Evidence: week-209-inventory.png.
- Open: item names from the game's text bank instead of object names; using/equipping items; experience orbs should become experience, not items.

## Step 210 – item names from the game's text bank
- The installed game has only data/lang/English, so there are no Polish item names. text.big holds TEXT_OBJECT_<X>_TITLE; OBJECT_HERO_STICK has no entry.
- WalkActivity.itemName(obj): OBJECT_HERO_ → OBJECT_, then textOf("TEXT_"+k+"_TITLE"), with pretty() as the fallback. Gold and experience orbs keep the Polish labels.
- Huawei, pause menu in the Guild: "Iron Longsword ×6", "Yew Longbow ×4", "Stick ×13" (fallback). Evidence: week-210-item-names.png. The player's save was used read-only: normal launch, no test files.

## Step 211 – experience orbs shown as experience
- Pause menu: "Doświadczenie: N kul" line, then "Ekwipunek" without OBJECT_EXPERIENCE_ORB. Pickup subtitle: "Doświadczenie +N kul(a/e)". Polish plural via orbWord().
- Storage is still OBJECT_EXPERIENCE_ORB in guild0.items (no format change). How much experience one orb gives, and the Strength/Skill/Will split, are NOT ported (unknown). Hero levels and spending experience are open.
- Huawei: "Doświadczenie: 12 kul" above the inventory. Evidence: week-211-experience.png. The orbWord fix (2–4 → "kule") was built and installed but not seen on screen.

## Step 212 – research: experience value of an orb (no code change)
- names.bin has no OBJECT_EXPERIENCE_ORB. The definition is THING_EXPERIENCE_ORB (global index 2384, class THING), plus STATS_EXPERIENCE_POOL/STRENGTH/SKILL/WILL_ITEM and INVENTORY_CATEGORY_EXPERIENCE_* (UI) definitions.
- The THING_EXPERIENCE_ORB payload (328 bytes) holds only the base fields, decoded with tools.make_engine_policy_fixtures.tag(), all tags matched: RenderFadeDistance 64, MinHealth -0.1, MeshHeight 2, MeshRadius 1, PersistenceFlags 1, no default script. No tag of ~40 guessed names (Experience/ExperienceValue/Amount/Value/...) occurs.
- Conclusion (inferred): the experience amount is assigned by code when the orb is spawned (quest script / creature death), not by the definition. The training dummy amount lives in the compiled quest code (exe), not in data. SlopPort keeps counting orbs. Next source to check: the exe's GiveHeroExperience / orb spawn call sites (tools/ghidra).

## Step 213 – research: where Fable sets experience amounts (no code change)
- Fable.exe strings: EXPERIENCE_GRANT_SMALL/MEDIUM/LARGE/XLARGE/HEROIC (0x1301c04...), per-quest ints (ArcheryExperience, TempleExperience, BountyHuntExperience, ...), classes CTCDExperienceOrb, CTCHeroExperience, CTCGeneratesExperienceOnKilling, CExperienceDef, CHeroExperienceDef. None of these names is in names.bin, game.bin or script.bin. A file search of the install (excluding the exe) was stopped after 5 minutes without a hit.
- Each name has exactly one code reference: `lea reg,[obj+off]; push reg; push "Name"; mov ecx,ctx; call 0x410be0`. 0x410be0 is called the same way for GoldReward, RenownReward, ArcheryHighScore, NumTriggers... → it is the save-game int transfer (inferred). So the amounts are quest object members, set in code (constructor or script), saved by name.
- Next (RE work, not started): find the quest object owning EXPERIENCE_GRANT_* (the caller at VA 0xf2d6fc, field offset from the lea) and its constructor writes; the same for the CTCDExperienceOrb amount and the Guild training orb. Until then SlopPort counts orbs only.

## Step 214 – research: EXPERIENCE_GRANT_* in Fable.exe (no code change, values NOT found)
- The function at VA 0xf2d6e0 (this=esi, ctx=arg) transfers a block of script globals: +0x3c EXPERIENCE_GRANT_SMALL, +0x40 MEDIUM, +0x44 LARGE, +0x48 XLARGE, +0x4c HEROIC, +0x50 NPC_COMMENT_FREQUENCY, +0x54 NPC_COMMENT_DISTANCE, +0x58 AmbushTradersNakedBoastCost, ... Each call is ctx->Transfer(name,&field,&default) via 0x410be0, and the default comes from 0x40e160 = `xor eax,eax; ret` (0).
- 0x410be0 dispatches on the context mode ([ctx+0x18], jump table 0x410c9c), so the values most likely arrive by load from a file or save, not as constants in code. No constructor writes immediates to +0x3c..+0x4c (byte-pattern scan). No tag(name) hash is in game.bin, script.bin or frontend.bin. No plain ini/txt in the install holds them.
- Tool: tools/exe_disasm_xp.py (capstone, run WITHOUT -I; prints the code around EXPERIENCE_GRANT_SMALL).
- Next: the jump table cases of 0x410be0 and the caller of 0xf2d6e0, to find the file or stream it reads (possibly a packed file inside a .big). Parked: low value for gameplay now.

## Step 215 – first creature generators (Greatwood_1)
- DATA: the regions are "empty" because every placed creature there belongs to a quest section (Greatwood_1: 14 creatures of the bandit-hostage quest BH_*; Lookout: 18 villagers of quest scripts), correctly hidden. Road life in Fable comes from MARKER_CREATURE_GENERATOR: Greatwood_1 has 3 (other wild maps 0). Fields: CreatureFamilies[], GenerationRadius 12–20, SelfTrigger FALSE, TriggerOnActivate TRUE (driven by separate activation triggers – not ported).
- game.bin CREATURE_GENERATION_FAMILY payload: 01 00 01 00 00, tag("Creatures")=0xc50c0369, u32 count, count × u32 global definition index, then 3 tagged ints (0x8e4f3a87 = 1..5, likely level/difficulty; 0x44bb321c=0; 0xf633f6ef=1). E.g. WASPS_01 = 4× CREATURE_HORNET_01, BEETLES_01 = 4× CREATURE_STAG_BEETLE, BASIC_BANDITS_01_A = BANDIT_GRUNT_LEVEL1_A+B, WOOD_NYMPHS_01 = 1 nymph.
- native spawnLoadedCreature: marker "@x,y,z,yaw" = a world point (generators have no script name). It still needs a loaded kind: the greatwood preload adds HORNET_01, STAG_BEETLE, WOOD_NYMPH_01.
- WalkActivity.runGenerators(): the hero within 22 m fires a generator once per visit. Hardcoded family per generator: 0 hornets, 1 beetles, 2 nymph (level 1, no bandits until hostile AI exists). 3 m ring, scripts GEN_<g>_<k>, section Q_GuildTraining. Actors restored from the region save are reused, not duplicated (the first version failed with "script name already exists").
- Huawei, test hook files/gen_test (hero 8 m north of generator 1): 4 stag beetles visible around the generator (zoomed screenshot checked), 60 FPS. Evidence: week-215-generators.png. Hornets and nymph were NOT seen on screen. The beetle kind uses ANIM_CREATURE_CHICKEN_NEW_IDLE (wrong idle chosen by the kind loader) – open. No AI, no random family choice, no despawn.

## Step 216 – creature idle: prefer animations named like the creature
- native/creatures.hpp: the CAppearanceDef scan reads raw u32 values, so a stray MBANK id could win (STAG_BEETLE → ANIM_CREATURE_CHICKEN_NEW_IDLE). New creatureNameBonus(): +10 when the animation name contains a word (>=4 letters, not CREATURE/LEVEL) of the definition name.
- Huawei Greatwood (gen_test): STAG_BEETLE → ANIM_STAG_BEETLE_IDLE_ON_GROUND_01, beetles now lie flat. Unchanged: bandits ANIM_BANDIT_IDLE_01, hornet ANIM_HORNET_HOVER_IDLE, Maze combat idle. Evidence: week-216-beetle-idle.png. Other regions/villagers were not re-checked on screen (the bonus can change their idle choice only when a name word matches).
- Found: CREATURE_WOOD_NYMPH_01 is missing from the loaded kinds (kind load failed, reason not logged) → generator 2 cannot spawn the nymph. Open.

## Step 217 – creature load failures are reported; >80-bone creatures load; hornets on screen
- loadCreatures JSON now has "skip_reasons" (up to 16 "DEF: reason", sanitized). Greatwood: "CREATURE_WOOD_NYMPH_01: bone count unsupported".
- native/creatures.hpp: the loader accepts up to 255 bones (was 80). The GPU skin shader holds 80 bones (bones[240] vec4); meshes above that already take the CPU skinning path in the draw code.
- files/gen_test now holds the generator index (0..2, default 1).
- Huawei: generator 2 "spawned 1/1 CREATURE_WOOD_NYMPH_01", ~59 FPS, BUT the nymph was NOT visible in screenshots near the generator (cause unknown: CPU path, scale, or placement – open). Generator 0: 4 hornets clearly visible hovering (week-217-nymph-hornets.png, bottom row).
- New bug seen: the "Porozmawiaj" (talk) button appears next to the hornets – talk targeting does not exclude non-human creatures. Open.

## Step 218 – generated creatures are not talkable
- WalkActivity: after scene.nearestActor(x,y,TALK_RANGE), an actor whose script starts with "GEN_" is dropped (near=-1). Limitation: a talkable NPC standing behind a generated creature is then also not offered (nearestActor returns one actor); a native filter by creature kind would be better.
- Huawei, gen_test 0: the hero walked among the 4 hornets, no "Porozmawiaj" button (it showed in step 217). Evidence: week-218-no-talk-hornets.png.

## Step 219 – bone palette sized by the GPU (nymph still NOT confirmed on screen)
- Correction to step 217: there is NO CPU skinning path for actors. The actor draw (scene-jni.cpp ~line 453) uses only skinProgram, and actor parts are uploaded only when bones <= the palette (line ~227). So a >80-bone kind loaded but was never drawn.
- The skin vertex shader is now built with bones[skinMaxBones*3], skinMaxBones=clamp((GL_MAX_VERTEX_UNIFORM_VECTORS-48)/3, 80, 255). Huawei reports 1024 → 255. Upload (line ~227) and hero (~429) checks use skinMaxBones. Other actors were not visibly affected (60 FPS in Greatwood).
- Log: "generator GEN_g_k at [x,y,z] hero ...". Nymph GEN_2_0 at (3266.08,3344.59,41.19), hero 8 m north, HUD "NPC 8.0 m". Screenshots show only a small shape behind the hero's hood; rotating the camera did not give a clear view. Status: spawned, drawable in principle, NOT verified visually. Next: a test camera aimed at an actor, or log the draw-call delta.
- Kind JSON: CREATURE_WOOD_NYMPH_01 mesh MESH_NYMPH_WOOD_01, idle ANIM_CREATURE_NYMPH_ON_FLOOR_IDLE_01 (lying on the floor – could explain why it is hard to see), bound 78.

## Step 220 – wood nymph confirmed on screen
- gen_test now places the hero 5 m east and 2.5 m north of the generator, facing west, so the hero no longer hides the creature.
- Huawei, generator 2: the >80-bone CREATURE_WOOD_NYMPH_01 is drawn: a crouched figure lying on the ground (ANIM_CREATURE_NYMPH_ON_FLOOR_IDLE_01) at the generator, HUD "NPC 5.6 m", 60 FPS. Evidence: week-220-nymph.png (zoomed crop). Step 219's bone palette is therefore confirmed. The pose looks like a resting/hidden state; the real nymph behaviour (rise, fight) is not ported.

## Step 221 – Greatwood Lake region; placement parser tolerates stray control bytes
- DATA: the Greatwood_2 west exit (3206.00,3376.55, r 3) and the Greatwood_4 exit share the high bits 0x3b8b97.. → both lead to Greatwood_3 (map origin 3008,3200). Pair: Greatwood_2 exit → Greatwood_3 entrance (3125.58,3337.76, yaw -2.528, z 51.40); Greatwood_3 exit (3130.91,3341.79) → Greatwood_2 entrance (3212.20,3376.21, yaw -0.094, z 47.94). tools/region_graph.py now takes map names as arguments.
- WILDS + "lake" (REGION_GREATWOOD_LAKE: Greatwood_3 + background ~LakeFiller_01, ~Filler_09, ~Greatwood_2, ~Greatwood_4). Save slot lake0; "Nowa gra" moves lake0.* too.
- Bug found: the original Greatwood_3.tng has one 0x16 byte inside GameTextDefName ("\x16TXT_SIGN_ORCHARD_FA...") and parsePlacements rejected the whole map. Control bytes other than \n\r\t are now dropped; bytes >126 still fail.
- Test hook files/lake_test (in Greatwood: hero placed at the lake exit). Huawei: Lookout → Greatwood → Lake works, 491 objects, 194 textures, 57–60 FPS; the hero walked onto the lake bridge. Evidence: week-221-lake.png. NOT verified: Lake → Greatwood (the scripted backward walk got stuck on the bridge, the exit was not reached).

## Step 222 – Lake → Greatwood verified
- In the lake, files/lake_test turns the hero at the entrance (3125.58,3337.76) toward the exit (3130.91,3341.79, 6.7 m away). With lake_test, tryExit logs "exit dist <to> <m> at x,y" once a second.
- Finding: straight from the entrance the hero did not move at all (distance stayed 6.68 m for minutes of forward input). After a step backward and a forward run he moved; the exit fired at 3128.54,3340.00 (3.0 m) → Greatwood entrance 3212.2,3376.21, 60 FPS. Evidence: week-222-lake-return.png (left: lake before the exit, right: arrival in Greatwood). So the entrance point itself blocks forward movement toward the exit; cause not investigated (likely collision at the gate pillars). A real player walking in from the lake side reaches it.
- Full chain now verified on the Huawei: Lookout ↔ Picnic, Lookout ↔ Greatwood, Greatwood ↔ Lake.

## Step 223 – Bowerstone South (first town region) + BowerstoneBridge in Lookout
- Fix: LOOKOUT_LEVEL was missing BowerstoneBridge.lev, although REGION_LOOKOUT_POINT has it as ContainsMap (the bridge south of Lookout was void). Lookout now has 278 objects (was 209) and 94k collision triangles.
- Pair: BowerstoneBridge exit (3310.96,3708.68, r 4) → BowerstoneSlums_v2 south entrance (3947.92,4288.19, yaw π/2, z 20.32); slums south exit (3947.84,4282.84, r 4) → bridge entrance (3311.01,3697.52, yaw -1.4934, z 20). The slums exit is 5.3 m behind the entrance, so stepping back fires it.
- WILDS + "bowerstone" (REGION_BOWERSTONE_SLUMS, only ContainsMap BowerstoneSlums_v2, no SeesMap in the .wld). Save slot bowerstone0; "Nowa gra" moves it.
- Huawei (place_test "3311 3702 1.5708"): Lookout bridge → Bowerstone South → back to the bridge. Bowerstone: 621 objects, 359 textures (21.5 MB), loaded in 993 ms, 17 placed creatures (chickens etc., quest-section hidden ones included), 249k collision triangles, 55–60 FPS. Evidence: week-223-bowerstone.png.
- Open: the other slums exits (to Posh/Jail at 3945,4350 and 3853,4302), townspeople (quest sections / no generators), shops, Bowerstone North.

## Step 224 – EntranceConnectedToUID decoded; Bowerstone North
- DATA (confirmed on all 14 checked exits): EntranceConnectedToUID >> 40 = MapUID of the target map (the "MapUID n;" line of each NewMap in FinalAlbion.wld, e.g. LookoutPoint 162441 = 0x27A89). The low 40 bits = low bits of the target REGION_ENTRANCE_POINT's UID. This replaces the step 208 heuristic. tools/region_graph.py now prints "uidlow" for each point and "-> (map, entrance uid)" for each exit.
- Decoded: Lookout W→PicnicArea, Lookout S→Greatwood_1, Lookout DemonDoor exit→DemonDoor_LookoutPoint, Greatwood_1 N→OrchardFarmEast, Greatwood_2 W→Greatwood_3, Greatwood_2 other→Fisherman, BowerstoneBridge→BowerstoneSlums_v2, Slums→Bridge/Posh/Warehouses, Posh→Slums/Jail, Jail→Posh/DesertedFarm, GuildWoods→HeroGuildComplexInside.
- WILDS + "posh" ("Bowerstone North", REGION_BOWERSTONE_NORTH: BowerstonePosh + background warehouses and fillers 01/02/04/05). Pairs: slums exit uid 1828 (3945.13,4350.38) → Posh entrance 291 (3283.39,4201.07, yaw 1.6406, z 25.71); Posh exit 292 (3284.13,4195.86) → slums entrance 1827 (3942.70,4345.64, yaw -1.9548, z 25.71).
- Test hook files/warp_test "region x y yaw": moves the hero once after arriving in that wild region (it fires again on every arrival in that region – test only).
- Huawei: Lookout bridge → Bowerstone South → (warp near the north gate) → Bowerstone North → back to South. North: 422 objects, 263 textures (15.8 MB), 12 placed creatures, 60 FPS. Evidence: week-224-bowerstone-north.png.

## Step 225 – the whole region graph generated from the game data
- New tools/make_region_graph_java.py → android/src/org/slopport/fable/RegionGraph.java (GENERATED, do not edit). It holds 141 regions (RegionName, RegionDef theme, display text key, ContainsMap + '~'SeesMap) and 129 exits (from region, exit x,y,radius, to region, spawn x,y,yaw,z), all resolved via the step 224 encoding (0 unresolved). Rerun the tool after changing it.
- WalkActivity: the hand tables WILDS / LOOKOUT_TO_PICNIC / ... are gone. Region key = RegionName ("GreatwoodEntrance", "BowerstoneSlums", ...), except "lookout" (LookoutPoint, guild-mode variant) and "guild" (HeroGuildComplexInside, keeps its hand-coded gate exit). wildOf(key) builds the level list from ContainsMap plus only the "Filler" SeesMaps (all SeesMaps would load whole neighbouring regions). Title = RegionName with spaces (the TXT_REGION_* text is not used yet). checkExits() loops RegionGraph for the current region, skipping exits inside the same region and exits into the Guild interior (from Lookout the hand-coded gate exit stays).
- So EVERY outdoor region and every exit in the data is reachable in principle. Only Lookout, Picnic, Greatwood, Lake, Bowerstone South/North were seen on the Huawei. Other regions may fail to load (memory, unsupported maps) – untested.
- Save slots now use the region name (e.g. BowerstoneSlums0.json). The keys of steps 208–224 (picnic0, greatwood0, lake0, bowerstone0, posh0) are orphaned (test data only). MainActivity "Nowa gra" moves any "<name>0.*" file.
- Save compatibility: a save whose "level" list is a PREFIX of the current list (maps appended since) is accepted (WalkActivity + WorldState; actors are UID-based). This repairs the step 223 regression: the player's real lookout0.json had failed with "Save map mismatch" since BowerstoneBridge.lev was added. Verified with the player's lookout0.json: "save from a shorter map list accepted", hero restored at 3282.8,3557.4.
- Huawei with the generated data: Lookout bridge → BowerstoneSlums → BowerstonePosh → BowerstoneSlums (621/295 objects, 46–60 FPS). Evidence: week-225-region-graph.png. Bowerstone North now loads 295 objects (step 224: 422 – no ~BowerstoneSlumsWarehouses background, which is not a Filler).

## Step 226 – region tour (STOPPED by the user, partial)
- Test hook files/region_tour (WalkActivity.regionTour): holds the index of the next region. Every region with an incoming exit (67) is visited for about 8 s through leaveTo(), then the next one.
- Run on the Huawei and stopped by the user at 14/67 (Darkwood1 and beyond). Up to there: 0 crashes/restarts. Visited: PicnicArea, GreatwoodEntrance, GreatwoodLake, GreatwoodBanditToll, GreatwoodCaves, GrannysHouse, Greatwood, two DemonDoors, Darkwood1 and others. Per-region quality (objects/FPS/visuals) not yet checked.
- To resume: echo 14 > files/region_tour (after backing up the save), launch, tap Lookout. The player's save is restored.

## Step 226 (finished) – all 67 reachable regions load on the Huawei
- After the user's pause the tour was resumed from index 13. Two native fixes (native/scene-jni.cpp):
  1. The level-list limit went from 16 to 64 ("Too many population levels": Darkwood1 has 59 maps with fillers). Background (~) maps over the memory budget (64 MB geometry / 4096 instances) are now skipped with a log line ("background level over budget, skipped") instead of failing.
  2. The first map of a multi-map region may now have no instances (allowEmpty = levels.size()>1). Eight regions had failed with "Placed population resolved no instances": DemonDoor_BanditCampPath, Darkwood2/3/4/5, Witchwood2, DarkwoodChapel, DemonDoor_Necropolis.
- tour.sh (scratchpad): restarts the app and moves to the next region after 60 s without progress. Gotcha: write files/region_tour with MSYS_NO_PATHCONV=1, or Git Bash rewrites /sdcard and the file is never created.
- Result: 13 regions in the first run, then 54 from Darkwood1 to Bordello. 0 stalls, 0 skipped background maps, "tour done". Log: docs/evidence/week-226-region-tour.log. Only loading was checked, not visuals or FPS in each region (8 s each). The player's save is restored.

## Step 227 – visual + FPS pass over all regions
- tour2.sh (scratchpad) takes a screenshot 5 s after each "tour at". There are 68 shots in 3 contact sheets: docs/evidence/week-227-regions-{0,1,2}.png.
- All regions render terrain, objects and the hero. FPS 58–60 almost everywhere. Lowest: Greatwood Entrance 45, Snowspire Village 43 (549 objects), Oak Bay 55 (888 objects). All within the 45–50 target.
- Defects seen:
  1. DemonDoor_LookoutPoint has a MAGENTA sky. A sky or theme texture is missing for that map (REGION_DEMON_DOOR_LOOKOUT_POINT?). Next step.
  2. Many small regions (Demon Doors, Bandit Camp Boss, Haunted House DD...): the camera sits right behind the hero's back. The spawn is close to a wall, so camera collision pulls the camera in. Expected, low priority.
  3. Caves and Darkwood are very dark. Probably correct (night or theme), not verified against the PC.
- The player's save is restored.

## Step 228 – no sky for ENVIRONMENT_INTERNALS (magenta sky fixed)
- DemonDoor_LookoutPoint uses ENVIRONMENT_INTERNALS (indoor theme). Its SkyGradient/texture is a magenta placeholder because the original draws no sky indoors. scene-jni.cpp now skips the sky pass when themeName contains "INTERNALS"; the screen clears to the fog colour. Huawei: dark background, 60 FPS. Evidence: week-228-dd-lookout-sky.png. The player's save is restored.
- Tour index gotcha: region_tour=N visits region N+1 of the list (tour2 shot numbers are +1 because shot 01 is the start in Lookout).

## Post-weeks TODO
- At the user's request: docs/TODO_PO_TYGODNIACH.md. Priorities: edge shimmer while moving (MSAA, alpha-to-coverage, aniso, LOD fade), mechanics, animations, touch UI and gamepad support.

## Step 229 – anti-aliasing: edge shimmer while moving (user report)
- Cause: WalkActivity rendered into a fixed 640x360 surface (setFixedSize) WITHOUT MSAA, upscaled 3x to 1920x1080. Every edge had triple-size jaggies that jumped from frame to frame.
- Fix: a custom EGLConfigChooser with EGL_SAMPLE_BUFFERS/EGL_SAMPLES 4 → 2 → 0 (log "egl samples=N"); default surface 1280x720. Test override files/render_cfg "W H SAMPLES". Native: width/height are no longer constexpr 640x360; they are read every frame from eglQuerySurface (EGL_DRAW). build-android.ps1 links -lEGL.
- Huawei, Lookout: 640x360 no AA 52.6 FPS | 1280x720 4xMSAA 54.9 FPS | 1920x1080 4xMSAA 40.8 FPS. Default = 1280x720 4x. Evidence (crops): week-229-antialias.png – edges clearly smooth.
- Not done: alpha-to-coverage for cutout materials (foliage, fences) and anisotropic filtering (textures use GL_LINEAR_MIPMAP_NEAREST). Next candidates, see docs/TODO_PO_TYGODNIACH.md §1. A render-quality option in the menu is also missing.

## Step 230 – alpha-to-coverage for cutout materials
- When the surface has MSAA (GL_SAMPLES>0, read once into a2cSamples), the three static/debris cutout draw loops pass cutout=1127 (1000 + ref 127) and enable GL_SAMPLE_ALPHA_TO_COVERAGE. Non-cutout draws turn it off again, and it is also turned off at the start of every frame. The material and skin fragment shaders: cutout>=1000 → discard only for a<ref-24, alpha out = clamp((a-ref)/48+0.5). Otherwise the old hard alpha test. Without MSAA nothing changes.
- Huawei Greatwood Entrance 1280x720: samples 0 = 54.7 FPS, samples 4 + A2C = 51.1 FPS. Fence edges smoother, no holes on the hero. Evidence: week-230-a2c.png (left without, right with).
- Possible risk: A2C stays on after the last cutout draw of a loop until the next state change. If holes appear on transparent effects or the hero, turn it off after each loop. Anisotropic filtering and a quality option in the menu remain open.

## Step 231 – trilinear + anisotropic texture filtering
- Batch textures: GL_LINEAR_MIPMAP_NEAREST → GL_LINEAR_MIPMAP_LINEAR (no visible mip seams). When GL_EXT_texture_filter_anisotropic exists, anisotropy min(4, max) (0x84FE/0x84FF), log "anisotropy N".
- The Huawei GPU does NOT report GL_EXT_texture_filter_anisotropic (dumpsys SurfaceFlinger), so only trilinear applies here. Greatwood Entrance 53 FPS (unchanged). The visual difference in a still frame is minimal (week-231-aniso.png). The player's save is restored.
- The anti-aliasing package (steps 229–231) is done. Open: a quality option in the menu (render_cfg as a UI setting) and checking it in motion with the user.

## Step 232 – basic gamepad support
- WalkActivity: dispatchGenericMotionEvent (SOURCE_GAMEPAD/JOYSTICK): left stick AXIS_X/Y → moveX/moveY (deadzone 0.15, rescaled), D-pad (HAT) as a fallback, right stick AXIS_Z/RZ → padLookX/Y, applied per frame as 2.6 rad/s yaw and 1.6 rad/s pitch. LTRIGGER/BRAKE > 0.5 = block.
- dispatchKeyEvent: A = door when the "Otwórz drzwi" button is visible, otherwise talk; X = strike; B = kick; L1/R1 = block (hold); START/SELECT = pause menu (onBackPressed). Gamepad input sets padMode → touch buttons alpha 0 (except the door button); any screen touch restores them.
- Huawei test with injected events (adb shell input gamepad keyevent): "pad mode true", X → "attack start", START → pause menu and back. Evidence: week-232-gamepad.png. NOT tested: analog sticks (they cannot be injected with input), a real Bluetooth pad, trigger mapping on different pads, menu navigation with the pad (pause/main menu focus), Y (unassigned, reserved for Will), on-screen button hints.

## Step 233 – pause menu navigable with the gamepad
- padFocusMenu(): finds the Buttons of pauseMenu recursively, makes them focusable, and draws the focused one at 1.12 scale with alpha 1 (others 0.7; on the Huawei theme the focused button is also orange). The HUD loses focusability (it used to take focus). START → setPadMode(true) and then pause, so focus is set at once.
- While paused: the D-pad moves focus (Android default), A = performClick on the focused button (no focus → padFocusMenu), B = resume.
- Huawei (injected events): START → "pad menu focus 3 buttons", D-pad down → "Zapisz" highlighted, B resumes. Evidence: week-233-pad-menu.png. Not proven from the log: that A on "Zapisz" really saves (no separate log line). The main menu (MainActivity) is NOT yet pad-navigable. The player's save is restored.

## Step 234 – main menu with the gamepad; pause "Zapisz" verified
- MainActivity.dispatchKeyEvent (SOURCE_GAMEPAD/DPAD): on the first pad key all Buttons (found recursively, collect()) get alpha 0.7 (disabled 0.3); the focused one gets alpha 1 and scaleY 1.2 (OnFocusChangeListener). Without this, Android's default focus was invisible. The D-pad moves focus, A clicks (on ACTION_UP), B = back.
- Pause "Zapisz" from the pad works: "pause save requested" → "save forced (pause menu)" (step 233 had grepped for the wrong line).
- Huawei (injected): 4× D-pad down → "Lookout Point" clearly highlighted. Evidence: week-234-main-menu-pad.png. The player's save is untouched (md5 OK in the earlier run of this step).
- Still open for the pad: a real Bluetooth pad (sticks/triggers), button hints on screen, Y/Will, remapping.

## Step 235 – smooth hero turning
- Clip crossfades already existed (FADE 0.2 s, setHeroBlend; step from 2026-11-28). New: the yaw drawn by setHero is heroDrawYaw, which approaches the target (heroFace or the camera yaw) at most TURN_RATE = 11 rad/s along the shortest arc. It snaps after a frame gap (dt>0.25 s, e.g. teleport or load). Game logic (heroFace for strikes/talk) is unchanged; only the drawn direction is smoothed.
- Huawei smoke test: stick to the right → the hero turns and walks to the right, no artefacts (week-235-turn.png). A 90° turn takes ~0.14 s, too short for the ~0.3 s screenshots, so the smoothing itself is NOT visually proven. The player's save is restored.
- Still open from the animation TODO: walk-cycle speed matched to movement speed (foot sliding), combat animations, creature sets.

## Step 236 – walk speed check; pad hint on context buttons
- Walk/run speed: there is no foot sliding to fix. The movement speed is the clip's root-motion speed (clipSpeed 2.67/6.5 m/s, gs = clipSpeed/stk), and animTime advances with dt. Struck from the TODO.
- Bug from step 232: pad mode set alpha 0 on ALL buttons except the door, which hid "Porozmawiaj" too. Now talk and door stay visible and read "Porozmawiaj (A)" / "Otwórz drzwi (A)" in pad mode. Build OK; not checked on the phone (needs an NPC nearby).
- docs/TODO_PO_TYGODNIACH.md: walking and turning are struck out.

## Step 237 – graphics quality option in the pause menu
- New pause button between Zapisz and Wyjdź: "Grafika: wysoka (720p, wygładzanie)" (1280 720 4) → "średnia (720p)" (1280 720 0) → "niska (360p, szybka)" (640 360 0), cycling. Written to files/render_cfg (step 229 reads it in onCreate), so the change applies after re-entering a region; the label says "– po ponownym wejściu".
- Huawei (pad): START, 2× D-pad down, A → "quality -> 1280 720 0", render_cfg written, label updated. Evidence: week-237-quality.png. Cosmetic: with 4 buttons the "Pauza" title slides under the HUD lines. The player's save and render_cfg are restored or removed.
- TODO §1 got a status line (MSAA/A2C/trilinear/quality done; LOD popping and z-fighting open).

## Step 238 – HUD hidden while paused; quality setting verified after re-entry
- setPaused: hud INVISIBLE while paused, so the "Pauza" title is no longer covered by our HUD lines.
- The "CPU/GPU/BAT" bar seen in every screenshot is NOT ours: it is not in the source and also shows over the main menu and the status bar. It is a third-party overlay on the phone and still covers part of the title.
- Quality verified: pause → "Grafika" pressed twice (→ low) → restart → log "render 640x360", "egl samples=0". The menu setting really applies. Evidence: week-238-pause-hud.png. The player's save is restored and render_cfg removed.

## Step 239 – health bar in the HUD
- WalkActivity: hpBar (custom View, 420x26 px, bottom centre, margin 36): dark background, red fill heroHp/100, gold frame. The render thread calls postInvalidate when |heroHp - hpShown| > 0.5 (no UI work every frame).
- Huawei Lookout: a full bar at the bottom centre, not covering the controls (week-239-hp-bar.png). Not tested with damage (needs a fight; fight_test exists). Will and XP bars are still missing; XP is in the pause menu.

## Step 240 – health bar checked with damage
- Test hook files/hp_test: heroHp=40 once (lastHurtAt=now). Huawei: the bar is 40% full right after, ~93% after 9 s (week-240-hp-damage.png). The bar follows heroHp.
- To check: regeneration looks faster than the code (5 HP/s after 3 s without a hit → ~70 expected after 9 s, ~93 seen). bullyFrame may run more than once per frame, or dt is larger. Not investigated yet. The player's save is restored and hp_test removed.

## Step 241 – CS_LOOK_LEFT → CS_HERO_LOOK_LEFT (open since step 178)
- graphics.big has the animation CS_HERO_LOOK_LEFT (and CS_FEMALE_VILLAGER_LOOK_LEFTU5); the cutscene uses the short name CS_LOOK_LEFT. WalkActivity.candidates() now also tries the generic form "CS_"+type+"_"+core (+"V"), so HERO CS_LOOK_LEFT → CS_HERO_LOOK_LEFT. The same rule should cover other short CS_ names of other actor types.
- Build OK. NOT verified on the phone: the full test needs the child Guild save (dummy_test → orb → ALARM). The expected log is "outro anim HERO CS_LOOK_LEFT -> CS_HERO_LOOK_LEFT", ALARM 25/25.

## Step 242 – CS_LOOK_LEFT verified (and the step 241 rule fixed)
- New test hook files/anim_test "<name>": in any region, runs outroHost.animate("HERO", name) once; log "anim_test <name> ok=…".
- The first run showed that typeOf("HERO") = YOUNG_HERO, so step 241 tried CS_YOUNG_HERO_LOOK_LEFT. Added: for types ending in HERO (other than HERO itself), also "CS_HERO_"+core.
- Huawei: "outro anim HERO CS_LOOK_LEFT -> CS_HERO_LOOK_LEFT", ok=true; the hero turns left (week-242-cs-look-left.png). This should complete ALARM 25/25 (not re-run).
- Note: the HUD showed 36 FPS in Lookout right after loading (earlier 51–55). Probably the early average; if it lasts, check the hpBar overlay (step 239). The player's save is restored.
- FPS check after 70 s in Lookout (720p 4xMSAA, hpBar): 46.5 / 49.4. Within the user's 45–50 target, but below the 54.9 of step 229. Cause not found (thermals vs hpBar overlay); compare with hpBar removed if it gets worse.

## Step 243 – FPS A/B: the health bar is not the cause
- Test hook files/no_hpbar (hides hpBar). Huawei Lookout, ~65 s each: with the bar 47.4 FPS, without 47.3. No difference.
- Most likely cause of 47 vs 55 (step 229): the phone's temperature after a long test series (thermal_zone0 about 45–47°C) and/or alpha-to-coverage (step 230). Not proven. Re-measure on a cool phone, and with render_cfg "1280 720 0" (no MSAA/A2C). Still within the user's 45–50 target. The player's save is restored.

## Step 244 – FPS A/B: MSAA + A2C cost almost nothing
- Huawei Lookout ~65 s each, warm phone (thermal_zone0 ~48°C): 1280x720 without MSAA 47.7 FPS, with 4xMSAA+A2C 47.4 FPS.
- The 55 → 47 drop is caused neither by AA nor by the health bar (step 243). The equal result points to thermal throttling, or a CPU limit, after a long test series. Verify on a cool phone. Keep the default "high".

## Step 245 – first creature AI: generator beetles wander
- Open items closed by the step 225 graph: Bowerstone's other exits (Jail, Warehouses) and the GuildWoods region come from RegionGraph; they loaded and rendered in the step 226/227 tour. Only the Guild interior keeps its hand-coded gate exit.
- WalkActivity.genWander (render thread, called before walker.tick): in GreatwoodEntrance, 5 s after arrival, the actors are scanned once for GEN_* scripts whose name contains BEETLE. Each one walks with NpcWalker.walkTo to a random point 1.5–5 m from its spawn every 4–8 s. If there is no walker (wild regions), one is created. NpcWalker.clipFor: BEETLE → ANIM_STAG_BEETLE_WALK_016|_01. Hornets and the nymph have no walk clip and stay put.
- Huawei (gen_test 1, region_tour 0): "generator 1 spawned 4/4 CREATURE_STAG_BEETLE", "wander actors [17, 18, 19, 20]"; between two shots 6 s apart the beetles moved (one walked up to the hero). Evidence: week-245-beetle-wander.png.
- To check: the second shot showed 41 FPS (the first 51). NpcWalker's A* plan (grid filled at 3 ms/frame) may cost frames; measure longer. No aggression or combat yet. The player's save is restored.

## Step 246 – cost of the beetle wandering
- Test hook files/no_wander (read once as a final field). Huawei Greatwood, ~70 s each with gen_test 1: wandering ON 47.3/48.7 FPS, OFF 50.3/52.0 FPS. About 3 FPS for 4 beetles, probably NpcWalker's per-walk A* grid (3 ms per frame while building). Within the 45–50 target; left ON.
- If it gets worse (more creatures): plain straight-line walking with collideMove for short wander hops, or cache the grid per generator. The player's save is restored.

## Step 247 – beetles attack the hero
- genWander: hero < 6 m and beetle < 12 m from home → walker.walkTo(hero, stop 1.5 m), re-aimed every 0.7 s. Beetle < 1.8 m and cooldown over → walker.stop, faceActor, actorLoop ANIM_STAG_BEETLE_ATTACK_01. After 0.45 s actorLoop "" (idle) and, if the hero is still < 2.2 m: blocked (blockHeld → "block" sound) or -8 HP, "impact" sound, hero hurt clip 8. Cooldown 2.5 s. All values CHOSEN (the creature COMBAT tables are not decoded).
- Huawei (gen_test 1): "beetle 17 attacks / hit hp=92 … 18 hit hp=60…", HP down to 28 in ~10 s, the health bar follows (week-247-beetle-attack.png).
- Open: the attacking beetle is not clearly visible in the shots, so attacks through walls are not ruled out (no line-of-sight check); the hero cannot hurt beetles yet; HP floor 1 means no death; hornets and the nymph stay passive.

## Step 248 – the hero hurts and kills beetles
- strike() → beetleStrike first: nearest wandering beetle within 2.2 m and ±70° of facing takes 35 damage (100 HP, so 3 hits), "impact" sound, ANIM_STAG_BEETLE_HIT_LEFT_01 for 0.6 s (beetleIdleAt then resets to idle), its attack is cancelled and its cooldown pushed back. At 0 HP it leaves wanderHome (no AI). CHOSEN values.
- ANIM_STAG_BEETLE_POSE_DEAD_01A fails in actorLoop with "IllegalStateException: Mesh directory mismatch" (the clip probably belongs to another mesh variant). Fallback: the dead beetle is hidden (setActorHidden).
- Huawei (gen_test 1, 16× pad X): beetles 17, 18, 20 "hurt hp=65/30", then "killed" and "hidden (no dead pose)". Evidence: week-248-beetle-kill.png.
- The killed lines appear twice in the log, probably two logcat readers (an earlier `kill %1` failed); not checked. Open: a real death animation (find the mesh that matches POSE_DEAD), XP/loot for a kill, hero death at HP 0.

## Step 249 – hero death from beetles (simplest version)
- A beetle hit can now drop HP to 0 (previously floor 1). At 0: HP back to 100, the hero is moved to wanderSafe (the position 5 s after arrival, saved at the beetle scan), and all beetles stop and cancel their attacks. Log "hero down -> respawn x,y". No death animation or screen yet.
- Huawei (gen_test 1, no defence): "hero down -> respawn 3292.5,3400.58". Evidence: week-249-hero-down.png.
- Problems: the respawn point is right next to the beetles (gen_test spawns them by the hero), so they attack again at once. A "hit hp=100" line in the same frame suggests a second beetle's pending hit was resolved in the same pass. Better: respawn at the region's entry point plus a few seconds of immunity. The player's save is restored.

## Step 250 – 5 s immunity after respawn; beetles go home
- On hero death: heroImmuneUntil = now+5 s; every beetle cancels its attack and walks back to its home (walkTo home, next wander in 5 s). While immune, pending bites are dropped and beetles neither attack nor chase.
- Huawei: "hero down" 15:17:18.706, next bite 15:17:26.252 (7.5 s later). Explains step 249: the "hit hp=100" line at 18.709 is the killing bite itself (the "hero down" log is written inside that branch before the "hit" line), so no extra damage. The respawn point is still wanderSafe (near the beetles), which immunity plus the walk home makes acceptable. The player's save is restored.

## Step 251 – beetle death animation
- Cause of the step 248 failure: NativeScene.actorLoop does NOT accept the "A|B" alternatives (NpcWalker resolves them itself), so the whole string was treated as one clip name. beetleStrike now splits on "|" and tries each clip in turn.
- Death: ANIM_STAG_BEETLE_FLIP_01 | KNOCKED_DOWN_FROM_HOVER_01 | POSE_DEAD_01A. On the Huawei FLIP_01 resolved ("beetle anim ANIM_STAG_BEETLE_FLIP_01", "beetle 18 killed"), so the beetle no longer disappears. Evidence: week-251-beetle-death.png.
- Open: actorLoop loops the clip, so the beetle may keep flipping instead of staying on its back (needs a play-once-and-hold option in native actorLoop). Correction: in step 248 POSE_DEAD_01A was passed alone (no "|") and still failed, so that clip really does not match the beetle mesh.

## Step 252 – no endlessly looping death
- 1.2 s after the kill (deadHideAt, checked at the start of genWander) the FLIP loop is stopped (actorLoop "") and the body hidden. Huawei: "killed" 15:24:54.598 → "corpse hidden" 15:24:55.803. The beetle flips once and disappears. A lying corpse needs a native "play once and hold the last frame" (not available yet).

## Step 253 – touch UI: virtual stick shown on screen
- stickView: a non-clickable full-screen View added after hpBar (touches pass through to the views below). While movePointer>=0 it draws a ring (radius = 18% of the height, the same as the movement radius in touch()) at the touch-down point and a knob at origin + move*radius. touch() calls postInvalidateOnAnimation on every event.
- Huawei (input swipe 400,800→430,600 over 3 s): ring and knob visible, the hero walks; after the finger lifts the stick disappears (week-253-touch-stick.png). Note: on this landscape screen the y coordinates for `input` are below 1080. The player's save is restored.
- Step 253b: docs/TODO_PO_TYGODNIACH.md got a status section covering steps 242–253.

## Step 254 – line of sight for beetle bites
- beetleClear(p): collideMove from the beetle towards the hero (radius 0.2 m). If the slide ends more than 0.6 m from the hero, a wall is in the way and the bite is cancelled ("bite blocked by wall"). The return expression is redundant (0.41 || 0.6, so effectively 0.6); simplify it.
- Huawei (gen_test 1, hero stands behind the stone wall as in steps 247–250): 25 s, 13× "blocked by wall", 0 hits. So the earlier bites DID go through the wall. Unchecked: a bite on open ground (collideMove might stop against the hero himself → false "blocked"). Next test: place the hero on the far side of the wall (warp_test). The beetles still play the attack animation behind the wall. The player's save is restored.

## Step 255 – bites on open ground still work
- warp_test "GreatwoodEntrance 3290.5 3398.08 0" (the generator 1 centre, written after arrival) + gen_test 1: in 25 s beetles 17/18/20 hit repeatedly (HP down to 4, then death/respawn with "hit hp=100"), 0× "blocked by wall". So beetleClear does not block bites on open ground, and the hero does not count as a wall. The warp itself left no log line (warpTest has no log); the result shows it worked. The player's save is restored.

## Step 256 – hornets join the AI (wander/attack/hit/death)
- genWander scans GEN_* actors named BEETLE → kind STAG_BEETLE, HORNET → kind HORNET (wanderKind). Clips per kind: attack ANIM_<kind>_ATTACK_01, hit ANIM_<kind>_HIT_LEFT_01, hornet death ANIM_HORNET_FALL_DEAD_01|DEAD_01. NpcWalker.clipFor: HORNET → ANIM_HORNET_HOVER_FORWARD_01. The hornet clips carry their own height above the ground, so they fly even though NpcWalker places z on the terrain.
- Huawei (gen_test 0 = 4× CREATURE_HORNET_01): hornets fly at the hero, attack (hit hp=84), take HIT_LEFT, and 3 of them were killed with FALL_DEAD_01 (week-256-hornets.png). Log lines still say "beetle …" for every kind (cosmetic). The nymph is left (its own logic/quest). The player's save is restored.

## Step 257 – XP for kills (simple)
- heroXp (int, session only, NOT saved): +10 for a beetle, +15 for a hornet (CHOSEN values; Fable's real XP split into Strength/Skill/Will orbs is not done). The HUD line shows "XP n" once it is >0. Huawei: 3 hornets killed → "xp +15 = 15/30/45", HUD "HP 92  XP 45" (week-257-xp-hud.png).
- Open: XP orbs, the three XP kinds, writing to save/slot0.json, spending XP (Guild).

## Step 258 – real pad: detected, test postponed
- The user paired a Nintendo Switch Pro Controller over Bluetooth; dumpsys input: "Device 12: Pro Controller", getevent /dev/input/event5. During a 90 s `getevent -lt` capture no events arrived (the pad was probably asleep or not used in time). At the user's request the stick/trigger test is postponed. Next time: capture getevent + logcat only after the user says "gotowe". Note Nintendo's A/B and X/Y layout versus Android's KEYCODE_BUTTON_A/B. The player's save is restored.

## Step 259 – FPS 47 → 58: cause found (marker() File.exists every frame)
- Cool phone (33°C) still gave 47 FPS, so heat is ruled out. 640x360 without AA gave 44 FPS, so the game was CPU-bound.
- The prof line gained a split of questFrame: pre/save/mid/father plus seg[0..4] at boohoo/chainScene/arrive/deadDad/quest.tick. Result: seg[1] = autoWalk+checkExits = 8.2 ms/frame. checkExits → tryExit for every RegionGraph exit calls marker("lake_test"); regionTour, graduate and runGenerators add more. Each call did getExternalFilesDir + File.exists on the external-storage FUSE mount.
- Fix: marker() caches the result per name for 1 s and getExternalFilesDir once. Huawei Lookout 720p 4xMSAA: perf fps 58.1 (median frame 16.7 ms = vsync), quest 8.54 → 0.34 ms. The step 229 regression came from the step 225/226 RegionGraph loop (many exits × marker).
- Side effect: creating or deleting a marker file (region_tour, guild0.ceremony, test hooks) is noticed up to 1 s later. The prof instrumentation (profSeg) stays; it is cheap. The player's save is restored.

## Step 260 – Greatwood FPS after the fix; XP is saved
- Greatwood after step 259: perf fps 59.8 (before 50–52), quest 0.29 ms.
- XP: written to save/hero_xp (background thread) after each kill, plus "xp" in the region save body. Read once on the first questFrame and on save load (max of both). Each region has its own save file (GreatwoodEntrance0, lookout0…), so XP lives in its own global file.
- Huawei: 3 hornets in Greatwood → hero_xp "45"; after restarting the game into Lookout the HUD shows "XP 45" (week-260-xp-persist.png). The user's save is restored and hero_xp removed (their save has no XP).

## Step 261 – corpses lie still (play once, hold the last frame)
- Native actorLoop: a clip name starting with "!" plays ONCE and holds its last frame (reactHold; render clamps time to duration-0.001 s). The hold and loop variants of the same clip are cached separately ("#hold"/"#loop" keys). Death clips: "!ANIM_HORNET_FALL_DEAD_01|!ANIM_HORNET_DEAD_01", "!ANIM_STAG_BEETLE_FLIP_01|!ANIM_STAG_BEETLE_KNOCKED_DOWN_FROM_HOVER_01". The corpse stays 20 s (deadHideAt), then it is hidden.
- Huawei (gen_test 0, gamepad X injected with `input gamepad keyevent KEYCODE_BUTTON_X`): "beetle anim !ANIM_HORNET_FALL_DEAD_01", "killed" 16:37:26 → "corpse hidden" 16:37:46 (20 s). 6 s after the kill the hornet lies on the ground by the hero's feet, not flipping (week-261-hornet-corpse.png, in build/shots). perf fps 58.6.
- Test trap found: plain `input keyevent KEYCODE_BUTTON_X` (keyboard source) clicks the focused HUD, which toggles the debug whole-map overview (hud.setOnClickListener). It looks like a broken camera. Always inject with `input gamepad keyevent`. Not a game bug.

## Step 262 – melee auto-target
- beetleStrike: if no enemy is in the ±70° cone, the nearest enemy within 2.2 m at any angle is hit and heroFace turns to it (log "auto-target N"). Without this, hornets that hover beside the hero could not be hit (one test run: 0 hits in 50 presses, hero died twice).
- Huawei: second run, hero turned away by a swipe: "auto-target 18" 16:38:59.334 then "beetle 18 hurt hp=65" 56 ms later. The visual turn of the hero model was not checked on a screenshot.
- The player's save is restored (12 files from the backup pushed back, hero_xp removed). The leftover gen_test hook file from an earlier session was removed too.

## Step 263 – hero death: knockdown, lying, get up
- On HP 0 the hero no longer teleports at once: hurtClip 10 (ANIM_HERO_BACK_KNOCKDOWN_GETHIT_1_1), then bullyFrame's existing chain holds 12 (KNOCKED_OUT_IDLE) for 1.5 s. heroRespawnAt = now + clipDur[10] + 1.5 s - 0.08 s; then HP 100, move to wanderSafe, get-up clip 11. Immunity lasts until respawn + 5 s. strike() is ignored while down. The usual hurt clip 8 is not started by the killing bite.
- Huawei (gen_test 0, no defence): "hero down (knockdown 2.13 s)" 16:44:33.266 → "hero respawned" 16:44:35.327. Shots: hero lying face down with HP 0 (week-263-hero-down.png), getting up with a full bar (week-263-hero-getup.png). 60 FPS.
- First try respawned 0.2 s after the chain had already started the get-up, so get-up began twice; fixed by the -0.08 s offset (second run shows one respawn, no double "get up").
- Open: no death screen/fade, no gold/XP penalty; respawn point is still wanderSafe (near the generator). The player's save is restored.

## Step 264 – bandits in the creature combat AI
- genWander: actor names containing BANDIT get kind "BANDIT". Clips: walk ANIM_BANDIT_WALK_01 (NpcWalker.clipFor, RUN_WITH_SWORD_01 as alternative), attack ANIM_BANDIT_ATTACK_RIGHT_1, hit ANIM_BANDIT_BACK_NORMAL_GET_HIT_1, death "!ANIM_BANDIT_BACK_KNOCKDOWN_GET_HIT_1|!ANIM_BANDIT_DEAD_POSE" (held, step 261). XP +25 (CHOSEN). Damage/HP/cooldowns are the shared creature values.
- Test hook files/gen_family: comma-separated creature list that replaces the generator's family. Only names in setCreatureTemplates load (CREATURE_BANDIT_GRUNT works; CREATURE_BANDIT_GRUNT_LEVEL1 fails with "Creature appearance is not loaded").
- Huawei (gen_test 0, gen_family "CREATURE_BANDIT_GRUNT,CREATURE_BANDIT_GRUNT", GreatwoodEntrance0 save removed for the test): "wander actors [17, 18]", walk at 2.2 m/s, "17 attacks / hit hp=92", 3 hits → knocked-down pose held, "xp +25". Shot: dead bandit lying, the second one walking up, 58 FPS (week-264-bandit-kill.png).
- Found: the player's GreatwoodEntrance0 save already contains GEN_0_* hornets from earlier tests, so generator 0 restores hornets instead of spawning the family. Not changed.
- Open: bandits have no weapon mesh in hand (attack is bare-handed visually), no blocking, no archers (no projectiles); bandits are not placed in real Greatwood generators yet (GW_FAMILY unchanged). The player's save is restored.

## Step 265 – death fade to black, gold penalty
- On hero death: cutsceneFade.requestBlack(1 s back, max(0.3, down-0.4) s to black) — note CutsceneScreenFade's argument order is (fade-in/back duration, fade-out/darken duration). The respawn happens under black, then cutsceneFade.fadeIn() fades back over 1 s. The player loses 10% of quest.gold (CHOSEN; forceSave when >0).
- Huawei (gen_test 0): "death penalty gold -0 = 0" (the test save has 0 gold, so the penalty itself is NOT verified with gold), "hero down" 16:53:50.372 → "hero respawned" 16:53:52.436. Shot 1.3 s after death fully black with HP 0 (week-265-death-fade.png); 3.3 s after death the scene is back, hero standing, full HP, 60 FPS.
- The player's save is restored.

## Step 266 – respawn at the region arrival point
- wanderSafe is now taken on the FIRST genWander call after arrival (log "respawn point x,y"), not 5 s later, so the hero respawns where he entered the region instead of wherever he walked in the first 5 s.
- Huawei (no gen_test): Lookout → GreatwoodEntrance, "respawn point 3291.005,3444.435", about 90 m from generator 0 (3297.64,3354.58). With gen_test the hook places the hero before genWander runs, so tests still respawn by the generator (test-only). Death itself was not re-run in this step. The player's save is restored.

## Step 267 – bandits block some strikes
- beetleStrike: a BANDIT target blocks 30% of strikes (CHOSEN): no damage, "block" sound, walker.stop, ANIM_BANDIT_BLOCK_1 for 0.6 s (beetleIdleAt), log "bandit N blocked".
- Huawei (gen_test 0, gen_family 2× CREATURE_BANDIT_GRUNT, GreatwoodEntrance0 save removed for the test): "bandit 18 blocked", no "bandit block anim" warning, so the clip loaded. In the shot taken 0.25 s later the blocking bandit is hidden behind the hero, so the block pose is NOT visually confirmed (week-267-bandit-block.png, 58 FPS). The shot also shows grunts are barefoot and unarmed (no weapon mesh yet).
- The player's save is restored.

## Step 268 – death penalty and respawn point verified
- Test hook files/gold_test: sets quest.gold = 100 once (goldTestDone).
- Huawei (gen_test 0 + gold_test, no defence): "gold_test 100" → "death penalty gold -10 = 90" → "hero down … -> respawn 3291.005,3444.435" → "hero respawned". So the 10% penalty works, and the hero respawned at the region arrival point (step 266) even with gen_test. Step 266's note that gen_test tests respawn by the generator is wrong: genWander's first call came before the gen_test placement.
- The player's save is restored.

## Step 269 – rigid weapons in creatures' hands
- Native: new JNI NativeScene.setCreatureWeapons("DEFSUBSTR=MESH@BONE;..."), called before loadCreatures. loadCreatures loads each weapon mesh once (loadStaticMesh), binds every vertex to joint 0 with weight 1, appends it to batch->assets (so loadBatchMaterials loads its textures) and adds it as an extra kind (ActorKind.rigidBone) to every matching spawn. Runtime/generator spawns inherit it (extraKinds are copied). Render: while skinning an actor, the world matrix of the named bone is taken from the first non-rigid part that has it (skin × inverse(IBM)) and used as the single bone matrix of the weapon part.
- Default rule (CHOSEN, not from the creature's real weapon data): "BANDIT_GRUNT=MESH_CLEAVER_IRON_01@Bip01 R Hand". Test hook files/weapon_rule replaces it.
- Log on load lists the owner's hand/weapon bones; bandit grunt: Bip01 L Hand, Bip01 R Hand, WEAPON_FOCUS_02, WEAPON_FOCUS_01, WEAPON_SCABBARD_01.
- Huawei (gen_test 0, gen_family 2× CREATURE_BANDIT_GRUNT, Greatwood save removed for the test): both bandits hold a textured cleaver in the right hand that moves with the hand; 60 FPS, textures 187 → 189 (week-269-bandit-weapon.png). Orientation is wrong: the blade points horizontally backwards (needs the weapon's own grip/helper transform). With @WEAPON_FOCUS_01 the weapon was not visible at all (not investigated).
- Open: real per-creature weapon from game data, correct grip orientation, hero weapons, a weapon on the dead body. The player's save is restored.

## Step 270 – weapon grip rotation
- Weapon rule bone may carry "#rx,ry,rz" (degrees); native builds Z*Y*X and applies it after the bone matrix (ActorKind.rigidOffset). Default rule is now "BANDIT_GRUNT=MESH_CLEAVER_IRON_01@Bip01 R Hand#0,0,90" (chosen by eye).
- Huawei, four candidates via files/weapon_rule: 0,90,0 and 0,-90,0 → blade horizontal backwards (like no rotation); 90,0,0 → blade hidden along the arm; 0,0,90 → handle in the fist, blade down/forward. Final build with the default: during a fight the bandit holds the cleaver properly and swings it (week-270-weapon-grip.png, 60 FPS, HP 92 after a hit).
- Still a guess, not the game's grip data. The player's save is restored.

## Step 271 – bandits from the real Greatwood generators (random family)
- runGenerators: generators 0 and 1 pick the BASIC_BANDITS_01_A family (2× CREATURE_BANDIT_GRUNT; the template, since _LEVEL1_A/_B appearances are not preloaded) with probability 1/3, otherwise their old family. Log "generator N family BASIC_BANDITS". Which generator really lists which families is NOT decoded (CreatureFamilies[] per marker); the 1/3 and the 0/1 assignment are CHOSEN. Actors restored from a region save keep their saved kind.
- Huawei (no gen_family hook; gen_test 0 only positions the hero; Greatwood save removed for the test): first try "generator 0 family BASIC_BANDITS", "spawned 2/2 CREATURE_BANDIT_GRUNT", both armed with cleavers (week-271-generator-bandits.png, 60 FPS). The player's save is restored.

## Step 272 – hero holds a sword
- Weapon rule "HERO=MESH@BONE#rx,ry,rz" creates one rigid kind (Scene::heroWeaponKind) in loadCreatures; the GPU hero pass draws it after the hero's skinned parts, with the hero's bone world matrix (heroSkin × inverse(IBM)) × grip rotation as the single bone. WalkActivity appends "HERO=MESH_SWORD_IRON_01@Bip01 R Hand#0,0,90" in wild regions only (CHOSEN; not the player's equipment, no sheathing). Only the GPU-skinned hero path draws it (the CPU-skinned fallback does not).
- Huawei (Lookout → GreatwoodEntrance, no other hooks): log "hero weapon MESH_SWORD_IRON_01 bone Bip01 R Hand"; standing hero holds the iron sword blade-down in the right hand (week-272-hero-sword.png); during the strike (gamepad X) the sword swings up over the head with the arm (week-272-hero-swing.png). 60 FPS, textures 189 → 190.
- Open: strikes still use the UNARMED animations (no sword attack clips), sword not saved as equipment, no sheathe/draw. The player's save is restored.

## Step 273 – sword strike animations
- In wild regions (where the hero has the sword, step 272) HERO_CLIPS 3/4/5 load ANIM_HERO_STRIKE_RIGHT_1 / STRIKE_LEFT_2 / STRIKE_RIGHT_3 instead of the UNARMED strikes; on failure the unarmed clip is kept. First try with ANIM_HERO_SWORD_1/2/3 failed ("Mesh directory mismatch or entry not found" – those names are not hero clips).
- Huawei (Lookout → GreatwoodEntrance, gamepad X twice): clips 4/5 loaded (durations 1.27 s / 1.13 s; they carry 1.0 / 1.8 m root movement – not checked whether the strike moves the hero), the hero slashes with the sword held in a real sword pose (week-273-sword-strike.png, 60 FPS). The second press logged a new "attack start", not "attack combo" – combo timing with the longer clips not checked. Hit ranges/damage unchanged. The player's save is restored.

## Step 274 – sword combo checked; sword only shown in combat
- Combo with the sword clips (8 gamepad X presses 0.3 s apart, no screenshots in between): attack start → combo → combo → start → combo → combo; each strike's hit test fires ~0.46 s after it starts. The combo log still prints the static HERO_CLIPS names (UNARMED_…), but the durations (1.13/1.27 s) show the sword clips are playing. Step 273's "no combo" was caused by the slow screenshot between presses.
- New JNI NativeScene.setHeroWeaponShown(boolean) (Scene::heroWeaponShown). WalkActivity: the sword is shown while attacking/blocking or with an enemy (wanderHome) within 10 m, and for 4 s after that; otherwise it is hidden (logs "sword drawn"/"sword sheathed"). No draw/sheathe animation and no scabbard on the body.
- Huawei: arrival "sword sheathed" (hero empty-handed, week-274-sword-sheathed.png), X at 17:30:33.371 → "sword drawn", 17:30:38.485 → "sword sheathed" (5.1 s). The player's save is restored.

## Step 275 – draw/sheathe animations (log-verified only)
- HERO_CLIPS 13 = ANIM_HERO_COMBAT_POSE_UNSHEATHE_INTO_QUICK_01, 14 = ANIM_HERO_COMBAT_POSE_SHEATHE_FROM_QUICK_01 (both 0.4 s, 77 tracks). When the sword visibility from step 274 flips and the hero is not attacking/hurt/down, the clip plays through the hurtClip slot (movement paused for 0.4 s).
- Huawei: both clips loaded ("clip 13/14 … duration 0.4"); X at 17:33:23.467, "sword sheathed" 17:33:28.956. The screenshot came after the 0.4 s clip, so the motion itself is NOT visually confirmed. Known mismatch: the sword is hidden at the START of the sheathe clip and shown at the START of the draw clip (should switch mid-clip). The arrival "sword sheathed" line from step 274 did not appear in this run (the attack came first) – not investigated. The player's save is restored.

## Step 276 – crossbow archers; sword switch mid-clip
- Sword visibility now switches halfway through the 0.4 s draw/sheathe clip (swordSwitchAt); if the clip cannot play, it switches at once.
- genWander: names containing ARCHER → kind "ARCHER". Between 2.5 and 10 m the archer stops, faces the hero, plays ANIM_BANDIT_CROSSBOW_FIRING_01 and 0.6 s later the shot resolves (rangedShot set; reach 12 m, same wall check, block, damage 8, death path as melee). Cooldown 3 s. Closer than 1.8 m it uses the bandit melee attack. Hit/death clips and XP (+25) are the bandit ones. Walk: ANIM_BANDIT_CROSSBOW_WALK_01. Weapon rule added: "BANDIT_ARCHER=MESH_BANDIT_CROSSBOW_01@Bip01 R Hand#0,0,90". There is NO visible bolt/projectile (instant hit after the clip). All values CHOSEN.
- Huawei (gen_test 0, gen_family 2× CREATURE_BANDIT_ARCHER, Greatwood save removed for the test): "archer 17 fires" / "archer 18 fires", "bolt dist=3.20" and "bolt dist=8.39" → hit hp=76, 68, 60, 52. Shots: both archers in the aiming pose (week-276-archers-aim.png, before the crossbow rule: empty hands); with the rule the crossbow loads (textures 190 → 191) and the hero staggers from a bolt with the sword drawn (week-276-archer-hit.png). The crossbow's grip rotation was not checked closely. The player's save is restored.

## Step 277 – archers in real generator groups; strike root motion answered
- runGenerators: a bandit group (step 271, 1/3 for generators 0/1) is now 50/50 "GRUNT+GRUNT" or "GRUNT+ARCHER" (CHOSEN). Log "generator N family A+B" (the "spawned n/m X" line still names only the first member).
- Huawei (gen_test 0, no gen_family hook, Greatwood save removed for each try): tries 0–3 hornets, try 4 "generator 0 family CREATURE_BANDIT_GRUNT+CREATURE_BANDIT_ARCHER", then "archer 18 fires".
- Strike root motion (open item from step 273): WalkActivity moves the hero only from clipSpeed of clips 0–2 (idle/walk/run), and gs = 0 while attackLeft > 0, so strikes never move the hero's position. Screenshots of slashes showed the hero in place. The native renderer's handling of the clip's own root track was not checked separately. The player's save is restored.

## Step 278 – visible crossbow bolt (2026-12-12)
- Weapon rule "PROJECTILE=MESH_ARROW_SINGLE@-" loads the arrow as projectileKind (all vertices on joint 0). Java archer fire calls NativeScene.fireProjectile(from archer hand height, to hero chest, flight 0.25 s; test hook files/bolt_slow = 2.5 s). The bolt leaves 0.35 s after the fire clip starts. Native keeps at most 32 and drops them when finished.
- Draw (scene-jni.cpp, GPU hero pass after the hero weapon): identity model matrix, bone 0 = basis with **mesh Y** along the flight direction and **scale 0.01**. The log "projectile MESH_ARROW_SINGLE bounds -11.76,-60.67,-12.48..11.75,68.73,12.45" shows the long axis is Y and the units are cm (~1.3 m long before scale). The first version (mesh X along the flight, no scale) drew a huge dark slab across the screen (bolt1.png).
- Huawei after the fix (gen_test 0, gen_family CREATURE_BANDIT_ARCHER×2, bolt_slow, Greatwood save removed): "generator 0 spawned 2/2 CREATURE_BANDIT_ARCHER", "archer 17 fires", "archer 18 fires", "archer 17 bolt dist=3.2". The screenshot shows a bolt of normal size in the air between the archer and the hero, tip pointing at the hero. HP fell 84→52. FPS 48–60.
- Pitfalls: gen_family needs full definition names (plain "ARCHER" → "Creature appearance is not loaded", 0/2). region_tour rewrites its index file, so remove it right after "tour 1/67 -> GreatwoodEntrance" (twice, 3 s apart) or the tour continues. Tours write other regions' saves (Bowerstone/Orchard/Picnic/Fisherman); delete those when restoring.
- Save restored from backup: files dir = 9, save = 12; test hooks removed.
- Still open: weapon/grip transforms and the 0.01 bolt scale are CHOSEN by eye or from bounds, not read from game data. The native root-track check and real generator family data are also still open.

## Step 279 – strike root motion from game data (2026-12-12)
- The clip log shows the sword strikes carry root movement: STRIKE_RIGHT_1/RIGHT_3 move -180 cm over 1.133 s and STRIKE_LEFT_2 moves -100 cm over 1.267 s. That is the same axis and units as WALK (-266.67 cm/s = clipSpeed 2.67 m/s). This answers step 277: the port ignored a real forward lunge.
- WalkActivity: strikeSpeed[0..2] = |movement|·0.01/duration, read in the step-273 sword-clip path (j0). attackFrame moves the hero along heroFace (or yaw) at that speed while attackLeft>0, through collideMove + pushOutOfActors + groundHeight, so the lunge cannot pass through walls or enemies. Only wild regions load STRIKE clips, so the guild and town are unchanged.
- Huawei, Greatwood, 3× gamepad X: "attack start dur=1.13333" and "strike lunge clip 3 1.5884253 m/s" (= 1.80 m / 1.133 s). The camera follows the hero, so the screenshot only confirms there is no glitch.
- First try did nothing: the speed was computed in the generic clip path, which the sword clips skip with `continue`.
- Save restored (9 / 12).

## Step 280 – generator families from game data (2026-12-12)
- Greatwood_1 TNG (inside FinalAlbion.wad) has 3 MARKER_CREATURE_GENERATOR blocks. Their local positions + (3264, 3296) equal GW_GEN 0/1/2, so the TNG order is the port order. CreatureFamilies[] per generator:
  - 0: WASPS_01-05, BASIC_BANDITS_01_A/01_D/02_A/02_B/03_A/03_B/04_A/04_B
  - 1: WASPS_01-03, BEETLES_01-02, BASIC_BANDITS_01_A/B/C, 02_D, 03_A/B/C, 04_B/C, WOOD_NYMPHS_01-02
  - 2: WASPS_01-05, BEETLES_01-02, BASIC_BANDITS_01_B/C/D, 02_A/C/D, 03_A/C, 04_A-D, WOOD_NYMPHS_01-02
- New tools/dump_generator_families.py decodes CREATURE_GENERATION_FAMILY members from game.bin (uses world_inventory.definition_index + audit_engine_alpha.payload). Examples:
  - BASIC_BANDITS_02_x = ARCHER_LEVEL1 + 3 GRUNT_LEVEL1
  - 03_x = 2 archers + 3 grunts
  - 04_x = LEADER + 2 archers + 2 grunts
  - WASPS_02 = 2 HORNET_LEV_02 + 2 HORNET_01
  - BEETLES_02 = 2 STAG_BEETLE + 2 STAG_BEETLE_QUEEN
- WalkActivity.runGenerators: removed the CHOSEN 1/3 bandits and 50/50 archer rule. Each generator now picks uniformly from its real family list, filtered to levels _01/_02 (CHOSEN: the real level gating by hero progress is not decoded; the tagged int 0x8e4f3a87 = 1..5 is probably the level). Members map to the preloaded template kinds (grunt/archer/hornet/beetle variants share the template look; the leader and queen kinds are not ported yet). Log line: "generator g family NAME = members".
- Huawei, gen_test 1, 4 runs: "generator 1 family WOOD_NYMPHS_02 … spawned 1/1 CREATURE_WOOD_NYMPH_01" ×2, "family BEETLES_02 … spawned 4/4 CREATURE_STAG_BEETLE" ×2. A bandit family was not drawn in these runs (the bandit spawn path itself was verified in steps 271–278). Save restored (9 / 12).
- Still open: the weapon grip and bolt scale are CHOSEN. The level filter is also CHOSEN, and the queen/leader kinds are not loaded yet.

## Step 281 – family levels from data; bandit leader and beetle queen (2026-12-12)
- The CREATURE_GENERATION_FAMILY tagged int 0x8e4f3a87 is the family level. tools/dump_generator_families.py now prints it. Examples: WASPS_01=1, WASPS_03=3, WASPS_05=5, BASIC_BANDITS_01_x=2, 02_x=3, 03_x=4, 04_x=5, BEETLES_02=3, WOOD_NYMPHS_02=5. Greatwood_1 has 24 distinct families: 1×L1, 6×L2, 6×L3, 5×L4, 6×L5.
- WalkActivity: GW_FAMILIES now holds the full CreatureFamilies[] lists. FAMILY_MEMBERS and FAMILY_LEVEL are generated from the tool output (all 24 families). runGenerators allows families with level ≤ min(5, 2 + heroXp/150). That mapping of hero progress to level is CHOSEN: the engine's real rule is not decoded. With XP 0 only L1–L2 families (wasps 01 and bandits 01) can appear.
- New templates in Greatwood: CREATURE_BANDIT_LEADER (mesh MESH_BANDITLIEUTENANT_01; uses the BANDIT AI) and CREATURE_STAG_BEETLE_QUEEN (mesh MESH_STAG_BEETLE_QUEEN; uses the STAG_BEETLE AI). loadedKindFor maps LEADER_LEVELn to the leader template and the queen to itself.
- Huawei: the gen_family hook "CREATURE_BANDIT_LEADER,CREATURE_STAG_BEETLE_QUEEN" gave "spawned 2/2"; the screenshot shows the red/armoured lieutenant, 60 FPS, textures 194/194. A natural roll with XP 0 gave "family BASIC_BANDITS_01_C" (L2). Save restored (9 / 12).
- Note: the bolt's 0.01 scale is not a guess. The mesh data is in centimetres like every other mesh (the hero is 194 units tall), so 0.01 converts cm to m.
- Still open: the weapon grip offset (#0,0,90 on Bip01 R Hand) is CHOSEN. The leader and queen use generic AI and stats.

## Step 282 – creature stat fields: lead only (2026-12-12)
- Tried to read HP/damage for the leader and queen from game.bin. The field tags are not CRC32 of the field names: crc32("Creatures") ≠ 0xc50c0369, and plain/inverted CRC also fail for "HitPoints".
- Byte diff of CREATURE_HORNET_01 vs CREATURE_HORNET_LEV_03 (both 1151 bytes): most differences are u32 definition references. The only numeric one is a float at payload offset 641 (after tag bytes b4 78 00 00 / 0x80 0x40): 4.0 → 5.0. This may be a level-scaled stat; not confirmed.
- Next step for whoever continues: find the tag-hash function in Fable.exe (definition loader) or match tags across many creatures, then map HitPoints/Damage. Until then the leader and queen use the generic bandit and beetle values (CHOSEN).

## Step 283 – definition field hash solved; creature Health from game.bin (2026-12-12)
- game.bin field tag = zlib.crc32(name, 0xffffffff) ^ 0xffffffff (CRC32 without the final xor). Check: "Creatures" → 0xc50c0369. Field names come from Fable.exe strings: hash every identifier and match it against the payload u32s. This makes every definition field readable from now on (step 282's lead is resolved).
- New tools/dump_creature_health.py ROOT FIELD DEF… prints a float field. Health values: BANDIT_GRUNT 20, BANDIT_ARCHER 15, BANDIT_LEADER 80, STAG_BEETLE 1, STAG_BEETLE_QUEEN 20, HORNET_01 4, HORNET_LEV_03 5, WOOD_NYMPH_01 25.
- WalkActivity: DEF_HEALTH map, startHp(actor) = Health × 5 (looked up by actorName). This replaces the flat 100. The ×5 scale is CHOSEN so that a grunt keeps its 3 hits of 35; the ratios between creatures are the game's. Log line: "creature N DEF start hp V".
- Huawei, gen_family STAG_BEETLE+BANDIT_LEADER: "creature 19 CREATURE_STAG_BEETLE start hp 5.0" then "beetle 19 killed" after one strike. With this scale the leader has 400 HP (12 hits). Save restored (9 / 12).
- Next: use the same hash to read hero weapon damage, the creature damage fields, and the hero level rule for family levels. The ×5 scale and the hero-XP-to-level rule are still CHOSEN.

## Step 284 – damage fields: not found yet (2026-12-12)
- Object/creature definitions list component definitions by global index, e.g. GRUNT: CCreatureStatsDef 9864, CEnemyDef 8976, CWeaponDef 8903, CCreatureDef 9867; LEADER: CCreatureStatsDef 9892, CCreatureDef 9889; BEETLE: CWeaponDef 10482, CCreatureDef 10483; HORNET: CWeaponDef 9087, CCreatureDef 10414; OBJECT_IRON_LONGSWORD has a CWeaponDef too.
- Matching hashed Fable.exe identifiers against these component payloads found only "Stats", "Type" and "Class". The damage/attack field names are not plain identifiers in the exe; they may be built at runtime or prefixed. A float diff over shared tags (grunt/leader/beetle/hornet CCreatureDef) found no 0.5–500 values that differ.
- Next: read the CCreatureStatsDef / CWeaponDef loaders in Fable.exe (REA/decompiler) to get the field names or byte layout. Until then damage stays CHOSEN: hero 35 per strike, beetle 8, archer bolt and bandit values as in steps 264–276.
## Step 285 – bandit leader tested in combat (2026-12-12)
- Huawei, gen_family CREATURE_BANDIT_LEADER, 25× gamepad X: "creature 19 CREATURE_BANDIT_LEADER start hp 400.0", 2× "bandit 19 blocked", then killed after about 12 landed hits (400 / 35). Matches step 283.
- Fix: startHp was evaluated on every hit (getOrDefault evaluates its default eagerly), which only spammed the log; it now runs only on the first hit (containsKey). Built and installed; this log fix was not re-run on the device. The kill log still says "beetle N killed" for every kind (cosmetic). Save restored (9 / 12).

## Step 286 – damage not in the stats component (2026-12-12)
- The GRUNT CCreatureStatsDef (index 9864) is only 67 bytes: 0100010980bb379cffffff5b6c61b3ffffffff9abb98ecfbffffff4a6838260000000057de7e2700000000ef26c50800000000a03829e10000803f129763f00000803f, i.e. tag/value pairs with values -1, -1, -5, 0, 0, 0, 1.0, 1.0. None of the tags hash from exe identifiers (ASCII or UTF-16, with or without class/m_ prefixes).
- Conclusion: melee damage is not a plain field in the creature or weapon components. In Fable it is probably computed in code (the hero's strength stat × weapon) or kept in action/attack definitions. Finding it needs Fable.exe decompilation. Not started.

## Step 287 – damage from game data; one data-derived scale (2026-12-12)
- Ghidra/REA could not finish analysing Fable.exe (16 MB) within its 330 s startup deadline. Instead, CamelCase tokens from the exe were combined into candidate names and hashed (step 283 hash). Results: tag 0xa7a6f0f9 = "Damage" (in the CWeaponDef component); 0xf633f6ef = "GenerationTypes" (family field). The family level tag 0x8e4f3a87 is still unnamed.
- CWeaponDef Damage values:
  - Hero swords: OBJECT_IRON_LONGSWORD 3, STEEL 4.5, EBONY 9, LEGENDARY 18.
  - Bandits: OBJECT_BANDIT_WEAPON_01/02 2; BANDIT_SWORD_SMALL/MED/LONG 2/3/3; BANDIT_SWORD_LIEUTENANT_01 10, _02 17; BANDITKING_SWORD 12.
  - Crossbows all 1; their bolts 0, so ranged damage is computed elsewhere.
  - Natural weapons: CREATURE_STAG_BEETLE 1, CREATURE_HORNET 1. Humans carry their weapon, so their own CWeaponDef is 0.
- CREATURE_HERO Health = 32. The port keeps heroHp 100, so there is one scale DATA_SCALE = 100/32 for everything. This replaces step 283's CHOSEN ×5, the hero's flat 35 per strike, and the creatures' flat 8.
  - Creature HP = Health × 3.125: grunt 62.5, archer 46.9, leader 250, beetle 3.1, queen 62.5, hornet 12.5, nymph 78.
  - Hero strike = 3 × 3.125 = 9.4. That is 7 hits for a grunt, 1 for a beetle, 27 for the leader.
  - Creature hits on the hero = weapon Damage × 3.125: beetle/hornet/archer 3.1, grunt 6.25, leader 31.25.
- Weapon assignment, CHOSEN by name: grunt = OBJECT_BANDIT_WEAPON_01 (cleaver-like); leader = BANDIT_SWORD_LIEUTENANT_01 (the leader mesh is MESH_BANDITLIEUTENANT_01); archer = crossbow (1).
- Huawei, gen_family LEADER+BEETLE: "creature 19 CREATURE_BANDIT_LEADER start hp 250.0" and 4× "creature 19 deals 31.25"; hero HP 100→68→50→18→0, then the knockdown/respawn path runs. Save restored (9 / 12).
- Not in data: Fable also scales damage by the hero's Strength/level, combo multiplier, and armour. Those are not ported, so these are base values.

## Step 288 – Fable.exe decompilation (Ghidra via REA) (2026-12-12)
- Ghidra 12.1.4 needs about 644 s of auto-analysis on Fable.exe (16 MB, 44,685 functions, 18,762 strings). REA's default 330 s startup deadline is too short; it was set to 3,600,000 ms with update_analysis_settings for this session only. A Fable.pdb is referenced (GUID f308a910-fbeb-4fff-9da4-4525bb45a745, age 0x11) but not shipped, so there are no symbols.
- Found the definition-type registry: the function at 0x44c72b (string xref 0x44debd). It registers every def type/component name ("CREATURE", "CCreatureDef", "HERO_COMBAT", "CCreatureStatsDef", "ARMOUR", "CREATURE_GENERATION_FAMILY", …) with a factory label each, e.g. HERO_COMBAT → 0x462433. Ghidra did not create functions at those labels. Pseudocode addresses are VAs; REA treats a bare number with no procedure as a file offset (VA = offset + 0x400000), so pass procedure starts.
- Field serialisers follow the pattern `push "FieldName"; mov ecx,edi; call serialize`, e.g. "NumWaveCreatures"/"Creatures"/"ShortWave" at 0xf26202. The linker tail-merges strings, so many field names exist only as suffixes of longer strings: "Damage" is not a standalone string.
- New tools/fable_field_hashes.json: hash → name for every string and string suffix in .rdata/.data (identifier-shaped only). It resolves "Damage", "Creatures", "Health", "Description", "Attractiveness"/"Scariness" (MAIN_HERO_STATS), and more.
- New tools/dump_def_fields.py ROOT DEF… dumps every recognised field with float and int views.
- Not resolvable from the exe: the HERO_COMBAT_MAIN_PC fields (all tags unknown, e.g. 0xbdc00d1f, 0x81479c47, 0xba0d2c55) and the family level tag 0x8e4f3a87. Their names come from the unshipped .def sources. The values are visible but unlabelled (2.0, 5.0, -16.2, 1.5, 10, 100, 0.25, …). Hero strength/combo multipliers would need runtime tracing of the damage code, which is not done.
- Edits from step 287 are in place and device-verified. No code changes in this step.

## Step 289 – weapon grip from mesh data (WEAPON_FOCUS_01 dummy) (2026-12-12)
- The compiled mesh header has helpers (20 B each), dummies (56 B each) and a name pool. Dummy layout: u32 name hash (zlib.crc32(name, 0xffffffff) ^ 0xffffffff), 3×3 rotation (9 floats, column-major as used), position (3 floats), parent i32. mesh.hpp now keeps helperBytes/dummyBytes/nameBytes; native logs "grip MESH … helpers=… dummies=… names=…".
- Weapon dummies: MESH_SWORD_IRON_01 has WEAPON_FOCUS_01 (0xf0843d80) at (0.06, 15.43, 0.25), plus AUG_01/02, COUNTER_PLACEMENT and TARGET_CURSOR_POINT. MESH_CLEAVER_IRON_01 has WEAPON_FOCUS_01 at (0.57, -1.33, 0.17) and WALL_MOUNT_DUMMY. MESH_BANDIT_CROSSBOW_01 has WEAPON_FOCUS_01 at the origin and SHOT_CREATION_DUMMY at (12.7, 62.17, -14.24). MESH_ARROW_SINGLE has WEAPON_FOCUS_01 and SHOT_CREATION_DUMMY.
- New weapon-rule syntax "MESH@BONE#focus": rigidOffset = inverse of the weapon's WEAPON_FOCUS_01 frame (Rᵀ, -Rᵀ·P), attached to the owner's WEAPON_FOCUS_01 bone (both the hero and bandit skeletons have it). This replaces the CHOSEN "Bip01 R Hand#0,0,90" for BANDIT_GRUNT, BANDIT_ARCHER and HERO. Step 269's "invisible on WEAPON_FOCUS_01" was caused by the missing grip inverse.
- Huawei:
  - Logs "grip MESH_SWORD_IRON_01 focus 1", "grip MESH_CLEAVER_IRON_01 focus 1", "grip MESH_BANDIT_CROSSBOW_01 focus 1".
  - Screenshots: the bandit's cleaver hangs at the hip when idle (the animated WEAPON_FOCUS bone follows the sheathed position) and sits in his right hand while fighting. The hero's sword is gripped in the right hand, blade down at idle and forward in strikes.
  - The archer's crossbow was not clearly visible in the one screenshot taken; not verified.
  - 57–60 FPS. Save restored (9 / 12); hooks removed.
- Still open:
  - Fable also uses SHOT_CREATION_DUMMY for the bolt origin; the port still fires from hand height.
  - The step-278 projectile uses its own basis, not WEAPON_FOCUS_01.

## Step 290 – crossbow visible and bolt from SHOT_CREATION_DUMMY (2026-12-12)
- Bug: when an outfit hides the base body (sp.hideBase, e.g. CREATURE_BANDIT_ARCHER), the base skeleton was never posed, so the rigid weapon had no hand bone ("haveHand=0") and was skipped. The archer's crossbow was never drawn. Fix: the hidden base kind is posed (compute-only, not drawn) when the spawn has a rigid weapon. Rigid weapons are also ordered after skinned parts.
- Weapon meshes store SHOT_CREATION_DUMMY (hash 0x43681cee). The renderer transforms it each frame into world space per spawn (Scene::shotPoints), exposed as NativeScene.weaponShotPoint(i). The archer fires from it, falling back to hand height when it is null.
- Huawei: the crossbow is now visible in the archer's hands. Log "bolt origin SHOT_CREATION_DUMMY 3287.81,3398.01,35.46 actor z 34.08" (1.38 m above the feet). 59 FPS. Debug logs removed and rebuilt; save restored (9 / 12).

## Step 291 – live tracing of PC Fable with Frida (2026-12-12, in progress, nothing ported)
- Setup: Fable.exe (PC, pid 2592) attached with REA/Frida (device "local"). The game is driven from code with SendInput scancodes; a tested helper is in the session scratchpad as key.py (W/A/S/D, left click = attack, screenshots via PIL). The keys only take effect while Fable is the foreground window, which the user has to switch to by hand; SetForegroundWindow from code is refused.
- The only PC save is a new game (child hero in Oakvale). The child can punch: left click.
- Memory diff before/after punching a chicken: candidate floats 30→20 (0x147c7c04) and 30→6 (0x166f8e04). Hardware write watchpoints showed 0x166f8e04 being rewritten by unrelated code (the object was freed, the chicken died), and 0x147c7c04 did not change. Neither is a confirmed health field yet. All watchpoints were cleared afterwards.
- Next: diff against an enemy that survives several hits (a childhood bully, or Guild training after childhood), then watchpoint its health to find the damage function → strength/combo multipliers. For XP, diff around the first XP gain (Guild training).

## Step 292 – autonomous PC Fable bot (no user, no window focus) (2026-12-12)
Tools in tools/fable_pc:
- bot.py: start (CreateProcess suspended in the game folder, prints pid) / resume <pid> (NtResumeProcess + auto-clicks "Continue Anyway" in the crash-recovery dialog via BM_CLICK) / run <actions> / routine <name> / state. Actions: <key>:<s>, lclick:<s>, rclick:<s>, look:<dx>, wait:<s>, shot:<path>.
  Input goes through %TEMP%\fable_bot_keys.txt (default HOOK mode; set FABLE_BOT_SENDINPUT=1 for real SendInput, which needs focus).
- fable_hooks.js (load with REA/Frida into the suspended pid before resume):
  - IDirect3D9::CreateDevice forces Windowed=TRUE. userst.ini SetFullscreen(false) is ignored by the game; userst.ini.bak_claude is the original.
  - The real device's Present saves the back buffer with D3DXSaveSurfaceToFileA when %TEMP%\fable_bot_shot.req exists. PrintWindow only gives black for D3D.
  - DirectInput8 GetDeviceState/GetDeviceData/Acquire are replaced with bot state.
  - GetForegroundWindow/GetFocus/GetActiveWindow return the game window.
- Earlier attempts and why they were dropped:
  - input_hook.js and capture_hook.js attach-time variants: a fullscreen game stops rendering without focus, and only a NULLREF dummy device can be created from the hook thread.
  - trace_decrease.js: memory-diff narrowing without hardware watchpoints. Watchpoints + script unload crashed Fable in step 291.
- Verified (PC, pid 7440): createDevice forced windowed 1176×664 → result 0; Present hooked; 10 DirectInput devices hooked; background screenshots of the intro saved (shot result 0).
- Not verified yet: game reacting to bot keys (still in the intro), and the damage/XP tracing itself.

## Step 293 – original XP, combat multiplier, strength/toughness and generator level rules (2026-12-12)
Source: Fable.exe code (Ghidra via REA, tools/fable_pc/disfn.py) plus live definitions read with Frida from a new game (child hero, Oakvale). Nothing here comes from guides. Offsets are struct offsets; release builds strip field names, so the names below are descriptive.
- Combat multiplier scales EXPERIENCE, not damage. Component CTCHeroExperience (id 0x68), counter c at +0x30, multiplier = max(1, int(c + 1)).
  - Hit (0x6d8790): c += health removed × weight × combo-sequence factor; timer reset. Damage is capped to the target's remaining health.
  - Tiers by multiplier ≥ 1(0)/5/10/20/40: timer 10/8/6/4/2 s, weight 0.12/0.08/0.04/0.02/0.01 (damage types 9 and 10 use about half).
  - Expiry (0x6d8580, 15 ticks/s): after the timer runs out c falls by 0.2 per second.
  - Hero hurt (0x6d80e0): c drops to the start of the current tier (or the previous tier when exactly on it). Blocked strike (0x6d7550): only resets the timer.
- General XP (0x6d77c0): gained = amount × multiplier, added to spendable (+0x14) and lifetime (+0x10). Amount per creature = CCreatureStatsDef +0x34 (0x77a890, orb total): tools/dump_creature_stats.py. Beetle 1, beetle queen 10, hornet 5, archer 11, grunt 12, wood nymph 30, leader 42.
- Hero level (0x6d64b0) = number of lifetime XP thresholds reached: 2000, 4000, 8000 ... 1024000 (doubling, 10 entries).
- Generator family level (CTCCreatureGeneratorCreator, around 0x7c9ad5): family def +0x48 is the level. Take the highest level ≤ hero level + 1 (if none, the lowest), then pick uniformly among families of exactly that level.
- Damage dealt (0x838bc0) × (1 + strengthLevel/7); damage taken (0x868b40) × (1 − 0.5·toughnessLevel/7). HERO_COMBAT object at component +0x58: +0xa8/+0xac = 2/1 with stat 0, +0xbc/+0xc0 = 0.5/1 with stat 2. Stat levels are 0..7.
- Hero health by level: 20, 35, 50, 65, 80, 95, 110, 130. The live hero has 20/20, although its creature def says 32.
- Stat upgrade costs (level 1..7), dumped by tools/fable_pc/dump_hero.js: strength 500,1200,3000,9000,24000,45000,86000; health 400,1000,2500,6000,13500,28000,58000; toughness 350,900,1800,4800,9000,19000,38000. Stats 3..9 are in the script output.
- Port (WalkActivity): comboHit/comboHurt/comboTick, creatureXp, heroLevel, pickFamily, strengthMult/toughnessMult. They replace min(5,2+XP/150) and the invented 25/15/10 XP. DATA_SCALE is now 100/20 (was 100/32), so enemies hurt 1.6x more relative to the hero, as in the original. HUD shows "xN" after XP.
- Verified on Huawei:
  - XP 0: generators 0 and 2 both chose WASPS_01 (level 1); 4 hornets gave +5 each; being hurt reset the counter to 0.
  - XP 16000, stats 7/7: heroLevel 4 picked BASIC_BANDITS_04_B (level 5); damage 6 instead of 3; hit taken 1 × 0.5 rounds to 1; beetle queen at x3 gave +30; HUD x3 gone 12 s later. 58–60 FPS.
  - Save restored (9 / 12, md5 identical), hooks removed.
- Not ported or not proven:
  - No level-up screen, so strength/toughness stay 0 unless save/hero_stats ("strength toughness") exists. The health level is not applied.
  - Skill/strength/will XP pools, combo-sequence factors (×1.5–2.5) and the half weights for damage types 9/10 are not ported.
  - Creature level variants still use the base creature's health, damage and XP (loadedKindFor).
  - Rule details were read from code; no live PC hit on a creature was recorded.
  - XP is granted at the kill instead of through orbs.
  - HERO_COMBAT_MAIN_PC field names cannot be recovered (stripped strings). Offset→value map: tools/fable_pc/defmap.py.
- PC tooling since step 292: DirectInput buffered data (GetDeviceData) is now fed by the bot, and it got from the menu into gameplay by itself. New tools: disfn.py, rtti.py, defraw.py, defmap.py, dump_expdef.js, dump_hero.js, trace_damage.js. dump_hero.js scans memory, so it needs no fixed address. userst.ini was restored to the original.


## Step 294
- Creature level variants use their own health/XP; +3 strength XP per melee hit; level-up screen (strength, health, toughness) with the real costs; sword guard and kick clips; UI made of the game's own sprites (FableUi.java). Tested on Huawei, save restored. Open items: docs/HANDOFF_CLAUDE.md, Step 294.

## Step 295 – hero bow, skill experience, mixed-hit combos, wood nymph (2026-12-13)

Correction to step 294: its block and kick clips, and the sword chain RIGHT_1 → LEFT_2 → RIGHT_3, are now CONFIRMED by the game's own animation table (read with `tools/fable_pc/animmap.py 10533`; index 10533 = CREATURE_HERO, 9031 = wood nymph).

Facts from Fable.exe / game.bin:
- Bow damage multiplier 0x789ce0: `(1 + accuracy*k) * (2*tanh(0.7 t) + (0.05 t)^2)`, t = seconds drawn (0x78a883 divides ticks by 15). Constants = HERO_COMBAT_MAIN_PC +0x84=1, +0x8c=0.7, +0x90=2, +0x94=0.05, +0x98=1. The stat map at +0x78 gives weight 1 to stat 4 only, so stat 4 scales bow damage (called "Celność"; the name is inferred from its effect). accuracy = level/7.
- Pull shown by the animation: tanh(0.05 per tick) (0x78a78d). Yew longbow damage 1.0; damage type 4 gives +6 skill XP per hit x multiplier.
- Combo sequence factors: other type than the last hit x1.5; [0,4] and [4,0] x2. [3,2,3] x2.5 needs magic, not ported.
- MBANK kind 7 clips (LONG_BOW_LOAD_START, LOAD_ANALOGUE, FIRE) are DELTAS over LONG_BOW_AIM_01 (a vertical aim sweep). A bone without keys = no change. Rotation = delta * base, position = base + delta; order chosen because only it keeps the bow hand still and draws in a straight line (`tools/host/clipadd.cpp`). Implemented in native/anim.hpp (Animation.delta, base pose args) and setHeroBase.
- The wood nymph's own damage is 0.0 (CWeaponDef 10292) and she has no walk clip: she hovers, teleports and summons.

Port:
- Wild regions: "Łuk" button (hold = draw, release = shoot), pad Y or right trigger. Yew longbow in WEAPON_FOCUS_02, clips from the table. Sword idle/walk/run clips (COMBAT_IDLE_1_1, WALK/RUN_WITH_SWORD) while the sword is drawn.
- Fourth stat row "Celność", paid from the skill pool; save/hero_stats has an 8th number (old 7-number files still load).
- hitCreature(actor, damage, type) is the shared damage path. A hit creature chases the hero for 12 s.
- Nymph: hovers up to 6 m away, summons two beetles, teleports when the hero is near or (40%) when hit.
- CHOSEN: 25 m range, 45° cone, 12 m fallback on any side, arrow 40 m/s, shortest draw 0.4 s, hero stands still while drawing, nymph distances/cooldowns/beetle count, larger combo factor wins, sequence resets with the combo.
- Fixed on the way: idle heuristic picked the nymph's STUNNED floor pose (creatures.hpp); MESH_BOW_YEW_01 failed the bounds check (packed slack 0.4%/0.001 → 1%); projectiles flew feathers first since step 278 (also crossbow bolts).
- New tools: tools/fable_pc/animmap.py, ctx.py; tools/host/clipinfo.cpp, clipadd.cpp (host g++, see file headers).

Checked on Huawei: draw/release by touch, tap by pad Y, arrow seen head-first in slow motion (bolt_slow), damage 1–2 as the formula says, skill XP +6 x multiplier, x2 sequences both ways, accuracy bought for 400 and 1.29 measured at 0.912 s (expected 1.29), nymph summons/teleports/hit/killed (+30 x4 XP), about 44–60 FPS. Phone save restored, 12 files md5-identical.
Not checked: right trigger and walking with the sword/bow clips seen in motion, nymph death pose on screen, crossbow bolt direction on an archer, anything against a live PC hit.
Not ported: magic, bow limb flex and the arrow in the hand, strafing while aiming, speed stat (tables t120/t12c), weapon pair 0x06153ec2 (1.0, 1.25), charged flourish.
Screenshots: build/shots/week-295-bow.png, week-295-stats.png.

## Step 296 – first spell: lightning, mana, will experience (2026-12-13)

Read from Fable.exe / game.bin (static code):
- CTCWillLightning: 0x7a0c6c (cast, picks the level arrays in 0x79f810), 0x7a2640 (per tick), 0x7a16f0 (pick targets), 0x7a1b20 (one struck target). Definition SPECIAL_ABILITIES_LIGHTNING_SPELL_DEF_INSTANCE (index 7366, serializer 0x46a568), level 0..3:
  - +0x3c range 10 m; +0x48 damage of the first target 1.75/3/4/6; +0x54 damage of chained targets 1/1.5/2.5/3; +0x9c number of chained targets 0/1/2/3; +0x78 bolts from the hand 1.
  - +0x100 hit interval 0.9/0.7/0.55/0.4 s: n = int(15*value) ticks, interval = n + random(n), hit when tick % interval == 0 (tick starts at -1, so the first hit is immediate). Damage type 2 (0x868ca0(2, damage)).
  - +0xc0 mana -80/-100/-125/-150 per second, int(value/15) per tick = 5/6/8/10. The spell ends at 0 mana.
- Mana: current hero +0x58, max +0x5c. Max = HERO_STATS +0x114 by level of stat 9 (0x6d8170): 1000,1350,1750,2200,2700,3200,3800,4500. Cost (will pool) 500,1200,2800,6200,11500,25000,54000. Regeneration 0x57d66b: +15 (HERO_STATS +0x4c) once a second after a delay +0x40 = 0 s, not while casting.
- Lightning level cost (HERO_ABILITY_WILL_LIGHTNING): 0, 5760, 18200, 48000. The list 30,30,30,30 is used as the minimum mana to start: INFERRED.
- Will XP: experience definition record 10513, map type -> pool, amount: 0 -> strength 3, 1 -> strength 1.5, 2 -> will 3, 3 -> will 5, 4 -> skill 6, 6 -> will 3, 8 -> will 1.
- Clips (animmap.py): WILL_LIGHTNING_ARMED_AIM (left hand casts), WITH_BOW_AIM (right hand), WILL_FINISH_LIGHTNING. Sounds: criteria tags need the CS_ prefix: CS_HERO_ABILITY_LIGHTNING_INIT / _CONTINUOUS / _END_HERO.

Port:
- WalkActivity.castFrame: wild regions, "Błyskawica" button (hold) or pad L1 (R1 and L2 still block). hitCreature(..., 2). Level 0 is free, as in the data.
- Native setBoltTexture / setBolts / drawBolts: jagged ribbons facing the camera, additive, from the casting hand to the target and on to the chained ones; texture = the player's own SPRITE_LIGHTNING_TRAIL_01 and SPRITE_LIGHTNING_GLOW_01. The zigzag shape (3 strands, 20 shapes/s) is CHOSEN; the original generator (LIGHTNING_* definitions) is not decoded.
- HUD: blue mana bar (HUD_HEALTH_BAR_STAMINA_SEGMENT) under the health bar. "Rozwój": rows Mana and Błyskawica, icon HUD_EXP_RING_WILL.
- save/hero_stats has 10 numbers (9th mana level, 10th lightning level); older files still load. Current mana is not saved, it starts full.
- CHOSEN: target selection, 0.2 s before the first hit, hero stands still, without a target the bolt goes 6 m ahead, a hit on the hero ends the spell.
- New tool: tools/fable_pc/vecuse.py OFFSET... lists functions that index per-level arrays of a definition.

Checked on Huawei: 3.5 s cast = 260 mana (52 ticks x 5), ends at 0 mana, +15/s; level 1 hits 3 and chained 2, intervals 12–19 ticks, +3 will XP x multiplier; beetles and nymph killed; cast with sword and with bow; mana and lightning bought (500 + 5760) and loaded after a restart; 49–60 FPS in most samples, one at 39.8. Sound clips load (3/1/5) but nobody listened to them.
Phone save restored from the step 295 backup, 12 files md5-identical. No fresh backup was taken before this step's tests; only files written by the tests differed.
Not checked: pad L1 on its own, levels 2 and 3 in play, anything against a live PC cast.
Not ported: other spells, so also sequence [3,2,3] x2.5 (damage type 3).
Screenshots: build/shots/week-296-lightning.png, week-296-stats.png.


## Step 297: fireball and heal (2026-12-13)

Read from Fable.exe / game.bin:
- Generic cast 0x5eec64 subtracts the CHeroAbilityDef list 7563da0f[level] at the start: lightning 30, heal 700/1000/1300/1800, enflame 180/280/440/640, fireball 0 (pays on release). CORRECTION to step 296: the 30 mana of lightning is a real start cost, not an inferred minimum.
- Fireball: CTCFireballSpell vtable 0x126e964 (update 0x7c93b0, release 0x7c89f0), def 7363: mana by charge 130/220/360/560, launch angle -10 deg, range 100. Charge: one level per second (0x8ee40d), capped by the learned level and by the mana (0x7c89ae). Shots 7218-7221: damage 8/18/35/70, damage type 3 (arrow and bolt 4). Will XP 5 per hit. +0x58 = 2.0: meaning unknown.
- Heal: CTCHealLife vtable 0x126e36c, update 0x7c3fb0, def 7360: per tick 1/1.5/2/3, total 15/25/40/65 (overshoots to the next tick: level 1 gives 25.5), radius 5/7/10/15 m for healing others (NOT ported).
- XP cost: fireball 500/4500/17800/54000, heal 2300/5850/15900/49000.

CHOSEN, not read: fireball speed 20 m/s, launch 0.15 s into the throw, targeting as the bow, 130 mana needed to start, no blast radius, effect shapes, 0.3 s shortest hold, spell switching ("Zmień czar", pad right-stick press).
Code: WalkActivity (castFrame/fireFrame/healFrame/glowFrame, statLv 8 entries, save/hero_stats 12 numbers, older files load), NativeScene.setGlows, FableUi atlas 8 tiles. Stat page: two columns.
Huawei PASS: charge 0/1/2 damage 8/18/35 and mana 130/220/360; heal level 2 hp 53.6 -> 189.3 (data scale 10; includes natural regen), 1000 mana; sequence fireball-lightning-fireball x2.5; throw with the bow in hand; bought both spells (8000 -> 5200 will XP), kept after a restart; 47-58 fps on the HUD.
NOT checked: how the sounds sound (they only load), pad L1/right stick, comparison with the PC game.
Shots: build/shots/week-297-*.png.

## Step 298: walking while aiming, bending bow, arrow on the string (2026-12-13)

- BUG of step 295 found and fixed: the bow was held back to front. Measured with a host tool: with the drawn pose the string ended 220 cm from the right hand; with the HEROBOW grip turned by 180 deg it ends 18 cm from the hand bone and 7 cm from WEAPON_FOCUS_01. The other 180 deg turn (limbs swapped) gives 16 / 12-13 cm; by bone names ("top_") it would put the top limb up, so which limb is up is NOT settled.
- The hero bow clips carry tracks for the bow's bones (Bow_bone_main, central_01-03, top_/Bottom_ shoulder, elbow, hand). AIM pulls central_03 to -106 cm, FIRE lets it swing back. The bow mesh is now skinned with them (heroBowBind/heroBowSkin in scene-jni.cpp), anchored at central_01 in the left hand. LOAD_ANALOGUE is not used.
- Arrow drawn from the nock (central_03) to the grip (central_01) from 60 % of the load clip (chosen) until release.
- Walking: ANIM_HERO_LONG_BOW_STRAFE_FORWARD/BACK/LEFT/RIGHT_01 (the game's STRAFE_MOVEMENT_* for BOW), speed 2.8 m/s from the clip's root motion. Pelvis and leg bones come from the strafe clip, the upper body keeps AIM and is moved with the pelvis (NativeScene.setHeroLegs). This split and the choice of one of 4 directions are the port's, not read from the exe.
- Test hook: files/strafe_test walks in 4 directions while the bow is drawn and shows the hero from the side.
Huawei PASS: all 4 directions, bow bends, arrow on the string, shot leaves. Shot: build/shots/week-298-bow.png.
NOT checked: touch stick together with the held bow button by a real finger (adb holds one touch), movement direction by a pad, PC comparison. Walking while casting stays blocked.
Player save restored after the tests.


## Step 299: enflame (2026-12-13)

Read: CTCWillEnflame vtable 0x126c824, update 0x7a4660, definition 7355 SPECIAL_ABILITIES_ENFLAME_DEF_INSTANCE (serialiser 0x465258).
- Damage by charge +0x88 = 8/18/30/50, radius by charge list +0x98 = 3/4.5/6/7.5 m, damage type 3 (0x868ca0 gets 3). One hit on release on everything valid in the radius.
- Charge: +0x7c.. = 0.5 s per level (0x8ee33b, type 3 in the table 0x8ee494), up to the learned level. The cast action writes the charge into the component (0x8ba2cc -> +0x14).
- Mana 180/280/440/640 is taken at the start by the LEARNED level (0x5eeba4), not by the charge. XP 3500/8100/22000/58000.
- Clips ANIM_HERO_INTO_ENFLAME_01, ENFLAME_LOOP_01, OUT_OF_ENFLAME_01. The fist (WEAPON_FOCUS_01) reaches the ground at 0.36-0.40 s of OUT_OF. The game puts the weapon away (CCreatureAction_SheatheItemToInventory_ForEnflame); the port hides the sword and swaps the bow for the sword.
CHOSEN: hit moment 0.36 s, look of the ring (existing flame sprites), no line-of-sight check (none was looked for in the exe beyond the list filter). NOT ported: the burning component put on targets after the hit, ENFLAME_COLUMN / SINGED effects.
Fireball explosion definitions 2429-2432 were read too: no field could be identified as a radius, so the fireball still has no blast radius.
Code: WalkActivity.flameFrame/ringGlows, statLv 9 entries, save/hero_stats 13 numbers (older files load).
Huawei PASS: charges 0-3, mana 640 at level 4, nymph and two beetles hit by one cast (1.8, 1.8, 5.6 m), cast after the bow, sword hidden and back, stat page with 9 rows, purchase kept after a restart. FPS: 42.4 average in the last 39 s run with recording (51.8 in an earlier recorded fireball run); the cause was not examined.
NOT checked: sounds by ear, pad, PC comparison. Shots build/shots/week-299-*.png. Player save restored.


## Step 300: burnt effect, fireball blast, short presses, FPS check (2026-12-13)

- Burnt effect: CTCBurntEffect vtable 0x126efbc, update 0x7cd9a0, start 0x7cdd10, definition 7367: +0x3c 0.0 s (to black), +0x40 0.5 s (SINGE_EFFECT flames end), +0x44 0.9 s (colour back). LOOKS ONLY, no damage over time (corrects the "burning component" note of step 299). Port: NativeScene.setActorTint (scales the creature's light uniforms; does nothing in a region without world lighting) + flame sprites, started by every type 3 hit. Flame sprites and their places are chosen.
- Fireball blast: CORRECTION of step 299, the radius does exist. FIREBALL_EXPLOSION_1..4 (2429-2432) refer to component definitions 11221-11224 (serialiser 0x4eb02f): +0x28 damage 3.75/10/16.5/30, +0x2c radius 4/4/5/6 m, +0x38 falloff flag 0 (off), hit function 0x80ca20, damage type 5. That +0x28 is the damage and +0x2c the radius is inferred from the values; the constructor was not read. CHOSEN: the creature hit by the ball is left out of the blast, no experience for type 5, it counts as type 3 for the combo.
- Short presses of the spell button/L1 between two frames were lost; castTap keeps them.
- FPS: the 42 fps of step 299 came with screen recording (media.codec 85 % CPU). Without recording: 48.5 while a nymph and beetles were active, 60 after casts of enflame and later (HUD).
Huawei PASS: nymph black with flames, colour back; blast of charge 3 hit two beetles at 4.0 and 4.1 m besides the target; pad right-stick press switches spells and a short L1 press casts (key events injected with adb, no physical pad).
NOT checked: sounds by ear, PC comparison, the blast for charges 0-2 hitting others. Shot build/shots/week-300-burnt.png. Player save restored.


## Step 301: physical shield (2026-12-13)

Read: CTCPhysicalShieldSpell vtable 0x126c53c, update 0x79eb30, constructor near 0x79e5f0, definition 7356 (serialiser 0x465390), ability 2528.
- Hit handling 0x734c60: while the shield is up the hit is marked as taken (ebx+0x26 or +0x25) and the function returns early; 0x734d9c -> 0x79e250 takes damage x +0x138[level] mana: 120/60/45/30 per damage point. At 0 mana the shield breaks. No time limit (timer +0x1c = -1). Strength is by the LEARNED level (0x5ede93, ability id 4).
- 200 mana to cast at every level, XP 900/5350/17700/45500.
- Looks: effects PHYSICAL_SHIELD_1..4 render MESH_PHYSICAL_SHIELD_WOOD/IRON/BRONZE/GOLD (graphics.big 378-381: four shields plus a transparent glow texture 4551). The port draws these meshes.
- Clips ANIM_HERO_SPECIAL_LOOP/OUTOF/REMOVE_PHYSICAL_SHIELD_01 (game table); sounds CS_HERO_ABILITY_SHIELD_INIT/CAST/CONTINUOUS_NO_POWERUP/END.
INFERRED from the list order of +0x138 and 7563da0f/1b8afcfa: which numbers are cost and XP.
CHOSEN: scale 0.24, turning 1.2 rad/s, opacity, fades, 0.2 s shortest hold, damage counted before toughness, recast removes it. NOT READ: if mana grows back under the shield (here it does, 15/s). NOT ported: PHYSICAL_SHIELD_n_HIT / DISPERSE effects, light.
Code: WalkActivity shieldFrame/shieldTakes/dropShield/shieldLook, statLv 10 entries, save/hero_stats 14 numbers (older files load); NativeScene.loadShield/setShield; tools/host/meshdump.cpp (mesh bounds and materials).
Huawei PASS: level 4, 10 damage = 300 mana and 1 damage = 30 mana, health unchanged; level 1 broke at 0 mana and the next hits hurt; second cast removes it. One HUD reading 46.9 fps while recording.
NOT checked: sounds by ear, PC comparison, levels 2 and 3 on the device, changing region with the shield up.
Shots: build/shots/week-301-shield.png, week-301-stats.png. Player save restored.


## Step 302: drain life, shield hit flash (2026-12-13)

Read: CTCDrainLife vtable 0x126e284, constructor 0x7c30e0, update 0x7c36a0, per target 0x7c3220, definition 7357, ability 2530. Everything goes by the LEARNED level (0x5ede93, ability id 6), no charging in this component.
- Damage +0x3c = 2/4/6/8, not more than the target's health; damage type 6 (3 will XP, record 10513). Others within +0x54 = 0/2/3/4 m of the main target are hit too (0x7c36a0 builds a square, then filters).
- Each target sends +0x48 = 1/2/3/4 orbs (SHOT_DRAIN_LIFE), each carries damage / orbs.
- Mana 90/130/170/200 at the start, XP 2800/6750/16500/44000.
INFERRED: the carried value heals the caster 1:1 (the orb's arrival code was not read).
CHOSEN: range 25 m and targeting as the bow, no cast without a target, hit 0.1 s into RELEASE_01, clips INTO/LOOP/RELEASE (RELEASE is in graphics.big but not in the game table, which names DRAIN_LIFE_01 for WILL_CAST_DRAIN_LIFE), orb speed and path, sizes. Sprites are those of effects DRAIN_LEVEL1 and DRAIN_ABSORB, colours untinted.
Shield: flash with the sprites of PHYSICAL_SHIELD_1_HIT / SHIELD_HIT; it is always in front of the hero, not on the side of the blow. The shield is gone after a region change (the activity restarts); the original's behaviour is unknown.
Code: WalkActivity drainFrame/drain/orbFrame/orbGlows, statLv 11 entries, save/hero_stats 15 numbers (older files load), mana moved to the left column of the stat page; FableUi atlas 256x256 with 12 tiles; setGlows accepts tiles 0-15.
Huawei PASS: level 4 hits nymph 8 and two beetles next to her in one cast; 4 orbs x 2.0 heal 8 in total; a target with 7 health gives 7; shield level 2 = 60 and level 3 = 45 mana per damage point; region change with the shield up, no crash.
NOT checked: drain levels 1-3, purchase of drain, sounds by ear, PC comparison. HUD readings 39-50 fps with screen recording on; not measured without it.
Shots: build/shots/week-302-drain.png, week-302-stats.png. Player save restored.


## Step 303: first-use hitch of animations removed; drain life levels 1-3 and purchase (2026-12-13)

Cause: each first use of a clip (slopport::loadAnimation -> meshEntry) scanned the whole directory of graphics.big again, about 50 ms each on the game thread; a fight starts several clips at once (walk, hit, fall).
Fix: native/mesh.hpp builds the directory index once per file (key: device, inode, size, mtime; mutex) and looks names up in it; info bytes are still read from the file. Without an inode (Windows host) the old scan is used. meshEntryById still scans.
Checked: host program, 8113 names, every 40th (203) compared with the old scan: 0 differences, no duplicate names. Huawei, same scene, NO screen recording, HUD right after the first cast at levels 1/2/3: before 41.0 / 38.8 / 42.6 FPS, after 60.2 / 59.9 / 60.3 (one sample each). Time from "hero deals" to the victim's first hit clip: 55 ms before (one sample), 5-8 ms after. The shield: about 60 FPS without recording (before the fix too).
Drain life PASS on Huawei: level 1 = 2 damage, 1 orb, 90 mana; level 2 = 4, 2 orbs, 130; level 3 = 6, 3 orbs, 170; each orb heals 2. Bought level 1 for 2800 will XP (9000 -> 6200), kept after a restart.
NOT checked: buying levels 2-4, sounds by ear, PC comparison, other regions' frame rate after this change.


## Step 304: force push; will XP and held-loop corrections (2026-12-13)

Read: CTCForcePushPower vtable 0x126c9bc, update 0x7a56b0; CTCForcePushed start 0x7986a0, update 0x798940, end 0x798770; definition 7353 (members from 0x465163), ability 2526.
- Every valid target nearer (3D) than +0x78 = 5/8/10/12 m, by the learned level, is thrown away from the hero for (radius - distance + 0.1 m), 2 m per tick (+0x88).
- Free end: damage 1.0. Stopped (it lags more than 20 % of a step): damage = the metres left. Damage type 8.
- +0x8c = 3/6/10/16 x (1 - distance/radius) is only for targets that cannot be pushed (component 0x31 check 0xd, or not a pushable thing). Not ported: the port does not know which creatures those are.
- Mana 120/150/180/220, XP 600/3600/12600/40000.
CHOSEN: burst 0.12 s into OUT_OF, direction kept on the ground, look of the wave (dust of FORCE_PUSH_EARTH, hit and small glow sprites of FORCE_PUSH_LEVEL_1; the original also draws ring meshes), Polish name. Sounds FORCE_PUSH_POWERUP_* exist, their use was not read.
Corrections: record 10513 gives 2 will XP for damage types 2 (lightning) and 6 (drain), not 3 as in steps 296 and 302; type 8 gives 1. The held loops of enflame and drain life froze on their last frame, now they loop (seen in code, not compared on video).
Code: WalkActivity pushFrame/pushedFrame/pushGlows, HERO_CLIPS 48-53, statLv 12, save/hero_stats 16 numbers; stat page 6 + 6 rows (lightning moved left); atlas tiles 12-14.
Huawei PASS: level 1 throws the bandit 1.8 -> 4.9 m; level 2 and 3 a nymph and two beetles to about 8 and 10 m; level 4 the bandit to 11.4 m, the archer is stopped by something for 1.08-1.53 damage; bought for 600, written to the save file; 56-60 FPS without recording.
NOT checked: sounds by ear, PC comparison, hornets and the other creatures, pushing next to water or a region edge.
Shots: build/shots/week-304-push.png, week-304-stats.png. Player save restored.


## Step 305: checks after force push, no code change (2026-12-13)

- CORRECTION of step 304: the targets that force push does not throw are not a kind of creature. 0x73a8a0(0xd) asks whether the creature is in mode 13, and 13 = CModeSleepBed (vtable 0x1275760, slot 1 = 0x84b800 returns 13): those asleep in a bed take 3/6/10/16 x (1 - distance/radius) instead. The port has no enemies asleep in beds, so nothing to add now. Things without the flag +0x6c & 8 also go that way; not looked at.
- Huawei PASS: a hornet is thrown at level 3 (1.8 -> 9.5 m). Force push bought from level 1 to 4 in a row (600 + 3600 + 12600 + 40000; 200000 -> 143200), stored, a fifth tap does nothing. Holding drain life and enflame for 5 s: the hero keeps the pose and the effect runs, no visible jump in six frames at 0.4 s steps.
- region_tour, hero standing at the entrance, no recording: 41 regions up to Witchwood Cavern (41/67), one HUD sample each: 53.6 (Barrow Fields), 56.3 (Graveyard), the others 59.5-60.7 FPS; no crash. The remaining regions and fights there were not measured.
NOT checked: buying drain life levels 2-4 (same buyStat code), sounds by ear, PC comparison. Player save restored.


## Step 306: berserk (2026-12-13)

Read: CTCBerserk vtable 0x126bb94 (constructor near 0x78c21f, per level 0x78bf00, start 0x78c900, update 0x78d250), definition 7351 (members 0x46a2fc), ability 2520 HERO_ABILITY_STENGTH_BERSERK.
- Lasts 15/18/23/30 s (+0x7c). Damage dealt x 1.25/1.5/2/2.5 (+0x88, used in 0x838de5), that factor grows by 0.1 (+0x94, 0x839ecb in the hit resolution). Damage TAKEN x 1.25/1.5/1.75/2 (+0x98, in 0x868b40). SpeedMultiplier 1.25.
- On the start everything within 5 m (+0xbc) gets a hit of 0.001. Colour 255,n,n with n = 100/80/50/0 over the first 15 ticks and back over the last 15. Mana 650/1000/1500/1800, XP 1600/6210/20500/51000.
INFERRED: the +0.1 is for each hit of the hero; the XP comes from strength (by the ability's name); the 0.001 hit only interrupts (here: they stop and wait 1.5 s).
CHOSEN: it starts 60 % into ANIM_HERO_SPECIAL_BERSERK_01, no second cast while it runs, no bow meanwhile unless drawn, the sword gets the colour too, Polish name.
NOT PORTED: a chance of 0/5/10/20 % per hit (0x78bfc0, effect not read), BERSERK_CRAZY_MOVE, effects SPECIAL_STRENGTH_BERSERK_*, changes to screen colour and camera.
Code: WalkActivity rageCast/rageFrame/rageHit, HERO_CLIPS 54-58, statLv 13, save/hero_stats 17 numbers; NativeScene.setHeroTint; SoundBoard rage_* (game names BEZERK); stat page rows 76 px so that 7 rows fit.
Huawei PASS: level 1 hits 3 -> 4, the bandit leader deals 65 instead of 50 to the hero (data scale 5: 10 x 1.25 rounded to 13); level 4 hits 3 -> 8, taken 100 and 10 instead of 50 and 5; duration 15.0/18.0/23.0 s at levels 1/2/3 (the end of level 4 was not seen); colour goes back to normal; 58-60 FPS without recording; bought 1 to 4 (80000 -> 690 strength XP), kept after a restart.
NOT checked: running speed measured, sounds by ear, PC comparison. Player save restored.
Shots: build/shots/week-306-berserk.png, week-306-stats.png.


## Step 307: multi arrow and slow time (2026-12-13)

Read (tools/fable_pc):
- Multi arrow: CTCMultiArrow vtable 0x126ed7c (start 0x7cc4d0, per arrow 0x7cc710), definition SPECIAL_ABILITIES_MULTI_ARROW_DEF_INSTANCE (members 0x46a260): arrows in all 12/16/24/28, per shot 3/4/6/7 (shot loop 0x8d5c4e), so 4 shots, no time limit. Damage of each arrow x 0.5/0.5/0.45/0.5 (+0x74 through 0x7bdcfc). Ability 2523: mana 700/900/1100/1300, XP 1000/5140/19500/47000.
- Slow time: CTCBulletTime vtable 0x126c49c (constructor 0x79d360, update 0x79c880), definition SPECIAL_ABILITIES_BULLET_TIME_DEF_INSTANCE (members 0x464db5): 10/14/18/22 s, divisor 2/3/3/4 given to the world clock (0x4c6170). 0x4c9d20 updates a slowed thing only on every n-th tick; 0x4c9920 says which things are slowed. Ability 2524: mana 700/850/1000/1200, XP 2000/6580/18800/47500.
INFERRED: the hero and what he owns is left out (a flag test in 0x4c9920, its meaning not proved by running the game), so the seconds are the hero's own; the 0.35/0.3/0.25/0.2 list (fade in 1 s, out 1.5 s, passed to 0x6b85d0) is the colour saturation of the picture; XP from skill (by the ability names).
CHOSEN: all arrows of a shot go for one target, the fan, the moments inside the clips, the hero's arrows keep their normal speed under slow time, no second cast while one runs.
NOT PORTED: particles of both, slower sounds (0x4c5f10), arrow markers on the hero (one a second, +0x5c).
Code: WalkActivity multiCast/slowCast/slowFrame, worldClock() = gameClock() - worldLag: use it for every creature timer. Those timers used System.nanoTime() in part, which runs on during a pause; that is fixed by the same change. HERO_CLIPS 59-61; heroClip/clipSpeed are now sized by HERO_CLIPS. statLv 15, save/hero_stats 19 numbers (shorter files load). Scene::slowClock in scene-jni.cpp slows every native Scene::clock(), so also doors and lip sync. Grey: shader() appends a mix with uniform satD to every fragment shader; a first version that copied the picture fell to 40 FPS.
Stat page: three columns of five, three lines a button.
Huawei PASS: slow 10.0/14.0/18.0 s at levels 1/2/3, the bandit leader attacks every 5 s at level 1 and 10 s at level 4 instead of 2.5 s; 60 FPS while grey; 3/4/6/7 arrows at levels 1 to 4, all hit, damage factor 1.96 of 3.93 at 3 s with accuracy 7; after 4 shots the bow is normal (1.44 instead of 0.72); both bought 1 to 4 and kept after a restart.
Also PASS: level 4 ends after 22.0 s, both spells at once (arrows fly 0.5 s at normal speed), region tour of 67 exits with the changed shaders without a crash (FPS not logged). Player save restored; test files moved to files/test307 on the phone, can be deleted.
NOT checked: sounds by ear, PC comparison. Damage is whole (0x6a68f0), so with a weak draw an arrow does 1 with and without the factor.
Shots: build/shots/week-307-slow.png, week-307-arrows.png (test marker bolt_slow), week-307-stats.png.


## Step 308: multi strike, battle charge, assassin rush (2026-12-13)

Read (tools/fable_pc):
- Multi strike: CTCMultiStrike vtable 0x126ee0c, start 0x7ccb00 (called from 0x83a107 when a blow lands), update 0x7cce20. SPECIAL_ABILITIES_MULTI_STRIKE_DEF_INSTANCE: interval +0x6c 0.5/0.4/0.35/0.3 s, blows +0x78 2/3/4/5, damage factor +0x84 0.75/0.67/0.69/0.7 (0x7cca80, used at 0x838cf3 for every blow). Ability HERO_ABILITY_STENGTH_DOUBLE_STRIKE: mana 180/240/340/440, XP 1200/4680/15700/43500.
- Battle charge: CTCBattleCharge vtable 0x126cbfc, update 0x7a8be0, run 0x7a8700, blast 0x7a7d20. Definition: +0x3c 1 m per tick, +0x40 way 7/8/9/10 m, +0x4c radius 3/4/5/6 m, +0x58 damage 10/17/30/50, +0x90 enemies 2/3/4/5. The touched one gets all, the others damage x (1 - distance/radius). Wall = blast, free end = none. Mana 150/200/300/400, XP 750/5400/17500/52000.
- Assassin rush: CTCAssassinRush vtable 0x126cf2c, update 0x7ab190, run 0x7aac50, place behind the enemy 0x7aa9e0. Definition: +0x68 2 m per tick, +0x80 way 4/5.5/7/8 m, +0x3c 0.4 m gap, +0x70 0.6 s and +0x78 world at 1/2 after a hit, no damage. Mana 75/70/65/60 (it gets cheaper), XP 400/2700/8100/20000.
INFERRED: mana and XP lists by their place in the ability definition (same order as slow time, which was checked before); CAST clip after a hit of the charge and MISS without; the charge counts as a melee hit; XP pools by the ability names.
CHOSEN: touch distance 1.1 m, target search of a dash, places around the enemy (10 at 36 degrees, 1.1 m), first blow 40 % into the clip, later blows need no reach, bandits cannot block the series.
NOT PORTED: particles, camera shake, hero nearly see-through in the rush (+0x74 = 100), flag +0x1a on the last blow (0x838d06, meaning not read).
Code: WalkActivity serieCast/serieFrame, dashAim/dashStep/dashContact, chargeCast/chargeBlast, rushCast; rushSlow joins slowBy in slowFrame. HERO_CLIPS 62-71. statLv 18, save/hero_stats 22 numbers (shorter files load). Native actorPosition now gives 5 floats: x, y, z, facing x, y (0,0 when not known). Stat page: 3 x 6, two lines a button.
Huawei PASS: series 2/3/4/5 blows at the right intervals; charge 7/8/9/10 m in 0.48/0.55/0.61/0.68 s, 10/17/30/50 to the touched one, 10 at 4.79 m at level 4 (50 x (1 - 4.79/6)), stops at walls; rush ends 1.1 m behind the back (place 0), then 0.6 s at half speed; all three bought 1 to 4 and kept after a restart; clips looked at in a recording. A hit by an enemy breaks the cast off like with the other spells (mana is gone).
gen_test puts the hero 5 m beside the generator, in Greatwood Entrance INSIDE a stone wall. collideMove lets somebody already inside a collider go, so he walks out of it; not a fault of the dash.
NOT checked: full way of the rush without an enemy, dash direction by the stick (adb has one touch), more than one touched enemy in a charge, sounds by ear, PC comparison.
Shots: build/shots/week-308-stats.png, week-308-charge.jpg, week-308-rush.jpg.


## Step 309: divine wrath and turncoat, creatures fight each other (2026-12-13)

Read (tools/fable_pc; new terse.py START END = short listing with float values and strings):
- Divine wrath: CTCDivineWrath vtable 0x126be84, constructor 0x78ece0, update 0x78fd50. SPECIAL_ABILITIES_DIVINE_WRATH_DEF_INSTANCE: +0xb8 build 3 s, +0xdc mana per second of the build 180/220/300/350, +0xa0 lasts 5/5.5/6/6.5 s, +0xac radius 8 m, +0x94 damage 1/2/2/2 (corrected in step 332), hit interval int(15 x +0x84 (0.4)) + int(15 x +0x88 (0.225/0.225/0.18/0.125)) = 9/9/8/7 ticks, +0xc4 end 1 s. Damage type 9. A victim is let go past sqrt(radius^2 + 5). XP price 4000/9000/25000/66000. Unholy power (CTCUnholyPower 0x126bfdc) has the same numbers.
- Turncoat: CTCTurncoatSpell vtable 0x126e5c4, update 0x7c6e50 (the spell) and CTCTurncoat 0x126e6f4 (the victim: add points 0x7c7a00, update 0x7c7c40, threshold 0x7c7840). Spell definition: +0x3c mana/s 160/200/240/280, +0x48 points/s 8/16/32/64, +0x54 stays turned 18/28/42/58 s, +0x60 range 7/8/9/10 m, +0x6c XP interval 1/0.8/0.6/0.4 s. Creature definition CTurncoatDef: +0x25 can be turned, +0x34 = 5 least threshold, +0x38 = 2 s before points fall, +0x3c = 2 points/s, +0x4c = 1, +0x50 = 0: threshold = max(5, full health). All creatures of the port can be turned. XP price 3200/6500/16000/45000.
- Ghost sword (next): 1..4 swords beside the hero for 30/35/40/45 s (CTCGhostSword 0x126e494, places by level at 0x7c5d9d).
INFERRED: XP pools by the ability names (wrath = skill, turncoat = will).
CHOSEN: wrath - button held for the whole build, letting go cancels, no XP, sprites. Turncoat - 1 will XP each time, start needs a quarter of a second's mana, turned ones look for enemies within 15 m, enemies go for a turned one within 6 m when nearer than the hero, they follow the hero, the hero cannot hurt them, a kill by a creature gives the hero general XP, sprites over the head.
NOT PORTED: alignment (wrath needs a good hero), unholy power, sky light, push of the wrath hits, original particles.
Code: WalkActivity wrathCast, turnCast, turnedFrame, brawl/brawlHit (creature against creature, use it for ghost sword, summon and raise dead), noTarget, hitCreature type BY_CREATURE = 100. HERO_CLIPS 72-78, statLv 20, save/hero_stats 24 numbers (shorter files load). Stat page 7 rows of 78 px.
Huawei PASS: wrath level 1 = 540 mana, 9 hits of 1 in 5 s, 0.61 s apart; level 4 = 1052 mana, 14 hits of 3 in 6.5 s, 0.48 s apart, two enemies at once (1.8 and 7.4 m), killed a grunt; let go after 1.2 s = cancelled. Turncoat level 4 turns an archer (15 points) in 0.25 s for 58 s, level 1: 8 points in 1 s, they fell again, turned after 0.95 s more and an enemy again after 18.1 s. The turned archer shot and struck grunts, they struck back and killed it. Both bought 1 to 4, kept after a restart. 58-60 FPS.
NOT checked: sounds by ear, PC comparison, turned beetle/hornet/nymph/leader, out of range during the spell, a turned one following the hero, region change with a turned one.
Shots: build/shots/week-309-stats.png, week-309-wrath.png, week-309-turned.png.


## Step 310: ghost swords (2026-12-13)

Read (tools/fable_pc):
- CTCGhostSword vtable 0x126e494: constructor 0x7c5570, places 0x7c5d9d, adding a sword 0x7c57c0, update 0x7c6460, sounds and effects at the start 0x7c57e0. SPECIAL_ABILITIES_GHOST_SWORD_DEF_INSTANCE: life 30/35/40/45 s (+0x3c, read by level at 0x7c5c6f), +0x4c 4 s of showing up (opacity 0 to 255), +0x50 1 s, +0x54 1 m from the hero. Swords by level: 1, 2 at the sides, 3 = front and sides, 4 = all round (jump table 0x7c6090).
- Creature GHOSTLY_SWORD: health 25 (tag 8687b478), damage 1 (tag f9f0a6a7, the same field that gives the queen 3). Ability: mana 500/600/700/800, XP 2500/6300/17200/51500.
INFERRED: no weapon is carried, so the creature's own damage counts; will pool by the ability name.
CHOSEN: a blow every 1.5 s, the same order of places kept while following, no new cast while any sword lives, opacity 0.7, vanishing in 1 s, stars round the blade, who they fight (brawl of step 309). NOT PORTED: the original particles.
Code: WalkActivity ghostCast/ghostSpawn/ghostGone/ghostFrame/ghostGlows; swords are "turned" creatures (allies) of kind GHOST_SWORD and hidden ones are used again. Native setActorAlpha (blended creatures), nearestActor skips scripts GHOSTSW_ (no talk button). GHOSTLY_SWORD is a creature template in every region with combat. Saved swords are removed at load. HERO_CLIPS 79-81, statLv 21, save/hero_stats 25 numbers (shorter files load).
Huawei PASS: levels 2, 3 and 4 give 2, 3 and 4 swords (level 1 not run), they follow the hero, fight bandits (1 damage each blow), vanish after 40.0 s, second cast uses the same actors, a leader (10 damage) destroyed one with its third blow. Bought 1 to 4, kept after a restart. 58-60 FPS.
NOT checked: sounds by ear, PC comparison, swords in other regions than Greatwood Entrance, going to another region with swords.
Saving with 4 swords alive and starting again: the 4 were removed at load (log), a new cast worked. go.sh deletes the region save, so this needs a start without that line.
Shots: build/shots/week-310-swords.png, week-310-fight.png, week-310-stats.png.


## Step 311: summon (2026-12-13)

Read (tools/fable_pc):
- CTCSummonSpell vtable 0x126c2b4: constructor 0x79a6e0, appearing 0x79acc0, recast while it lives 0x79b6f0 (called from 0x72b36d: the creature is only brought to the hero), upgrade 0x79b650, update 0x79b9d0 (opacity 0 to 255).
- SPECIAL_ABILITIES_SUMMON_SPELL_DEF_INSTANCE: life 25/40/60/90 s (+0x3c, learned level), +0x48 first creature = names.bin 0x11b2d = CREATURE_HORNET_FIRST_SUMMON (Health 20, Damage 5), +0x4c 4 s of showing up, +0x50 1 s of going.
- Upgrade rule, CTCSummonableCreature 0x79c290: the killed creature's CSummonableCreatureDef rank (+0x28) is not lower than the killer's and the definitions differ -> the summoned creature becomes that kind where it stands, time already used stays used (+0x28), the kind is static (0x138306c), so later casts bring it. Rank -100 = cannot be had.
- Ranks: first wasp 0, HORNET_01/02/03 1/2/3, beetle 4, grunt 6 (levels 6/8/11), archer 7/9/12, leader 7.75 (levels 7.75/10/12.75). 44 rank definitions in game.bin.
- HERO_ABILITY_WILL_SUMMON_SPELL: mana 500/700/950/1150, XP 1800/5030/14400/46000.
INFERRED: will pool; recast costs mana again.
CHOSEN: 1.5 m in front of the hero, the kind is kept in save/hero_summon (whether the original saves it was not read), the first wasp uses the look of CREATURE_HORNET_01, level variants use the look of their base, stars, marks over allies as in step 309. NOT PORTED: particles, glowing eyes (+0x64, +0x68).
Code: WalkActivity beast* (beastCast/beastSpawn/beastKill/beastEnd/beastFrame), actors "BEAST_n:DEF" removed at load, hidden ones are used again per kind; statLv[21], save/hero_stats 26 numbers (shorter files load); HERO_CLIPS 82-84; stat page 8 rows of 70 px, statBtn sized by STAT_COST.
Also changed: genWander runs in every wild region while the hero has creatures of his own (before, ghost swords stood still outside Greatwood Entrance).
Raise dead (HERO_ABILITY_WILL_RAISE_DEAD) is NOT ported on purpose: the executable has only the cast action (CCreatureAction_CastWillRaiseDeadSpell) and no spell class or SPECIAL_ABILITIES definition like every other spell has, so there is nothing to read what it does.
Huawei PASS: wasp killed a grunt in a few blows, became CREATURE_BANDIT_GRUNT_LEVEL1_A with 76.8 s left of 90, then LEVEL1_B with 53.5 s; kind kept after a restart; recast brought it to the hero (10.3 s left, not prolonged); gone after 25.0 s at level 1; killed by two leaders after 2.9 s; a saved creature is removed at load; bought 1 to 4; swords and wasp cast in Fisherman, swords followed the hero there. 58-60 FPS.
NOT checked: sounds by ear, PC comparison, level 3, upgrade to archer/leader/beetle, fights outside Greatwood Entrance (no enemies there in the port).
Shots: build/shots/week-311-wasp.png, week-311-bandit.png, week-311-stats.png.


## Step 312: good and evil, unholy power (2026-12-13)

Read (tools/fable_pc):
- Morality = CTCHeroStats +0x28, whole number, set by 0x57c2e6 (17 callers), limits -1000..1000 (MAIN_HERO_STATS tag e863e2a6 = 1000), 0 at birth. Goodness 0x57a690 = (1000 + morality) / 2000.
- Killing: NHeroStatModifierEvent::CKilledThing 0x8f5c20 adds the first field of the creature's CCreatureStatsDef (+0x28): wasps +1, bandits and nymphs +2, beetles 0, villagers -14, traders -10, children -20, guards -12, chickens -2. Hits add the 2nd / 3rd field (0x8f5c50; 0 for all enemies of the port).
- Birthday deeds: script value OVI_MoralityChangePerDeed = 0.001 (script.bin entry 597), times 1000 (0x899f53) = 1 per deed.
- HERO_ABILITY +0x90 (tag 6613d645) = lean: heal life +0.2, shield +0.15, summon +0.15; drain life -0.2, berserk -0.15, turncoat -0.15; all others 0. Price 0x5ee77c: base - base*lean*morality/1000. Highest level 0x5ee6bf: one less when lean < 0 and goodness > 0.33, or lean > 0 and goodness < 0.66. So level 4 of a good spell needs morality 320 or more, of an evil one -340 or less.
- Divine wrath and unholy power have lean 0: no character asked for in these data or functions. CORRECTION to step 309, which said wrath needs a good hero: that was not read anywhere.
- Unholy power: CTCUnholyPower 0x126bfdc; its definition differs from divine wrath only in effect names, so it is the same spell.
CHOSEN: kills by the hero's creatures change the character too, flames for unholy power, the name "Piekielny gniew", level 4 bought before stays.
NOT PORTED: the hero's looks by character, opinions of people, temples, original particles.
Code: WalkActivity morality, addMorality, creatureMorality, STAT_LEAN, statMax, statCost, darkWrath/wrathFx (wrathCast serves both); BirthdayQuest.Host.deed; FableUi HUD_STATBOX_MORALITY_*; SoundBoard dark_*. HERO_CLIPS 85-88, statLv 23, save/hero_stats 28 numbers, the last is the morality and may be negative (shorter files load).
Huawei PASS: unholy power level 4 took 1051 mana, killed a grunt with 7 hits and a wasp with 2; morality 10 -> 12 -> 13, written to the file. Morality 500 and -500 load, prices fit the rule (summon 46000 -> 42550, drain life 44000 -> 39600), the fourth level of the other side is refused. Summon (step 311): grunt -> archer, wasp -> beetle also work; a summoned grunt lost to a leader in 7.9 s. 58-60 FPS.
NOT checked: the birthday deeds changing it in the game itself, sounds by ear, PC comparison, casting levels 1-3 of unholy power. Buying it 1 to 4 works. Fixed on the way: the five counters wrapped with large numbers and pushed the buttons down by a row; now one line of smaller text (tested with 888888 in four of them; shot week-312-stats.png).
Shots: build/shots/week-312-unholy.png, week-312-good.png, week-312-evil.png.


## Step 313: the hero's looks by good and evil (2026-12-13)

Read (tools/fable_pc):
- CTCHeroMorph (vtable 0x1265cf4), CHeroMorphDef = game.bin entry 10535 (no name; 11246 is a second one). List de9b0516: 156 records of 6 numbers {kind, kind, order, base texture, layer texture, 2}. Kind 6 = evil (ANTITAN and EVIL layers of HERO_SKIN_FACE/TORSO/BACK/ARMS/LEGS, MOUTH, EYE and bumps), kind 7 = good (TAN, blonde hair), 5 = age, 8/9 = muscle, 10 = will, 11 = body hair.
- Weight 0x71ba60: evil = (0.5 - goodness)*2, good = (goodness - 0.5)*2. A layer is put on the base with alpha weight*255 (0x71dbd0).
- Effects of the definition: FLIES from evil 0.6, ALIGNMENT_EVIL_RAYS from evil 0.7, ALIGNMENT_GOOD_SUNBEAMS from good 0.7; only while the hero stands (0x71c9f0): HALO_WEAK to HALO_STRONG over good 0.6..1, HERO_GOOD_BUTTERFLIES from good 0.8. Halo effects draw mesh 0x167 MESH_SWORD_BLAST_01.
Port: native loadHeroMorph (21 layers for 6 textures, 47-65 ms per load) and setHeroMorality (mixes on the CPU from the untouched base, re-uploads only changed textures); halo = fifth mesh of loadShield, over "Bip01 Head"; WalkActivity.moralityLook; red vapour = atlas tile 15. Adult hero only.
CHOSEN: 3 s of standing before the halo (the game's number is set at run time, not read), halo white, 0.36 m, 0.34 m above the head bone; number and brightness of the glows; plain alpha mixing for mode 2.
NOT PORTED: bumps, flies, butterflies, footprints, horns (OBJECT_HERO_HORNS, MESH_HERO_HORNS_01..03; the condition was not found), looks by age, strength and will, blonde hair only where a hair mesh uses these textures (the port's hero has none: the hood hides it).
Huawei PASS: morality -1000 white face, pale mouth, red vapour; 0 unchanged; 1000 tanned face, sparks, halo; the halo goes when walking; the look is mixed again at once after a kill (900 -> 902). 60 FPS. Test file face_test turns the hero towards the camera.
Also checked now, left from step 312: unholy power cast at levels 1, 2, 3 (mana 541, 661, 902; 6.0, 6.5, 7.0 s).
NOT checked: comparison with the PC game, long play with changing character.
Shots: build/shots/week-313-looks.png (evil, neutral, good), week-313-halo.png (standing, walking).


## Step 314: looks by skill, will, age; flies and butterflies (2026-12-13)

Read (tools/fable_pc):
- Weight of each layer kind, 0x71ba60: 5 old = (age-0.2)*1.25, 8 muscle = skill (field +0x4c, not strength), 10 will = will, 11 body hair = strength - skill, all 0..1.
- strength / skill = bought levels of the stats of the group / their maximum (0x6d83b0). Will = levels of the abilities and of magic power / their maximum (0x5ee8bf; which abilities 0x5ee02e counts was not settled, the port counts all of its own). Age = (years - 18) / (65 - 18) (0x57b060); every bought level adds a fixed number of years (0x6d8a1f, 0x5eef64).
- Flies: SPRITE_FLY; butterflies: SPRITE_BUTTERFLY_FLYING_01 and 02 (good from 0.8, only standing).
Port: native setHeroMorph(12 weights, halo), layers sorted by the third column of the record (50 layers, 73-101 ms per load); the glow atlas is now 256x512 (8 rows, tiles 16..18 = fly, two butterflies); a glow with negative brightness is alpha blended instead of added.
CHOSEN: 0.6 of a year per bought level (the game's number sits in a definition I could not name), paths and sizes of flies and butterflies. The port has one of three skill stats, so muscle stays weak.
NOT PORTED: body size (hero_strong / weak / tall / fat .bncfg), bumps, footprints, horns, marks from the berserk spell.
Huawei PASS (neutral): beginner plain face; all bought = lined face with blue will marks, age 65, weights 1. Evil: flies and red vapour; good: butterfly, halo. Lightning still drawn and still hits after the atlas change. Fixed on the way: setGlows refused the new tiles ("Invalid glows").
NOT checked: the other spells' glows after the atlas change (same code path as before), comparison with the PC game.
Shots: build/shots/week-314-age-will.png (beginner, all bought, evil, good; taken before the glow fix), week-314-flies-butterfly.png.


## Step 315: the hero's body - weak, strong, tall, berserk (2026-12-13)

Read:
- data/Bones/hero_strong|weak|tall|berserk|fat.bncfg are plain text: a scale x, y, z for every bone. The game sums (scale - 1) * weight of all active files onto 1 (0xa44f40).
- Weights (0x71ba60): strong = (strength - 0.5) * 2, weak = (0.5 - strength) * 2, tall = skill, fat = fatness, berserk = berserk.
- So a new hero is thin and grows with Strength, Health and Toughness.
Port: WalkActivity.loadShapes / shapeFrame, native setHeroShape and shapeHero (scene-jni.cpp). heroDraw carries the scale and is used only for the skin, heroSkin stays unscaled, so weapons and hand glows keep their size. The looks of steps 313-314 and the body now also run in regions without enemies (castFrame, adult hero only).
NEW DATA FILES, optional: Bones/hero_{strong,weak,tall,berserk}.bncfg, in MainActivity.OPTIONAL (the importer copies them). Without them the plain body is drawn (checked).
NOT SETTLED: how the bone offset is scaled. The code at 0xaa1ae3 and 0xaa2cb0, read literally, multiplies entry i-1 by the scale of i; that opened a gap between hood and collar. The parent's scale made the neck cut through the hood. The bone's own scale gave the best picture and is used - CHOSEN by eye.
CHOSEN: the body is raised by what the toes sink in the bind pose; berserk grows and shrinks over half a second.
NOT PORTED: fat (the port has no eating), teen and young sets.
Huawei PASS: weak 1, middle, strong 1, tall 1/3; berserk on top of strong, 30 s, hit x2.5, back to normal; 58-61 FPS. The 18 spells were stepped through with one enemy after the atlas change of step 314: no glow errors; healing, drain, slow, turn, swords and summon did not start in that run (full health, no target or too little mana), so their glows were not seen again.
KNOWN: at full strength a few small slits show the neck through the hood when the head bends. Whether the PC game has them was not checked.
NOT checked: the body in a region without enemies, a shield or bow on a strong hero.
Shots: build/shots/week-315-body.png (weak, strong, tall, berserk), week-315-spells.png (taken with the earlier offset rule).


## Step 316: decapitation in berserk (2026-12-13)

Closes the open point of step 306 (a chance of 0/5/10/20 % per hit with an unread effect). Read:
- 0x838e03 rolls 0x78bfc0 for every hit of a berserk hero and stores the result in the hit structure at +0x1b.
- 0x667580..0x6678e0: a creature with CTCDecapitation (component type 0x11d0d085, 0xd1) hit with that flag, and with both low bits of its byte +0xbc set (their meaning was not read; taken as true for bandits), goes into CCombatAction_GenericResponseToDecapitation (vtable 0x125ad94).
- 0x867010: it takes ALL the remaining health, so this is an instant kill and not only a way to die.
- 0x7ef710: the severed head is an object from the creature's CDecapitationDef (bandit grunt: OBJECT_BANDIT_HEAD_DECAP_01). It starts 1.6 m up with 0.4 m a tick along (a direction vector of the victim, taken as its facing, +0.3 up), and it turns.
- Other attacks carry the flag too: attack data byte +0x5c (0x857cb0) and an arrow flag +0x67 set from one place (0x8d5e46).
Port: decapRoll / decapitate / headsFrame in WalkActivity; native setActorHeadless (bones under Bip01 Head shrink into the neck) and setFlyingHeads; the mesh comes through the weapon rule SEVERED=MESH_BANDIT_HEAD_DECAP_01; the body plays ANIM_BANDIT_DECAPITATED_01. Melee hits on bandits and archers only, all with the same bandit head.
Fixed on the way: severed heads and arrows no longer take the red light of the berserk hero.
CHOSEN: gravity, bounce, spin, red puff; the head vanishes after 20 s like the body. NOT PORTED: the two other sources of the flag, the reaction of onlookers, the statistics counter, the head as an item to pick up, villagers' heads.
Test file decap_test = every berserk hit on a bandit decapitates.
Huawei PASS: forced: killed by one blow of 9 (normally not lethal), 36 XP and the kill counted, head at rest 4.7 m away after 1.7 s. Unforced at level 3: two rolls against 0.1, both false, normal damage and death. A natural success of the roll was not seen.
Also checked, open since step 315: the body shape in the Guild (no enemies) and a bow carried by a strong hero (normal size, in the hand). Drawing the bow and a carried shield were not seen with the strong body.
Shots: build/shots/week-316-decapitation.png (headless bandit, the head top right, strong hero in the Guild).


## Step 317: the special blow (flourish) (2026-12-13)

Read (CTCHeroCombat-like component 0x30, vtable 0x126724c):
- 0x6d7f20 (counter update after a hit) compares the combat multiplier before and after; when it is higher it calls 0x733e10(1): +0x44 goes up, message FLOURISH_AVAILABLE. +0x44 >= 0 means "available" (0x733ee0). It is not a stack of blows: the number only picks the ability (count modulo list, 0x733480).
- Lost (0x733e10(0) sets -1): the multiplier falls with time (0x6d8580) or the hero is hurt (0x6d80e0 -> 0x6d7e70).
- The list of abilities comes from HERO_COMBAT_MAIN_PC +0x11c = [2542] = HERO_MELEE_COMBAT_ABILITY_KNOCKDOWN: damage x1.25 (+0x44). Blocking: the game's own help text calls the blow "unblockable"; the flag was not traced.
- FLOURISH_LEVEL_1..4 (clips ANIM_HERO_LIGHT_FINISH_TIMED_*, somersault, back stab ...) are added only by the functions at 0x73698a.., which look like debug buttons (their callers were not traced). KNOCKDOWN_LEVEL_2/3 (x1.5, x2) are named by no definition found. All left out.
- Check against the game's tutorial text ("three hits in a row"): 3 hits x 3 damage x 0.12 = 1.08, multiplier 2.
Correction to step 316: in the ability definitions the attack flag +0x5c (decapitation) is set only for HERO_MELEE_COMBAT_ABILITY_BERSERK_CRAZY_MOVE (x2, STRENGTH_BERSERK_MAD_ACTION, used at 0x78c3e7 and 0x78cdd3), so the special blow does not behead by itself. The crazy move is NOT PORTED.
Port: WalkActivity setFlourish / downFrame / bladeGlow, clips ANIM_HERO_STRIKE_RIGHT_FINISH_1 and LEFT (FINISH variants from the hero's table) with their root motion; the button "Kopnij" (pad B, the original's button) becomes "Mocny cios" while the blow is ready; a press during a strike waits for its end. Native: glow tiles >= 200 are placed along the blade (x = 0 grip .. 1 tip); atlas tile 19 = purple.
CHOSEN: the blow is taken at its start, and a multiplier raised by that same blow gives a new one; clips by turns; 1.4 s on the ground, then the recover clip; hornets, beetles and ghost swords are not knocked down; the look of the glow; swords only in wild regions.
Huawei PASS: ready after the third 3-damage hit (x2), lost when hurt, lost 12 s after the last hit (x3 -> x2), blow 4.0 damage (3.75 rounded by wholeDamage), bandit knocked down and up after 1.4 s, 59-60 FPS. Not tried: nymph, archer, pad button, blow that kills, during berserk.
Shot: build/shots/week-317-special-blow.png.


## Step 318: crazy blow, hit moments from the clips, blocked blows give the special blow (2026-12-13)

Read:
- Animations carry time events: chunk TMEV = u32 size, name, 0, float seconds. New tool: `python tools/fable_pc/animevents.py NAME_REGEX`. COMBT_STRIKE_EVENT / STRIKE_START_x .. COMBT_STOP / STRIKE_END_x = the weapon hits; COMBT_ACTION_FINISHED; ALLOW_MOVEMENT_INTERRUPT. STRIKE_RIGHT_1: 0.167-0.267, 0.3, 0.433 of 1.133 s. The port hit at 40 % of the clip (0.45 s) and waited for its end, so the fight was about 3 times too slow.
- Crazy blow: HERO_MELEE_COMBAT_ABILITY_BERSERK_CRAZY_MOVE [2555], damage x2, clip ANIM_HERO_SPECIAL_BERSERK_MAD_ACTION (3.233 s, 16 STRIKE_START events). Berserk adds it to the list of special blows (0x78c3e7 -> 0x736640) and takes it off at the end (0x78cdd3 -> 0x7366c0). The blow = counter +0x44 modulo list (0x733480): 0 = knockdown, 1 = crazy blow. This replaces the "NOT PORTED" of step 317. Its decapitation flag goes through the same berserk roll as other blows (0x78bfc0).
- Blocking: the hit handler 0x734c60, weapon branch, ends with 0x733e10(1) at 0x735263: a blow taken on the weapon also gives the special blow. Special attacks (0x5dad10) and the counter attack of creatures leave before it.
INFERRED: the meaning of the event names; every STRIKE_START of the crazy clip is one blow.
Port: anim.hpp Animation.events (and in the JSON of loadHeroAnimation); WalkActivity clipEvents -> evHit / evDone / evMove: strikes, kick, special blows and the first blow of multi strike hit at the time of the clip, the next blow of a chain starts at ACTION_FINISHED, walking ends a blow after ALLOW_MOVEMENT_INTERRUPT. A tap at any time of a strike queues the next one. Crazy blow: CRAZY clip, flourCount; button "Furia". Bandits swing with ANIM_BANDIT_ATTACK_LEFT_1 (hits at 0.367-0.533; the code uses 0.45 s) instead of RIGHT_1 (hits at 0.033, a follow-up blow).
Fixed: blows moved the dead (GET_HIT clip on corpses); the nymph teleported while lying on the ground.
CHOSEN: one hit test in the middle of the window; the crazy blow cannot be blocked, sword reach, its last blow knocks down; a bolt taken on the weapon counts as a blocked blow too.
Huawei PASS: event times in the log equal the tool's; crazy blow as count 1 in berserk (nymph, 19.0 damage, killed by the first of the 16 blows); special blow on bandit, archer and nymph (down, up after 1.4 s, nymph teleports 1.9 s after that); special blow that kills a bandit; block gives the special blow; pad B reaches the kick / special button (`input gamepad keyevent KEYCODE_BUTTON_B`).
NOT checked: all 16 blows on one living enemy, walking out of a blow by the stick, pad B while the special blow was ready, balance after the faster strikes, other creatures' hit moments (0.45 s for all; hornet and beetle clips say 0.43, ghost sword 0.33-0.37), sound by ear, PC comparison.
Test hooks: crazy_test (every special blow in berserk is the crazy one), flour_test (every 4 s next to the nearest creature, special blow; it breaks a spell cast, so create it after the cast).
Shot: build/shots/week-318-crazy-blow.png.


## Step 319: the rhythm of the enemies (2026-12-13)

Read (CCombatManager, vtable 0x1261eb4; the debug texts in the exe name the rules):
- 0x6e97f0 "may this creature attack": no, while another one of the group attacks ("not attack - based on : other attackers"), and no, while the attack pattern stands at a 0 ("attack patterns").
- ATTACK_PATTERN_* (definitions 415-421, +0x3c list): CONTINUOUS 1, HARD 1 0, MEDIUM 1 0 0, EASY 1 0 0 0, STOCATTO 1 0 1 0 1 0, SUPEREASY 0 0 0 0 0 0 0 1. 0x6e8600 goes one place on after a finished attack (0x6ea343) and, at a 0, after 0.5 s (manager +0x30, set at 0x6e830b).
- The pattern comes from the attack style (+0x84: class of the target -> pattern; hero = 0, creatures = 3, style +0x90): BANDIT_GRUNT_ATTACK_STYLE1 EASY, 2 HARD, 3 CONTINUOUS; archers EASY; hornet 01 SUPEREASY, 02 EASY, 03 and summoned CONTINUOUS; beetle CONTINUOUS.
- COMBAT_SEQUENCE_* (class of distance + list of actions): ATTACK_SHORT = near attack, leap back (CCreatureAction_LeapBack); IDLE_SHORT = leap back; ATTACK_MIDDLE = mid attack, 2HITS (grunt level 2), 4HITS (level 3). Ranges of grunts 0.9 / 2.5 / 5.0 m.
- Clips: ATTACK_LEFT_1 1.433 s, hits 0.367-0.533, 1.5 m forward; RIGHT_1 0.667 s, hits 0.033-0.133; JUMP_BACK_01 0.967 s, 1.28 m; hornet 1.6 s, 0.433-0.733; beetle 1.5 s, 0.433-0.7; ghost sword 1.1 s, 0.333-0.667.
INFERRED: the action numbers of the sequences (28 near, 25 mid, 13 leap back, 21 idle, 18/19 strafe) from the order in the built-in bandit sequences; a chain is LEFT, RIGHT, LEFT, RIGHT.
Port: WalkActivity foeThinks / foeStrike / leapBack / foeBusy / foeStop / foePause; one turn (patReady) for all who fight the hero. The attack clip now plays to its end (it was cut off at the hit). Bandits strike from 2.5 m with a lunge. A hit by the hero breaks the attack.
CHOSEN: hit test in the middle of the window; near = 1.3 m; the pattern of the striking creature instead of the group's first; who struck last lets another go first; standing in place of strafing and combat idle clips; archers keep their own 3 s; 0.6 s after a hit.
Huawei PASS: level 1 every 2.93 s, level 2 two blows 0.2 s apart and then a near attack with a leap, level 3 four blows; hornets take turns every 5.1 s; archers every 3 s; a bandit hit by the hero loses his blow; level 1 bandit killed in a normal fight with taps only; crazy blow of step 318 goes on to the next enemy and hit one nymph three times in a row.
NOT PORTED: strafing, boasts, side and rear strikes, unblockable attack, dialogue of the fight.
NOT checked: several bandits at once, balance over a longer game, sound, PC comparison. Ghost swords: see the log line below.
Creature against creature: a ghost sword and a level 2 bandit trade blows every 1.7 s, 60 FPS. The blow of the one who was just hit lands about 0.5 s late (GET_HIT holds brawlHit back; older behaviour).
Shot: build/shots/week-319-bandit-level2.png.


## Step 320: how bandits move in a fight (2026-12-13)

Read: the combat sequences are lists of CCreatureAction_* numbers registered at 0x6f5c10-0x6f7f00: 14 StrafeForward, 15 StrafeBackward, 18 / 19 DiagonalStrafeBL / BR, 12 UnblockableMidAttack, 20 Charge, 27 MidAttackSide. StrafeLeft / Right, CombatIdle (SPECIAL_IDLE), Boast (SPECIAL_BOAST) and LeapBack (MOVEMENT_STRAFE_BACKWARD) have their own classes. This CORRECTS step 319, which took 18 / 19 for plain strafes.
Clips and their own movement: STRAFE_FORWARD 0.533 s 1 m, STRAFE_BACKWARD 0.4 s 1 m, STRAFE_BACK_LEFT / RIGHT 0.4 s 1 m back and 1 m aside, COMBAT_IDLE_1_1 / 1_2 2.5 / 1.333 s, BOAST_THREATEN / SHOUT 2.3 / 1.533 s.
Port: WalkActivity FOE_SEQ (lists of the four attack styles by distance), foeThinks draws one that fits, attacks only in turn; foeNext plays it action by action. Letters: F forward, B back, L / R diagonal, I combat idle, S boast, J leap back, A near attack, M middle attack. Long range 5 / 4.5 / 4 m for grunts 1 / 2 / 3.
INFERRED: an even draw between the sequences of the list; which clip of a pair plays.
CHOSEN: near = 1.3 m; 3 s of path finding after a step that a wall stopped; a fighting bandit stays angry for 12 s more; the approach step ends 1 m from the hero.
Huawei PASS: levels 1, 2 and 3 alone; three bandits at once (two level 1, one level 2): never two attacks at the same time, the others step up, boast or hold the stance, 58 FPS; a fight with taps only killed two of the three, the third followed the hero for over 25 m; archer as before, every 3 s.
NOTE for tests: a swing at nothing moves the hero about 1 m forward, so a long row of blind taps walks him out of the fight. In one such run the two living bandits got stuck on the way and gave up.
NOT PORTED: ATTACK_LONG_EASY of level 3, charge, side and rear strikes, unblockable attack, boast voices; strafing of hornets, beetles and other kinds (they still stand and wait).
NOT checked: balance over a longer game, sound, PC comparison.
Shots: build/shots/week-320-three-bandits.png, week-320-stance.png.


## Step 321: how monsters fight - nymph thorns, hornets, beetles (2026-12-13)

Read:
- Beetle: BEETLE_ATTACK_STYLE has one sequence, the middle attack, pattern CONTINUOUS. Hornet: FODDER_CREATURE_ATTACK_STYLE(_EASY / _NASTY) names three sequences that exist only in the exe: FODDER_MAIN_ATTACK (0x9070e0, STRIKE_MEDIUM_FRONT), FODDER_SECONDARY_ATTACK (0x907170, STRIKE_MEDIUM_SECONDARY), FODDER_COMBAT_IDLE (0x907290, SPECIAL_IDLE). So neither of them circles the hero: the port was right to let them wait in place. STRIKE_MEDIUM_FRONT of the hornet has ATTACK_01 and ATTACK_02 (animmap 9091).
- Nymph: CAIStateGroup_NymphFloatAround (0x91c3d0) is a light that flies on a curve around the target; CAIStateGroup_NymphAttack (0x91c6a0): appear, summon if possible, else shoot (CCreatureAction_NymphShot 0x8ca680) and wait (IDLE_AFTER_SHOT 0x8ca700) while the target stays in range (0x80f190), then back to the light (0x91c080).
- CNymphDef 10291 (wood nymph): +0x28 nearest 5 m, +0x34 farthest 8 m, +0x3c trap 1249 OBJECT_WOOD_NYMPH_THORN_TRAP, +0x40 1 shot, +0x44 0.5 s, +0x4c fade 1 s. Game time is 15 ticks a second (0x1375550).
- Trap definition 10327 -> THING_EXPLOSION_WOOD_NYMPH_THORNS (2424) -> CExplosionDef 11216: damage 5 (same field f9f0a6a7 as weapon damage), radius 1.5 m. Clip CAST_SPELLS_01a 2.267 s, event SHOT at 1.067 s; THORNS_RISE_01 3.3 s.
Port: WalkActivity nymphThink / thornFrame / thornsRise; creatures.hpp loads OBJECT_* with a skinned mesh as a kind; the burst goes the way of every blow (toughness, rage, physical shield). Hornets draw ATTACK_01 or 02.
INFERRED: which offsets of CNymphDef hold which field (ten fields in order from +0x28, they fit the code that reads them).
CHOSEN: burst 0.35 s after the thorns start to rise; not blocked by the weapon; next shot 2 s after the clip; she leaves when the hero is nearer than 5 m (3.6 before).
Huawei PASS: cast at 5.6-8.0 m, thorns under the hero, 15 of his points (5 x 3.125 cut to whole game points), again every 4.3 s; a running hero 2.31 m away was not hurt; thorn actor is used again; hornets bite as before.
NOT seen on screen: hornet ATTACK_02 and the casting nymph (she stood outside the camera).
NOT PORTED: the nymph as a flying light, traps of the other nymphs (ice, bones), secondary attack of hornets (its condition is not read).
NOT checked: the physical shield against thorns, sound, PC comparison.
Shot: build/shots/week-321-nymph-thorns.png.

## Step 322 - the wood nymph is a light between attacks, and her body is finally drawn (2026-12-13)
Read in Fable.exe / game files:
- CTCNymph, CNymphDef 10291: a light flies on a cubic curve, new random point every 30 ticks = 2 s (0x80f270, 0x80fad0), within 8 m (+0x34) of the target and 1-4 m (+0x2c, +0x30) above the ground (0x80f130); she may appear at 5-8 m from the target (0x80f190); fade in / out 1 s (+0x48 0x80f870, +0x4c 0x80f5e0). The body is hidden and cannot be hit meanwhile.
- The clips hold her body high: pelvis 3.05-3.13 m above the root in HOVER_IDLE_01, 0.12 m in ON_FLOOR_IDLE_01; LAND_ON_GROUND_01 (action SUMMON_CREATURES_INTO) goes from 3.10 m to 0.9 m in 0.6 s. So 3 m is the authored height, not a port error.
Three old port errors (open riddle since step 217 "the nymph was NOT visible"):
1. MESH_NYMPH_WOOD_01 has 82 bones, the skin shader holds 80. Step 217 wrote that larger meshes take a CPU path: for creatures there is NO such path. Now such meshes are cut into parts with at most 80 bones, each with its own bone list (ActorPart.palette).
2. The visibility test used a 1.2 m ball at 0.9 m above the root; for meshes over 80 bones it is now 2.9 m at 2 m.
3. She hovers above the top of the default camera frame. NOT changed: look up with the right half of the screen.
Port: WalkActivity nymphTeleport / orbNext / orbPlace / nymphGlows, FableUi tile 20 (green SPRITE_LAMP_GLOW_01), landing clip before the summon (nymphLand), aimZ 3.1 m for a hovering nymph (1 m while she is down). She starts every fight as a light and goes back to it when the hero is nearer than 5 m.
CHOSEN, not read: colour, size and trail of the light (the original is particle emitter 840-842), appear not before 2 s and at any free place after 12 s.
Checked on Huawei: light with trail seen; nymph seen hovering and casting; appears at 5.0-5.2 m after 2.8-8.8 s; turned back into a light once when the hero was too near; thorns against the physical shield: "takes 5.0 for 300 mana", health bar unchanged; 56-60 FPS without recording (one reading 51.6). Phone save restored, 12 files md5-identical.
NOT checked: the landing seen on screen (only the 0.6 s in the log), a bow or spell hit on the hovering nymph (auto-aim took the beetles), her death, sound, PC comparison, other creatures over 80 bones.
Open: the original may raise the camera in combat with a flying enemy; not read.
Shot: build/shots/week-322-nymph-light.png.

## Step 323 - target lock ("Namierz"); the nymph can be fought (2026-12-13)
Read in Fable.exe / game.bin: CInputProcessZTarget (0x688eb0: press stores the target and starts a window of 15 ticks), CInputProcessTargetLockCycleTargets (0x689050), CInputProcessTargetLockRightStickTargetSelect (0x689130), camera mode CZTargetNew (vtable 0x127754c), CAMERA_ZTARGET_DEFAULT; the PC build has its own CAMERA_MANAGER_PC_MAIN with mouse look. CTargetingDef ends with a list 1:4, 2:6, 4:10, 8:14, 16:14 (read as distances in m; what the keys mean is not established).
Port: WalkActivity lockFrame / lockPick / lockSet. Button "Namierz" / "Pusc cel" above "Blok" (shown only with an enemy in sight within 14 m), pad: left stick press. While locked the camera keeps turning to the target and looks up at flying ones, the hero faces it when standing and striking, sword, bow and aimed spells take it first. A sideways drag of the look area (right stick) picks the next enemy on that side, at most every 0.5 s. After a kill the next enemy within 10 m; over 14 m it lets go; while the nymph is a light the camera is free and the lock waits 12 s.
CHOSEN, not read: turning speed, framing, the 0.75 m shift over the right shoulder, drag length, 10 m, 12 s. No target marker is drawn (the original has CDrawHighlightingTargetingCursor).
Checked on Huawei: lock on nymph, archer, beetles; landing before the summon seen; lightning seen on the hovering nymph; nymph killed by lightning (level 4) and once by the sword alone; knock-down clip started (log); lock goes to the next enemy after a kill; drag switches both ways; 50-54 FPS while recording. Phone save restored, 12 files md5-identical.
NOT checked: real pad, bow on the nymph, her corpse on screen, sound, PC comparison. Walking while locked still uses the normal walk clips (no sword strafing).
Shot: build/shots/week-323-lock.png.

## Krok 324 (2026-12-13) – kroki w bok, unik i znacznik przy namierzonym celu
- Źródło: mapa animacji CREATURE_HERO (animmap.py 10533). STRAFE_MOVEMENT_FORWARD/BACK/LEFT/RIGHT mają broń "*", więc z mieczem grają te same klipy ANIM_HERO_LONG_BOW_STRAFE_*_01 co z łukiem (2,8 m/s z ruchu klipu); STRAFE_IDLE = COMBAT_IDLE_1_1. MOVEMENT_STRAFE_JUMP_* = ANIM_HERO_DODGE_FRONT/BACK/LEFT/RIGHT_1_1, koniec akcji (COMBT_ACTION_FINISHED) 0,5 s przód/tył i 0,533 s boki; droga z klipu 4,16/4,00/3,42/3,44 m.
- Port (WalkActivity): lockStrafe (nogi z klipu strafe, góra z postawy z mieczem, twarz do celu), dodgeFrame (przycisk „Unik” przy namierzeniu, pad A; kierunek z gałki, bez gałki w tył; kolizje jak przy chodzeniu), lockGlow (złote światło nad celem, kafel 21 atlasu; limit w scene-jni.cpp podniesiony do <22).
- WYBRANE, nie z oryginału: pełna gałka w stronę celu dalszego niż 3 m = bieg; cała droga klipu w czasie do COMBT_ACTION_FINISHED; unik bez nietykalności; wygląd znacznika (oryginał: CDrawHighlightingTargetingCursor 0x645f8d, rysowanie nieodczytane do końca); dźwięk uniku = świst miecza; układ przycisków.
- Błąd złapany w teście: clipDur był ręczną listą 92 liczb; po dodaniu 4 klipów ostatnie 4 (unik w prawo, mocny cios P/L, szał) się nie wczytywały. Teraz copyOf(…, HERO_CLIPS.length).
- Huawei PASS: 4 kierunki kroków, 4 uniki (log „dodge … m from”, „dodge over at”), w bok 3,37–3,42 m zmierzone na wolnym terenie, przy przeszkodzie krócej; mocny cios P i L po poprawce trafia (100→80→60→40); strzała w namierzoną nimfę w powietrzu (HP 120 po trafieniu); 52–57 FPS przy nagrywaniu.
- NIE sprawdzone: prawdziwy pad, dźwięk, szał (klip się wczytuje, nie odpalony po zmianie), porównanie z PC, zwłoki nimfy. Kamera potrafi wejść za mur albo tuż za plecy bohatera po uniku. Na tle nieba znacznik wygląda na biały.
- Hak testowy strafe_test działa też przy namierzeniu (kierunek zmienia się co 1 s). Zapis gracza przywrócony (SAME 12). Kopia sprzed kroku: %TEMP%/Walk29.bak. Zrzut: build/shots/week-324-strafe-dodge.png.

## Krok 325 (2026-12-13) – przewrót omija cios, kamera przy namierzaniu
- Źródło: CCombatAction_ControlledStrafeJump (vtable 0x1276974). Start 0x85bd70: klip "MOVEMENT_STRAFE_JUMP_[BLOCK_]FORWARD/BACK/LEFT/RIGHT" (progi 45 i 135 stopni) i tryb stwora 0x46 = ModeRollAround (vtable 0x1268270); koniec 0x85c0e0/0x85c120 zdejmuje tryb. Zamach broni 0x7bfe30 (metoda we wszystkich vtable broni) w 0x7c0196 pomija cel w tym trybie (test 0x85eeb0), chyba że definicja broni ma flagę +0xaa. Wniosek: turlający się bohater nie dostaje ciosu wręcz. Pocisków i czarów tam nie ma – bez zmian.
- Sterowanie: CInputProcessJumpingAndRolling 0x6a40d0: gałka >0,8, puszczona poniżej połowy w 10 tyknięć, drugi raz w tę samą stronę (dot >0,707) w 7 tyknięć. Port: flickFrame (WYBRANE: 30 tyknięć/s, tylko przy namierzeniu).
- Kamera (WYBRANE): lockShoulder co 0,2 s porównuje miejsce za prawym i lewym ramieniem oraz z widokiem o 1,3 m wyższym; podniesienie trzyma się min. 1,2 s.
- Huawei PASS: 8 z 8 ciosów chybiło przy przewrocie (hak dodge_test), podwójne wychylenie 5/5 (hak flick_test), kamera zmienia ramię; szał i MAD_ACTION działają po poprawce clipDur z kroku 324.
- Zostaje: bohater tuż przy murze bywa częściowo zasłonięty; flaga +0xaa i tryb 0x19 nieopisane.

## Krok 326 (2026-12-13) – nowe sterowanie dotykowe (prośba gracza)
- Wzorce: duży atak pod prawym kciukiem, reszta łukiem; gałka tam, gdzie padnie kciuk; cele dotyku min. 10–15 mm (Apple HIG, Xbox/Unity, NN/g); układ konfigurowalny jak w Tomb Raider (Feral).
- FableUi.Round/roundButton: pierścień HUD_COMBAT_RING_0, ikony HUD_ICON_* po etykiecie przycisku (tablica TOUCH, wszystkie 18 czarów), celownik z HUD_CROSSHAIR_*, gałka HUD_COMBAT_RING_BLACK + HUD_CONTROLLER_THUMBSTICK_LEFT. Grafiki czytane z plików gracza, nie ma ich w APK. Bez plików zostają zwykłe przyciski.
- WalkActivity: TOUCH_AT (środek od rogu i średnica dla 1080 px), touchLayout, touchFade (bez wroga przyciski walki bledną), strona „Sterowanie” w pauzie: rozmiar, widoczność, ręka, licznik FPS (SharedPreferences "touch"). Napisy techniczne widać tylko z licznikiem FPS lub plikiem debug_hud.
- NOWE MIEJSCA STUKNIĘĆ (1920x1080, średnie, prawa): Uderz 1735 895, Unik 1500 920, Blok 1552 735, Kopnij 1735 655, Namierz 1735 452, Czar 1348 780, Łuk 1500 535, Zmień czar 1330 610, Porozmawiaj 1120 660, Drzwi 930 660, Pauza 1830 76, w pauzie Sterowanie 1234 746, Wyjdź 1234 844.
- Huawei PASS: wszystkie przyciski poza Łukiem, Blokiem, Kopnij i Drzwiami stuknięte w nowym układzie, ręka lewa, 3 rozmiary, rozmowa, ukrywanie przy klawiszu pada; 58–60 FPS.
- NIE sprawdzone: dwa palce naraz (adb nie umie), wygoda w dłoni, ekran inny niż 16:9, prawdziwy pad. Brak przesuwania pojedynczych przycisków. Nakładka z temperaturą to inna aplikacja i zasłania napis zadania.
- Kopie sprzed: %TEMP%/Walk30.bak (przed 325), Walk31.bak i Fui31.bak (przed 326). Zapis gracza przywrócony (SAME 12). Zrzuty: build/shots/week-325-roll-camera.png, week-326-touch-ui.png, week-326-touch-settings.png.

## Krok 327 (2026-12-13/14) – wypad, ciosy w bok i za siebie, obchodzenie muru
- Źródło: numery akcji z rejestracji 0x6f5c10: 24 FarAttack (STRIKE_LONG_FRONT = ANIM_BANDIT_LUNGE_1: 0,9 s, 3,71 m, cios 0,3–0,567 s), 25 MidAttack, 27 MidAttackSide, 28 NearAttack, 41 BodgeSideStrike (0x8bf0f0, STRIKE_MEDIUM_SIDE = ATTACK_LEFT_1/RIGHT_1). Sekwencje: ATTACK_LONG_EASY = boast, wypad, odskok (poziom 3); BODGED_RIGHT/LEFT/REAR_STRIKE (klasy 16/8/32) poziom 1 i 2; BODGED_SIDE_STRIKE (56) poziom 3. Nieblokowalny cios (12) mają strażnicy i bohaterowie-rywale, nie zwykli bandyci.
- Port: foeBlow (X wypad, T cios w bok), foeFace/foeAngle/foeSide, foeTurn. WYBRANE: bok >45°, tył >135°; cios sięga 90° na boki, więc kto wbiegł za plecy, nie obrywa.
- Błąd naprawiony: wróg za niskim murem machał przez niego bez końca. foeSees (promień 0,5 m nad ziemią) i NpcWalker.roundWalls (komórki przy celu i starcie wolne tylko wtedy, gdy je widać) każą mu obejść mur; dotyczy też żuka i szerszenia.
- Narzędzie: tools/host/clipinfo.cpp pisze czas i własny ruch klipu; buduje się BEZ bigb.cpp.
- Dwa palce naraz: sendevent na /dev/input/event4 (oś X = 1079 − y ekranu, Y = x ekranu) działa z adb; bieg + Uderz i bieg + Blok PASS; Kopnij i Łuk w nowym układzie PASS.
- Huawei PASS: wypad z 2,0–4,0 m trafia za 5, ciosy w bok/za siebie na poziomach 1 i 3, „misses, the hero is behind him”, obejście muru na filmie. Zrzut: build/shots/week-327-lunge-wall.png.

## Krok 328 (2026-12-14) – blok wroga i zatoczenie po zablokowanym ciosie
- Źródło: CCombatAbilityBlock{Unarmed,LightWeapon,HeavyWeapon,ProjectileWeapon}AttackDef w COMBAT_TYPE (cztery odwołania na początku; kolejność wyprowadzona z kolejności klas i indeksów). Decyzja CTCCombat 0x733cf0: losowa liczba % 100 < szansa; potem przez czas +8 blokuje wszystko, a po nim przerwa +0xc (0x733aef). Poziomy 1/2/3: miecz 20/35/50 % i przerwa 2/20/1 s, ciężka 10/20/30 % (3/20/3 s), pięść 20/50/50 %, pocisk 2/30/60 % (30/15/5 s); czas gardy 0,25 s, dla pocisku 0. Łucznicy nie mają tych zdolności. Zastępuje to wybrane 30 % z kroku 267.
- STRIKE_RECOIL (0x858cc0): zablokowany napastnik się zatacza. Klipy: bandyta LEFT_RECOIL_1 (1 s, 1 m) i RIGHT_RECOIL_LEFT_1 (1,333 s, 0,5 m), żuk ATTACK_BLOCKED_01 (1,2 s), szerszeń RECOIL_01 (0,967 s, 1 m). W mapie bohatera nie ma STRIKE_RECOIL, więc on się nie zatacza.
- Port: foeBlocks, foeGuard, foeGuardUp, foeRecoil; hak testowy block_test (zawsze blokuje). WYBRANE: bandyta nie blokuje w trakcie własnego ciosu i tuż po trafieniu; klip zatoczenia wg strony ciosu; ruch w 0,5 s. Mocny cios i szał dalej przebijają gardę.
- Huawei PASS: 4 z 4 ciosów po bloku bohatera przerwały serię; bandyta poz. 3 zasłonił 3 z 5 ciosów; strzała zablokowana (block_test); żuk i szerszeń się odbijają; 58 FPS. Zrzut: build/shots/week-328-bandit-block.png.
- NIE sprawdzone: dźwięk, szanse w długiej statystyce, blok na poziomach 1 i 2 na telefonie, porównanie z PC. Nieprzeniesione: BLOCK_COUNTER_ATTACK, BLOCK_BROKEN_RESPONSE, ciężka broń i pięści.
- Zapis gracza przywrócony (SAME 12). Kopie sprzed: %TEMP%/Walk32.bak (przed 327), Walk33.bak (przed 328).
- Poprawka do obchodzenia muru (krok 327/328): wysokości promieni liczone z terenu (NpcWalker.groundAt), a droga do tego samego celu nie liczy się od nowa co 0,7 s, bo kasowało to omijanie przeszkody. Huawei: 10 na 10 prób w miejscu z murkiem (5 szerszeń, 2 żuk, 2 bandyta poz. 1, 1 poz. 2) – wróg dochodzi i trafia. Przedtem 1 z 3 prób szerszenia utykała.

## Krok 329 – kontra bandyty po trafieniu, korekta bloku z kroku 328, przycisk Drzwi

- KOREKTA kroku 328: nazwy klas zdolności w stylach ataku potwierdzone przez CRC nazwy z Fable.exe: de47585b BlockUnarmed, 041f1060 BlockHeavyWeapon, 0d7b779f BlockLightWeapon, ab7a63a6 BlockProjectileWeapon, d841b7bd BlockCounterAttack, 52ef5adb UseProjectileWeapon, fbedabfe GetHitCounterAttack. To, co krok 328 brał za „blok strzał” {2/30/60 %}, to GetHitCounterAttack. Zwykli bandyci NIE mają bloku pocisków → strzały zawsze trafiają (BLOCK_SHOT usunięte).
- BlockCounterAttack (kontra po bloku) mają tylko przywódcy 2 i 3, zabójcy, strażnicy, część bohaterów i nieumarłych; nie zwykli bandyci. NIE portowane (w porcie nie ma tych przeciwników).
- Blok: 0x7348c0 + 0x7332f0 (los % 100 < szansa), stożek 120° przed broniącym, potem 0,25 s blokuje wszystko i przerwa 2 / 20 / 1 s (0x733aef).
- GetHitCounterAttack: {szansa, przerwa} poziom 1: 2 % 30 s, 2: 30 % 15 s, 3: 60 % 5 s. WalkActivity: HIT_COUNTER, foeCounter(a), tylko po zwykłym ciosie bronią (type 0), nie po zamachu specjalnym. WYBRANE (nie z danych): kontra rusza w chwili trafienia i zwykłym ciosem bandyty; zasięg 2,5 m.
- Haki: counter_test (zawsze kontruje), no_block (nigdy nie blokuje), block_test jak w 328.
- Huawei (Uderz 22 razy na poziom): L3 trafienia 6, bloki 6, kontry 2; L2 7/1/1; L1 6/1/0; 0 FATAL. Próba za mała, by sprawdzić szanse. Dwa trafienia w 0,2 s w serii to nie błąd: cios z prawej trafia po 0,083 s klipu.
- Przycisk Drzwi (930 660): 3 z 3 stuknięć, wrota demona otwarte / zamknięte / otwarte; ikona i napis się zmieniają. exit_test stawia bohatera ~3 m przed wrotami, trzeba podejść (swipe 270 775 → 270 600, 900 ms).
- NIE sprawdzone: strzała w bandytę po zmianie (usunięta gałąź bloku), przebita garda (BLOCK_BROKEN_RESPONSE, nieportowana), dźwięk, prawdziwy pad, porównanie z PC.
- Dowody: build/shots/week-329-strike-back.png (walka z L3), week-329-door.png.

## Krok 330 – przebita garda (łuk) i ciosy nie do zablokowania

- Pole trafienia +0x1c = „można zablokować” (konstruktor 0x7a3bc0 daje 1; 0x838c71 zeruje je, gdy metoda +0x74 bieżącej akcji zwraca 0). 0x7348c0 przy 0 w ogóle nie próbuje bloku → pełne obrażenia. Zwracają 0 m.in.: BlockCounter, UnblockableMidAttack, BanditKingAttack / Lunge, ScorpionCharge, TrollSwipe, BattleChargeImpact, FodderUnblockablePrimaryAttack. 0x857220 (229 klas) odczytuje to z właściciela – nie prześledzone, więc dla mocnego ciosu bohatera dalej opieramy się na tekście pomocy gry.
- Przebita garda (CCreatureAction_BlockBroken, 0x7350eb): flaga +0x1f (w kodzie walki wręcz nie znalazłem miejsca, które ją ustawia) albo 0x5dad10: broń BRONIĄCEGO ma typ 3. Że typ 3 to broń strzelecka, wynika z mapy animacji: bohater ma BLOCK_BROKEN_RESPONSE tylko dla BOW / CROSSBOW (wniosek, nie odczyt typu broni z danych). Zwykły bandyta blokuje mieczem → jego garda nie pęka; nic do portowania po jego stronie.
- Skutek w oryginale: 0 obrażeń, brak ładunku mocnego ciosu, klip LEFT / RIGHT losowo.
- Port (WalkActivity): GUARD = klipy ANIM_HERO_BOW_BLOCK_LEFT/RIGHT_01 (0,967 s), guardBreaks(a), guardDown. Blok z łukiem w ręku nie chowa już łuku od razu. WYBRANE: do końca klipu bohater nie ma gardy, potem sam bierze miecz; dotyczy tylko bandytów (beetle i hornet nie mają broni).
- Huawei: 3 z 3 gard z łukiem przełamane pierwszym ciosem bez obrażeń, po klipie miecz i zwykły blok z zachwianiem wroga; strzała trafiła bandytę mimo block_test (1 z 1; potwierdza korektę z kroku 329); 56 FPS, 0 FATAL.
- NIE sprawdzone: kusza, bełt kusznika w gardę z łukiem, poza gotowości z łukiem (port używa pozy bez broni), dźwięk, prawdziwy pad, PC.
- Dowód: build/shots/week-330-guard-broken.png.

## Step 331: other nymphs (2026-12-14)

- Lake, ice, succubus and queen nymph: health 50/15/50/150, trap damage 5/8/12/20, own trap objects (thorns, ice, bones). They are loaded only when gen_family names them; no natural generator of the port uses them yet.
- All nymphs summon three creatures, again 3 s after all are dead. Data want black scorpions (wood), hobbes (lake), undead soldiers (succubus), QUEEN_NYMPH_SUMMON_FAMILY (ice, queen). CHOSEN: beetles stand in, the port has none of those.
Huawei PASS: four kinds, 45 s each, 0 FATAL, 55-57 FPS, every trap burst under the hero. The log shows ice 20, succubus 30, queen 50 for 8, 12, 20: DATA_SCALE is 5 and the test hero had toughness level 7, which halves the damage. The queen killed the hero with five traps.
NOT checked: sounds, PC comparison, second summoning after the first three are dead, loading in natural generators.
Shot: build/shots/week-331-nymph-traps.png (ice, succubus, queen).

## Step 332: audit of the machine-code claims (2026-12-14)

Full report: docs/AUDIT_MACHINE_CODE.md. New tools: tools/fable_pc/audit_refs.py, audit_vtables.py, audit_values.py, audit_tables.py.
- Fixed: wrath and unholy power level 4 = 2 damage (CORRECTION to step 309: not 3); combo weight of types 9 and 10; blast (type 5) adds nothing to the combo but stays in the hit history; 10 imprecise addresses.
Huawei PASS: wrath level 4, 10 hits of 2, combo +0.12 each (2 x 0.06); fireball blast hit a second hornet for 10 and the combo stayed 0.48. Player's save restored (12 files the same).
NOT checked: unholy power on the phone (same code), the rest of the descriptions in raw code, PC comparison.

## Step 333: black scorpion, the real summon of the wood nymph (2026-12-14)

Read (game.bin, clips):
- CREATURE_SCORPION_BLACK (1289): health 10, damage 1, XP 12, morality 0 on death. Animation table 9041.
- SCORPION_ATTACK_STYLE (1067): ATTACK_PATTERN_MEDIUM (417) = 1 0 0, so a blow and 1 s of pause. Sequences FODDER_COMBAT_IDLE and SCORPION_LUNGE_ATTACK, the middle attack 960.
- STRIKE_MEDIUM_FRONT = pincers (window 0.367-0.6 of 1.3 s) or tail (0.5-0.933 of 1.4 s); STRIKE_MEDIUM_LUNGE = jump (0.4-0.867 of 1.3 s); STRIKE_RECOIL = PINCERS_BLOCKED 0.967 s; RISE_UP 1.633 s; FALL_DEAD = DIE_01.
- Clip length = float at byte 57 of the unpacked animation.
CHOSEN: blow in the middle of the window, pincers or tail 1 : 1, jump from 1.8 to 4 m and it lands 1 m away, RISE_UP played when summoned.
Code: WalkActivity scorpionStrike, spawnSummoned (4th number: 1 = scorpion), kind SCORPION; NpcWalker walk clip. Loaded in GreatwoodEntrance. Lake, succubus, ice and queen nymphs still summon beetles.
Huawei PASS: wood nymph summoned 3 scorpions, they jumped (2.2-4 m), stung and used pincers, 5 in the port's units each (damage 1 x DATA_SCALE 5; toughness 7 halves it to 0.5, rounded back to 1); two blows blocked, both staggered; three killed, +12 XP each; 1.3 s after the last one the nymph summoned three more. 0 FATAL, 55 FPS. Save restored (12 files the same).
NOT checked: the RISE_UP clip seen on film, sound, PC comparison, burrowing (TUNNEL, GO_UNDERGROUND exist in the table, not ported), poison, knock-out by the special blow, the scorpion as a turned or summoned ally.
Shots: build/shots/week-333-scorpions.png, week-333-scorpions-fight.png.

## Step 334: hobbe, summoned by the lake nymph; choice of attacks as in the game (2026-12-14)

Read (game.bin, clips):
- CREATURE_HOBBE_BASIC: health 12, damage 2, axe OBJECT_HOBBE_WEAPON_AXE_BASIC, XP 12, morality +2 on death. Pattern EASY = a blow and 1.5 s of pause.
- Two blows in a row (left, then right): hit at 0.433 s, next one at 0.533 s, clip 1.333 s. Recoil 0.8 s, block clip 0.633 s, boast 3.867 / 2.633 s.
Read (Fable.exe) - how the next sequence is chosen, 0x6eae20:
- Sequences are sorted by type into lists (attack, block, boast, other). A creature that may attack (0x6e97f0) draws from the ATTACK list (0x6eb2f2); the others (0x6eb313) come only when it may not or has no attack for this range.
- A boast (type 3) needs a target in mode 0x1d Stunned, 0x1f KnockedDown, 0x42 ExplosiveForcePushed or 0x5c SummonerDie (0x85f010).
CORRECTS step 320 (an even draw among all sequences, so foes wasted their turns; three hobbes did nothing for 18 s). It holds for all FOE_SEQ foes: bandits, guards and hobbes.
Port: WalkActivity kind HOBBE, foeStyle 4, hobbeClip, foeThinks; NpcWalker walk clip. The lake nymph summons 3 hobbes. The hobbe model is loaded only when gen_family names LAKE or HOBBE. The boast plays only over a defeated hero, for level 1 style bandits and hobbes; the block list is still the separate guard code.
CORRECTS step 333: the scorpion jumps from 1.4 m, not 1.8 m (the style says 1 m, + 0.4 for body size).
CHOSEN: ranges near 1.15 m, middle 1.7 m, long 3 m; a boast needs the hero within 5 m; no get-up clip after a knock-down; no decapitation; even draw inside a list weighted by FOE_SEQ.
Huawei PASS:
- One hobbe: two blows of 5 each on every turn (about every 4 s), step back and forward; 2 blows blocked, both staggered him; the special blow knocked him down, the next hit killed him, morality +2. A hero with no toughness died and the log shows the boast over him.
- Lake nymph: 3 hobbes, killed, a second wave 2.5 s after the last death; after the change 22 blows in about 50 s, the three take turns, 58 FPS. In the earlier run with 7 actors 46 FPS.
- Three bandits (levels 1, 1, 2): 5 blows in 30 s, always on their turn, 58 FPS.
0 FATAL. Player's save restored (12 files the same).
NOT checked: the boast seen on film (the camera has the hero in front, and the screen goes dark about 2 s later), guards after the change, the hobbe's own guarding (5 %) and counter (10 %), sound, balance, PC comparison.
KNOWN: beside the stone wall at the entrance a hobbe partly sinks into it, and once he needed 12 s to get round it (path finding of step 327).
Shots: build/shots/week-334-hobbes.png (three hobbes), week-334-hobbe-block.png.

## Step 335: second pass of the machine-code audit: descriptions, fields, fight ranges (2026-12-14)

Report: docs/AUDIT_MACHINE_CODE.md, part "Second pass". New tools: tools/fable_pc/audit_fields.py (are the +0x.. fields of a sentence really used in the functions it cites) and audit_ranges.py (port ranges against game.bin).
Fixed in the port (WalkActivity):
- Fight ranges (0x6e99b0, see the report): bandits near 1.4, middle 3, long 6.1 / 5.6 / 5.1 m; archers 0.9 / 2 / 4.1; hobbe 1.25 / 2.2 / 4.1; blows to the side and the rear 2 m; beetle 1.5 m; scorpion jumps from 1.5 to 5.1 m. CORRECTS steps 320, 333 and 334. Creatures that are not bandits now stop 1.3 m from the hero (CHOSEN, else the beetle would stand at the edge of its range).
- Lunge of the level 3 bandit: the hit comes when he gets within reach inside the window 0.3-0.567 s of the clip, not always at 0.433 s; both lunges from 4.28 m had missed a standing hero.
Huawei PASS: three bandits (levels 1, 2, 3): blows start at up to 2.97 m and land; lake nymph with hobbes: double blows from 2.08 m; beetle at 0.7 m; scorpions jump from 4.0 and 2.47 m, then pincers and tail. 0 FATAL, 58 FPS. A lunge from 4.62 m still misses, as calculated. Player's save restored (12 files the same).
NOT checked: a lunge from under 4.4 m after the fix (none came up in the last two runs), guards, hornet range (the game: to 2.5 m, the port keeps 1.8 m because the way its attack clip moves was not measured), PC comparison.

## Step 336: third pass of the machine-code audit: native code, animation, old rules (2026-12-14)

Report: docs/AUDIT_MACHINE_CODE.md, part "Third pass".
Fixed in the port:
- native/anim.hpp: rotations mixed as in the game (quatMix, affineMix), between keys and between clips; a track without rotation keys = no rotation. The rule of step 295 for clips laid over a pose is now proven.
- WalkActivity: no mana comes back while the shield is up (0x57d65a); the counter of a hit bandit starts after 0.267 s, of a hobbe after 0.6 s (foeCounterAt, counterFrame). CORRECTS step 329.
- Scripts: quotes lost by PowerShell 5.1 in 13 verify-*.ps1; stderr taken for an error in verify-coordinates.ps1 and build-device-tests.ps1.
Huawei PASS: shield, four blows taken in 24 s: mana 4240, 4180, 4120, 4060, nothing back in between; counter 0.278 s after the hit (bandit) and 0.629 s (hobbe); bandit, hornet and hobbe with the new mixing: body, hands and weapons look right in 12 frames of blows, crossbow and rest, 54-59 FPS, 0 FATAL; quest replay PASS on both ABIs. Shot: build/shots/week-336-animation.png. Player's save restored (12 files the same).
CORRECTS steps 334 and 335: "guards" are not fighters in the port, nothing to test.
NOT checked: the points in "Limits of the third pass".

## Step 337: fourth and last pass of the machine-code audit (2026-12-14)

Report: docs/AUDIT_MACHINE_CODE.md, part "Fourth and last pass". The audit is finished.
- New: tools/fable_pc/emu_anim.py runs the original animation and bow functions in an emulator and compares them with the port: PASS (6000 samples, worst 0.0002 degrees). tools/fable_pc/animmask.py shows bone masks; tools/host/samplevec.cpp, maskdiff.cpp; clipreach.cpp corrected.
- native/anim.hpp: AMSK chunk read into Animation.maskBones. scene-jni.cpp: lip sync uses that mask (5 bones). lipsync.hpp: weight() mixes two frames.
- WalkActivity: contactReach: hornet strikes from 1.1 m (was 1.8), stag beetle from 0.8 m (was 1.5), both come closer first. Test hook lunge_test.
- Huawei: bandit's lunge from 3.48-4.29 m hits, from 5.30 m misses; 58-59 FPS, 0 FATAL; player's save restored, 12 files the same.
- Mouth movement seen in a close-up: build/shots/week-337-mouth.png. NOT done: side by side with the live PC game (the PC has only the save of a new character).

## Step 338: port compared with the running PC game (2026-12-14)

Report: docs/AUDIT_MACHINE_CODE.md, part "Fifth pass". Run: bot.py start, load fable_hooks.js and live_capture.js, bot.py resume <pid>, in the game load live_rules.js / live_hurt.js, then live_compare.py and live_rules_check.py.
- Same as the live game: bone sampling (5092), key times (6000), strength, toughness, bow curve, combo decay, combo after a hit on the hero (90).
- Fixed in WalkActivity: COMBO_TIME 8/6/4/2/2, COMBO_WEIGHT 0.08/0.04/0.02/0.01/0.01, COMBO_WEIGHT_SLOW 0.04/0.03/0.02/0.01/0.01 (were one step off). CORRECTS step 293.
- Huawei: first blow gives combo 0.08. Player's saves on the phone and the PC restored.
- Bow, spells and grown-up enemies: see step 338b.
- Frida 17: a NativeFunction returning float gave garbage here; use the fstp stub in live_rules.js.

## Step 338b: real fights in the running PC game (2026-12-14)

Report: docs/AUDIT_MACHINE_CODE.md, "Sixth pass". With live_console.js any command runs in the game's thread: create("CREATURE_...",x,y,z), give("OBJECT_...",n), cast(id) after live_magic.js.
- Fixed in WalkActivity: wholeDamage goes UP (hitCreature gets the exact damage), HERO_BOW_DAMAGE 6, first blow x1.5, blow types remembered 3 s (hitAge), comboLeft from the step before. CORRECTS steps 293 and 295.
- Fights are therefore harder for both sides and the bow is six times stronger.
- Ability ids: 1 force push, 3 enflame, 4 shield, 6 drain life, 8 berserk, 11 lightning, 16 fireball, 18 divine wrath, 19 unholy power.
- Commands must be inside (function(){...})(): a global var can overwrite the console's own.
- The other abilities: see step 339.
- Shots: build/shots/week-338-pc-sword.png, week-338-pc-lightning.png. Phone and PC saves restored.

## Step 339: every hero ability compared in the running PC game (2026-12-14)

Report: docs/AUDIT_MACHINE_CODE.md, "Seventh pass" (ids of the abilities, what is the same, what is not compared).
- Fixed in WalkActivity: WRATH_TICKS 4/4/3/2 and a last hit (wrathLast), rageMult grows when the hero is hit (CORRECTS step 306), heal adds only above 1, SERIE_EVERY in whole ticks.
- live_magic.js: spell(id, level 0-3, ticks the button is held). "no answer" = look at a screenshot, a message box may be open.
- Shots: build/shots/week-339-wrath-huawei.png, week-339-pc-rage.png, week-339-pc-lightning.png. Phone (12 files the same) and PC saves restored.

## Step 340: durations, prices, morality and blows of the enemies in the running PC game (2026-12-14)

Report: docs/AUDIT_MACHINE_CODE.md, "Eighth pass".
- CORRECTS step 312: the limit of morality is 2000, not 1000 (child 100); save/hero_stats keeps the number as it is, so an older save is now half as good or evil. A birthday deed is 2.
- CORRECTS steps 287 and 310: DEF_DAMAGE grunt 3 (LEVEL1_A 2), archer 2 (blade 3), leader 4.875, ghost sword 10.
- New tools: tools/fable_pc/live_watch.js, live_creatures.js. A created thing: create(...)+4 -> +0x10 -> first word.
- Shots: build/shots/week-340-pc-swords.png, week-340-pc-thorns.png, week-340-swords-huawei.png. Phone (12 files the same) and PC saves restored.
- Step 340 end: level 4 durations (30.5/45.1/90.2 s), wasp LEV_02 0.33 and deeds (+2/-2) seen live; statCost in double gives all 12 live prices. Audit closed. Archer blade 3 seen on Huawei (shot week-340-archer-blade-huawei.png).

## Step 341: archer range and rate from the live game (2026-12-18)
AUDIT_MACHINE_CODE.md "Ninth pass": shooting up to 11.5 m, a bolt each 2.5 s; Huawei bolts every 2.51 s. Backup %TEMP%/Walk47.bak.

## Step 342: archer blade or crossbow from the brain priorities (2026-12-18)
AUDIT_MACHINE_CODE.md "Tenth pass": within 10 m (component 0xaa +0x64) the melee groups 240/241 win over the crossbow 233; port shoots only from 10 to 11.5 m. Huawei PASS. Backup %TEMP%/Walk48.bak.

## Steps 343-344: enemy rhythm (2026-12-18)
Grunt rhythm equals the game (3.7 s); long gaps on the phone were a wall detour. Leader pattern MEDIUM (2 pauses, was 3). See AUDIT_MACHINE_CODE.md.

## Step 346: age per level 0.7 (read live, 2026-12-18)
Was CHOSEN 0.6. Huawei age 37.6 at 28 levels. Backup %TEMP%/Walk50.bak.

## Step 347: charge touch 0.9 m, rush place 1.3 m (body radii, 2026-12-18)
See AUDIT_MACHINE_CODE.md. Huawei charge hit at 0.78 m.

## Step 348: body radius per kind for charge and rush (2026-12-18)
bodyR(): 0.6 / 0.3 / 0.1 from CPhysicsDef. Huawei PASS.

## Step 349: hero blow lands at first contact in the window (2026-12-18)
See AUDIT_MACHINE_CODE.md. evHit = start, evHitEnd = end, inReach().

## Step 350: creatures hit at the start of the strike window (2026-12-18)
foeHitAt from TMEV starts. Huawei grunt 0.38 s, beetle 0.44 s.
- Steps 352-356 (machine-code audit): strafe 45/135 split confirmed; fireball throw at PERFORM_ACTION 0.2/0.267 s; berserk at RUMBLE 0.567 s; combo patterns never overlap; fireball blast also hits the direct target. Details: docs/AUDIT_MACHINE_CODE.md, docs/CHOSEN_LIST.md.
- Steps 357-359: fireball blast only at charge 3-4 (game.bin); beetle comment fixed; creatures notice the hero from 14 m (live), was 6 m.
- Steps 360-363: enflame hit at PERFORM_ACTION 0.333 s; nymph thorn delay and lightning range not found in data; lightning first hit 0.133 s (live).
- Step 364: kills by summoned creatures no longer change morality (CEventDied goes to the killer; 0x8115a0 needs the hero).
- Step 366: gen_off test file (hero offset in m from the generator); 14 m notice checked on Huawei (12 m comes, 16 m does not).
- Step 368: creature leash 30 m (live: a beetle followed a walking hero 29 m). Walk the PC hero with rn s:1.5 (bot keys), not by writing his position.
- Steps 367-373: leash 30 m (live), lightning range not measurable with live_magic, bully punch 5 (game 1 x DATA_SCALE), not phone-tested.
- Steps 374-383: bully punch not phone-tested (no prologue reachable), queen summons = ice horde with beetles standing in (count 3, step 331), 40 % teleport not in CNymphDef. Paused: 16 G entries left.
- Step 384: campaign check - prologue passes on Huawei; no adult main quests exist yet (see HANDOFF).
- Step 385: prologue -> Lookout -> Guild verified in one run on Huawei (deaddad_test fixed for fresh starts).
- Step 386: Guild training -> woods re-verified on Huawei; adult quests are the remaining blocker (first: Q_WaspBoss).
- Step 387: Q_WaspBoss playable on Huawei (intro, wasps, queen, outro, QUEST_COMPLETE); simplified waves.
- Step 388: no attacks in cutscenes; Q_WaspBoss re-verified; screenshot shows hornet on the ground (TODO).
- Step 389: docs/CAMPAIGN_MAP.md lists all main quests with start points; next quest per its order.
- Step 390: Q_OrchardFarmRaidGood playable on Huawei (simplified).
- Step 391-393: bandit camp stage A; respawn-outside-map fix; virtual pad (VirtualPad.java, tools/vpad.sh) works; sword grip still open.
- Step 394: Q_BanditCamp playable end to end on Huawei; hero sword grip fixed (#focusx).
- Step 395: Arena framework, rounds 1-2 fought on Huawei; arena geometry missing on screen; Arena not reachable by exits; TODO list docs/TODO_FULL_PLAYABILITY.md.
- Steps 396-397: Arena stray enemies fixed; Arena completed with the virtual pad only (seek); stick move and block verified.
- Step 398: undead soldiers work (Arena round 3 won with the virtual pad).
- Step 399: balverines in Arena round 4 (won with virtual pad); look not verified.
- Steps 400-401: trolls (Arena 6, 7) won with virtual pad; fast_test + arena_test=N: test 7 min instead of 40; camera inside big creatures OPEN.
- Step 402: Arena round 8 = scorpion king; all 8 Arena rounds playable (simplified); king size OPEN.
- Step 403: Arena reachable by walking (Witchwood4 -> ArenaExterior boundary -> Arena door).
- Step 404: Q_BountyHunt playable end to end (4 regions), scene D verified.
- Step 405: prison quest route runs end to end in test, but mother scenes broken (no mother, dialogue skipped), guard not spawned, Kraken skipped.
- Step 406: DialogSpeak/SneakTo in cutscenes; prison mother scenes now run in the right region with subtitles.
- Step 407: woods (maze) and dome ceremony re-run on Huawei: OK.
- Step 408: Hook Coast summoners + Maze fight run end to end in fast test (simplified).
- Step 409: Kraken, Jack and dragon fights complete in fast test (simplified, bandit AI); dome look and Jack visibility unchecked.
- Step 410: Jack visible in the fight; fight falls below the dome floor (no dome ground) - open.
- Step 411: dome ground height is correct; the problem is missing dome floor/wall meshes (step 410 corrected).
- Step 412: FrescoDome walls (dome INT_02..06 parts) drawn around the Jack fight.
- Step 413: good-ending epilogue movies play after Jack and the dragon; GAME_COMPLETE logged.
- Step 414: Oracle, Hero Souls (3) and Fire Heart run as simplified scene+fight steps; Jack now gated by fireheart.done.
- Step 415: chain Hook Coast -> Kraken -> Oracle -> 3 souls -> Fire Heart -> Jack -> dragon completes in one run with real gates (fast_test).
- Step 416: Fable.exe fully decompiled to D:/gry/Fablr/fable_decomp (44 684/44 685 functions).
- Step 417: audit started (docs/AUDIT_PORT_VS_EXE.md): wasp quest - level has 2 scripted picnic hornets, the port spawns 5 (guess); script API vtable not yet named.
- Step 418: first half in one run OK up to bounty; prison section bug fixed (prison OK); enemy fade between camera and hero (partly).
- Step 418b: camera fade covers big creatures (troll) - hero visible in Arena rounds 6-7 (screens).
- Step 419: wasps, orchard, bandit camp, bounty and all Arena waves from original data (FableDecomp names + SCRIPT_DEF).
- Step 420: Hook Coast 3 summoners with wardogs; dragon calls helpers by health. Verified on Huawei (step-423-second).
- Step 421: original quest rewards (gold, renown, experience, morality). Verified in logs.
- Step 422: Fire Heart sun/moon puzzle, 5 rounds. Verified with the auto hook; not yet played by hand.
- Step 423: Hero Souls waves; own animations for minions, summoners, screamers. Whole campaign to GAME_COMPLETE in two runs (fast_test + strong_test).
- Step 424: bandit camp guards/king really appear (earlier passes were without them), re-visited regions spawn enemies again, Whisper ally in the Arena.
- Step 424 result: last build installed on Huawei; wasps, bandit camp A/B/king, Arena with Whisper, Fire Heart passed (docs/evidence/step-424-last); player save SAME 12.

## Steps 425-429: gaps filled, full campaign passes (2026-12-20)
Own AI of Kraken, Jack, dragon; Nostro's shield; boasts; evil endings; whole prison and the way to the Oracle; house interiors; camera and unreachable enemies in the bandit camp; real health of 14 quest creatures. Full automatic campaign: 20/20 stages (test375), then prison, Oracle and Nostro again with the new health (test376). Limits and untested parts: docs/HANDOFF_CLAUDE.md, steps 425-429.

## Steps 430-434: more gaps filled (2026-12-20)
Wasp queen phases, summoner spells, warden's room, quest items, weapon damage of enemies, hero's better swords (port choice), one purse of gold, Guild Seal and boast dialogs in the game's style, no running on the spot, enemies stuck at a slope. Last build: first half 11/11 with normal damage, second half 9/9 with strong_test (fast_test skips cutscenes in both). Still guessed: docs/AUDIT_PORT_VS_EXE.md. Not done by hand: opening the warden's book, buying a sword in the dialog, second half with normal damage.

## Step 435: Necropolis, Oracle, shops, armour, creature clips (2026-12-20)
Necropolis enemies from the map instead of guesses; talk with the awake Oracle and its symbol game; real shops with prices of Fable.exe; armour protects by the original formula and is drawn on the hero; creature animations from each creature's own action table. Checked by hand on the phone: shop purchases, armour look, Oracle talk, symbol game won 5/5. Results of the campaign test: below.
Step 435 tests: Necropolis with the new clips OK (209 s); "Nowa gra" pressed by hand - old progress went to save_backup, the prologue started; the warden's book opened by walking on the phone (a too fast walk was heard by the warden, as in Fable). Player's save unchanged after every test.
Step 435 campaign test: 13 stages OK, then the phone itself crashed (kernel panic in the USB tethering driver, same as at 19:42, not in the game). Analysis in docs/HANDOFF_CLAUDE.md.
Tests moved to the Redmi Note 8 (user's choice after the Huawei crashes). Oracle stage OK there; full campaign running.
Step 436: new menu option to import the game's music; each region plays its own music from the game data. Checked on the Redmi. The full campaign also passed on the Redmi: 20/20 stages.
Step 437: tests faster - both phones test at once (each half of the campaign), test hero gets the best sword and armour, script waits less.
Step 437: Whisper cutscene - test pad steered the hero during the cutscene (sliding, through walls); stick is now blocked during cutscenes (built, to verify). Armour/flicker not explained yet.
Step 437 result: 20/20 on two phones in 1855 s (was 3943 s). Cutscene stick fix verified at the Whisper scene.
Step 437: sound fix - voices were silent because 337 audio tracks were held at once; now a pool of 8. Both halves 20/20 with the cutscene fix.
Step 437: sound fix verified on both halves (20/20); armour loss not reproduced after the cutscene fix (screenshots through the Whisper scene).
Step 438: bug hunt tool (tools/bughunt.py) + 8 fixes: audio spam, lipsync, missing creature templates (Kraken stage 2 tentacles), quest-section markers, cutscene music names, scene clips, cage door, engine action->clip table.
- Step 438 (2026-12-21): bug hunt tools (bughunt.py, watchdog, FAILURE log, WALLPASS/WALLPASS_MESH, SlopPortLook) + fixes 1-17 (sound pool, lipsync, Kraken tentacles, farm markers, music, scene clips, cage door, action table, Theresa, chain extras, bandit crowd, frame exception, Maze/ice troll alpha, bind-pose idle). Huawei retired + Fable uninstalled (save backup docs/evidence/huawei-save-backup). + GL context-loss fix (HOME/resume or background install no longer stops the world).
- Step 439 (2026-12-22): walls (stepOk, no step crosses a wall), LEV walkable flag enforced for hero and creatures, pier/bridge floors for creatures and spawns, OFFMAP logger, trapped safety net; summoner aura (blue rectangles) fixed: skin shader cutout + blended glow cards; doubled summoners hidden; hostages HOST1/HOST2, CameraShake, narrower see-through zone; test bot detours. Details: docs/HANDOFF_CLAUDE.md step 439.
- Step 440 (2026-12-22): reach test for all regions (tools/test-reach.sh), 8 kinds of gates that never opened now open (native/door-clips.hpp from game.bin), CTCDoor Open TRUE read. Details: HANDOFF step 440.
