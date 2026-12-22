# Nadrzędny cel SlopPort

Ustalony przez użytkownika: 2026-11-23.

Doprowadzić do działającego, grywalnego, natywnego portu Fable: The Lost Chapters na Androida, instalowanego jako APK i korzystającego z osobno wskazanych plików oryginalnego wydania Windows użytkownika.

## Warunki ukończenia

- APK uruchamia natywny silnik ARM na rzeczywistym telefonie; nie wymaga Winlatora, Wine ani emulacji Windows/x86.
- Użytkownik wskazuje pliki instalacji Windows. APK nie zawiera oryginalnych danych gry.
- Działają rozpoczęcie gry, renderowanie świata, sterowanie dotykowe, postać, animacje, kolizje, walka, interakcje, zadania oraz dźwięk.
- Działają zapis i odczyt postępu oraz poprawne wznowienie aplikacji.
- Pełne przejście gry stanowi końcowe kryterium zgodności; uruchomienie menu albo pojedynczej sceny jest etapem pośrednim.
- Port jest testowany na Huawei P9 lite. Od początku priorytetem są wysoki i stabilny FPS oraz małe zużycie RAM na słabym sprzęcie, zgodnie z docs/PERFORMANCE.md. Cel bazowy 30 FPS wymaga pomiarów; nie jest obecnie osiągniętym wynikiem.

## Sposób realizacji

Wykorzystywać narzędzia morluto/rea i zweryfikowane ustalenia BuffJesus/FableDecomp, odnotowując pochodzenie i ograniczenia. Zachować anonimowość użytkownika i jawną informację o autorstwie AI. Kod ARM ma odtwarzać zachowanie gry Windows; identyczność bajtów instrukcji x86 i ARM nie jest kryterium natywnego portu.

Każdy etap powinien przybliżać do grywalnej gry i mieć sprawdzalny wynik na urządzeniu. Prototyp importera, walidator archiwów, syntetyczny benchmark lub dokumentacja nie oznaczają ukończenia celu. Blokady techniczne należy zapisywać i rozwiązywać bez deklarowania niepotwierdzonych sukcesów.

## Stan przy ustaleniu celu

Cel otwarty. Działa prototyp hosta Android i podgląd katalogu BIGB. Natywny moduł C++ nie jest jeszcze zbudowany; działa podgląd tekstur OpenGL ES 2, ale brak renderera świata i rozgrywki. Dokładny stan oraz blokady: README.md.

## Aktywny cel obejmujący roadmapę

Użytkownik polecił dokończyć wszystkie pakiety 15–208. Cel pozostaje aktywny do rzeczywistego odbioru wydania 1.0; odbiory pojedynczych pakietów nie kończą tego celu. Po pakiecie 15 działa podgląd oryginalnych wysokości terenu LEV, bez materiałów, obiektów i rozgrywki. Aktualny stan oraz dowody są w PROGRESS.md i docs/WEEK_015.md.

Aktualizacja po pakiecie 16: działają wybrane statyczne LOD0 MBANK i podgląd oryginalnego posągu. Cel pełnej gry jest nadal aktywny. Materiały/UV, dalsze typy siatek, animacja i pełne zachowanie świata pozostają do wykonania; szczegóły w docs/WEEK_016.md.

Etap 17 jest w trakcie: działają UV i oryginalne diffuse posągu. Nie odebrano jeszcze transparent blending ani całości materiałów. Cel wszystkich pozostałych pakietów pozostaje aktywny; kolejne bramki w docs/WEEK_017.md.

Dalszy postęp etapu 17: kontrolowane GPU UV/binary cutout przeszło na obu ARM. Zidentyfikowano MESH_WINDOW_6_NOTBROKEN i diffuse 3685 z rzeczywistym częściowym alfa; nadal brak zweryfikowanego blend/depth i wdrożenia transparent. Cel pozostaje aktywny.

Nowsze ustalenie etapu 17: statyczna analiza retail PC potwierdziła przepływ flag materiału przez kolejkę oraz SRCALPHA/INVSRCALPHA z wyłączeniem zapisu głębokości w normalnej gałęzi transparent. Dowód: docs/evidence/week-017-static-render-states.json. Implementacja Android i test częściowego alfa nadal otwarte; szczegóły i granice ustaleń w docs/WEEK_017.md.

Aktualizacja: kontrolowana próba częściowego alfa przez wspólny helper stanów i produkcyjny shader przeszła na obu ABI Huawei. Rzeczywisty model przezroczystego okna oraz sortowanie/test zasłaniania pozostają otwarte. Cel całej roadmapy nadal aktywny, etap 17 nieodebrany.

Nowszy postęp: kontrolowane zasłanianie i brak zapisu głębokości przez szkło zweryfikowano na GPU obu ABI. Analiza oryginału ustaliła D3DCMP_GREATER przed dispatch kolejki. Nadal brak odbioru rzeczywistego okna i sortowania; wszystkie pozostałe pakiety pozostają w zakresie celu.

Nowsza implementacja: rzeczywiste okno DXT3 działa na obu ABI Huawei, tekstura zgodna z Pillow, obraz identyczny po utracie kontekstu. Zakres obejmuje pojedynczą grupę diffuse i stałą kamerę; ogólna kolejka przezroczystości świata nadal otwarta. Nie jest to odbiór etapu 17 ani zmiana pełnego celu.

Kolejny postęp: kolejność pojedynczej transparent grupy zależy teraz od model-view. Próba GPU dwóch warstw z przeciwnych stron i powrót kamery rzeczywistego okna przeszły na obu ABI. Etap 17 i cel całej roadmapy pozostają aktywne; kolejka wielu grup świata nadal otwarta.

Nowszy postęp: dodano wspólną kolejkę trójkątów wielu materiałów i zakresy IBO w rendererze statycznego modelu. Kontrolowane przeplatanie grup na GPU przeszło na obu ABI; pełna ścieżka IBO wielu grup i integracja obiektów świata pozostają do odbioru. Nie zmienia to zakresu ani statusu celu.

Kontrolowana próba przełączania VBO/IBO i zakresów indeksów przeszła przez tę samą funkcję draw co renderer na obu ABI. Dalsze materiały i rzeczywista scena wielu grup pozostają otwarte; etap 17 oraz pełny cel nadal aktywne.

