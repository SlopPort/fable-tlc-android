# Tydzień 18 — rozmieszczenie instancji

Status: W TRAKCIE — odczyt rekordów i transformacje trzech map prologu sprawdzone; brak aktywacji i renderowania rozmieszczonych obiektów. Otwarty zakres materiałów etapu17 pozostaje niezależnie zapisany w WEEK_017.md.

## Wdrożone — 2026-11-24

`native/placements.hpp` odczytuje ograniczony profil tekstowego TNG v2. Zachowuje rodzaj i sekcję obiektu, UID jako dokładny tekst uint64, definicję, nazwę skryptu, typ fizyki, pozycję oraz opcjonalne wektory Up/Forward i ObjectScale. Obsługuje CTCPhysicsStandard, CTCPhysicsNavigator i CTCPhysicsLight. Sekcja pozostaje informacją dla przyszłej logiki aktywacji; czytnik nie aktywuje żadnego obiektu.

Wektory zachowują surowe wartości. Czytnik nie normalizuje niejednostkowych baz i nie tworzy orientacji dla rekordów, które jej nie zawierają. Skala nieobecna ma wartość1 i osobną informację o braku pola. Oryginalne TrackNode powtarzają identyczny ScriptName; takie powtórzenia są przyjmowane. Sprzeczne powtórzenia w obecnym profilu są odrzucane, bez deklarowania pełnej semantyki wszystkich wariantów TNG.

JNI `NativeWorldBank.placements` udostępnia rekordy, a `placementMatrices` wylicza macierze kolumnowe dla zorientowanych rekordów przy jawnie podanym początku mapy i skali appearance. Stosuje wspólne reguły z etapu10: początek mapy plus pozycja lokalna, surowa baza Up/Forward, skala appearance×instance×0.01. To jeszcze nie odczyt definicji wyglądu ani połączenie z modelem.

## Dowód zgodności

Trzy TNG obejmują980 rekordów: West874, MemorialGarden0, East106. Pełną orientację ma976 rekordów; cztery CTCPhysicsLight/nav seeds pozostają pozycjami bez przypisanej orientacji.

`tools/make_placement_manifest.py` porównuje kanoniczne rekordy natywnego czytnika hosta z niezależnym parserem Python. Zapis kanoniczny obejmuje wszystkie tożsamości, sekcje, typy fizyki, pozycje, kierunki, skale i informację o obecności skali. Do testowego APK trafiają wyłącznie metadane i hashe, bez TNG oraz zawartości rekordów.

Oryginalny konstruktor macierzy0x00A357B0 jest wykonywany w ograniczonym helperze po sprawdzeniu pełnego SHA256 Fable.exe. Wejścia są najpierw zaokrąglane do float32, w tym dodanie początku mapy i konwersja skali, zamiast dodawania niezaokrąglonego tekstu w double. Porównanie dotyczy jawnej skali appearance1 i rzeczywistych ObjectScale. Obserwacje Windows są oddzielnym plikiem danych przesyłanym na autoryzowany telefon, poza APK.

Oba ABI Huawei przeszły po16 647 kontroli, w tym pełne980 rekordów i976 macierzy. Największy błąd elementu macierzy to1.862645149230957e-09, przy niezmienionej tolerancji z etapu10:2e-7+2e-6×abs(expected). Własny przykład sprawdza UINT64_MAX, znak zera, rodzaj wielowyrazowy, sekcję, pomijanie pól edytora, niejednostkową bazę i ujemną skalę. Odrzucono23 błędne wejścia: m.in. przepełnienie UID, złą wersję, konflikty pól, niepełną orientację, NaN/Inf, niepoprawną liczbę, komponenty, ucięcie i błędne argumenty macierzy.

Pełne kontrole telefonu, Pillow/replay i30 testów Python przeszły; przywrócono ARM64. APK SHA256:b09ddee847ff2ebddc64dfe69c3bb73b6ac3503eaafb0bf7ef85912bdb60a27d. Dowody: `docs/evidence/week-018-placements-{device,textures,replay,expected,summary}.json`.

## Pozostałe prace

Powiązanie instancji z definicją appearance i modelem, aktywowanie odpowiednich sekcji oraz rysowanie instancji w scenie pozostają otwarte. Nie odebrano wszystkich TNG gry ani wszystkich typów fizyki. Wynik nie oznacza ukończenia etapu18, etapu17 ani celu wydania1.0.

## WLD wybiera właściwy TNG z WAD — 2026-11-24

`native/map-placements.hpp` łączy istniejące czytniki w jedną operację. Wybiera mapę po pełnej ścieżce z WLD, wyprowadza jej nazwę TNG i pobiera ten wpis z WAD. Początek mapy oraz rekordy pochodzą z tego samego wyboru. Nowy JNI `loadMapPlacements` zwraca `NativeMapPlacements`: opis wybranej mapy i wpisu archiwum, odczytane rekordy oraz macierze zorientowanych instancji. Wywołujący nie przekazuje już osobno zawartości TNG do tej operacji.