Nowsze ustalenie: źródło AlphaRef to runtime primitive i definicja ENGINE; odczytano domyślne wartości 240/160 z oryginalnego game.bin. Reguła efektywnego progu 239 dla pełnego draw alpha wymaga wdrożenia na Androidzie. Nie odebrano etapu 17 ani pełnej roadmapy.

Normalny próg 239 wdrożono dla profilu niezmodyfikowanego retail PC i sprawdzono granicę 238/239/240 na GPU obu ABI Huawei. Runtime konfiguracji, local detail, fading i dalsze materiały pozostają otwarte. Cel wszystkich pakietów nadal aktywny.

Połączone Transparent+BooleanAlpha obsłużono w normalnym przebiegu i sprawdzono na rzeczywistym oknie DXT1 na obu ABI Huawei. Dodatkowe mapy i dalsze przebiegi nadal otwarte; etap 17 i cel wszystkich pakietów pozostają aktywne.

Natywny odczyt ENGINE z danych użytkownika steruje już progiem renderera. Poprawne i uszkodzone własne definicje oraz rzeczywiste pliki przeszły obie architektury Huawei. Dalsza integracja local detail/fading i materiałów nadal otwarta; pełny cel pozostaje aktywny.

Zbadano normalizację i flagi oryginalnego fadingu oraz zapisano kotwice trybów shaderów. Implementacja fadingu pozostaje otwarta do potwierdzenia operacji łączenia alfa; cel wszystkich pakietów nadal aktywny.

Operację alfa dwóch oryginalnych shaderów diffuse potwierdzono systemowym disassemblerem DX9; zapisano dowody i powiązanie trybu. Wdrożenie fadingu i dalsze materiały nadal otwarte. Pełny cel pozostaje aktywny.

Wdrożono końcowy drawAlpha w zwykłym diffuse i zweryfikowano 255/128/0/powrót na obu ABI Huawei. Dalsze prawa zanikania i specjalne przebiegi nadal otwarte. Etap 17 oraz pełny cel roadmapy pozostają aktywne.

Oryginalny shader diffuse wykonano w Windows DX9: porównanie 28 prób na obu ABI daje 27 dokładnych i jedną różnicę kanałów o 1. Pełna zgodność alfa nadal nieodebrana; etap 17 i pełny cel pozostają aktywne.

Rozszerzone 65 536 prób wykryło i pozwoliło naprawić duże rozbieżności kwantyzacji. Oba ABI mieszczą się w tolerancji 1 dla pełnej siatki zwykłego point-sampled przebiegu. Dalsze materiały, filtrowanie i specjalne ścieżki nadal otwarte; cel całej roadmapy aktywny.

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

## Krok 82 (Codex 2026-12-04) — orientacja przed teleportacją

Odebrano API konstrukcji Up/Forward i odczytu yaw/pitch/roll w obrotach, z porównaniem oryginalnego kodu PC53/64. Huawei ARM32 i ARM64:3952 bitowo zgodne odczyty kątów,2000 porównań konstrukcji przy tolerancji1e-12 i10 odrzuceń błędnych wejść na ABI. Regresja świata na obu ABI i34 testy Python przeszły. Dowód: docs/evidence/week-095-facing-math.json. APK:4186e3c620bf24195c3f7307a53e2aed49cfc1068bfcadb0a0c25aa95ca3aa0f; przywrócono ARM64.

To matematyczna podstawa, bez teleportacji świata i bez podłączenia RemoveExtras. Następne zadanie: zachować niezależną skalę/pozę i rozwiązywać cele po UID przed integracją rzeczywistego hosta. Pełny przebieg sceny, checkpoint, pakiet95 i cały cel są nadal otwarte.

## Krok 83 (Codex 2026-12-04) — załadowane cele i stabilne UID

Dodano dokładne wyszukiwanie załadowanych NPC/markerów/obiektów aktywnych sekcji, odłączone metadane i jawną enumerację NPC z wyborem uwzględniania limbo. Huawei ARM32/64: po16 prób, w tym rzeczywiste markery Teresy, deduplikacja proxy bramy, konflikt nazw i usunięty runtime UID po restore. Przeszły wcześniejsze próby świata i obrotów oraz34 testy Python. Dowód: docs/evidence/week-095-loaded-thing-lookup.json. APK:5415d2f2c6a89b5333bc2e2709ffd9eeaff448023d02c60318a2a2a3a5b730b0. Profil próby usunięty; instalacja ARM64 przywrócona.

Kontrakt dotyczy obecnych załadowanych reprezentacji, bez dowodu pełnej oryginalnej bazy encji/żywotności/kontrolerów. Nadal trzeba oddzielić i zapisać pozę fizyki oraz skalę przed teleportacją i rzeczywistym hostem RemoveExtras. Pełna scena, checkpoint, pakiet95 i cały cel nie są ukończone.

## Krok 84 (Codex 2026-12-04) — placement NPC i zapis v8

Oddzielono orientację Up/Forward i skalę od macierzy renderowania. Dodano operacje po UID oraz rdzeń zmiany położenia/yaw z zachowaniem skali. Zapis v8 utrwala siedem surowych bitowych wartości albo jawną nieznaną reprezentację; sprawdza spójność z modelem przed zastosowaniem. Pełne starsze zapisy v2–7 nie zawierają tych danych, więc nie odgaduje się ich z modelu. To własny placement, bez pełnego oryginalnego Teleport/kontrolerów.

Huawei ARM32/64: po28 nowych prób,256 relokacji i faceActor bez utraty skali; po restarcie224 wartości orientacji/skali oraz512 wartości macierzy32 stworzeń. Zachowano wcześniejsze próby świata, obrotów i34 testy Python. Dowód: docs/evidence/week-095-creature-placement-v8.json. APK:3e1f035238cc9a3e9f6bc8715c934fe6eb94de7ea671a0b36d5f5484f5f6ced3. Profile prób wyczyszczone, instalacja ARM64 przywrócona.

Następny zakres: rzeczywisty host RemoveExtras korzystający z UID/markerów i tej reprezentacji, właściwa żywotność i późniejszy Remove. Nadal otwarte są pełna scena, kamera, checkpoint, pakiet95 i cały cel.

## Krok 85 (Codex 2026-12-04) — bufor pozy obiektu skryptowego

Zweryfikowano oryginalne sprawdzanie dostępności encji, osobny bufor pozy/yaw i predykat globalnej enumeracji. Dodano CutsceneEntityState. Huawei ARM32/64: po6144 obserwacje bufora i16384 wyniki flag/typu zgodne z wykonanym kodem PC; przeszła też regresja świata (16 celów,28 placement/zapis) i34 testy Python. Dowód: docs/evidence/week-095-script-entity-cache.json. APK:ed1e33123591ba6663589315ecdf8bfb79e132206aa6bddabe63269e50b635ee. Biblioteki natywne bez zmian, profil próby usunięty, ARM64 przywrócone.

Sam ruch fizyki nie odświeża bufora skryptowego. Przed rzeczywistym hostem RemoveExtras trzeba ustalić tworzenie/ponowne używanie wrapperów podczas wyszukiwania, cykl ich odświeżania i pełny zakres enumeracji z traktowaniem bohatera. Kontrolowane granice referencji nie są pełnym silnikiem zarządzania encjami. Pełna scena, checkpoint, pakiet95 i cały cel pozostają otwarte.

## Krok 86 (Codex 2026-12-04) — własność obiektów skryptowych

Dodano CutsceneEntityRegistry z jawnymi Lease. Ponowne pobranie zachowuje obiekt/pozę i aktualizuje tylko metadane; osobna operacja najpierw usuwa wpisy bez właścicieli, następnie odświeża pozostałe pozy. Rozdzielono przypisanie/naprawę encji od zwykłego refresh. Powiązanie fabryki i cache-hit odczytano statycznie; wykonano oryginalny sweep0x7047D0.

Huawei ARM32/64: po64 zgodne przebiegi sprzątania/odświeżania oraz dodatkowe własne próby cyklu własności i rebind. Zachowano6144/16384 obserwacje kroku85, regresję świata (16 celów,28 placement/zapis) i34 testy Python. Dowód: docs/evidence/week-095-script-wrapper-registry.json. APK:45a9f12f58015168820691a9c1b705d0c06eae9c4453b365d98e555d0369df55. Profil próby usunięty, ARM64 przywrócone.

Nadal pozostają pełne odwzorowanie populacji/obszaru/bohatera, właściwy cykl aktualizacji i podłączenie magazynu/grupy do rzeczywistego RemoveExtras. Pełna scena, kamera, checkpoint, pakiet95 i cały cel nie są ukończone.

## Krok 87 (Codex 2026-12-04) — rzeczywista załadowana grupa RemoveExtras

Połączono protokół z NativeScene, UID, buforami pozy i jawnymi Lease. Na Huawei ARM32/64 wykonano grupę0 rzeczywistego Macro5:28 NPC staje się niewidocznych i trafia do markera, Teresa pozostaje widoczna, skala jest zachowana. Własne RETURN i limbo hide/show działają na tej samej grupie; późniejsza rejestracja i nowy NPC nie zmieniają jej. Nieobsługiwane HERO/obszar blokują się bez mutacji. Uchwyty i prywatny świat próby zostały posprzątane, przywrócono ARM64.

Przeszły wcześniejsze próby świata,2448 obserwacji protokołu na ABI, magazyn/bufor/predykaty, obroty i34 testy Python. Dowód: docs/evidence/week-095-loaded-remove-extras.json. APK:b4ce63be9c5d9a7112148d26ec5b8f049e30b1b0158317796c46ec7e8679fbea.

To adapter bieżącej załadowanej populacji, bez pełnego oryginalnego managera/obszaru/bohatera i skutków kontrolerów. Kolejka nadal blokuje się na grupie3 Remove w Macro5. Następne pozostają ten handler, kamera/HERO, pełne planowanie sceny oraz checkpoint bufora/grupy/kursora. Pełna scena, pakiet95 i cały cel są nadal otwarte.

## Krok 88 (Codex 2026-12-04) — Macro5 kończy się, blokada na kamerze

Dodano routing Remove zgodny z420 wykonanymi przypadkami oryginału na kontrolowanych granicach. Załadowany host przyjmuje pusty/potwierdzony brak zwykłego celu; żywe usuwanie i dead nadal blokuje. Rozpoznanie braku korzysta z pełnych aktywnych rekordów źródłowych załadowanych map, także obiektów nierenderowanych. Kamera CAM_OIF_SHOT1 nie jest mylona z nieistniejącym celem; żywy alias TRUE też nie jest pomijany.

Huawei ARM32/64: całe Macro0–5 przechodzi w próbie rzeczywistego świata; kolejka blokuje się dopiero na Macro6 UseCamera.420 obserwacji Remove na ABI i poprzednie regresje świata/protokołu/magazynu/obrotów oraz34 testy Python przeszły. Dowód: docs/evidence/week-095-remove-routing.json. APK:0404f1b86788c3f13f54f325f9c6b4f86379010e1c68d5a4b4d1ea9977a5d596. Profil próby usunięty, ARM64 przywrócone.

Następne: reprezentacja kamery i UseCamera, z poprawnym przeliczeniem lokalnych rekordów per mapa na pozycje świata. Nadal otwarte są pełne Remove, globalna populacja/obszar/HERO, planista, pełna scena i checkpoint. Pakiet95 i cały cel pozostają nieukończone.

## Krok 89 (Codex 2026-12-05) — źródła kamer i origin per mapa

Dodano odczyt CTCCameraPointScripted i zachowanie origin właściwej mapy przy agregacji rekordów. NativeScriptedCameraPoint udostępnia odłączone38 wartości źródłowych/placementu oraz flagi; surowy CoordBase jest oddzielony od położenia obiektu w świecie. Huawei ARM32/64:42 kamery/1596 wartości bitowo zgodnych z niezależnym odczytem WAD/WLD, konflikt nazwy/UID, sekcje, ujemne zero i11 odrzuceń. Przeszły wcześniejsze regresje świata/protokołów i34 testy Python. Dowód: docs/evidence/week-096-scripted-camera-source.json. APK:c468accdb8491e84e6c28737e5f8f6f4723b5bd85142e4d512e4c0eb2f6fbe54; profil próby usunięty, ARM64 przywrócone.

UseCamera nadal blokuje Macro6. Następne są oryginalne obliczenia układów/projekcji i aktywacja kamery, z uwzględnieniem odrębnych konwersji czasu/liczb0x9E18B0/0x9E1960. Dane źródłowe nie są aktywnym kontrolerem ani checkpointem. Pakiety95/96 oraz cały cel pozostają otwarte.