Na obu ABI Huawei ładowanie trzech map prologu daje wszystkie980 rekordów zgodne z niezależnym parserem i identyczne976 macierzy jak ścieżka porównana z oryginalnym konstruktorem PC. Sprawdzany jest również rozmiar wybranego wpisu oraz wyprowadzona pełna nazwa TNG. Pusty TNG ogrodu pozostaje prawidłowym wynikiem bez instancji.

Dwa własne wpisy Own/A.tng i Other/A.tng mają różne pozycje. Test potwierdza wybór zarówno właściwego wpisu, jak i właściwego początku mapy, zamiast dopasowania po basename. Odrzucono8 błędnych przypadków: niepoprawny deskryptor, null WLD/query, brak pełnej ścieżki, NaN skali, brak wpisu, duplikat znormalizowanej nazwy i uszkodzony TNG. Deskryptor wywołującego pozostaje otwarty także po błędzie; brak gwarancji zachowania jego współdzielonej pozycji odczytu. Wcześniej zwrócone dane Java pozostają niezależne od późniejszych odczytów i błędów; nie jest to test rollbacku działającej sceny.

Po16 710 kontroli instancji na ABI. Pełne kontrole telefonu, Pillow/replay i30 Python przeszły; przywrócono ARM64. APK SHA256:8b711d4ef9b08a252107e7cd1e1ab1bd798d0810c3a2cf3c60b3d242fb587e54. Dowody: `docs/evidence/week-018-map-load-{device,textures,replay,reference,summary}.json`. Skala appearance nadal jest jawna; powiązanie z definicjami/modelami, aktywowanie sekcji i renderowanie rozmieszczonych instancji pozostają otwarte. Etapy17/18 i pełny cel1–208 nadal aktywne.

## Natywny początek mapy z WLD — 2026-11-24

`native/world-layout.hpp` odczytuje wszystkie398 rekordów map FinalAlbion.wld oraz141 nazw regionów z listami ContainsMap i SeesMap. Zachowuje identyfikatory map/UID uint32, pełną nazwę poziomu, nazwę skryptu, MapX/MapY, IsSea i LoadedOnPlayerProximity. Retencja nazw sześciu początkowych skryptów nie oznacza ich uruchomienia. Liczniki MapUIDCount72 i ThingManagerUIDCount1 są zachowane jako osobne pola, a nie używane jako liczba map czy instancji.

Czytnik sprawdza domknięcie bloków, jednoznaczność identyfikatorów i pełnych nazw oraz wszystkie1325 odwołań regionów do istniejących map. Nie odtwarza jeszcze parametrów wyświetlania regionu/minimapy ani znaczenia list dla aktywacji i widoczności. Początek mapy ma Z0, zgodnie z dostępnymi polami X/Y; skala appearance nadal jest jawnym argumentem.

JNI `worldLayout` udostępnia te dane, a `worldPlacementMatrices` rozwiązuje pełną nazwę poziomu w WLD i przekazuje odnaleziony początek do istniejącego konstruktora macierzy. Nie ma zastępnika wybierającego mapę po samej nazwie pliku. Własny test dwóch plików A.lev w różnych katalogach sprawdza rozróżnienie, obsługę separatorów i wielkości liter. Ścieżki z pustym segmentem, kropką, przejściem do katalogu nadrzędnego i ścieżki bez znalezionej mapy nie są akceptowane.

Pełny zapis kanoniczny danych WLD jest zgodny z niezależnym parserem Python na obu ABI Huawei:398 map,141 regionów i1325 referencji. Natywne rozwiązywanie początku daje identyczne tablice wszystkich976 macierzy prologu jak wcześniejsza ścieżka z jawnym początkiem, porównana z oryginalnym konstruktorem PC; największa różnica od oryginału pozostaje1.862645149230957e-09. Po16 684 kontroli umiejscowienia na ABI, w tym28 błędnych przypadków WLD/query i wcześniejsze23 błędy TNG. To porównanie konstruktora i danych źródłowych, bez odbioru całego oryginalnego przebiegu tworzenia i aktywowania obiektów.

Pełne kontrole telefonu, Pillow/replay i30 Python przeszły; przywrócono ARM64. APK SHA256:b83a702e891f5db6b8bd11e37e6d6e05bc6875f1b524224ec81fef41c49126a3. WLD użytkownika i obserwacje macierzy są przesyłane osobno do katalogu testowego telefonu. Audyt obu APK potwierdza brak wpisów plików WLD/TNG i brak pełnej zawartości źródłowego WLD. Dowody: `docs/evidence/week-018-world-layout-{device,textures,replay,apk-audit,reference,summary}.json`. Etapy17 i18 oraz cel całej roadmapy pozostają aktywne.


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