## Krok 90 (Codex 2026-12-05) — matematyka względnych wektorów kamery

Dodano natywne przeliczenia orientacji i współrzędnych kamery oraz JNI, bez aktywacji kontrolera. Oryginalne funkcje PC i ich normalizator/obrót/macierz wykonano w ograniczonej referencji: 1024 przypadki × PC53/64 × dwa helpery = 4096 obserwacji, 12288 składowych modelu Windows bitowo zgodnych w tym korpusie. Huawei ARM32/64: po 4096 porównań (kopie bitowo, obliczenia z tolerancją 0.00002), poprzedni świat/42 kamery i obroty przeszły; 34 testy Python również. Dowód: docs/evidence/week-096-scripted-camera-math.json. APK: 37e28519febc2c4d7cbe92298de0f2123d7a009af47835133816a318e07401d0. Profil próby usunięty, ARM64 przywrócone.

Względna orientacja używa kierunków XY, a współrzędne odejmują CoordBase i dodają opcjonalną bazę. Nadal trzeba odtworzyć inicjalizację względem rodzica, powiązać gettery z kontrolerem i ustalić projekcję/FOV/przejścia. UseCamera nadal blokuje Macro6. Pełna scena, checkpoint, pakiety 95/96 i cały cel nie są ukończone.

## Krok 91 (Codex 2026-12-05) — inicjalizacja i gettery pozy kamery

Dodano cameraPose/evaluateVectors: warunkowe CoordBase względem rodzica z chwili inicjalizacji, osobna bieżąca pozycja rodzica i cztery gettery kierunku/pozycji. Wykonano oryginalne inicjalizatory bazowy/skryptowy i gettery na kontrolowanych granicach pól/rodzica/CRT.1066 przypadków (w tym42 rzeczywiste kamery) × PC53/64 =2132 obserwacje;31980 składowych Windows bitowo zgodnych. Huawei ARM32/64: po2132 zgodne porównania, poprzednie4096 helperów, świat/kamery/obroty i34 testy Python przeszły. Dowód: docs/evidence/week-096-scripted-camera-pose.json. APK:3c28222905fcc55b9aa3ef2aadda84c0a7f3d5c1ac7e530faad2861aee59175a. Profil próby usunięty, ARM64 przywrócone.

Kolejne są konfiguracja/aktualizacja kontrolera i przekazanie do widoku, FOV/projekcja i przejścia.0x69C3D0 jest przypisaniem współdzielonego uchwytu, nie samodzielnym dowodem aktywacji kamery. UseCamera nadal blokuje Macro6. Pełna scena/checkpoint, pakiety95/96 i cały cel pozostają otwarte.

## Krok 92 (Codex 2026-12-05) — rdzeń kontrolera kamery

Dodano natywną inicjalizację/aktualizację/zakończenie kontrolera i NativeCameraController. Oryginał wykonuje jeden przyrost na wywołanie przed terminem, nie domyka endpointu na końcu i kończy niestacjonarne SelfTerminate dopiero po terminie. Wykonano oryginalne funkcje na kontrolowanych granicach:256×12×PC53/64 =6144 obserwacje,116736 składowych Windows bitowo zgodnych, liczniki/terminy zgodne. Huawei ARM32/64: po6144 porównania; wcześniejsze kamery/świat/obroty i34 testy Python przeszły. Dowód: docs/evidence/week-096-camera-controller-core.json. APK:0d6eaf64e779758245f23e63d893bdf44b75e479e31849e96d7ee7654f011675. Profil próby usunięty, ARM64 przywrócone.

Ważne: oryginalny mnożnik FOV wynosi1/360 (obroty), nie przelicznik na radiany; stara hipoteza była błędna. Konfiguracja/konwersje czasu i opcjonalnego FOV, reset/binding właściciela, cykl/planista oraz projekcja pozostają do portowania. UseCamera nadal blokuje Macro6. Cała scena/checkpoint, pakiety95/96 i cały cel pozostają otwarte.

## Krok 93 (Codex 2026-12-05) — konfiguracja FOV/czasu

Dodano konfigurację źródłowego i opcjonalnego FOV w obrotach oraz dokładny model TransitionTime×frequency/CRT low32, niezależnie dla PC53/PC64. Oryginalny blok konfiguracji i CRT wykonano dla4096 przypadków:8192 dokładne wyniki,25 zachowanych różnic precyzji. Huawei ARM32/64: po8192 porównania bitowe; wcześniejsze kontrolery/kamery/świat/obroty i34 testy Python przeszły. Dowód: docs/evidence/week-096-camera-config.json. APK:d8bba53626fd642f7fcdb764ce18245ff7d8c02aba798a1527bbc584b793bcff. Profil próby usunięty, ARM64 przywrócone.

Konfiguracja wymaga jawnego frequency i precision; nie wybrano arbitralnie częstotliwości działającego planisty. Dalej: reset/binding/instalacja kontrolera (raporty camera-install i camera-install-state), projekcja/aspekt i argumenty UseCamera, podmiot/HERO/CameraPause/planista. Macro6 nadal blokuje się; pełna scena/checkpoint, pakiety95/96 i cały cel pozostają otwarte.

## Krok 94 (Codex 2026-12-05) — pola resetu właściciela

Dodano natywny resetOwner zwracający initialEye, aktualny target i FOV, bez cofania stanu/deadline. Wykonano oryginalny reset na osobnym buforze właściciela po6144 sparowanych update PC53/PC64, sprawdzając43008 składowych i brak nadpisania pozostałych bajtów. Huawei ARM32/64: po6144 porównania bitowe resetu, wcześniejsze kamery/świat/obroty i34 testy Python przeszły. Dowód: docs/evidence/week-096-camera-owner-reset.json. APK:a64320190747aa17c526d700c6c7d3cb23ab0ebfb45457b4a80f97ab95a43ede. Profil próby usunięty, ARM64 przywrócone.

Własne API zwraca odłączone pola, nie aktywuje rendererowego właściciela. Odczytane ścieżki owner/wrapper/view-math/view-apply pokazują kolejne normalizacje, roll, FOV/historię i natychmiastowy wspólny update po instalacji. Te przeliczenia, pełny binding/lifetime, projekcja i planista są następne. Macro6 nadal blokuje się; pełna scena/checkpoint, pakiety95/96 i cały cel pozostają otwarte.

## Krok 95 (Codex 2026-12-05) — osie widoku i setter FOV

Dodano pointAt/XY-only oraz surowy setter FOV na14 słowach widoku. Wykonano oryginalne funkcje i normalizator dla2048 własnych przypadków PC53/PC64:4096 obserwacji,57344 słowa. Skończone wyniki/zera/infinity/metadane są sprawdzane bitowo; tylko wyliczone NaN porównywane klasą bez payloadu. Huawei ARM32/64: po4096 zgodnych porównań, wcześniejsze kamery/świat/obroty i34 testy Python przeszły. Dowód: docs/evidence/week-096-camera-view-axes.json. APK:29e26bf701c7f2a2db76e5dd7e53bf23c29887ec339e4a869be42a56faa2a0e5. Profil próby usunięty, ARM64 przywrócone.

Nie aktywowano widoku. Dalej roll z ogólną macierzą osiową, wrapper/instalacja/historia, wspólny apply/update i projekcja/planista. Macro6 nadal blokuje się; pełna scena/checkpoint, pakiety95/96 i cały cel pozostają otwarte.

## Krok 96 (Codex 2026-12-05) — pointAt → roll widoku

Dodano sekwencję obrotu widoku po pointAt z ogólną macierzą osiową i oryginalnymi zapisami float. Generator77 równań jest odtwarzalny względem EXE. Oryginał:4096 obserwacji sekwencji PC53/PC64, maksymalny skończony błąd modelu2.465e-32. Huawei ARM32/64: po4096 zgodnych porównań z granicą1e-12; wcześniejsze kamery/świat/obroty i34 testy Python przeszły. Dowód: docs/evidence/week-096-camera-view-roll.json. APK:8b0c460c36360a5c6b4c810974effbbb7bc796d26bda7de57203160f1bd2865a. Profil próby usunięty, ARM64 przywrócone.

Szerszy bezpośredni roll na ogromnym nienormalizowanym Forward nadal ma15 niezgodnych składowych w8 obserwacjach; negatywna diagnostyka jest zachowana, nie odebrana. Publiczne API odtwarza rzeczywiste wywołanie pointAt przed roll, nie bezpośredni surowy roll. Dalej bramka epsilon i etapowanie wrappera, instalacja/historia, wspólny apply/update i projekcja/planista. Macro6 nadal blokuje się; pełna scena/checkpoint, pakiety95/96 i cały cel pozostają otwarte.

## Krok 99 (Codex 2026-12-05) — wspólny stan po zmianach NPC i hook kamery

Sprawdzono/zachowano zmiany Claude97/98 (ruch/powroty NPC, poprawka dojścia, UTF-8). Naprawiono usuwanie nowego marszu przez stary callback; rzeczywisty NpcWalker na granicach testowych: stara wersja odtwarza błąd, obecna przechodzi dojście, podmianę callbacka, powrót i tolerancję float. Dodano odłączony staging całego hooka inicjalizacji kamery oraz połączenie z resetem NativeCameraController. Oryginał:4096 obserwacji, w tym2858 z ustawieniem kierunku i1238 bez,192512 słów. Nie jest to aktywacja renderera.

Po wykryciu zastąpionego APK przebudowano wspólny stan i testowano odłożoną parę: e489b45f467b4ca7539bc5658f50f1a722bddb377c03de9176c30e0824154956. Huawei ARM32/64: hook, wcześniejszy świat/kamery/obroty i pełny verify-device PASS;34 testy Python PASS. Skróty zainstalowanych APK i stabilność źródeł kompilacji sprawdzone. Profil prób posprzątany, ARM64 przywrócone. Dowody: week-096-camera-wrapper-initialization.json i week-096-shared-state-review.json. Nowego pełnego quest_test/cold-restart nie wykonywano.

Dalej manager/lifetime/kolejka, common apply/update, projekcja/aspekt i zegar. Pomiar Hero wymaga EYE_SET_L/pozycji encji, nie zgadywanego ModelScale lub stałej1. Macro6 UseCamera, podmiot/HERO/CameraPause, pełna scena/checkpoint, pakiety95/96 i cały cel pozostają otwarte. Ruch NPC nadal jest opisanym prototypem, bez odbioru oryginalnej nawigacji.

## Krok 100 (Codex 2026-12-05) — Hero w korekcie wspólnej kamery

Dodano natywny model0x84D7E0 (korekta wysokości) i0x661AA0 (EYE_SET_L–root) ze snapshotem jawnych punktów, bez zgadywania ModelScale. Oryginał na kontrolowanych granicach:4096 obserwacji PC53/PC64,16384 składowe modelu Windows bitowo zgodne. Huawei ARM32/64: po4096 porównań (kopie bitowo, obliczenia do1 ULP), wcześniejsze świat/kamery/obroty i34 testy Python PASS. Dowód: docs/evidence/week-096-camera-hero-geometry.json. APK:07f5b083c56e13f688b32561eca883da024bdebe8c39427ced97c9debe4a01d0. Odłożona para i źródła stabilne, tożsamość zainstalowanych pakietów sprawdzona, profil prób posprzątany i ARM64 przywrócone.

To zależności pełnego common update, nie jego gotowa integracja. Nadal trzeba rozwiązać żywego Hero i animowane punkty, dispatch/korekty0x84DC10, kolejkę/lifetime/projekcję/zegar. Macro6 UseCamera, podmiot/HERO/CameraPause, pełna scena/checkpoint, pakiety95/96 i cały cel pozostają otwarte. Pełnego verify-device/quest_test/cold-restart/pomiarów po rozgrzaniu nie powtarzano w tym kroku.

## Krok 101 (Codex 2026-12-05) — wspólna aktualizacja kamery

Dodano model całego0x84DC10 i ogranicznika0x84CDF0, z kontrolowanymi granicami wywołań świata i kontrolą kolejności/argumentów. 2048 obserwacji PC53/PC64,106496 pól modelu Windows bitowo zgodnych. Huawei ARM32/64: po2048 porównań nowego jądra i wcześniejsze świat/kamery/obroty PASS;34 testy Python PASS. Nowy kod ARM jest w osobnej bibliotece testowej, produkcyjny APK07f5b083 pozostaje bez zmian. Dowód: docs/evidence/week-096-camera-common-update.json; odłożona para build/camera-common-apks. Skróty instalacji sprawdzone, profil prób posprzątany, ARM64 przywrócone.

To odbiór jądra na własnych niezerowych callbackach, bez aktywacji widoku. Nadal trzeba odtworzyć rzeczywiste korekty postaci/przeszkód, punkty animowanego Hero, dispatch/gettery zasobu, manager/kolejkę/lifetime/projekcję/zegar. Macro6 UseCamera, podmiot/HERO/CameraPause, pełna scena/checkpoint, pakiety95/96 i cały cel pozostają otwarte. Pełnego verify-device/quest_test/cold-restart/wydajności po rozgrzaniu nie powtarzano w tym kroku.

## Krok 102 (Codex 2026-12-05) — korekta postaci w kamerze

Dodano model całego0x84D910: warunki wykonania, oddzielne współczynniki z zasobu/getterów, korekta oka i zachowanie kierunku celu. Referencja oryginału:4096 obserwacji PC53/PC64, w tym2304 aktywne,24576 wynikowych słów modelu Windows bitowo zgodnych. Huawei ARM32/64: po4096 porównań do1 ULP, nieaktywne kopie bitowo; wcześniejsze kamery/świat/obroty i34 testy Python PASS. Dowód docs/evidence/week-096-camera-character-correction.json. Odłożona para build/camera-character-apks; źródła i tożsamość instalacji sprawdzone, profil prób posprzątany, ARM64 przywrócone.

Nowa korekta jest w testowej bibliotece ARM; produkcyjny APK07f5b083 jest niezmieniony. Rzeczywiste lookup/gettery/refcount i animowane punkty postaci nadal wymagają adaptera. Następna zależność: przeszkody0x84DB30/0x84D2F0, dalej spięcie wspólnej kamery i manager/lifetime/kolejka/projekcja/zegar. Macro6, podmiot/HERO/CameraPause, pełny checkpoint, pakiety95/96 i cały cel nadal otwarte. Pełnego verify-device/quest_test/cold-restart/wydajności po rozgrzaniu nie powtarzano.

## Krok 103 (Codex 2026-12-05) — zapytania przeszkód kamery

Dodano całe0x84D2F0/0x84DB30 i korektę0x84CCC0: ograniczenie odległości, prostopadłe odcinki, maski15/9, zachowanie wyjść i dwustopniową korektę oka/flagę. Referencja PC53/PC64:4096 obserwacji i434176 pól modelu Windows bitowo zgodnych, w tym od0 do10 query. Huawei ARM32/64: po4096 obserwacji do1 ULP dla obliczanych pozycji i bitowo dla protokołu, wcześniejsze kamery/świat/obroty oraz34 testy Python PASS. Dowód docs/evidence/week-096-camera-obstacle-correction.json; odłożona para build/camera-obstacle-apks. Źródła i skróty instalacji zweryfikowane, profil prób posprzątany, ARM64 przywrócone.

Query świata0x877C40 oraz entity/anchor nadal są kontrolowanymi granicami, nie silnikiem kolizji. Nowe jądro jest testowe, APK produkcyjne07f5b083 niezmienione. Odczytano następne0x877C40/0x877840: lista pomijanych encji i rozstrzyganie kategorii geometrii; ich port i właściwe query kategorii są następne. Dalej rzeczywiste dane postaci, spięcie wspólnej kamery, manager/lifetime/kolejka/projekcja/zegar. Macro6, podmiot/HERO/CameraPause, pełny checkpoint, pakiety95/96 i cały cel nadal otwarte. Bez nowego pełnego verify-device/quest_test/cold-restart/wydajności po rozgrzaniu.

## Krok 104 (Codex 2026-12-05) — wybór wyniku kolizji

Dodano całe0x877840: warunki/maski kategorii, krótkie odcinki, porównania odległości z oryginalnym zapisem poprzedniej różnicy Z do float, odstępy i zachowanie wcześniejszego identyfikatora encji po zmianie zwycięskiej kategorii. PC53/PC64 i Huawei ARM32/64: po16384 obserwacje, wszystkie10 pól bitowo. Wcześniejsze kamery/świat/obroty i34 testy Python PASS. Dowód docs/evidence/week-096-camera-world-query.json; odłożona para build/camera-world-apks. Źródła i tożsamość instalacji sprawdzone, profil prób posprzątany, ARM64 przywrócone.

Granice przecięć kategorii nadal są własne, bez rzeczywistego silnika geometrii i listy wykluczonych encji. Nowe jądro jest testowe, APK produkcyjne07f5b083 niezmienione. Odczytano kolejne funkcje kategorii i przejścia po podłożu; ich port wymaga potwierdzenia instrukcji i kontraktów. Dalej rzeczywiste dane postaci, spięcie wspólnej kamery i manager/lifetime/kolejka/projekcja/zegar. Macro6, podmiot/HERO/CameraPause, pełny checkpoint, pakiety95/96 i cały cel nadal otwarte. Bez nowego pełnego verify-device/quest_test/cold-restart/wydajności po rozgrzaniu.

## Krok 105 (Codex 2026-12-05) — poprawka wysokości podłoża w produkcji

Odtworzono całe0x81EA50 i zastąpiono biliniowe NativeScene.groundHeight oryginalnym próbkowaniem naprzemiennych trójkątów. PC53/PC64:8960 wyników bitowo zgodnych. Huawei ARM32/64: po8192 próby własnych siatek i384 produkcyjne zapytania na trzech rzeczywiście załadowanych mapach do1 ULP PASS. Zweryfikowany poprzedni APK jest negatywnym punktem odniesienia: te same nowe testy wykazały różnicę wysokości12.889085 zamiast12.891581. Nowy APK przechodzi ten przypadek oraz świeży pełny verify-device obu ABI, świat/kamery/obroty i34 testy Python.

Aktualny APK:79c3a4b1716f24a10aa2713f8bb97d3c1d67288c940cc1a246875f8cac78f833. Odłożona para build/terrain-height-apks, dowód docs/evidence/week-096-terrain-height-sampling.json, pełny raport build/device-checks/terrain-height.json. Źródła i tożsamość instalacji sprawdzone, profile prób posprzątane, ARM64 przywrócone.

To poprawka faktycznie wywoływanego samplera, bez odbioru pełnego loadera runtime, oryginalnego renderowania/LOD/normali i samych query geometrii. Następne są normalna oraz marsz po podłożu/kategorie, lista pomijanych encji, rzeczywiste dane postaci i spięcie wspólnej kamery. Manager/lifetime/kolejka/projekcja/zegar, Macro6, podmiot/HERO/CameraPause, pełny checkpoint, pakiety95/96 i cały cel nadal otwarte. Bez nowego pełnego quest_test/cold-restart/odbioru wydajności rozgrywki po rozgrzaniu.

## Krok 106 (Codex 2026-12-06) — normalna załadowanego podłoża

Odtworzono całe0x81F6C0 z oryginalną konwersją indeksów i tablicą odwrotnego pierwiastka, zachowując obliczenia oraz ścisły wybór przekątnej. PC53/PC64:26880 składowych bitowo zgodnych. Huawei ARM32/64: po8192 własne porównania i384 produkcyjne odczyty normalnej na trzech rzeczywiście załadowanych mapach do1 ULP PASS. Sprawdzono niezmienioną wysokość po każdym zapytaniu oraz cztery brakujące/nonfinite pozycje. Wcześniejsze świat/kamery/wysokości/obroty i34 testy Python PASS.

Aktualny APK:fb1786755c227377bac00f0aa4657bb37b31a41f93ecec4d151b06484e20df5f. Odłożona para build/terrain-normal-apks; dowód docs/evidence/week-096-terrain-normal-sampling.json. Źródła i skróty instalacji sprawdzone, profil prób posprzątany i ARM64 przywrócone. Świeżego pełnego verify-device nie wykonywano; ostatni pełny przegląd dotyczy kroku105/APK79c3a4b1.

Nowe NativeScene.groundNormal jest odczytem prawidłowych komórek załadowanej mapy (NaN poza nimi), nie pełnym lookup/fallback0x63AB10. Aktywna kamera i renderowanie jeszcze go nie używają. Następne: marsz0x8751D0 do prawdziwego końca0x875499, callbacki/normale/query kategorii i flagi komórek. Dalej lista pomijanych encji, dane postaci, spięcie wspólnej kamery i manager/lifetime/kolejka/projekcja/zegar. Macro6, podmiot/HERO/CameraPause, pełny checkpoint, pakiety95/96 i cały cel nadal otwarte. Bez nowego quest_test/cold-restart/odbioru wydajności rozgrywki po rozgrzaniu.

## Krok 107 (Codex 2026-12-06) — przebieg próbkowania odcinka

Dodano całe0x8751D0..0x875499: warunek długości, próbki, zmiany kroku/granicy, środek korekty, normalne i zakończenie do100 prób/czterech korekt. Referencja wykonuje też oryginalne jądro normalnej; lookup/predykat/mapa pozostają jawnie kontrolowane. PC53/PC64:2048 obserwacji i1273856 pól bitowo zgodnych. Huawei ARM32/64: po2048 porównań przebiegu do1 ULP dla obliczeń, bitowo dla protokołu i niezmienionych wyjść; wcześniejsze świat/kamery/rzeczywiste wysokości i normalne/obroty oraz34 testy Python PASS.

To nowe jądro testowe, bez aktywacji query kamery. Produkcyjny APKfb178675 i poprzednie źródła produkcyjne są niezmienione. Odłożona para build/terrain-march-apks; dowód docs/evidence/week-096-terrain-march.json. Źródła i tożsamość instalacji sprawdzone, profil prób posprzątany i ARM64 przywrócone. Ostatni pełny verify-device nadal dotyczy kroku105/APK79c3a4b1.

Następne: rzeczywiste callbacki i flagi komórek, lookup/fallback normalnej, wrappery kategorii i powiązanie ze światem. Nie uznano własnych predykatów/siatki za oryginalne kolizje. Dalej lista pomijanych encji, dane postaci, wspólna kamera i manager/lifetime/kolejka/projekcja/zegar. Macro6, podmiot/HERO/CameraPause, pełny checkpoint, pakiety95/96 i cały cel nadal otwarte. Bez nowego quest_test/cold-restart/odbioru wydajności rozgrywki po rozgrzaniu.

## Krok 108 (Codex 2026-12-06) — rzeczywiste flagi podłoża

Odtworzono oryginalny blok konwersji pól LEV do runtime bits1..4, w tym dosłowne najmłodsze bity bajtów i zależność bit1->bit3 podczas ładowania. PC53/PC64:8192 obserwacje bitowo zgodne, z kontrolą wszystkich300 bajtów własnej siatki na próbę. Każde pole wejściowe/przedni bajt flag obejmuje256 wartości; wszystkie16 kombinacji niskich bitów występuje. Niezależny parser potwierdził format21/version7 wszystkich50947 komórek trzech map. Nowe Terrain cache i NativeScene.groundCellFlags udostępniają odzyskane dane, zamiast zgadywać znaczenie walkable lub wartości dla nieobsługiwanych rekordów.

Huawei ARM32/64: po8192 porównania konwersji i384 produkcyjne odczyty flag na rzeczywiście załadowanych mapach bitowo PASS; wcześniejsze wysokości/normalne/marsz/kamery/świat/obroty i34 testy Python PASS. Wykonano świeży pełny verify-device obu ABI — PASS. Aktualny APK:d5e7986a1a28f20dc0a8bd3f73df1b8995d5153d0f95fa8efa9f1990375cb89c. Odłożona para build/terrain-flags-apks; dowód docs/evidence/week-096-terrain-cell-flags.json, pełny raport build/device-checks/terrain-flags.json. Źródła/tożsamość instalacji sprawdzone, profil prób posprzątany i ARM64 przywrócone.

To odzyskane dane przy ładowaniu i odczyt załadowanych komórek, bez pełnego starego readera/resource lifetime, dynamicznych aktualizacji flag lub gotowych predykatów kamery. Następne: lookup/predykaty, wrappery kategorii i połączenie ze światem. Dalej lista pomijanych encji, dane postaci, wspólna kamera i manager/lifetime/kolejka/projekcja/zegar. Macro6, podmiot/HERO/CameraPause, pełny checkpoint, pakiety95/96 i cały cel nadal otwarte. Bez nowego quest_test/cold-restart/odbioru wydajności rozgrywki po rozgrzaniu.

## Krok 109 (Codex 2026-12-06) — zapytanie granicy na załadowanym podłożu

Odtworzono dwa predykaty0x874EE0/0x874F10 i wrapper0x8754A0, łącząc je z marszem i normalną. PC53/PC64:2048 własne i768 próby na danych map,30976 pól modelu Windows bitowo zgodnych. Odczyty flag/lookup nadal są jawnymi mostami snapshotu, bez oryginalnego odświeżania/lifetime. Nowe produkcyjne NativeScene.loadedTerrainBoundary korzysta z rzeczywistych załadowanych danych i rozróżnia korektę, clear tej kategorii oraz niedostępność wymaganych danych.

Huawei ARM32/64: po2048 własne porównania i384 rzeczywiste zapytania (128 korekt,256 clear) do1 ULP dla geometrii PASS, wraz z wcześniejszymi flagami/wysokością/normalną/marszem/kamerami/światem/obrotami i34 testami Python. Aktualny APK:86476823a010372e3f371c9aa8927fe0a2445bb8afb55b6763226bea02439232. Odłożona para build/terrain-boundary-apks; dowód docs/evidence/week-096-terrain-boundary-query.json. Źródła/tożsamość instalacji sprawdzone, profil prób posprzątany i ARM64 przywrócone. Ostatni pełny verify-device nadal dotyczy kroku108/APKd5e7986a.

To zapytanie dwóch kategorii granicy na załadowanym snapshotcie, nie pełna kolizja świata ani aktywacja kamery. Lookup/global refresh/dynamiczne flagi, predykat i kategoria wysokości, geometria/lista pomijanych encji, dane postaci, wspólna kamera i manager/lifetime/kolejka/projekcja/zegar pozostają otwarte. Macro6, podmiot/HERO/CameraPause, pełny checkpoint, pakiety95/96 i cały cel nadal otwarte. Bez nowego quest_test/cold-restart/odbioru wydajności rozgrywki po rozgrzaniu.


## Aktualizacja110 —2026-12-06

Odtworzono moduł wyboru wysokości874F40, predykatu874F80 i kategorii875550, z poprawną kolejnością walidacji/odczytów, spillami float32, obsługą NaN, natychmiastową korektą i ponownym root na ścieżce marszu. Całe oryginalne ciała plus8751D0, z jawnymi własnymi dostawcami:4096 przypadków×PC53/PC64=8192 obserwacje/122880 pól bitowo zgodnych. Huawei ARM32/64 po8192 porównania bitowo zgodne; wcześniejszy świat/kamery/mapy i osobne obroty obu ABI oraz34 testy Python PASS.

Produkcja pozostaje APK86476823a010372e3f371c9aa8927fe0a2445bb8afb55b6763226bea02439232 z kroku109; nowy moduł ma obecnie tylko testowe podłączenie Android. Test APK2eb5996f4c2937beeb2014f69e38b8b82491f4b784a4b60b49e26c40c6e05b12, odłożona para build/terrain-surface-apks, dowód docs/evidence/week-096-terrain-surface-kernel.json. Źródła/tożsamości zweryfikowane, profil prób posprzątany i ARM64 przywrócone. Ostatni pełny verify-device nadal108; bez nowego cold-restart/quest_test/warm gameplay performance.

Dodatkowo potwierdzono ENGINE_THEME+6C=WaterHeight i+70=WaterType:25 offsetów instrukcji serializera45979B odpowiada schematowi przypiętego upstream, CRC25 pól zgodne we wszystkich462 zwykłych definicjach, osobny NULLDEF. Następne jest odtworzenie całego dostawcy63A420/81FEC0/81FCC0/81FB00 na tych rzeczywistych danych i produkcyjne spięcie powierzchni. Brak odbioru lifetime/lookup/globali/renderowania wody. Macro6, aktywna wspólna kamera/HERO/CameraPause, manager/kolejka/projekcja/zegar, geometria świata, checkpoint, pakiety95/96 i pełny cel wszystkich pozostałych tygodni pozostają otwarte.


## Aktualizacja111 —2026-12-06

Odtworzono całe81FB00/81FCC0/81FEC0/63A420: kwalifikację wody, zagnieżdżone tematy, rzeczywiste mieszanie wag z byte wrap, próg0.05, średnią narożników z gruntem i walidacje kategorii świata. Dodano ścisły parser pól ENGINE_THEME oraz produkcyjne NativeScene.loadedTerrainWaterHeight na rzeczywistych załadowanych danych;0 jest wynikiem znanym, NaN oznacza brak wymaganych danych lub nieobsługiwane wejście. To snapshot z jawnymi granicami lookup/lifetime, nie pełne odwzorowanie managera świata ani renderowanie wody.

PC53/PC64:8192 własne obserwacje/155648 pól i768 prywatnych obserwacji na rzeczywistych narożnikach/14592 pól bitowo zgodnych. Huawei ARM32/64: po8192 własne porównania wszystkich19 pól i384 zapytania rzeczywistych map,190 niezerowych i194 zerowe, bitowo zgodne;5 braków daje NaN. Wcześniejsze moduły świata/kamer/podłoża, osobne obroty i34 testy Python PASS. Świeży pełny verify-device obu ABI PASS, raport build/device-checks/terrain-water.json. APK45dbe1c7e07cb8fb55448e325ae62c50c2a5544f767d379c32c0e579f1a26891, test0e78629b37f3f770fd3bd9d5e7690590dc3ac2d3c10afffc939d2f53d4e2a16f, odłożona para build/terrain-water-apks. Dowód docs/evidence/week-096-terrain-water-height.json; źródła i tożsamość zainstalowanych pakietów sprawdzone, profil prób posprzątany i ARM64 przywrócone.

Następne: spięcie dostawcy wody z predykatem/kategorią powierzchni110, zachowując szeroką średnią wewnętrzną i odrębne przerwanie przy niedostępności danych. Nie prowadzić tego przez zawężający float JNI; prawidłowe zero dodatkowej wysokości także wpływa na max w874F40. Pełny lookup/streaming/lifetime/global refresh, dynamiczne flagi, geometria świata i lista pomijanych encji, aktywna wspólna kamera/HERO/CameraPause, manager/kolejka/projekcja/zegar, Macro6, pełny checkpoint i odbiory95/96 pozostają otwarte. Bez nowego quest_test, cold-restart czy odbioru rozgrzanej rozgrywki. Nie uznano całej roadmapy ani dodatkowego tygodnia za ukończone.
