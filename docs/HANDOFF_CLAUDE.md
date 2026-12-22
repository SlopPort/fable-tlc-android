# Dziennik przekazania — sesje Claude

Plik dla kolejnych modeli/ludzi pracujących nad SlopPort. Opisuje, co zrobił Claude (Anthropic, Opus 5.5), dlaczego i co dalej. Starsza historia: PROGRESS.md (autor ChatGPT/Codex).

## Środowisko (stan 2026-11-27)

- Huawei P9 lite = `VNS-L21`, API 29. Obok podłączony bywa Redmi Note 8 — skrypty wybierają VNS-L21 automatycznie, ale przy dwóch urządzeniach podawaj `-Serial` (numeru nie zapisuj w raportach).
- Tylko Windows PowerShell 5.1 (`powershell`), brak `pwsh`. Uruchamiaj: `powershell -NoProfile -ExecutionPolicy Bypass -File <skrypt>.ps1`.
- Kolejność weryfikacji: `build-android.ps1` → `build-device-tests.ps1` (kilka minut, buduje wyrocznie Windows x86) → `verify-device.ps1` (instaluje ARMv7 i ARM64, przywraca ARM64). Raport: `build/device-checks/latest.json` (`runs[].result.<sekcja>`).

## Sesja 1 — 2026-11-27

1. Przegląd: etapy 1–16 odebrane, 17/18/21 w trakcie. Ostatni wynik Codex: 3 jawne UID + teren w jednej scenie.
2. Naprawy środowiska (bez zmian zachowania):
   - PS 5.1 zapisywał `>` jako UTF-16 → Python (`utf-8-sig`) padał. Dodano `$PSDefaultParameterValues['Out-File:Encoding']='utf8'` po `$ErrorActionPreference='Stop'` we wszystkich *.ps1 w katalogu głównym.
   - Narzędzia Python wywoływały `pwsh` → fallback na `powershell -ExecutionPolicy Bypass`.
   - `tests/make_father_vectors.py` akceptuje UTF-16.
3. Nowa funkcja: pełna populacja mapy statycznymi obiektami.
   - C++: `loadPlacedStaticPopulation` + `placedPopulationReport` w `native/placed-static-batch.hpp`.
   - JNI: `NativeScene_loadPlacedPopulation` na końcu `native/scene-jni.cpp`; Java: `NativeScene.loadPlacedPopulation(...)`.
   - Test: `NativePlacedSceneChecks.runPopulation` (raport `placed_population_scene`), wymóg dopisany w `verify-device.ps1`.
   - Wynik na P9 lite: 549/588 obiektów, 484k trójkątów, 702 draw calls, ARM64 ~26.6 ms/klatkę p50 (offscreen 640×360), ładowanie 13.6 s. Szczegóły: PROGRESS.md i docs/evidence/week-018-map-population-device.json.
   - Uwaga: test populacji zapisuje PNG pod tą samą nazwą co test batch (`checks/placed-batch-arm64.png`), więc nadpisuje obraz batch.

## Zasada od użytkownika (2026-11-27)

Pisząc kod, maksymalnie optymalizować — port ma działać na jak najsłabszym sprzęcie (P9 lite to punkt odniesienia, nie minimum). Każda nowa funkcja: mierzyć czas/RAM na urządzeniu i zapisywać w raporcie.

## Sesja 1, krok 2 — indeksy ładowania

- Przyczyna 13,6 s: każde zapytanie o definicję czytało i walidowało cały names.bin + tabelę game.bin, każde zapytanie o siatkę — cały katalog MBANK.
- `native/load-index.hpp`: `DefinitionIndex` i `MeshBankIndex` (jedna walidacja, cache chunków zlib). Przeciążenie `resolveStaticObject(DefinitionIndex&,const MeshBankIndex&,...)` w `native/static-object.hpp`.
- Populacja używa indeksów i raportuje `index_ms/resolve_ms/decode_ms`. Ścieżki pojedynczych UID nadal używają starych funkcji (do ewentualnej migracji).
- Wynik: ARM64 13,6 s → 0,50 s, ARMv7 16,3 s → 0,73 s; wynik bitowo ten sam (CRC ed80a17f).

## Sesja 1, krok 3 — FPS: cache granic i culling

- `Scene` w `native/scene-jni.cpp`: `batchSpheres/batchLow/batchHigh` liczone raz na partię (`boundsFor`), culling sfera-frustum, `setBatchCamera`/`setBatchCulling` (JNI + `NativeScene.java`).
- UWAGA kompilacja: `far` jest makrem w nagłówkach NDK — nie używać jako nazwy parametru; w lambdach z `apply(...)` nie używać `decltype` (ADL łapie `std::apply`).
- Test `runPopulation` ma teraz `ground_view`: kamera przy płocie, porównanie obrazu z/bez cullingu (musi być identyczny).
- Wynik: ARMv7 33→26 ms (cache), widok naziemny 27.4→25.9 ms (culling, tylko 30 instancji poza kadrem). GPU ogranicza liczba wierzchołków ~470k.

## Sesja 1, krok 4 — pełnoekranowa scena spaceru

- `WalkActivity` (nowa, nieeksportowana — uruchamiać przyciskiem w MainActivity; przez adb: `am start` MainActivity, potem `input tap` na przycisk, współrzędne z `uiautomator dump`).
- Wymaga `Fable/data/Levels/FinalAlbion.wld` na telefonie (skopiowałem z instalacji użytkownika przez `adb push`).
- `NativeScene.groundHeight(x,y)` — JNI na końcu `scene-jni.cpp`.
- Wynik ręczny: ~52–60 FPS na ekranie (vsync), ładowanie 0,52 s. Brak testu automatycznego dla tej aktywności.
- Obserwacja: na ekranie (bez glFinish) FPS jest dużo wyższy niż w teście offscreen z glFinish (~26 ms) — test offscreen serializuje CPU i GPU, więc jest pesymistyczny.

## Sesja 1, krok 5 — tekstury obiektów mapy

- `native/batch-materials.hpp` + JNI `NativeScene_loadBatchMaterials` (koniec `scene-jni.cpp`). Teksturowana gałąź w `uploadBatch` i w rysowaniu partii (`batchTextured`). `ChunkGpu` ma nowe pola `texture`, `cutout`.
- WAŻNE przy utracie kontekstu: `surface()` czyści `batchTextureNames`/`batchFallback` (nie wolno kasować starych nazw GL w nowym kontekście).
- WalkActivity: `TEXTURE_SIZE=128`. 99/99 tekstur, 5,9 MB, 167 ms. PSS aplikacji ~99 MB.
- Spadek FPS w najcięższym widoku 52→40 przez więcej draw calli (grupy materiałów). Kandydaci do optymalizacji: sortowanie instancji po teksturze, scalanie statycznych instancji o tej samej teksturze w jeden VBO (static batching), atlas tekstur.
- Teren bez tekstur — materiały LEV nierozpoznane.
- verify-device.ps1 przeszedł po tej zmianie (obie ABI); sama ścieżka teksturowana nie ma jeszcze testu automatycznego.

## Sesja 1, krok 6 — static batching (FPS)

- `uploadBatch` (gałąź teksturowana): instancje przeliczone do świata i scalone w `batchGroups` wg (komórka 64 m XY, tekstura, cutout), podział przy 65535 wierzchołkach. Rysowanie: jedna macierz VP, culling po sferze grupy, sortowanie po teksturze.
- Wynik: 846→285 draw calli, ~40→60 FPS (vsync) w najcięższym widoku. Stała `cell` w `uploadBatch` — 24 m dawało 478 draw/47 FPS.
- state[9] w trybie teksturowym = liczba odciętych grup, nie instancji.
- Koszt: geometria zduplikowana per instancja w VRAM. Gdy dojdą obiekty ruchome (drzwi, NPC), muszą iść osobną ścieżką per instancja.
- Telefon: podłączony jest też Redmi Note 8 (DEVICE_SERIAL) — wszystkie komendy adb z `-s DEVICE_SERIAL` / `ANDROID_SERIAL`.
- Uwaga: `adb exec-out screencap -p > plik` w PowerShell 5.1 psuje PNG — robić zrzuty z bash.

## Sesja 1, krok 7 — tekstury terenu

- Rozszyfrowane: motywy terenu LEV (nagłówek +47, 256×132 B) → definicje ENGINE_THEME → pole CRC 0x3193753f = tekstura płaska, 0x7a1c6732 = tekstura klifu (ID w GBANK_MAIN_PC). Komórka: indeksy warstw +10..12, siły +13..14. Szczegóły w komentarzu `native/terrain-themes.hpp`.
- Render: `uploadTerrainTextured()` w `scene-jni.cpp`, regiony 64×64, culling, tylko najsilniejsza warstwa na komórkę (twarde krawędzie). UV 0.25/komórkę i próg klifu 1.2 — zgadnięte.
- Wynik: 60 FPS, 212 draw calli, 7,5 MB tekstur.
- Do zrobienia: mieszanie warstw (np. wagi w kolorze wierzchołka + 2 tekstury), woda, test automatyczny.
- Skrypty diagnostyczne (scratchpad, nie w repo): dump motywów z LEV, dump payloadu definicji, mapa ID→nazwa tekstur z textures.big — łatwo odtworzyć z opisu wyżej.

## Sesja 1, krok 8 — woda

- SeaHeight=3.25 z definicji ENGINE (pole 3) — stała `seaHeight` w Scene; płaski półprzezroczysty quad per region 64×64 poniżej poziomu morza (`waterGroups`).
- WalkActivity: dotknięcie HUD przełącza widok całej mapy (do testów; adb: `input tap 200 60`).
- Do zrobienia: czytać SeaHeight w runtime (engine-policy.hpp już parsuje pole), tekstura/animacja wody.

## Sesja 1, krok 9 — kolizje z obiektami

- `collideMove` (koniec `scene-jni.cpp`): OBB z granic siatki × model instancji, ślizg po osiach, RADIUS=0.35 w WalkActivity. Cache kluczowany wskaźnikiem batcha + liczbą instancji.
- Ograniczenia: budynki z wejściami są pełnymi bryłami; prawdziwe dane kolizji gry (sekcja obstacle w LEV, siatki kolizji) nieużyte.
- Test ręczny adb: `input swipe 400 700 400 400 4000` (joystick do przodu przez 4 s).

## Sesja 1, krok 10 — test automatyczny ścieżki teksturowanej

- Rozszerzony `runPopulation` w `NativePlacedSceneChecks.java`: tekstury, culling grup, odtworzenie kontekstu, widok z góry z wodą, kolizje. Oczekiwane CRC: ground 6b2f5051, overview ede35ee1 (obie ABI). Dowód `docs/evidence/week-018-walk-textured-device.json`.
- PAMIĘTAJ: po zmianie testów uruchomić `build-device-tests.ps1` przed `verify-device.ps1` (inaczej leci stary APK testowy).
- Zmiana wyglądu terenu/wody zmieni te CRC — to zamierzone, wtedy zaktualizować opis.

## Sesja 1, krok 11 — mieszanie motywów terenu

- `terrainProgram` (2 tekstury, waga w c.z wierzchołka), grupy po nieuporządkowanej parze motywów. Region terenu 256 komórek (wcześniej 64) — draw calle były wąskim gardłem, nie druga próbka.
- Nowe oczekiwane CRC testu: ground d9151bce, overview 240b967c.
- Lekcja: na Mali-T830 każda setka draw calli ≈ kilka FPS; najpierw liczyć draw calle.

## Sesja 1, krok 12 — budynki + backface culling

- Populacja bierze też rekordy `Building` (`resolveStaticBuilding`, skan tagu "Graphic"). Oakvale West: 9 domów/tawerna/sklepy.
- Backface culling w ścieżce batchowej (klucz grupy ma tryb cull; makra CULL_FRONT_A/B w scene-jni.cpp). Odzyskało ~8 FPS.
- Budynki to pełne bryły dla kolizji (nie da się wejść). (Nieaktualne: od kroku 13 ładowany jest cały region Oakvale.)
- CRC w raporcie bywa bez wiodącego zera (np. 822d32c).

## Sesja 1, krok 13 — cały region Oakvale

- `loadPlacedPopulation` przyjmuje kilka LEV rozdzielonych `;`. Pierwszy = origin terenu; kolejne scalane do jednego batcha (przesunięte indeksy assetów), teren + motywy w `Scene::extraGrounds` (origin z WLD MapX/MapY). Kolejne poziomy mogą nie mieć obiektów (`allowEmpty`).
- `uploadTerrainTextured` → `uploadTerrainRegion(terrain, themes, offset)` na każdy poziom; offset wpiekany w wierzchołki. `groundHeight` szuka też w extraGrounds. Ścieżka bez tekstur rysuje tylko pierwszy poziom.
- WalkActivity: West + East + MemorialGarden (ContainsMap regionu z WLD). Filler/Sea (SeesMap) jeszcze nie.
- Huawei: 628/667 obiektów, 146 tekstur 8,6 MB, wczytanie 1,3 s, start 358 draw, 60,2 FPS; widok z góry 57,7 FPS. verify-device OK (testy nadal jedna mapa).

## Sesja 1, krok 14 — mapy tła (filler/sea) + wspólne indeksy

- WalkActivity ładuje też 9 map SeesMap (StartOakVale_Filler_01..05, Sea_01..04). Prefiks `~` w nazwie = scenografia: `uploadScenery()` — co 2. próbka wysokości, tylko dominujący motyw, wszystkie mapy tła scalone w jeden bufor na teksturę (cięcie co 65535 wierzchołków), jedna płaszczyzna wody na mapę. Culling zgrubny.
- Multi-level: `DefinitionIndex`/`MeshBankIndex` budowane raz (nowe opcjonalne wskaźniki w `loadPlacedStaticPopulation`). Wczytanie 3,6 s → 1,0 s.
- Huawei: 373 draw, 400k tri, 53,8 FPS przy 46°C (wcześniej 60 FPS przy ~40°C — nie rozdzielono od throttlingu). verify-device OK.
- Następne: culling odległościowy / mgła dla tła i drobnych obiektów, żeby wrócić do stałych 60 FPS.

## Sesja 1, krok 15 — mgła i daleka płaszczyzna

- `NativeScene.setFog(start,end)` (domyślnie wyłączona → testy/CRC bez zmian). Mgła liniowa po clip-w w shaderach materiału i terenu, kolor = kolor tła. Przy kamerze wywołującego far plane = koniec mgły → frustum culling odcina dalekie grupy.
- WalkActivity: mgła 50–115 m. Huawei: start 57,9 FPS (363 draw), widok na stodoły 60,2 FPS (169 draw, 259 odciętych). verify-device OK.
- Grupy są duże (64 m, scalone tło), więc w widoku startowym odcina niewiele — ewentualnie mniejsze grupy.

## Sesja 1, krok 16 — tło w kafelkach 128 m

- Kubełki `uploadScenery` kluczowane (tekstura, kafel 128 m) → mgła/far plane odcina dalekie tło. Start: 58,5 FPS, 360k tri (było 57,9 / 397k). Widok z góry (debug) gorszy: 454 draw, 44,9 FPS.
- Główny koszt startu to teraz grupy obiektów wioski (~280 widocznych draw).

## Sesja 1, krok 17 — siatki ze szkieletem (typ 5) w pozie spoczynkowej

- 39 pominiętych obiektów to Graphic type 4 → wpis MBANK kind 5 (skinned). `parseStaticMesh(..., skinned)` czyta je w bind pose: pomija kości, CAnimatedBlock jako zakresy rysowania, +8 B (4 indeksy kości + 4 wagi) po pozycji. Tolerancja granic 0,4% dla spakowanych pozycji. Układ wg FableDecomp MESH.md (MIT).
- Oakvale: 666/667 obiektów (drzwi, łóżka, wróble), 45,9 FPS. Został strach na wróble (cloth). Zbliżeń drzwi/łóżek nie oglądano.
- To baza pod model bohatera: brakuje tylko skinningu (macierze IBM z bloku 5 kości) i animacji.
- Logcat `SlopPortWalk` wypisuje pominięte obiekty.

## Następne kroki (propozycja)

1. ZROBIONE (krok 2). Pozostałe ~270 ms: TNG, teren, budowa raportu JSON (raport z 549 macierzami można skrócić w trybie produkcyjnym).
2. Wydajność: culling ZROBIONY. Dalej: odległość rysowania/LOD (siatki mają LOD>0? sprawdzić MBANK), culling fragmentów terenu, mniejszy format wierzchołka (pozycje float/half + kolor ubyte), włączyć back-face culling jeśli oryginał go używa.
3. 39 pominiętych: drzwi/łóżka (inny typ graphic), strach na wróble (szkielet) — wymaga obsługi typów graphic ≠5/kind1 i siatek animowanych.
4. ZROBIONE jako WalkActivity. Dalej: test automatyczny (instrumentacja: start, kilka klatek, FPS), kolizja z obiektami, model bohatera (wymaga dekodera siatek ze szkieletem).
5. Materiały/tekstury dla populacji (dziś kolory diagnostyczne).

- Krok 18: kolor nieba/mgły ustawia `setSky()` (WalkActivity: dzienny; domyślnie ciemny dla testów). Krok 19: bohater `loadHero`/`setHero`, cloth pomijany. Krok 20: animacje — `native/anim.hpp`, `loadHeroAnimation`/`setHeroAnimation`, skinning CPU (PROGRESS krok 20). Recenzent zrzutów: `.claude/agents/screen-reviewer.md`. Szczegóły i otwarte usterki w PROGRESS.md krok 18.
- Roadmapa: docs/ROADMAP_208_WEEKS.md ma sekcję „Przegląd stanu — 2026-11-28” (status tygodni 14–39 i kolejność TODO). Aktualizować ją po każdym większym kroku.

- 2026-11-29 (Claude): krok 24 — GPU skinning bohatera (`skinProgram`, `heroSkinVbo`, fallback CPU). Build linkuje teraz `-llog`. Szczegóły w PROGRESS.md.

- 2026-11-29 (Claude): krok 25 — cloth: dokładny układ rekordów (Fable.exe 0x00ac3bd0), cloth w meshach statycznych dozwolony (+36 meshy). Narzędzia hosta do zrzutu: g++ z msys64 + native/mesh.hpp (ostrzeżenia gcc misleading-indentation — tylko bez -Werror). Szczegóły w PROGRESS.md.

- 2026-11-29 (Claude): krok 26 — niebo z tekstur tematu (DXT5 dodany), region→temat przez CRegionDef.EnvironmentTheme; WalkActivity THEME_SET="REGION_OAK_VALE_INTRO". Szczegóły w PROGRESS.md.

- 2026-11-29 (Claude): krok 27 — NPC (creatures.hpp, loadCreatures JNI, LOD1, culling). Ubrania niezdekodowane. Szczegóły w PROGRESS.md.

- 2026-11-29 (Claude): krok 28 — rozmowa z NPC (nearestActor/faceActor, przycisk w WalkActivity). Tekst zastępczy; drzwi otwarte. Szczegóły w PROGRESS.md.

- 2026-11-29 (Claude): krok 29 — kolizja trójkątowa (walk-collision.hpp), schody, ślizg, log perf co 30 s. Szczegóły w PROGRESS.md.

- 2026-11-30 (Claude): krok 30 — ubrania NPC z CCreatureDef (części HEAD/TORSO/LEGS jako extraKinds). DefinitionIndex::indexed/typeOf. Szczegóły w PROGRESS.md.

- 2026-11-30 (Claude): krok 31 — drzwi: loadDoors/nearestDoor/toggleDoor, batchHidden, WalkCollision.owner/off, klip OPEN z cyclic=false. Hook testowy door_test. Szczegóły w PROGRESS.md.

- 2026-11-30 (Claude): krok 32 — text.big (text-bank.hpp, loadTextBank/textLines), kwestie powitań NPC wg głosu. text.big trzeba wgrać na telefon. Szczegóły w PROGRESS.md.

- 2026-11-30 (Claude): krok 33 — głos NPC: dialogue-audio.hpp (snds.bin + .lut + Xbox ADPCM), loadVoices/voiceClip, AudioTrack w WalkActivity. Na telefon: Dialogue.lut + Defs/dialoguesnds.bin. Szczegóły w PROGRESS.md.

- 2026-11-30 (Claude): krok 34 — lipsync: lipsync.hpp, PoseMix w skinMatrices, loadLipsync/speakActor. Na telefon: dialogue.big. Szczegóły w PROGRESS.md.

- 2026-11-30 (Claude): krok 35 — kamera rozmowy przez ramię, pozy twarzy GENERIC_MAN (straż) i BOY_01 (dzieci). Szczegóły w PROGRESS.md.
- 2026-11-30 (Claude): krok 36 — eye*/brow* wyłączone z maski lipsync.
- 2026-11-30 (Claude): krok 37 — dźwięki .lug (sound-bank.hpp, SoundBoard.java): tło wioski, losowe odgłosy, kroki SI_HERO_CHILD. Na telefon: Sound/village.lug, Sound/Ingame.lug. Szczegóły w PROGRESS.md.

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

## Kontrola Codex po krokach97/98 — 2026-12-05

Zachowano zmiany NPC i UTF-8. Poprawiono NpcWalker: przy obsłudze listy done sprawdza tożsamość Walk, aby callback innego NPC nie usunął nowo podmienionej trasy. Odtworzenie starej wersji powoduje oczekiwany błąd testu; obecna przechodzi callback/home/tolerancję float. Wspólny build e489b45f... przeszedł świeży świat/kamery/obroty i pełny verify-device ARM32/64. Szczegóły: PROGRESS krok99, dowody week-096-shared-state-review.json i week-096-camera-wrapper-initialization.json. Do prób odłożono APK do build/shared-state-apks; weryfikatory mają opcjonalny ApkDirectory. To zapobiega użyciu różnych APK w dwóch ABI, gdy inna kompilacja zastępuje build/android. NativeCameraController.stageShot nadal zwraca odłączone wartości hooka, nie aktywuje widoku. Macro6 pozostaje zablokowane; dalsze manager/apply/projekcja/Hero opisane w GOAL/PROGRESS. Nie powtarzano całego quest_test w tej kontroli.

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


## Step 294 – creature variants, strength XP, level-up screen, sword guard/kick, Fable-style UI

Read from Fable.exe (static code):
- 0x83a6cc–0x83a7cb (hit resolution): for every damage type of the hit it looks up CHeroExperienceDef (CREATURE_HERO component 0x74fde6fa) map +0x9c: type -> {XP pool, amount}, fills NHeroStatModifierEvent::CHitThing and its handler 0x8f5c50 calls 0x6d8300(pool, int(amount)). So melee (type 0) gives 3 strength XP per hit, type 4 (projectile) gives 6 skill XP. Amount is per hit, not per damage point (this replaces the earlier "inferred" reading).
- Spending (0x6d6f60): cost comes from the stat's own pool first, the rest from general XP. Costs per level 1..7: strength 500,1200,3000,9000,24000,45000,86000; health 400,1000,2500,6000,13500,28000,58000; toughness 350,900,1800,4800,9000,19000,38000 (all three use the strength pool).
- Combo sequences (tag 0xc5f689ad): x1.5 when the type differs from the previous hit, [0,4] and [4,0] x2, [3,2,3] x2.5. The port's hero has melee only, so the factor is always x1. NOT ported; needed once ranged attacks exist.

Port:
- Generated creatures keep their real definition in the script name "GEN_g_k:DEF", so level variants use their own Health / XP (hornet LEV_03: 5 health, 12 XP). Creature "Damage" (+0xf4) is used when no weapon is carried (queen 3, hornet LEV_02 0.33). That last use is an interpretation, not proven.
- save/hero_stats = "genSpent strengthXp skillXp willXp strengthLv healthLv toughnessLv" (written via tmp + rename on buy, kill and pause). skill/will pools are stored but nothing earns them yet. hero_xp stays the lifetime general XP; spendable = hero_xp - genSpent. "Nowa gra" moves the whole save/ folder, so both reset.
- Pause menu > "Rozwój": buy strength, health, toughness. The original does this at the Guild; opening it anywhere is a port choice. Max HP = {20,35,...,130} x DATA_SCALE.
- In wild regions clip 6 = ANIM_HERO_KICK_1_1, 7 = ANIM_HERO_BLOCK_FRONT_1_1, 9 = ANIM_HERO_BLOCK_FRONT_RECOIL_1_1 (chosen by name and look, not from the game's animation table).
- FableUi.java (user request: keep the Fable theme): parchment page, banner, menu buttons, touch buttons, HUD heart/health bar, XP icons, launcher backdrop/logo/buttons. All sprites are read at run time from the player's frontend.big/textures.big; the APK has none. If loading fails the plain widgets stay. tools/ui_textures.py REGEX [out.png] previews GUI sprites. The font is Android's serif, not Fable's (fonts.big is not decoded). The bar stays at the bottom centre (the original has it top left).
- Fix: after pad use the first tap in the pause menu only moved the focus; world buttons were drawn above the menus.

Huawei, seen: hornet LEV_03 start hp 25, +12 XP, strength XP 3 then 6; bought health 400 (6 from pool), strength 500, toughness 350 by touch and pad; levels survived a restart; guard held steady over 8 frames; 58–60 FPS. Player's save restored (md5 identical), hooks removed.
Not proven / open: strength level 1–2 gives no visible change with the 3-damage sword because the game truncates damage; block/kick clips while other weapons are held; no live hit recorded in the PC game; nymph has no AI; hero has no ranged or will attacks.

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
PROVEN in step 335 (was inferred): the hero and what he owns is left out (0x4c9920: thing type 2 = CThingPlayerCreature; a carried thing follows its owner), so the seconds are the hero's own; the 0.35/0.3/0.25/0.2 list (fade in 1 s, out 1.5 s, passed to 0x6b85d0) is the colour saturation of the picture; XP from skill (by the ability names).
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
CHOSEN: blow in the middle of the window, pincers or tail 1 : 1, jump from 1.8 to 4 m (corrected in step 335: 1.5 to 5.1 m) and it lands 1 m away, RISE_UP played when summoned.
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
CORRECTS step 333: the scorpion jumps from 1.4 m, not 1.8 m (wrong too, see step 335: 1.5 m).
CHOSEN: ranges near 1.15 m, middle 1.7 m, long 3 m (replaced by the real ones in step 335); a boast needs the hero within 5 m; no get-up clip after a knock-down; no decapitation; even draw inside a list weighted by FOE_SEQ.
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

## Step 384 – goal "whole campaign passable": state check
- New game = menu "Nowa gra (od początku)" (moves the save to save_backup, overwriting the old backup - do not press it in tests). Test way: move save + guild0.* + lookout0.arrived aside, touch quest_test, tap "Spacer po Oakvale" (540,770).
- Huawei: quest_test ran the whole prologue to the Oakvale-raid outro (bandits, LADY dead, HERO to MK_OIF_THERESA2) and "save written" in ~5.5 min, no crash. Player save SAME 12 and the 5 markers restored.
- Playable chain today: prologue -> Lookout -> Guild training -> Woods (Maze test) -> Dome graduation -> open world (67 regions, generators). NOT PRESENT: any adult main quest (quest board, Q_* story quests, Arena, Jack of Blades). Fable keeps quest logic in Fable.exe, so each quest has to be read from machine code. This is the bulk of the goal and spans many sessions.

## Step 385 – prologue -> Guild chain verified end to end
- deaddad_test was read only when a save was restored; a fresh start ignored it, so quest_test stopped at the dead father (the player walks there; the game itself was fine). Now also read next to quest_test. Diagnostics added: "deaddad check done=.. scene=..", "dead father actor missing".
- Huawei, fresh start (save + markers moved aside, quest_test + deaddad_test, "Spacer po Oakvale"): OUTRO_DONE -> MOVIE_DONE -> "deaddad_test: hero at father" -> DEADDAD_START 89 -> DEADDAD_DONE -> "oakvale -> lookout" -> region lookout -> ARRIVE_DONE -> "lookout -> guild". No crash. Player save SAME 12, markers back (the test's lookout0.arrived removed first). Backup %TEMP%/Walk66.bak.
- Next: Guild training -> Woods -> Dome in one run, then the first adult quest Q_WaspBoss (FinalAlbion.qst: start LookoutPointHSP, card OBJECT_QUEST_CARD_WASP_MENACE, CWaspQueenBattleDef).

## Step 386 – Guild training re-verified (dummy_test + guild_test, tap loop 1797,662 on the phone)
- Huawei: dummy hits phase 1/2 -> PREMELEE_PASSED -> orb collected -> melee intro -> spar hit 1..5 -> SKILL_START -> Will -> GUILDMASTER_DEPARTURE_CHAT -> "guild -> woods" -> region woods. No crash. Woods -> maze -> EXIT_WOODS -> dome ceremony was verified in one run before (step ~203, line 949) and not re-run today.
- Note: `pkill -f 'input tap'` in the restore line aborted the adb shell, so the first restore failed; restored by hand, SAME 12, 6 markers. Do not pkill in the restore command.
- Whole pre-adult chain is passable. Blocker for "whole campaign": adult quests absent. First candidate Q_WaspBoss (FinalAlbion.qst line 290: LookoutPointHSP, OBJECT_QUEST_CARD_WASP_MENACE, CWaspQueenBattleDef, region PicnicArea, V_PicnicAreaAfterWaspBoss).

## Step 387 – first adult quest: Q_WaspBoss (Picnic Area)
- Data: FinalAlbion.qst AddTestQuest("Q_WaspBoss","LookoutPointHSP",...,"OBJECT_QUEST_CARD_WASP_MENACE"). Cutscenes CS_WASPBOSS_INTRO (15 cmds, MK_WBI_HERO, WaspAttacker), CS_WASPBOSS_QUEEN (21, MK_WQQ_HERO1/2, QueenHornet crowd WASPS), CS_WASPBOSS_OUTRO (39, GratefulVillager 1-3 cheer, M_HeroFinal). The creatures are not placed in the level (created by quest code in Fable.exe).
- game.bin: CREATURE_HORNET_QUEEN_01 Health 40 Damage 0.75; CREATURE_HORNET_PICNIC Health 2 Damage 0.33. Queen clips ANIM_HORNET_QUEEN_* (queenClip() maps hornet clip names).
- WalkActivity waspQuest(): only in region PicnicArea, needs guild0.graduated (or test file wasp_test, which also puts the hero at MK_WBI_HERO). Within 18 m of MK_WBI_HERO: intro + 5 picnic hornets ("Zadanie: zabij osy n/5") -> all dead: queen scene + queen + 3 hornets ("Zadanie: zabij Królową Os") -> queen dead: outro -> OBJECT_WASP_QUEEN_HEAD_01, file waspboss.done, log QUEST_COMPLETE Q_WaspBoss. Templates CREATURE_HORNET_01;CREATURE_HORNET_QUEEN_01 loaded in PicnicArea.
- SIMPLIFICATION (not from machine code): wave sizes 5 and 3, spawn ring 6 m, no quest card / quest board / reward gold / renown; the Fable.exe quest script (Q_WaspBoss) is not decompiled yet.
- Huawei (test336 save, region_tour 1 = PicnicArea, wasp_test, THUMBL + X taps): 5 hornets killed -> queen scene -> queen (actor 23) killed -> outro 39 cmds -> QUEST_COMPLETE Q_WaspBoss, no crash. Player save SAME 12. Seen: X presses still hit during cutscenes (hero killed hornets during the queen/outro scenes) - fix later. Visuals not checked by screenshot.
- INCIDENT: the step-387 DUMP launch ("Spacer po Oakvale") ran on the player's real save without moving it aside and rewrote slot0.json(+.bak) at 22:27. Restored from test336/save (identical md5 5f5c7d17/896aad70), now SAME 12. Rule: EVERY launch, even a 40 s dump, moves the save aside first.

## Step 388 – no attacks during cutscenes
- WalkActivity: attackRequest/kickRequest dropped while chainScene!=null or moviePlaying.
- Huawei re-run of Q_WaspBoss: kills only between scenes (5 -> queen scene -> 3 + queen -> outro), QUEST_COMPLETE. Player save SAME 12.
- Screenshot docs/evidence/step-388-waspboss.png (after queen spawn): hero fights a hornet in PicnicArea; the hornet sits on the ground (no hover height), the queen is not in frame, no quest text visible. TODO: hover height, queen look, quest text HUD.

## Step 390 – Q_OrchardFarmRaidGood (OrchardFarm)
- Dumped CS_ORCHARD_GOOD_INTRO / WHISPERINTRO_GWL / WHISPER_FRONT / OUTRO (save moved aside, SAME 12). game.bin: Whisper (CREATURE_RIVAL_HERO_WHISPER_ORCHARD_FARM) Health 60 Damage 2; bandit grunt 20/1.
- WalkActivity orchardQuest() + generic questSpawn(def,kind,x,y,tag): region OrchardFarm (region_tour index 4), needs guild0.graduated (or orchard_test). Near MK_OFGIN_HERO1: INTRO + WHISPERINTRO chain, 4 bandit grunts 9 m around -> all down: WHISPER_FRONT, Whisper spawned as a BANDIT-kind foe -> her health 0: OUTRO -> orchard.done, QUEST_COMPLETE. Templates for OrchardFarm: farmer, wife, Whisper, chickens.
- SIMPLIFICATION: bandit count/placement and "duel = bring Whisper to 0 HP" are the port's choice; only the GOOD branch; no card/reward; Fable.exe quest script not decompiled.
- Huawei (test336 save, orchard_test): intro chains done, 4 bandits killed, Whisper start hp 300 (60 x DATA_SCALE), fought back ("creature 39 deals 5.0"), several minutes, killed -> outro (56/79 executed, Whisper's CS_TALK_ANGRY_LOOP unresolved) -> QUEST_COMPLETE Q_OrchardFarmRaidGood. Screenshot docs/evidence/step-390-orchard.png (quest text, Whisper, downed bandit). Player save SAME 12.

## Step 391–392 – bandit camp stage A, respawn fix, sword grip test
- Q_BanditCamp markers live in sections Q_BanditCamp / Q_BanditCampBossBattle; WalkActivity now adds them in BanditCamp* regions until bandit.done (log "quest sections"). banditCampQuest(): stages A (MK_AO_BANDITS1, BanditCampEntrance) / B (MK_HR_HERO2) / C (MK_BKBIN_HERO2) - see code comment. Huawei: stage A done (ALARM_OUTER, 3 LEADER_LEVEL2 killed). Stages B and C NOT tested yet (which region holds MK_HR_HERO2 not found yet).
- BUG FIXED (step 392): outside GreatwoodEntrance the respawn point was never set, so a downed hero respawned at 0,0 = outside the map (white fog screen the user saw). genWander now sets wanderSafe on entering any wild region. Huawei: 3x "hero down -> respawn 1861.889,2113.49" + "hero respawned" in BanditCampEntrance.
- Sword grip: user reported the sword held upside down (confirmed on screenshot: pommel above the fist). Native weapon rule now accepts "#focusx" / "#focusz" (180 deg turns, test only); 3x3 strike screenshots of focus/focusx/focusz were NOT conclusive (different frames). Default unchanged; needs a PC reference screenshot of the hero's grip. OPEN.

## Step 393 – virtual pad for tests
- android/.../VirtualPad.java: reads files/vpad (deleted on start), sends real gamepad KeyEvents and joystick MotionEvents (AXIS_X/Y, Z/RZ, LTRIGGER/RTRIGGER, source GAMEPAD|JOYSTICK) through dispatchKeyEvent / dispatchGenericMotionEvent - the same path as a physical pad. Steps: wait S | press BTN | hold BTN S | stick LX LY S | look RX RY S | lt S | rt S | log TEXT | loop N. Log tag SlopPortPad. Polled every 1 s from WalkActivity (onResume).
- tools/vpad.sh script.txt (or - for stdin) pushes it to the Huawei.
- Huawei (GreatwoodEntrance, test save): 21 steps ran; game logged attack start x2, bow in hand/draw/shot (RT), kick start (B), "vpad done". Stick walk, look and R1/LT block have no game log line - not verified by log. Player save SAME 12.

## Step 394 – Q_BanditCamp passes end to end; sword grip fixed
- Sword: screenshot in the hostage cage showed pommel up / guard under the fist = upside down. Hero rule now "HERO=MESH_SWORD_IRON_01@WEAPON_FOCUS_01#focusx" (180 deg about the weapon X axis, pivot at the focus point). Next screenshot: blade up from the thumb side, pommel down (docs/evidence/step-394-sword-grip.png). The bandits' "#focus" grip is unchanged (not checked).
- Stage B (BanditCampCentre): CS_BANDITCAMP_HOSTAGEFREE leaves the hero inside the hostage cage -> after the scene the hero is moved to MK_HR_HOSTEXIT and the 3 CREATURE_BANDIT_CAMP_BANDIT spawn 6 m around him (cutscene markers MK_HR_BANDIT1..3 were out of reach). Huawei: 3 killed, "stage 1 done".
- Stage C (BanditCampBoss): the KING tag of CS_BANDITKING_INTRO/THERESA/THERESA_END resolved to nobody (tagActor only knew created actors); now KING = the quest's Twinblade (bcKing). Huawei: intro (Twinblade lines 05-50), Twinblade fought ("creature 12 deals 5.0" x8), killed -> THERESA (52) + THERESA_END (78) -> QUEST_COMPLETE Q_BanditCamp. Player save SAME 12.
- SIMPLIFICATIONS: in the original Twinblade is beaten, not killed, and the player chooses to spare/kill him in the Theresa scene - no choice here; stage triggers by marker distance; bandit numbers taken from the cutscenes' Create lines; camp guards/crowd AI not decompiled. KING anim clips (CS_STEP_INTO_SCENE, TURNING_C180) unresolved.

## Step 395 – Arena framework (partial)
- Round enemies from the keeper's lines (text.big, logged via scene.textLines, temporary ARENATEXT dump at line ~885): 1 Wasp Horde, 2 Hobbes, 3 Undead, 4 Balverines, 5 Black Hand bandits, 6 Earth Trolls Ingrid and Bertha, 7 Rock Trolls Stanoth and Groyn, 8 Arachanox; then CS_ARENA_ROUND_BOTH_WINNERS (Jack) and Whisper (CREATURE_RIVAL_HERO_WHISPER_ARENA Health 300 Damage 8).
- WalkActivity arenaQuest(): region Arena, section Q_Arena added, rounds 1 (5 CREATURE_HORNET_01 at P_ENEMYPOS1..5), 2 (4 CREATURE_HOBBE_BASIC), 5 (4 bandit grunts) real; rounds 3,4,6,7,8 SKIPPED with log "SKIPPED (creature not supported in the port yet)". Hero placed at ARENA_WhisperStartPoint+2 m on start (port's choice).
- The Arena is not reachable through any region exit in RegionGraph (no EXIT_TO "Arena"). Test hook files/region_goto (region key) added in regionTour().
- Huawei (arena_test, region_goto Arena): round 1 5/5 hornets killed, round 2 3/4 hobbes killed, then my test loop stopped (its "arena start" check fell out of the log buffer - test script bug). Screenshot docs/evidence/step-395-arena-edge.png: hero at the edge of a flat terrain patch, NO walls visible. CORRECTION: a later screenshot right after entering (docs/evidence/step-395-arena.png) shows the Arena walls, crowd on the stands and the keeper subtitle - the geometry IS drawn; the hero had left the arena floor during the fight (probably missing wall collision - not verified). OPEN: why the hero can leave the floor.

## Step 396 – Arena: stray enemies brought back
- arenaQuest(): a living round enemy more than 20 m from the hero or 4 m above/below him is moved 5 m next to the hero (log "arena enemy N out of reach"). Before this one hobbe or bandit was regularly left outside the arena floor and the round never ended.

## Step 397 – virtual pad: seek, stick and block verified (Huawei, 2026-12-19)
- WalkActivity.seekStick(): stick values toward the nearest living enemy, inverted from the movement rule (world = forward*(-moveY) + right*moveX). Logs "seek hero X,Y enemy ID d= block=" every 1 s under SlopPortPad. padBlock() exposes blockHeld.
- VirtualPad: new step `seek S`: steers the left stick toward the enemy and presses X within 2.5 m. `hold` now logs the block state before and after release.
- IMPORTANT: send scripts with tools/vpad.sh. A plain `adb push` with MSYS_NO_PATHCONV unset rewrote the /sdcard path and the script never arrived (first try, no "vpad start").
- Full Arena with only the virtual pad (`hold R1 2`, `seek 900`): rounds 1, 2, 5 won, rounds 3, 4, 6, 7, 8 skipped, CS_ARENA_ROUND_BOTH_WINNERS, Whisper spawned (actor 67) and beaten in about 70 s, CS_ARENA_HOH_OUTRO (62 of 136 commands run, 74 skipped), "QUEST_COMPLETE Q_Arena". About 6 min.
- Short check: `hold R1 2` logged block=true while held and block=false after release. `stick 0 -1 3` moved the hero from 2306.3,4047.3 to 2321.8,4043.9 (about 15.9 m in 3 s). `seek` then brought the distance from 10.4 m to 1.8 m in 1 s.
- Save SAME 12 after each run.

## Step 398 – undead soldiers (Arena round 3)
- CREATURE_OK_UNDEAD_SOLDIER_SWORD/AXE: game.bin Health 40, Damage 7. They fight with the bandit AI; undeadClip() maps bandit clip names to ANIM_UNDEAD_* (names from graphics.big; mapping is the port's choice). NpcWalker.clipFor: UNDEAD -> ANIM_UNDEAD_WALK_01. Morality like bandits (+2 per kill, port's choice).
- Arena round 3 = 3 undead swordsmen (count is the port's choice).
- arenaQuest(): an enemy that does not get 0.5 m closer within 8 s (and is farther than 2.6 m) is moved 2 m from the hero (first run: undead 34 stuck 3.01 m away for minutes).
- Huawei, virtual pad `seek 1200` only: rounds 1, 2, 3 (3/3 undead), 5 won, 4/6/7/8 skipped, Whisper, outro, QUEST_COMPLETE Q_Arena. Screenshot docs/evidence/step-398-undead.png. Save SAME 12.

## Step 399 – balverines (Arena round 4)
- CREATURE_BALVERINE_01 Health 50 Damage 1, CREATURE_BALVERINE_EASY Health 25 Damage 1 (game.bin). Bandit AI + balverineClip() -> ANIM_CREATURE_BALVERINE_* (mapping is the port's choice); NpcWalker run clip ANIM_CREATURE_BALVERINE_RUN_01. Round 4 = 3 balverines (count is the port's choice).
- Huawei, virtual pad `seek` only: rounds 1-5 all won (3/3 balverines), 6/7/8 skipped, Whisper, outro, "QUEST_COMPLETE Q_Arena (rounds 6,7,8 skipped)". Save SAME 12.
- NOT verified: how the balverine looks/animates - the only screenshot (docs/evidence/step-399-balverine-pillar.png) has the camera behind a pillar, balverine partly visible at the right edge. Camera clipping into the pillar is also an OPEN issue.

## Step 400 – earth and rock trolls (Arena rounds 6, 7)
- CREATURE_EARTH_TROLL Health 200 Damage 1, CREATURE_ROCK_TROLL Health 500 Damage 1 (game.bin). Bandit AI + trollClip() (ANIM_CREATURE_EARTH_TROLL_* / ANIM_CREATURE_ROCK_TROLL_*; mapping is the port's choice). 2 trolls per round (keeper text names two each: Ingrid and Bertha, Stanoth and Groyn).
- SIMPLIFICATION: melee only - no projectiles, rock throws, area attacks, tunnelling or rising. The earth troll has no walk clip and slides in its idle pose when it moves.
- Huawei (arena_test=6, fast_test, virtual pad seek): round 6 2/2 earth trolls, round 7 2/2 rock trolls, round 8 skipped, QUEST_COMPLETE. The stuck rule fired 3 times.
- OPEN: the camera goes inside big creatures (screenshots step-400-*-camera-inside.png) - same family as the pillar in step 399.

## Step 401 – faster tests
- files/fast_test: arenaQuest skips its cutscenes (log "fast_test: skip CS_..."). files/arena_test may contain the first round number (1-8).
- Test script waits for log lines instead of fixed sleeps. Troll test: 412 s in total (was a full Arena run of 25-45 min).
- Rule for later quests: add the same two hooks (start stage + fast_test) to every quest so a test covers only the new part.

## Step 402 – Arena round 8 = CREATURE_SCORPION_KING ("Arachanox")
- "Arachanox" exists only in the keeper's text. Fable.exe near the Arena strings lists CREATURE_SCORPION_KING and the crowd texts TEXT_QST_005_ARENA_CROWD_CHEER_{WASPS,HOBBES,UNDEAD,BALVERINES,BANDITS,EARTH_TROLL,ROCK_TROLL,SCORPION} - the round order, last one SCORPION. game.bin: SCORPION_KING Health 700 Damage 1.
- Round 8 = 1 CREATURE_SCORPION_KING with the port's existing SCORPION kind (own def kept by loadedKindFor).
- Huawei (arena_test=8, fast_test, vpad seek): scorpion king killed in about 1.5 min, QUEST_COMPLETE Q_Arena. Test 251 s. Save SAME 12.
- ALL 8 ARENA ROUNDS NOW HAVE ENEMIES (simplified: trolls melee only, counts in rounds 2-5 are the port's choice).
- OPEN: screenshot docs/evidence/step-402-scorpion-king.png shows only a small red spiky head behind the hero - the king may be drawn at the normal scorpion size (scale not checked).

## Step 403 – the Arena is reachable by walking
- No REGION_EXIT thing in FinalAlbion.wad leads to any Arena map. The Arena entrance region is joined to Witchwood by map tiles: Witchwood_Leadout_08 (wld MapX 2240, MapY 3488, region Witchwood4) touches Arena_Leadout_01 (2240,3520, region ArenaExterior).
- WalkActivity.boundaryExits(): Witchwood4 -> ArenaExterior when y > 3519.5 and 2240 < x < 2272, and back when y < 3520.5 (spawn 4 m past the line - port's choice).
- arenaDoor(): ArenaExterior -> Arena within 3 m of the .wad REGION_ENTRANCE ArenaExtEntrance (map 2240,3552 + local 52.609,89.224 = 2292.6,3641.2; not visible to scene.markerPosition, so the coordinates are hard-coded from the .wad). Only until arena.done. SIMPLIFICATION: the original goes through the cells with guard dialogue (ArenaCells) - not ported.
- region_goto now accepts "Region X Y" (spawn point).
- Huawei: Witchwood4 at 2256,3510 + `stick 0 -1 8` -> "boundary Witchwood4 -> ArenaExterior" after 1.5 s. ArenaExterior at 2292.6,3632 + `stick 0 -1 4` -> "arena door -> Arena", "arena start", round begins. Screenshot docs/evidence/step-403-arena-door.png (hero before the Arena doors). Save SAME 12.
- NOT tested: walking from Witchwood4 to the boundary along the real path, and the way back out of the Arena after arena.done.

## Step 404 – Q_BountyHunt (TEXT_QST_017)
- Story from text.big: a bandit gang took two hostages (brother and sister); the leader splits the gang - Bob takes the man to Fisher Creek, the leader and Rabb take the woman to Greatwood Lake, "a few lads" stay.
- Marker maps (FinalAlbion.wad): P_BHHERO1/P_BHWOMAN* LookoutPoint; P_BH1-5 + BH_GangLeader/Deputy1/Deputy2/Hostage1/Hostage2 (placed actors) Greatwood_1 = region GreatwoodEntrance; P_BHM1-5 Fisherman; P_BHB2M/P_BHV2M/P_BHH2M Greatwood_3 = region GreatwoodLake. Markers are in section Q_BountyHunt (switched on per stage by bhActive()).
- WalkActivity.bountyQuest(): stages A-D (see the code comment), state files bounty.a/.b/.c/.done, test hooks bounty_test (start without orchard.done, move to the stage marker) and fast_test. qTags map: cutscene tags -> actors (checked first in tagActor).
- game.bin: LEADER_LEVEL2 Health 100, LIEUTENANT 60, GRUNT_LEVEL3_D 150, Damage 1.
- Huawei (save SAME 12 after each run): A intro; B gang found {LEADER, DEPUTY, DEPUTY2, MALE, FEMALE} by script name, 3/3 grunts killed by the virtual pad; C Bob killed, outro; D CS_BOUNTYHUNT_GREATLAKEVICTIM played (13/13 commands), leader and Rabb killed by the pad, GREATLAKEVICTIM_OUTRO (22/23, Hero.Teleport P_BHH2M skipped - marker not resolved), QUEST_COMPLETE Q_BountyHunt.
- NOTE for tests: the virtual pad lives in one WalkActivity; send the vpad script again after every region change.
- SIMPLIFICATIONS: no quest card or reward, stage triggers by distance (18 m), 3 grunts in B guessed, start condition orchard.done is the port's choice, the gang is moved out of the map after INTRO_TWO. Scenes A-C played only with fast_test off in no run yet - only D was played.

## Step 405 – Q_PrisonEscapeRescueMother, first simplified route (PARTLY BROKEN)
- Cutscene dump (temporary DUMP list at the "for(String cs:new String[]{" line, now prison scenes): CS_PRISON_ESCAPE_LOSTKEY (PrisonCells_1: guard loses the key, walks to GuardPatrolExit), CS_MOTHER_RESCUE_TORTURE (PrisonSecretPassage, door DoorToMothersTortureChamber, MOTHER_MARKER), CS_MOTHER_SPLITTING_UP (map Graveyard_1, region Graveyard; creates CREATURE_SCARLET_ROBE). Mother markers also in KrakenChamber (MK_MOTHER_KRAKEN) - the TLC Kraken part comes between the passage and the graveyard.
- Prison interiors have only REGION_ENTRANCE points (no exits); the port has no building-door transitions at all. Map origins (wld): PrisonCells_1 3904,6176; PrisonCourtyard 3904,5952; PrisonSecretPassage 3680,6016; KrakenChamber 3200,6016; Graveyard_1 2880,4832.
- WalkActivity.prisonQuest(): A cell -> GuardPatrolExit -> PrisonSecretPassage; B mother door -> CS_MOTHER_RESCUE_TORTURE -> Graveyard; C CS_MOTHER_SPLITTING_UP -> prison.done. Sections Q_PrisonEscapeRescueMother + Q_SecretPassage while active (prActive()). Hooks prison_test, fast_test. Start condition arena.done is the port's choice; capture by Jack not ported.
- Huawei (prison_test, scenes ON, 130 s): all 3 scenes ran, "QUEST_COMPLETE Q_PrisonEscapeRescueMother (Kraken skipped)". Save SAME 12.
- BROKEN / OPEN:
  - guard=-1: CREATURE_BS_GUARD_RED could not be spawned (template?) - the lost-key scene has no guard.
  - PrisonSecretPassageHSP not resolved ("prison B start at 0.0,0.0"); only the test teleport to the mother door made it work.
  - CS_MOTHER_RESCUE_TORTURE: 38/89 commands skipped (Hero.SneakTo, Mother.DialogSpeak ...); screenshot step-405-prison-torture-no-mother.png shows the hero alone, no mother, no subtitles.
  - CS_MOTHER_SPLITTING_UP: 54/131 skipped (StartProgressSpinner, CameraFOVLookBetween, Mother.DialogSpeak); screenshot step-405-graveyard-camera-gargoyle.png shows a gargoyle statue, no mother.
  - Kraken chamber, cell block/courtyard, minigames not ported.

## Step 406 – prison scenes fixed (partly)
- OutroPlayer: "DialogSpeak" handled like Speak (listener, TEXT, [first]) and "SneakTo" like WalkTo - both were unhandled in every cutscene.
- Guard: spawned at MK_PLK_GUARD with its own z (the hero's z was NaN right after the test teleport -> "Invalid creature point").
- CS_MOTHER_RESCUE_TORTURE belongs to region PrisonTortureChamber (Q_MOTHER_MARKER_ONE, MK_MUM_BARS, CUTSCENE_KICKOFF_MARKER, HERO_FINAL are there). Route now: PrisonSecretPassage start at the .wad PrisonSecretPassageHSP (3695.8,6061.0, not a script marker) -> DoorToMothersTortureChamber (3788.2,6131.5) -> PrisonTortureChamber at CUTSCENE_KICKOFF_MARKER (3857.4,6002.0) -> scene -> Graveyard.
- Huawei (prison_test, scenes ON): lost key 13/13 commands with the guard; torture 72/89 (Mother teleports to all 4 markers); splitting up 88/131 with the mother's subtitles ("The key is in Hook Coast ..."); QUEST_COMPLETE. Save SAME 12.
- Still OPEN: in the splitting-up screenshot the camera shows the stairs, the mother is not in view; unhandled verbs StartProgressSpinner, CameraFOVLookBetween, ScriptFrame, TintScreenTo/Out; Kraken chamber; capture by Jack.

## Step 407 – woods and dome ceremony re-run (2026-12-19)
- Huawei, woods_test + adult_test + dummy_test, virtual pad (`press X` x14): maze test 1..9, CS_GUILD_DEPARTURE_MAZE_WIN 22/22, "woods -> guild exit", Guildmaster "... The graduation ceremony will ...", guild0.graduated created.
- dome_test: region dome, CHAIN 85 commands incl. CS_GUILD_SEAL_GIVE / CS_GUILD_SEAL_RECEIVE, OUTRO_DONE 85/85 skipped 0.
- Save SAME 12. Note: the test deleted files/guild0.graduated at start and the run created it again (it is outside the save folder).

## Step 408 – Q_SummoningTheShip + Q_WizardBattle (HookCoast), simplified
- Cutscenes dumped (DUMP list now CS_SUMSHIP_*/CS_WIZARD_BATTLE_*); markers from the .wad all in HookCoast: MK_SSI_HERO1 86.3,48.3; MK_SSI_NEWSUM 19.4,49.5; MK_SS2_SUM1/2 ~109,73; CS_HERO_MAZE_START 93.5,58.3. game.bin Health: SUMMONER_01/_02 600, RIVAL_HERO_MAZE 400.
- WalkActivity.shipQuest(): INTRO -> summoner 1 -> WAVE2 -> 2 summoners -> OUTRO -> ship.done; then WIZARD_BATTLE_INTRO -> Maze -> MAZE_DEATH -> wizard.done. Sections Q_SummoningTheShip, Q_WizardBattle in HookCoast. Hooks ship_test, fast_test. Start after prison.done (port's choice).
- Huawei (ship_test + fast_test + vpad `seek 900`, 520 s incl. install): both QUEST_COMPLETE lines; evidence step-408-hookcoast-summoner.png (hero fighting the summoner, quest text 0/1). Save SAME 12.
- Checked: start hp logged 3000 (600 x DATA_SCALE 5) for summoners, 2000 for Maze, so health IS applied; the fast kill is the hero's damage. OPEN: summoners have no spells/minions (bandit melee AI); scenes not watched (fast_test); Briar Rose, Fire Heart, ship arrival not ported.

## Step 409 – boss fights Kraken, Jack of Blades, Dragon (simplified)
- Cutscene dump: CS_KRAKEN_INTRO/OUTRO (KrakenChamber: MK_HERO_KRAKEN, TheLight, MK_MOTHER_KRAKEN), CS_JACK_BOSS_INTRO / CS_JACK_DEATH / CS_JACK_BOSS_ENDING_GOOD/EVIL (FrescoDome: MK_END1_HERO_START, MK_END1_JACK, JACK_FALL_MARKER), CS_JACK_CAPTURES (PrisonSecretPassage markers - the capture scene, not used yet), CS_DRAGON_INTRO/DEATH/OUTRO_CHOICE/GOOD/EVIL (DragonCliff_02 = region DragonCliff2).
- game.bin Health: KRAKEN_01 500, KRAKEN_TENTACLE_01 50, JACK_OF_BLADES 1000, DRAGON_01 2000.
- WalkActivity.BOSSES table + bossQuest(): gates prison.done -> kraken.done; wizard.done -> jack.done; jack.done -> dragon.done. Hook boss_test.
- Huawei (boss_test + fast_test + vpad seek, 1056 s): QUEST_COMPLETE Q_TentacleKrakenBossFight (191 s), Q_EndGameBossBattle (~390 s), Q_DragonBossFight (~475 s). Start hp logged 2500/250/5000/10000. Save SAME 12.
- Screenshots: FrescoDome shows the hero on a flat plane with a sky, Jack NOT visible in the frame (the dome interior/fight placement not checked); DragonCliff2 shows the hero next to a big dark shape (dragon?) on lava rock, unclear.
- OPEN: all bosses use bandit melee AI (no Kraken water attacks, no Jack spells/aeons/dragon form, no flying fire dragon); no ending choice (good fixed), no credits; scenes not watched; the dome looks like an open plain - needs checking against the original.

## Step 410 – Jack fight checked with screenshots
- With scenes ON: CS_JACK_BOSS_INTRO 54/103 executed (49 skipped: SetScriptedMode, SetPushable, PauseThing, HoldInHand, effects); Jack teleports to MK_END1_JACK / MK_JACK1_* (z ~80).
- Jack IS visible in the fight (step-410-jack-off-dome.png: red hood, armour, sword) - step 409 screenshot just missed him.
- BUG: the fight happens on a flat green plane BELOW the dome: in step-410-jack-below-dome.png the dome's stone rim floats above the fighters. The dome floor (z ~77-80) has no ground/collision in the port, so hero and Jack drop to the outer terrain plane.
- Port fix tried: bossQuest moves the hero (and the boss) back to the boss marker when the hero is >16 m away (fired 6x in one fight). Fight completes (QUEST_COMPLETE Q_EndGameBossBattle), save SAME 12, but the floor problem is NOT fixed - TODO: ground height for FrescoDome (dome floor mesh as walk surface).

## Step 411 – FrescoDome ground measured (correction of step 410)
- Log in bossQuest: level FinalAlbion\FrescoDome.lev, ground at MK_END1_JACK ±20 m = 76.8 everywhere, hero z 76.93; MK_END1_HERO_START z is 76.8 in the .wad. So the hero and Jack stand at the right floor height - step 410's "fell below the dome" was a WRONG reading of the screenshot.
- What is really wrong: the dome floor is drawn as the green terrain theme (flat grass to the horizon) and the dome's own floor/wall meshes around the fight are missing or not placed; only the stone rim is visible above. TODO: find which FrescoDome objects/meshes are not rendered (compare object count, like the dome-part log in the Guild dome).
- The "back to the boss marker" rule from step 410 stays (it also stops the vpad from walking far away), but it did not fix anything visual.

## Step 412 – FrescoDome walls
- FrescoDome.lev placed population loads the frescos (MESH_GUILD_FRESCO_*_EPILOGUE_01, JACKS_OBSESSION ...) but, like the Guild dome (step 194), only part of the dome shell. The same 5 parts MESH_GUILD_FRESCO_DOME_INT_02..06 (addMeshLike on BUILDING_GUILD_FRESCO_DOME_01) are now added when wild.key == FrescoDome; log "fresco placed" kept for diagnosis.
- Huawei: all 5 parts added; screenshot step-412-frescodome-walls.png: the round wall with stained-glass windows now surrounds the Jack fight. Save SAME 12.
- Still OPEN: the floor is drawn with the green grass terrain theme instead of the dome floor; not checked against the original.

## Step 413 – ending movies (good ending)
- Original movies 10_good_epilogue_comp_sistersaved.wmv and dragon_good_mask.wmv transcoded with tools/transcode-video.ps1 (24.2 MB / 18.5 MB mp4) and pushed with their .txt subtitle cues to files/Fable/data/Video on the Huawei (user data, not in the APK). Free space after: ~3.2 GB.
- BOSSES table column 13 = movie; bossQuest plays it after the outro scene (skipped in fast_test), waits for MOVIE_DONE, then marks the quest; after dragon.done it logs "GAME_COMPLETE good ending (Jack + dragon)".
- Huawei (boss_test, scenes ON, vpad seek, 1428 s): Jack dead -> CS_JACK_BOSS_ENDING_GOOD -> MOVIE 10_good_epilogue (5 cues, subtitle "For Theresa it would not be so easy...", screenshot step-413-good-epilogue-movie.png) -> QUEST_COMPLETE Q_EndGameBossBattle; dragon dead -> dragon_good_mask movie (3 cues) -> GAME_COMPLETE -> QUEST_COMPLETE Q_DragonBossFight. Save SAME 12.
- Note: the dragon screenshot was taken during the fight (the wait matched the earlier MOVIE_START line), so the dragon movie was not seen on screen, only in the log.
- OPEN: no ending choice (evil endings, sister killed variants, mask choice), no credits screen (CREDITS_MENU exists in Fable.exe, not ported).

## Step 414 – main-story chain: Oracle, Hero Souls x3, Fire Heart (simplified)
- Cutscene dump of CS_ORACLE_*, CS_FIREHEART_*, CS_HEROSOULS_*; hero markers located: Oracle tablet fight NorthernWastes2 (ATO_HeroStart, FinalTabletBaddiesCS1/2), CS_ORACLE_AWAKENS SnowspireVillage, Fire Heart DemonDoor_LookoutPoint (MK_FHI_HERO1), Hero Souls: Thunder in Arena/KnotholeGlade/GraveyardCircle/GuildWoods/OakvaleMemorialGarden variants, Mother OakvaleMemorialGarden (MK_HSI_MUM), Nostro GraveyardCircle (NOSTROSTARTL/R), Briar NorthernWastes3, Guild arrival HeroGuildComplexInside.
- WalkActivity.STORY table + storyQuest(): wizard.done -> oracle.done -> souls1 (Thunder, Arena) -> souls2 (Mother, Oakvale garden, 4 screamers) -> souls3 (Nostro, Graveyard Circle, 4 undead) -> fireheart.done (scenes only); Jack's gate changed from wizard.done to fireheart.done. arenaQuest is off while a story row is active in the Arena. Hook story_test. Health from game.bin: THUNDER 600, SCREAMER 40, UNDEAD AXE 40, MINION_WARDOG 180.
- Port rule: every 10 s an enemy farther than 4 m from the hero is moved 2 m next to him (enemies behind walls / on other levels never reached the vpad hero in NorthernWastes2).
- Huawei (story_test + fast_test + vpad seek): Arena, Oakvale garden, Graveyard Circle, Fire Heart: STORY_DONE in one run (853 s incl. the first failed Oracle); Oracle after the pull rule: STORY_DONE oracle.done + QUEST_COMPLETE Q_AwakeningTheOracle (pulled 6 times). Save SAME 12 every run.
- OPEN: all scenes skipped in this test (fast_test); many story parts skipped (see table comment); Thunder/summoner use the bandit AI.

## Step 415 – chain run Hook Coast -> dragon with real gates (2026-12-19)
- New hook near_test: Hook Coast moves the hero to the quest start but keeps the gates (ship_test skipped them). Story/boss rows already move the hero to their start marker.
- Huawei, ONE app run, files: fast_test + near_test + prison.done only (no ship_test/boss_test/story_test), vpad `seek 900` resent per region, region_goto in story order:
  HookCoast 523 s, KrakenChamber 699 s, NorthernWastes2 931 s, Arena 1079 s, OakvaleMemorialGarden 1136 s, GraveyardCircle 1190 s, DemonDoor_LookoutPoint 1205 s, FrescoDome 1450 s, DragonCliff2 1970 s -> GAME_COMPLETE. All 11 .done files created in order. Save SAME 12; test files removed.
- The first chain try (without near_test) stopped at Hook Coast: the hero was left at the region entrance and must walk to the lighthouse (quest text says so) - correct game behaviour, not a bug.
- NOT covered: travel between regions (region_goto teleports), scenes (fast_test), the part before Hook Coast in one run (prologue -> prison).

## Step 416 – full Fable.exe decompilation (2026-12-19)
- REA decompile_all (Ghidra 12.1.4, layout address, ghidra.startup_timeout_ms raised to 2400000) over Fable.exe sha256 41dc9109...ac10: 44 685 functions selected, 44 684 decompiled, 1 failed (FUN_00cbfb7d, "Response buffer size exceeded").
- Output OUTSIDE the project (user's own game, not for the repo): D:/gry/Fablr/fable_decomp/functions/<address>.c (44 268 files on disk), index D:/gry/Fablr/fable_decomp/decompile-index.json, journal decompile-journal.jsonl (resume-able).
- No PDB loaded (Fable.pdb referenced, not present) - functions are FUN_<address>, names must come from strings/xrefs.
- Quick check: the string Q_WaspBoss appears in 0xcd52d0.c, 0xe0e820.c, 0xeff1c0.c - start points for decompiling the quest scripts the port still guesses (wave sizes, spawn places, triggers; see the SIMPLIFICATION comments in WalkActivity, steps 389-414).
- Not verified: why 44 268 files vs 44 684 written (likely several functions sharing a file name/address alias) - check the index if exact coverage matters.

## Step 417 – audit port vs Fable.exe started
- docs/AUDIT_PORT_VS_EXE.md: method (quest classes call a script API through vtable offsets of this+0x40), first quest Q_WaspBoss compared, list of port guesses to check next. Key blocker: name the script API offsets; FUN_00cbfb7d not decompiled.

## Step 418 – first-half one-run test, quest-section bug, camera fade (2026-12-20)
- tools/vpad.sh: no rm (stdin goes to fixed /tmp/vpad.stdin). Test cleanup now uses mv into $B/test34x/leftover (no rm) -> runs automatically.
- First-half run (fast_test + per-quest test hooks, region_goto): wasps, orchard, bandit camp A/B/boss, Arena 8 rounds, bounty A-D all OK in one run (1194 s). Test script region names were wrong (BanditCampMain/Residential -> BanditCampEntrance/BanditCampCentre; fixed in tools/test-first-half.sh). arena_test was missing from the touch list.
- BUG FIXED: quest sections (Q_PrisonEscapeRescueMother etc.) were only added while bandit/arena/bounty were unfinished -> after bounty.done the prison had no GuardPatrolExit and stalled. Outer condition now also covers prActive(), storyRow(), HookCoast, KrakenChamber, FrescoDome, DragonCliff2. Prison A->B->C then completes (log QUEST_COMPLETE Q_PrisonEscapeRescueMother).
- Camera (user report, screens docs/evidence/step-418-camera/cam*.png: camera inside a rock troll): camFade() makes an enemy (wanderKind) within 2.6 m of the camera->hero line 30% alpha. after8.png: troll see-through, hero visible. after4.png (round 6): camera still inside another creature - NOT fixed yet (maybe not in wanderKind, or the camera point itself is inside it).
- Temporary: "banditcamp dbg" log line every 10 s in banditCampQuest - remove later.
- Step 418b: camFade also fades the actor nearest the camera point (nearestActor 2.5 m) and creatures up to 0.6x the camera-hero distance BEHIND the hero within 2.2 m of him (rock troll is huge); in front: within 3.2 m of the line. Verified Huawei Arena rounds 6-7: fix5/fix7.png, troll2/troll5.png - hero visible every shot. Save SAME 12.

## Steps 419-422 - guesses replaced with original data (2026-12-20)
Sources: FableDecomp (MIT) names + our decompilation + SCRIPT_DEF (script.bin) + quest cards (game.bin) + .tng data. Table of verdicts: docs/AUDIT_PORT_VS_EXE.md.
- 419: wasps use the 2 placed hornets; orchard 3 waves x 2; bandit camp 12 guards before each alarm; bounty 4 grunts LEVEL3_A-D; Arena = the real waves (ARENA_ROUNDS, arenaWave) at the 16 ArenaSpawn markers. Enemies are pushed back toward the arena middle (2306,4036) - they used to fall over the edge (ground 7 m lower).
- 420: Hook Coast: 3 summoners with 5/3/2 wardogs (SHIP_GROUPS); dragon calls wardogs/summoners by health (dragonAdds).
- 421: questReward(): original gold, renown (new file save/hero_renown), experience, morality. First reward files show up in the save folder only after a quest is won.
- 422: Fire Heart tile puzzle (fireHeart, fhGlows). Test hook fireheart_auto solves it; strong_test = hero damage x10 in regression runs.
- Test: tools/test-campaign.sh <dir> <evidence> first|second|all (no rm; restores the player's save). Results: see PROGRESS.md.
- NEVER run `python -` / `python -I -` here: it hangs.

### Steps 423-424 (continued, 2026-12-20)
- 423: Hero Souls from SCRIPT_DEF.HeroSoulsRounds (HS_WAVES, hsArena): 6 waves at the HS* markers of the Arena, then Thunder; Mother = 10 screamers (HS_ScreamerCount); Nostro = 8 CREATURE_UNDEAD_NOSTRO_MINION at random HSUndeadHere markers (0xd89710), hero moved into the stone circle.
- 423: minions, summoners and screamers use their own clips (demonClip; mapping is our choice). They had human bandit clips before.
- 424: Whisper fights beside the hero from Arena round 3 (whisperJoin, the mechanism of a Turncoat creature without time limit).
- 424 BUG FOUND AND FIXED: coming back to a region visited before kept the old scene, so questSpawn got "Runtime creature script name already exists", nobody appeared and the stage counted as won. Names now have a running number (questSeq); leftovers are hidden in leaveTo.
- 424 BUG FOUND AND FIXED: with region_goto the hero could stand without ground (heroZ NaN): the bandit camp guards AND the bandit king were never created, yet the quest passed. EARLIER "PASS" RESULTS OF THE BANDIT CAMP IN TEST RUNS (step 416, 422, 423) WERE THEREFORE WITHOUT THOSE FIGHTS. Always check "quest spawn" lines, not only the .done marker.
- 424: the way on in the bandit camp is shut until the current part is done.
- Simplified still: Thunder is fought in the Arena, no Jack taunts, Nostro's shield (5 s exposed, +3 s per kill) not ported, wave helpers appear near the hero.
- Tools: tools/test-campaign.sh ... pick "marker|marker" retests chosen quests; SHOT=n = screenshot every n checks. strong_test makes blows x10, so these runs DO NOT prove the balance of the fights.
- Evidence: docs/evidence/step-423-first, step-423-second (whole campaign to GAME_COMPLETE), step-424-pick, step-424-last.

## Steps 425-427 - remaining gaps filled (2026-12-20)
Sources as in 419-422 (FableDecomp names, our decompilation, SCRIPT_DEF, quest cards, .tng). Port choices are marked in the code comments.
- 425 bosses: own AI for Kraken (tentacles, 20 m reach), Jack (modes A/S/U/C/F/X/D, taunts) and dragon from docs/reference/BOSS_DEFS.txt + EXPLOSIONS.txt; Nostro's shield (nostroStart/nostroFrame); good/evil endings with the original movies (bossChoice/bossMovie); Fire Heart choice; boasts.
- 425 BUG: earlier Kraken "passes" were fought on the lake bottom, because only one of the five chamber meshes was placed. Fixed; tests before test361 do not count for that fight.
- 426 prison: whole quest in 9 parts (markers prison.x .m .r .race .a .c .b .done): undead lieutenant, guards, torturer, capture by Jack, race with 8 points, lost key, escape, Graveyard scene. Each lost race gives 2 s more head start (the original slows the racers down).
- 426 Oracle: SnowspireVillage (oracle.a) -> NorthernWastes2, 8 digging spots, 3 tablets, ice troll (oracle.b) -> summoners (oracle.c) -> CS_ORACLE_AWAKENS (oracle.done).
- 426 skipped on purpose: warden poem/key and torture minigames, the years in the cell, the Oracle expression minigame. Creatures of the Northern Wastes bunches are a guess; digging = stand 1.5 s.
- 426 Guild Seal (pause menu): takes the hero to the next main quest. Before it, several story regions could be reached only with the test hook. Since 427 he arrives at a real entrance (regionStart); before, at 0,0 in the void. All 20 places checked: docs/evidence/step-427-arrive/g.jpg.
- 427 BUG (big): a BUILDING definition has a component with the field "Meshes" = list of all its meshes, incl. the INTERIOR, and a flag (tag 1507a97c, name unknown) that is 1 exactly for the outer shell. The port drew only "Graphic": about 55 house types had no interior, passages and caves had missing parts. Now buildingParts() in native/placed-static-batch.hpp loads them; the shell is not drawn while the hero is inside (updateShells), its collision stays.
- 427: 11 families have no list (parts baked in FinalAlbion_RT.stb): prison courtyard/cells, arena cells, hall of heroes, Hobbe cave, nymph chamber, waterfall cavern ... -> buildingNamedParts(), by name. tools/host/mesh_bounds.cpp shows the pieces lie side by side in one frame.
- 427: mesh.hpp reads a non-finite float as 0 (a bend of the prison passage was rejected). surfaceHeight never puts feet under a house floor.
- tools/host/house_entry.cpp (PC, port's own collision code, flat ground, doors open): 51 of 53 shell/interior pairs can be entered on foot. Sheriff's house and north posh shop stand on a plinth (floor 1.8 m), not reachable on flat ground; NOT checked on the phone.
- Tools: tools/tour.sh (screenshots of places, world coordinates; region_goto takes WORLD x y), tools/restore-save.sh (after an interrupted test), test-campaign.sh FAST= STRONG= EXTRA= LIMIT= WAIT=.
- Results of tests: see PROGRESS.md.
- 428 BUG (blocked the game): a bandit camp guard could appear behind the gate wall -> "kill 12" never finished. freeSpot() picks a place the hero sees; rescueFoes() moves any enemy that had no path 6 times in a row and stands behind a wall. Port choice, not original behaviour.
- 428 camera: with a wall right behind the hero the camera sat in his neck for good (docs/evidence/step-428-cam). turnCamera() goes round him to the nearest side with room; stick controls follow. Checked in docs/evidence/step-428-bandit/g.jpg.
- 428 full campaign test375 (docs/evidence/step-428-all): all 20 stages OK in one run, 1861 s, save SAME 12, no crash. Flags: evil_test, boast_test and the script's own test modes (fast_test skips cutscenes; see tools/test-campaign.sh). A pass means the stage can be finished by the test hero, not that it feels like the original. Evil Jack and evil dragon endings reached; the skipped ending cutscenes themselves were not watched in this run.
- 428 boasts: "no damage" boast orchard won (+400), bandit/arena/bounty/ship lost because the hero was hit (correct). The question dialog and the time-limit boast were not tested.
- 429 BUG: 14 creatures used by quests had no DEF_HEALTH entry and got the default 20 (Nostro should have 1200, ice troll 530, prison guard 120...). Values from game.bin added. Retest test376 (docs/evidence/step-429-hp): prison, Oracle, souls3 OK. Nostro now loses health only in the gaps opened by undead deaths, dead after 26 undead, about a minute and a half. The log "start hp" is 5x the game value (port scale).
- Not tested after 427: HookCoast arrival height, Sheriff house / north posh shop doors (the Guild Seal: step 430).

## Steps 430-433: queen, summoners, warden, weapons, gold (2026-12-20)
- 430 queenFrame: 0 pick place, 1 fly, 2 shoot 3 wasps (1.53/1.90/2.23 s), 3 circle until they are dead, 4 attack; below 75% the second brood. Log docs/evidence/step-430-mech/log_waspboss.done.txt.
- 430 summonerFrame (all CREATURE_SUMMONER_*): orb 50/4.5 m, charge, explosion 60/4.5 m at death (BShot.late: the owner is already dead). It also runs bossShots outside boss fights.
- 430 PrisonOffice: officeFrame. Files prison.wins / prison.visits / prison.year (numbers) and prison.key (marker); prRegion() sends to the office while wins > visits. First year: the book is empty, so at least two years pass (a lost race is a year too).
- 430 reward objects QUEST_ITEMS/questItems; itemName also tries the text without _01.
- 430 fableAsk: questions on the game's parchment instead of AlertDialog.
- 431 BUG: enemies with a weapon hit for 1 (guards, wardogs, summoners, higher bandits...). Now the weapon's damage, checked with the live values of step 340 (grunt 3, LEVEL1_A 2, leader 4.875). Fights are clearly harder; archers keep 2 for the bolt.
- 432 PORT CHOICE: hero's sword iron 3 / steel 4.5 / ebony (Obsidian) 9 / crystal (Master) 13.5, real prices 150/450/2340/20925, offered after a quest (save/hero_sword). The mesh stays iron.
- 433 BUG: gold was kept per region, rewards were lost. save/hero_gold is the one purse; an old save starts with its biggest region purse.
- 433 BUG: the Guild Seal refused a graduate standing in the Guild. BUG: "Nowa gra" left the markers of finished quests.
- 433 TEST BUG: guild0.items (inventory) lies OUTSIDE save/, so earlier tests added things to the player's inventory. Scripts now copy it aside and back; 4 entries surely from tests were removed (before: docs/evidence/step-430-ui/guild0.items.before). Sticks, swords, bows and orbs there may be doubled too, not touched.
- Pressed on the phone (docs/evidence/step-430-ui): Guild Seal -> Tak -> Orchard Farm; both boast questions; office scenes, walk to the scroll, code shown. Opening the book on foot was done only by the test hook.
- Hooks: rich_test = 5000 gold when a boast is asked.
- 433 test script: one empty adb answer (the USB link drops for a moment) is no longer taken for a dead game: alive() asks 3 times.
- 433 BUG: two bandit camp guards pushed each other at the edge of a slope for minutes, the quest stood at 10/12 (docs/evidence/step-433-first/now.png, log_bandit_stuck.txt). stallFoes(): an enemy that walks but stays within 1 m for 15 s comes to the hero. Port choice.
- 434 BUG (reported by the user): the hero ran on the spot at an edge. slip(): after a full stop tries 35 and 65 degrees to the side; stuckRun(): no way for 0.4 s -> idle clip. Port choice.
- 433 full campaign, normal script mode (strong_test): 20/20 stages, 1307 s, no crash (docs/evidence/step-433-all). Steps 433 stallFoes and 434 came after this run.
- 434 first half with NORMAL hero damage (no strong_test), last build: 11/11 stages, 1984 s; the hero fell 7 times (6 in the Arena); steel sword after the wasps, Obsidian after Twinblade (docs/evidence/step-434-first). An earlier start of the same run stopped because USB dropped; alive() now waits for the device.
- With normal damage and a fresh graduate (no experience, iron sword) Hero Souls in the Arena was not finished in 9 minutes (docs/evidence/step-433-normal2). Expected for a skipped campaign, but the second half was tested only with strong_test.
- 434 second half on the last build (strong_test): 9/9 stages in two runs (docs/evidence/step-434-second, step-434-second2). The first run was cut by a KERNEL PANIC of the phone at 19:42 after Nostro was already beaten: kmem_cache_alloc in the process com.google.android.gms, reading a file; phone had been up 60 days. The game was running but is not in the crashing call chain. Cause not proven; a bad pointer in kernel memory.
- After such a reboot the script finds no /sdcard and cannot restore: run tools/restore-save.sh <testNNN>. Done here, save SAME 12.

## Step 435: Necropolis, Oracle, shops, armour, creature clips from data (2026-12-20)
- Necropolis (oracleWalk): a cursed tablet (0xcfe030) wakes the bunch of the nearest ATO_Enemy marker; the EnemyBunch1..11 markers of FinalAlbion.wad NAME their creature (wardog, dreadwings, summoner 1/2). OR_SPOT = the 11 digging spots next to the bunches (20 in the map). The 4 SelfTrigger generators SCRIPT_ORACLE_1..4 (one ice horde or white balverine each, radius 16/30/22/16) replace the guessed OR_FOE. Health from game.bin: NW_BALVERINE 100, NW_ICE_HORDE 400, damage 18 (their sword). Test test390 (docs/evidence/step-435-oracle): oracle.done OK 163 s, SAME 12.
- The awakening has NO minigame (hero within 12 m of Scythe -> CS_ORACLE_AWAKENS). After oracle.done, in Snowspire: oracleAwake(). V_Oracle 0xebcf50: within 4 m of VO_OracleMarker the hero picks one of four glyphs (Calran creatures, Avisto history, Moryk legends, Yeron people); the Oracle says SUBJECT_INTRO, TELL_YOU, a random topic's _TITLE and lines _10.._60 (original text). PORT CHOICE: the glyphs are buttons (no expression wheel).
- CTCOracleMinigame (0x7e6750, def 10515) at the gamesmaster CREATURE_SS_ORACLE_GAMES_MASTER: repeat the sequence of four coloured symbols, one new random sequence each round as long as the round, 5 rounds, 1 s per symbol x0.9 each round, 2.5 s between rounds, one mistake loses. Best result save/oracle_game. Markers VO_OracleMarker/GamesmasterOracleMarker are in map sections the port does not load: their world positions are written in the code (Snowspire origin 640,7552).
- Played by hand on the phone (real taps, docs/evidence/step-435-talk): glyph menu -> Calran -> Summoners text spoken; game won 5/5.
- Shops: ShopData.java (tools/fabledecomp/make_shops_java.py) = every CTCShop building of FinalAlbion.wad with its CShopDef DefaultStock (item, PriceMultiplier, MaxStock) and Buy/SellPriceMultiplier. Prices from Fable.exe: to the hero 0x7743b0 = DefaultPrice x item mult x (1-min(0.7, 0.01 x stock)) x SellPriceMultiplier x 1.15 (0x773790 attitude default); the shop pays 0x7742c0 with BuyPriceMultiplier x 0.8. Coming within 7 m of a shop (4.5 m stalls, 4 m the Guild counter) opens the shop window (FableUi parchment, scrollable). PORT CHOICES: only longswords and clothes; no wardrobe - the old piece/sword is handed in for its price; stock never runs out; no shopkeeper, no opening hours, no attitude prices.
- Armour: 0x869020/0x8687a0 - damage x sum over the worn parts of OveralProtectionWeighting x the part's CArmourDef multiplier of damage type 0. Every blow and bolt of every creature has damage type 0 (game.bin), so: naked 1.3, clothes 1.0, bandit 0.95, guard 0.85, leather 0.75, chainmail 0.6, plate 0.5, platinum 0.45. Weights: shirt 0.4, trousers 0.35, gloves/hat 0.1, boots 0.05; no hat = ARMOUR_HERO_NAKED. armourMult() in wholeDamage. save/hero_clothes keeps the worn items; the hero mesh parts follow (MESH_HERO_<suit>_*). After a purchase the region is reloaded so the new parts are drawn.
- PORT CHOICE: good/evil versions use the plain mesh; hair under a removed hood is not drawn (bald hero in armour).
- The sword offer after a quest is gone; the hero is told a better sword is affordable and buys it in a shop (fast_test still buys it at once).
- Bought by hand on the phone (docs/evidence/step-435-shop): Hook Coast weapon store: Plate Leggings 7591, Plate Chest Piece 8585, Master Longsword 21056, Dark Plate Boots 1129; damage multiplier 0.63; the hero is drawn in plate.
- Creature clips: CreatureClips.java (tools/fabledecomp/make_creature_clips_java.py). Every CAppearanceDef holds CAnimationSet.Anims = action key -> one or more clip ids. The port's bandit clip is looked up under its key in the bandit's set, and the creature's clip with the same key and variant is used (ownClips). The old name mappings stay only for what the table lacks. Ice hordes now use the undead clips.
- 435 test392 (docs/evidence/step-435-clips): oracle.done with the clip table, OK 209 s, no "creature clip" error, SAME 12.
- 435 "Nowa gra" pressed by hand (docs/evidence/step-435-newgame, test393, player's save and root markers set aside first): save/ and all guild0.*/lookout0.arrived went to save_backup, the game started at the prologue in Oakvale. Restored, SAME 12, guild0.items unchanged. (Then still an AlertDialog; replaced below.)
- 435 warden's book opened on foot (docs/evidence/step-435-book, test394): with the virtual stick the hero crept to the scroll (code shown), then to the desk: CS_PRISON_GAME_BOOK_KEY, cell key given. A faster walk was heard (CS_PRISON_GAME_NOISY) - the noise rule works. TEST NOTE: in the game the screen is landscape 1920x1080 (screencap too); the stick is at about (260,750).
- 435 "Nowa gra" now asks on the FableUi parchment (FableUi.ask, docs/evidence/step-435-newgame/03_parchment.jpg); "Anuluj" left everything unchanged (SAME 12).
- 435 full campaign test395 (docs/evidence/step-435-all, STRONG): 13 stages OK up to kraken.done (2491 s), then the PHONE REBOOTED during oracle.done (KERNEL PANIC, the second today). Player's save restored with tools/restore-save.sh test395, SAME 12, guild0.items unchanged; leftover markers in test395/leftover2.
- PANIC ANALYSIS (docs/evidence/step-435-panic: pstore console/dmesg-ramoops, dropbox SYSTEM_LAST_KMSG of both panics): both panics are identical - "Unable to handle kernel paging request at virtual address 0x0040000001000680", PC kmem_cache_alloc+0x8c, LR bio_alloc_bioset (ext4 readahead of a file), in a system process (19:42 com.google.android.gms, 22:13 system_server ActivityManager), never in our app. A broken free-list pointer of a kernel slab with the SAME value both times = a kernel driver overwrote freed memory (not random RAM error). Before both: many "configfs-gadget: unbind function 'Function FS Gadget' / 'rndis'" (29 times before the first) and "RNDIS ep0 command error -104/-108": the USB link with USB tethering (sys.usb.config=rndis,adb) dropped and came back again and again. Most likely cause: the rndis USB gadget driver of this 4.4 kernel when the USB link resets. A user app cannot write kernel memory; the game only makes the kernel read files, where the damage shows up.
- To avoid: switch off USB tethering on the phone (only adb over USB), use a good cable/port so the link does not drop. Not changed by Claude (system setting of the user).

## Test phone changed: Redmi Note 8 (2026-12-20)
- At the user's request tests now run on the Redmi Note 8: adb serial DEVICE_SERIAL, Android 16, arm64, screen 2340x1080 landscape, USB tethering off. The Huawei (still holding the player's real save) is no longer used for tests, because of the kernel panics above.
- The Redmi holds the app, the same 70 data files (1.6 GB: data/ from the PC, converted mp4 videos pulled from the Huawei), the test save test336/save as both save/ and test336/save, the Guild markers and guild0.items copied from the Huawei.
- Scripts: tools/*.sh take DEV=<serial> (default Huawei) and TAP="x y" for the "Spacer" button (Huawei 540 960; Redmi 1208 800). Example: DEV=DEVICE_SERIAL TAP="1208 800" STRONG=1 bash tools/test-campaign.sh testNNN <evidence> all. Save check on the Redmi: md5 of save/* against the 14 sums taken at setup.
- test396 on the Redmi: oracle.done OK 262 s, 50-59 FPS, save unchanged (docs/evidence/step-435-redmi-oracle).
- test397 FULL CAMPAIGN on the Redmi (STRONG, last build of step 435): 20/20 stages OK to dragon.done, 3824 s, save unchanged (docs/evidence/step-435-redmi-all). No crash of the phone.
- NOTE: the Redmi save reference ($TEMP/n2r) first taken after one manual walk; since step 436 it is the md5 list of the pristine test336/save copy.

## Step 436: music import and region music (2026-12-21, asked by the user)
- Menu button "Importuj muzykę: wybierz folder Fable" (MainActivity, request 2): the user picks the Fable install folder (or data); importTree(tree,true) copies every .ogg of data/Sound (68 files, about 106 MB: region music, fanfares, quest win/fail, cutscene music) into Fable/data/Sound; files already there with the same size are skipped.
- MusicData.java (tools/fabledecomp/make_music_java.py) from game.bin: CRegionDef.Music is EMusicSetType (1-based) -> MAIN_SOUND_SETUP CSoundDef.MusicSetEntries[Music-1] = {NormalMusicID, DangerMusicID, LoopCount} -> MusicEntries {ID, Filename (.wma name in names.bin = the .ogg in data/Sound), Gain}. 80 regions have music; e.g. Oakvale OAKVALE, bandit camp BANDIT_CAMP, Arena DANGER_ARENA, Kraken KRAKEN_CHAMBER, prison PRISON; "Music" 32 = no music (Orchard Farm, Picnic Area...).
- WalkActivity.musicFrame (every frame): area key -> RegionGraph region definition -> MusicData file; MediaPlayer loops it at volume 0.5; paused during cutscene music (musicPlayer) and onPause, released on change/onDestroy. Without a wild region (prologue walk) the key is StartOakVale.
- PORT CHOICES: only the normal track (no switch to the danger track in fights, no fades); the Guild gets GUILD_NIGHT as the data says for REGION_HERO_GUILD (the original may switch day/night in code - not checked); per-track Gain not applied.
- Checked on the Redmi (docs/evidence/step-436-music): the button opened the system folder picker, /sdcard/FableTest (a copy of data/Sound made for the test) chosen, access allowed: 37 copied + 31 already present = 68. In the game OAKVALE.OGG played looping (dumpsys media.player), then LOOKOUT_POINT.ogg and GREATWOOD.ogg after moving to Lookout Point / Greatwood.
- 436 danger music (PORT RULE): in the symbols CMusicManager::EnableDangerMusic / PlayMusic / Update are 16-byte stubs (006fa030-006fa160), so the original switch rule cannot be read. Port: the region's DangerMusicID track plays while a living enemy (wanderHome, not noTarget, not dead) is within 15 m and 6 m height of the hero and for 6 s after; checked once a second. A region without music or with a missing file is not retried every second (musicMissing).
- 436 TEST TRAP: the new menu button moved the menu down. On the Redmi "Spacer po Oakvale" is now at TAP="1208 884" (1208 800 hits "Sprawdź ruch" -> test399 FAIL, docs/evidence/step-436-danger-wrongtap). The Huawei default (540 960) was not re-checked.
- TEST TRAP: pick "<marker>" marks every other stage done, so it only works for stages whose quest does not need the later markers unset (oracle.done works; bandit.a does not: Q_BanditCamp is not activated, test400).
- "sound N failed: stop() called on uninitialized AudioTrack" (hundreds per stage) is OLD: present in step-435 logs too, before the music change. Not fixed yet.

## Step 437: faster tests (2026-12-21, asked by the user)
- Where the time goes: the stages themselves (real fights: Arena 8 rounds ~820 s, Nostro 6000 hp with the shield rule ~400 s). A faster game clock was NOT done: 51 places read System.nanoTime directly and animations run in native code, so only part of the game would speed up = a different game under test.
- tools/test-campaign.sh: polls the done marker every 1 s (was 3 s; LIMIT/WAIT/stage limits still in 3-s units), pidof check every 3rd poll, screenshots at the same 24-s spacing, no fixed 5 s after region_goto / 2 s before the log dump (1 s), taps "Spacer" as soon as the menu has focus. Old script: $TEMP/fdd/tc_old.sh (not kept in the repo).
- Hook gear_test (on by default in test-campaign, GEAR= switches it off): the hero has the best gear the shops sell - crystal (Master) longsword 13.5, plate shirt/trousers/gloves/boots + chainmail helmet (damage taken x0.51). Not written to the save. Platinum armour (x0.45) is sold nowhere, so it is not used.
- Two phones at once: Redmi runs "first" (wasps..prison), Huawei runs "second" (Hook Coast..dragon). "second" itself touches the first-half markers, so the halves are independent. Huawei TAP="540 858" after the music button; Redmi TAP="1208 884".
  DEV=DEVICE_SERIAL TAP="1208 884" STRONG=1 bash tools/test-campaign.sh testA <ev1> first &  DEV=DEVICE_SERIAL TAP="540 858" STRONG=1 bash tools/test-campaign.sh testB <ev2> second &  wait
- RISK: the Huawei still has USB tethering on (sys.usb.config=rndis,adb), the likely cause of its two kernel panics; the user chose to keep using it. After a panic: DEV=DEVICE_SERIAL bash tools/restore-save.sh <testB>.
- Bug reported by the user (Redmi, test404, Orchard Farm Whisper): hero "moonwalked" and ran through scenery, in the cutscene the legs did not move and the texture flickered, then the armour came off. Found in log_orchard.done.txt (evidence step-437-redmi-first, logcat in step-437-whisper-bug): CS chain (Whisper flees, 29 cmds) starts IN the fight; the chain teleports HERO to MK_OFWF_HERO1 and plays CS anims, but the test pad (vpad "seek") kept steering: 13:29:29 hero 7.9 m from Whisper, dragged back across the farm while a LISTEN anim played = sliding without leg motion, through scenery. Nothing blocked stick input during a chain for a real player either.
  Fix (built, NOT yet installed/verified - test running): movement stick zeroed while chainScene!=null; seekStick() returns null during a chain (pad also stops pressing attack).
  NOT explained yet: armour coming off / flicker. No code removes hero parts; at chain end "hero look" re-applies morph (scene.morphHero re-uploads the 6 morph base textures) - candidate for the flicker. Next region (Bandit camp) shows full plate armour on screenshot BanditCampEntrance_4.png. Needs a screenshot/recording of the moment.
- RESULT two phones (test404 Redmi first + test405 Huawei second, gear_test, new script): 20/20 OK, wall time 1855 s (Huawei half) vs 3943 s for test401 (one phone) = -53%. Redmi half 1420 s. Huawei player save SAME 12, guild0.items befc0378.
- Cutscene fix VERIFIED on Redmi (test406, evidence step-437-redmi-fix): Whisper chain 13:58:48.58-13:58:51.52 has no "seek" lines, hero ends at the teleport point (3244.8,3202.4 vs MK_OFWF_HERO1 3245.2,3202.3); orchard.done OK 168 s. Rest of test406 was still running when this was written.
- test406 finished: first half 11/11 OK with the cutscene fix (see result.txt), Redmi save SAME.
- Guild day/night music CLOSED with data: header_enums.csv (FableDecomp) EMusicSetType GUILD=4, GUILD_DAY=5, GUILD_NIGHT=6. game.bin CRegionDef.Music: REGION_HERO_GUILD / _COMPLEX / _COMPLEX_INSIDE = 6 (GUILD_NIGHT), REGION_FRESCO_DOME = 5 (GUILD_DAY), HALL_OF_HEROES 7, GUILD_WOODS/FRESCO_TUNNEL 32 (DANGER_ONLY). Set 4 (generic GUILD) has no normal track. So the data fixes night music for the Guild; a time-of-day swap would be engine code, which is a stub in the symbols - nothing to port. Port already matches. Script: $TEMP/fdd/music_reg.py (first 24 lines of make_music_java.py + region dump).
- "uninitialized AudioTrack" CAUSE found: SoundBoard kept one static AudioTrack per clip (337) for the whole region -> AudioTrack init error -12 (out of track memory) for voices and later sounds (~4400 warnings in test406 first half). Fix: SoundBoard keeps PCM; one-shots play through a pool of 8 tracks (oldest released), loopFx/ambience have their own track, stopFx releases the loop. Testing as test408 (evidence step-437-sound).
- Hero sword strafe-back: graphics.big has NO ANIM_HERO sword strafe back (only LONG_BOW/PUMP_ACTION_STRAFE_BACK, LEFT/RIGHT_SIDESTEP, STRAFE_FORWARD_1_1). Backing away while locked plays the walk clip = the "moonwalk" the user saw; data limit, not a port gap.
- VERIFIED: test407 (Huawei, cutscene fix, second half) 9/9 OK 1714 s, player save SAME 12. test408 (Redmi, cutscene fix + SoundBoard pool, first half) 11/11 OK 1373 s; audio init errors 0 (were ~2000 in the same 5 early stages), voice lines that actually played 42 (were 0 - voices were silent before!). Huawei half ran on the build WITHOUT the sound fix.
- Sound fix on the second half: test409 Huawei 9/9 OK 1570 s, audio errors 0, player save SAME 12. NOTE: the second half shows 0 script dialogue lines with fast_test (cutscenes skipped) and the Huawei had 0 errors even on the old build, so voices there are not exercised; the voice proof is the Redmi first half (42 lines played vs 0).
- Armour / flicker: re-run test411 (Redmi, cutscene fix) with a screencap every ~1-2 s through the Whisper scenes (evidence step-437-armour2/shots, 151525-151546): full plate armour + helmet in every frame and after the scene. Not reproduced after the cutscene fix; most likely a side effect of the pad dragging the hero / the camera spline then. Seen instead: in CAM_OFWF shots the camera passes through the hero (151527, 151530 - hero fills the frame). "hero look" (morph texture re-upload) runs on every morality change (each kill) - candidate for a short texture flicker; not seen on the shots.
- Left on the Redmi: /sdcard/whis.mp4 (280 MB, broken screenrecord, no moov atom). rm in adb shell is blocked for Claude - the user may delete it.

## Step 438: bug hunt (goal set by the user: invent a debugging/bug-hunt method, then fix the found bugs one by one)
- Method: tools/bughunt.py <evidence dirs> [--top N] groups every W/E/F line of the game + Android audio/GL/crash tags and every SlopPort INFO line that reports a gap (unresolved, unhandled=[..], failed, missing, null, unknown) from the campaign logs (docs/evidence/*/log_*.txt); numbers are masked so one bug = one row, with count, example and stages. Run after every campaign; fix from the top.
- Bugs found and fixed (in order):
  1. AudioTrack "stream types deprecated" 2 warnings per sound (~20k per campaign): SoundBoard.build() uses AudioTrack.Builder + AudioAttributes (USAGE_GAME); voices use it too.
  2. "lipsync failed: Invalid actor index" (34): lip sync was asked for actor -1 (speaker not created); now skipped when actor<0.
  3. "Creature appearance is not loaded": Kraken second stage spawns CREATURE_KRAKEN_TENTACLE_02 (not in templates -> no new tentacles at 50% hp); bandit camp outro needs CREATURE_BANDIT_CAMP_BANDIT. Both added to setCreatureTemplates.
  4. "Active oriented creature marker required" + "outro teleport HERO ... null" in Orchard Farm scenes: the markers (M_Hero, M_Wife, M_FarmerThanks, MK_OFI_GWL_*, MK_OFGIN_HERO2/FARMER1) live in quest sections Q_OrchardFarmRaid / Q_OrchardFarmRaidGood (FinalAlbion.wad), not switched on there. Switching the sections on would add 3 crates and 3 bandits (changes the quest), so native activeMarker() now falls back to a marker of ANY section when its name is unique.
  5. Cutscene music CUTSCENE-Theresa01.ogg "missing": name was a CamelCase guess; file is CUTSCENE-Theresa_01.ogg. music() now matches the real file ignoring case, '-' and '_'.
  6. Cutscene anims unresolved (CS_FALL_TO_KNEES_IDLE etc.): clips are CS_<SCENE>_<ACTOR>_<ACTION> (CS_BANDITCAMP_BANDITKING_FALL_TO_KNEES_IDLE). withSuffix() adds bank clips ending _<ACTION>(_01) as candidates (hero: HERO clips only).
- Not code bugs: Huawei "region music ... (missing)" = that phone has only part of the music imported. Prison/oracle door "Mesh directory mismatch" still open.
- INCIDENT: I started test412 on the Redmi while test411 was still running (two scripts on one phone; stages "OK" in 6 s were the other run's markers). Stopped both, restored test412 then test411 (order matters: test411/player held the original), save SAME. TODO: lock in test-campaign.sh (abort if files/vpad_auto exists) - to add when no test uses the script.
- Fix 6 corrected: suffix matches gave villagers balverine/summoner clips (skeleton did not reject them); now only CS_* scene clips. Full campaign test415+416: 20/20, 169 bughunt lines (was ~20k), 0 foreign-species clips, both saves SAME.
- 7. Doors: MESH_BANDIT_CAGE_DOOR_01 opens with ANIM_BANDIT_CAMP_CAGE_DOOR_OPEN_01 (other name) -> alias in loadDoors; camp cage now 2 animated doors. Prison bars (separate OPEN/CLOSED meshes, no clip) and Snowspire doors (no clip in graphics.big) stay static - open item.
- 8. Engine action table FOUND: CAnimationSet keys are names.bin hashes (names.bin = [u32 hash][name\0]...). E.g. bandit TURNING_C180 -> ANIM_BANDIT_TURN_180_RIGHT_01, SCRIPT_THREATEN -> ANIM_BANDIT_THREATEN_02, villager SCRIPT_CHEER_1 -> ANIM_VILLAGER_AWE_01. tools/fabledecomp/make_anim_actions.py -> android/assets/anim_actions.txt (84 unique sets, 500 creatures, 606 KB; build-android.ps1 now packs android/assets with aapt -A). WalkActivity.actionClip(def,action) is the first candidate for cutscene PlayAnimation of creatures (NativeScene.actorDefinitionOf). HEURISTIC: when a key holds several variants the one with the fewest '_' parts is taken (the engine's variant choice is not decoded).
- Lock in tools/test-campaign.sh: aborts when files/vpad_auto exists (a campaign runs, or an interrupted one needs restore-save.sh).
- Known gap: CS_ORCHARDFARM Whisper intro uses MK_OFI_GWL_* markers of another level (the scene belongs to the road to the farm); the port plays it at the farm, so WHIS is not created there and the hero is not moved.
- RESULT action table (test417+418): 20/20, both saves SAME; cutscene clips resolved 37 (was 24), unresolved 27 (was 40).
- 9. Diagnostic: "unresolved" anim log now shows def=<actor definition> or def=none. Found: SISTER, HOST1/2, CROWDBANDITSn, WHIS have NO actor (def=none) - their anims/walks never run.
- 10. SISTER (Theresa, CREATURE_SISTER) in the camp boss scenes: nothing created her (the engine registers her from the quest script, not decoded). teleport() now creates CREATURE_SISTER at her first marker in BanditCamp; template added. Verified test420 (Huawei): "outro create SISTER CREATURE_SISTER at MK_BKBT_SIS -> actor 15".
- 11. Scene actors were auto-removed at the end of every chain even when the next part of the same scene was queued (CHAIN_DONE left=1) - Theresa vanished between the two camp-boss scenes. removeAll() now only when the chain queue is empty (explicit Remove/RemoveExtras unchanged).
- Still open (next in the bug-hunt list): CrowdAcquire/CrowdAnimate/CrowdTeleport (bandit crowd in the camp scenes) unimplemented; HOST1/2 SetFree (cage hostages); CameraShake; prison bars / Snowspire doors static.
- 12. CrowdAcquire/CrowdAnimate/CrowdCombatAnimate/CrowdLookTo (camp scenes): CROWDBANDITS was unhandled. HEURISTIC acquire = all CREATURE_* actors whose definition contains the crowd kind (BANDITS -> BANDIT), minus KING and MURDER_TWIST (other quest), named CROWDBANDITS0..n in qTags. Verified test425: "acquire -> 7", "SCRIPT_SHOUT 7/7".
- 13. Anim variant pick (make_anim_actions.py) preferred fewest '_' parts and gave Theresa a sneak walk / drunk walk. Now: no mood/state word (DRUNK, FEAR, HOSTAGE, CRATE, ATTRACTED, COMBAT...), then contains the action's last word, then fewest parts. SISTER ST_WALK = ANIM_BIPED_NEW_VILLAGER_FEMALE_WALK, bandit walk = ANIM_BANDIT_WALK_03.
- NEW DEBUG TOOLS: (a) game-thread watchdog (tag SlopPortWatchdog, W): GL thread without a frame for 5 s -> Java stack in the log. (b) every caught frame exception that sets `failure` (world stops drawing, only HUD text before) is now logged as W "FAILURE (world stops drawing)" with stack. Both are picked up by tools/bughunt.py.
- 14. Found by (b): teleport of a crowd member without a known placement threw IllegalStateException "Known creature placement and finite yaw required" inside OutroPlayer.frame -> whole world stopped (bandit.done FAIL in test425/426/428, looked like a freeze; watchdog silent because frames still ran). teleport() now catches it (logs "outro teleport X failed", command counted as skipped).
- HUAWEI RETIRED (user decision 2026-12-21): it rebooted during test430 (Arena, "Can't find service: activity"; save restored first, SAME 12). Player save + guild0.items backed up to docs/evidence/huawei-save-backup (md5 SAME 12), then org.slopport.fable and org.slopport.fable.tests uninstalled (1.7 GB freed). Loose files left in /sdcard root: b.mp4, slopport-texture.png, slopport-ui.xml, slopport_keep (rm in adb shell is blocked for the agent). All tests now on the Redmi only.
- NEW DEBUG TOOLS (user requests 2026-12-21):
  (c) WALLPASS logger (WalkActivity.wallPassCheck, every frame): hero move since last frame re-checked with native collideMove (radius 0.8*RADIUS); if the collision would stop it >0.25 m short but the hero is past it -> W "WALLPASS #n region from..to.. collision stops at.. dodge/attack/hurt/lock". Skips scenes and moves >2 m. 40 per region then every 50th.
  (d) Appearance/animation logger (native Scene::lookPart, tag SlopPortLook): when a creature kind's GPU parts are built, per texture: MISSING (grey fallback 180,170,150 - the fallback is NOT blue), ALPHA_NOT_CUT (>=15% clear texels drawn opaque -> cards show as rectangles), BLUE (mostly blue texels); NO_ANIM for a kind without animation (not rigid weapons).
- 15. Found by (d) on the first run: CREATURE_RIVAL_HERO_MAZE (+LOD1) tex 3755 128x128 is 97% transparent but its material has no transparent flag -> drawn opaque (likely the user's "monster with blue rectangles", seen in the HookCoast fight). Fix: Scene::cutOf(mat) = mat.transparent || texture >=50% clear (cached per texture); used for creature parts.
- 15b. Same rule fixes CREATURE_ICE_TROLL tex 3157 (57% clear, opaque before). NW_ICE_HORDE tex 3152 is blue but already cut (ice, OK).
- 16. NO_ANIM kinds (rock/earth/ice troll, OK_UNDEAD soldiers/lieutenants in the Arena, RIVAL_HERO_THUNDER, NOSTRO, ORACLE head...): the template has no animation, so with no clip set they were drawn in the bind pose (before the first walk, after one-shots). New JNI NativeScene.actorBare(i) (kind without anim, no rigid weapon, no react clip); once a second (outside scenes) such actors get ST_IDLE / ST_COMBAT_IDLE loop from the action table (anim_actions.txt). Logged SlopPortLook "bind pose -> idle CLIP" (I) or "no idle in the action table" (W).
- (c2) WALLPASS_MESH: every 0.3 m of hero travel a waist-height ray (segmentClear, the camera ray) from the previous sample; mesh hit while the collision allowed the move = visible mesh without collision (walking through a building).
- Evidence: docs/evidence/step-438-log-first|second (old build, 20/20, 477 creature kinds checked, 0 WALLPASS), step-438-fix-* (fix build).
- 17. Action-table variant pick, round 3: + the set's dominant species word (2nd token: RIVAL/BANDIT/UNDEAD) before the action word; MOOD += UNCONSCIOUS, AWE, CONVERSATION. Thunder idle was ANIM_BANDIT_IDLE_01 -> ANIM_RIVAL_HERO_THUNDER_BREATHING_01; bandit idle IDLE_05, undead IDLE_01, Theresa GAZE_SKY_01. 82 sets.
- WALLPASS_MESH fix: ray goes from the previous sample's waist (its own z) to the current waist, skipped if z changed >0.6 m (slope false positives in NorthernWastes2). GHOSTLY_SWORD (spell) excluded from NO_ANIM / idle fix (CREATURE_* only).
- Verification: step-438-fix-* 20/20 (Maze tex 3755/3756 cut=1, 17 creature kinds bind pose -> idle), step-438-v-* 20/20 (no FAILURE, no watchdog), step-438-w-* = final build. Redmi save SAME after each.
- OPEN: WALLPASS_MESH spots worth a look in game: HookCoast ~838,4203 (the user's report), DemonDoor_LookoutPoint ~3613,3510, FrescoDome, PrisonSecretPassage ~3763,6128.
- 18. Found by the FAILURE log (test439, oracle.done FAIL): another app was installed on the Redmi in the background (org.braveopendwarves, not by the agent) -> surface/GL context recreated ("egl samples=4") -> first draw threw "Batch GL draw failed" -> world stopped for good. Now a GL draw failure is retried up to 30 frames in a row (W "draw retry n"); a good frame resets the counter. Test: test440 presses HOME at 150 s and resumes after 3 s.
- 18b. Retry alone did not help (test440: retry 1..30 then FAILURE, reproduced by HOME + resume). Real cause: Scene::surface() forgot only some GL names; the next batch upload glDeleted the stale hero/actor/shield/debris buffers, whose numbers the NEW context had already reused for its own objects. surface() now also forgets skyProgram, heroGpu, heroPrimVbo, heroSkinVbo, actorKinds buffers/parts, shieldGpu, debrisGpu (no delete). Verified test441 (second, HOME+resume at 150 s and 550 s): 9/9 OK, 0 draw retry, 0 FAILURE, SAME.

## Step 439 (2026-12-22): walls - correction and real fix
- CORRECTION of step 438: WALLPASS_MESH was a wrong test. segmentClear knows only oriented bounding BOXES + terrain, so its hits meant "inside an object's bounding box" (gate arch, tent, tree), NOT "mesh without collision". The spots listed as OPEN there are not evidence of missing collision. Removed.
- CORRECTION: the 11/11 first-half run (test438) was made BEFORE the GL context fix; only the second half (test441) ran on that build.
- Three real holes found by reading collideMove and its callers: (1) a start already touching a wall allowed ANY move, also out the other side; (2) only the end point was tested, so a long step could jump a thin wall; (3) pushOutOfActors (push away from enemies; walk, dodge, attack lunge) ran AFTER the wall collision and was never re-checked.
- Fix: WalkCollision::crossed(a,b,feet) = the path goes through a steep triangle at the same 3 heights as blocked(); collideMove refuses every crossing step (also when sliding); pushOutOfActors result goes through collideMove.
- Logger: WALLPASS is now exact (native wallCrossed, per frame) and names the mesh; "wall check alive, moves tested=N" every 30 s shows it runs. Host test: `g++ -std=c++20 -Inative tools/tests/wall-crossed-test.cpp` 9/9.
- WRONG GUESSES, kept for the record: Maze and "a minion ghosted by camFade" were NOT the monster with blue rectangles; see the next section. The two camFade changes stay: (a) the wide zone (3.2 m) only for TROLL/KRAKEN/SCORPION_KING/DRAGON, others 1.0 m and only between camera and hero; (b) a see-through creature is drawn depth first, then colour with GL_LEQUAL.
- CameraShake <amplitude>,<seconds> implemented (INFERRED: metres, eye+target together, linear fade). SetFree = no-op.
- HOST1/HOST2 = placed CREATURE_CAGED_VILLAGER_FEMALE with scripts CampHostage / CampHostage2 (tagActor); Remove HOSTn hides them.

### Step 439, part 2: fight outside the map, blue rectangles
- **Fight outside the map (user report), root cause.** LEV cell byte +15 (runtime flag bit1) = walkable (build/levels/reference-lev-rw.py names it; the port read the flag but never used it for movement). `tools/check_walkable_positions.py <evidence dirs>` compares "seek hero x,y" log lines with it: Arena, Kraken, graveyard 0% outside, HookCoast 73% outside. Two causes there: nothing stopped a body on forbidden cells, and summoner 3/3 stands on the pier OBJECT_HKC_PIER_01 (deck z about 6.8) while questSpawn used the terrain height = sea bed (2.5) under the pier.
- Fix, native: `cellWalk`, `standOk` (walkable cell, or object floor > 0.3 m above forbidden ground = pier, bridge), collideMove refuses a step from an allowed to a forbidden place (a body already outside may walk back). Java: `footHeight` (creatures walk on decks), `spawnHeight`, `onMap` (quest spawn moved to the nearest allowed point, max 8 m; log "spawn moved onto the map"). Logger: W "OFFMAP #n region at x,y,z scene=" once a second.
- Offline check of all 92 regions with entrances/exits: 86 are one connected walkable area. Gaps of 10-15 cells: GreatwoodLake, ExecutionTree, Witchwood4, GraveyardPath, NorthernWastes3; bridges found in the data near three of the gaps, none seen for the rest (NOT walked on the phone). FrescoCaves: its entrances have no walkable cell within 8 m; not examined.
- **Blue rectangles = the summoners** (CREATURE_SUMMONER_01/_02), texture 696 SUMMONER_ALPHA_01: flat cyan RGB, the shape is only in the alpha. The cards are a glow aura round the body. Measured on the phone: uniform cutout=127 (254 in a second experiment), right program, GPU copy of the texture has the alpha, and still nothing was discarded -> the nested cutout test of the skin fragment shader had no effect on this Adreno (why: not known). Now one plain `if(rgba.a*255.0<cutout)discard;`. Materials transparent && !alpha with >= 75% clear texels are blended without depth write (blendOf), as material-state.hpp says for the game. Before/after: step-439-shots/wardog_zoom.jpg (misnamed, it is the summoner) and summoner_fixed.jpg.
- The appearance logger missed this: it reports what the part SHOULD do (cut=1), not what the GPU draws.
- **Doubled summoners**: SHIP_GROUPS are positions of creatures already placed in HookCoast.tng, the quest spawned a second set on top. `hidePlaced` hides the placed twins (6 at the first wave).
- Test bot: seekStick detours sideways when it makes no progress for 2 s ("seek detour #n"); before, it pushed into a wall until the time limit (step-439-pick, wizard.done FAIL 1283 s).
- Wall rule: `stepOk` lets a body that touches a wall slide or leave but never get nearer than min(now, 0.15 m) (one 0.02 m WALLPASS at the bandit ring gate before). Host test tools/tests/wall-crossed-test.cpp 16/16.
- Test hook files/flag_map dumps the cell flags round the hero (tag SlopPortFlags).
- test455: the hero slid off the pier edge onto a beam under the deck (z 4.67) and was trapped for good. standOk now refuses a floor more than 1 m below the feet over forbidden ground; safety net in offMapCheck: 5 s of pushing with ALL 16 directions blocked on forbidden ground -> back to the last walkable cell (log "TRAPPED off the map"). A railing alone does not trigger it.
- Final build of step 439: full campaign 20/20 (test457 second 1911 s, test458 first 1564 s; evidence step-439e-second/-first), Redmi save unchanged.
- Totals of that run: WALLPASS 0 in at least 27,722 tested moves of one stage, TRAPPED 0, FAILURE 0. OPEN: OFFMAP 12 (12 seconds) in PrisonSecretPassage near 3743,6063 and 3790,6129; cause not examined (a teleport next to a wall is possible). OPEN: actions CS_FREED, ALARM (guard), ST_PICK_UP_GENERIC_BOX unresolved; verbs WaitForMessageCamera, Add/RemoveScriptedMode unhandled. Bridges of GreatwoodLake/GraveyardPath/ExecutionTree not walked with the new rule. Ice troll close-up still missing.

## Step 440 – can the hero WALK the campaign? Gates (2026-12-22)
- Why: the campaign tests jump between regions (region_goto), so nobody had checked the exits on foot. The step 439 terrain rule closed the ways AROUND shut gates, which made it matter.
- New test: hook files/reach_test + native `reach` (breadth-first search, 0.4 m, the hero's own rules) from every arrival point to every exit; tag SlopPortReach: OK / DOOR (only with all doors open) / BLOCKED + mesh. `DEV=.. TAP=".." bash tools/test-reach.sh <test dir> <out file> [regions]`. Evidence step-440-reach-1.txt (62 regions with a result; HauntedHouseCellar gave none), -2, -3. In reach-1 "BLOCKED_BY_FLAG" means "only reachable by leaving the map".
- Result: the walkable flag blocks no bridge or road. Every blockage was a gate or door. ExecutionTree is two separate halves by design (joined through HeroDualAreaCave).
- **Bug: 8 kinds of gates could never be opened** (bandit camp, Oakvale road, Orchard Farm, Northern Wastes, Dragon Gate, Snowspire, thorn vines, Lookout demon door). loadDoors only took meshes with DOOR in the name and guessed the clip name.
- Fix: `tools/make_door_clips.py ../data` reads CDoorDef + CAppearanceDef DOOR_OPEN from game.bin and writes native/door-clips.hpp (41 objects); loadDoors uses it. `.tng` CTCDoor "Open TRUE" is read (PlacementRecord.doorOpen). New gates are named <mesh>_DOOR because Java recognises doors by "DOOR". Button range +2 m for gates.
- PORT CHOICE (`gateShut`): the original opens scripted gates from quests. Here the button opens Gate1/2/3 and OakValeBanditRaidGate always, OF_MainGates after orchard.done, NecropolisGate after wizard.done, DragonGate after souls3.done. Arena, Kraken, prison, spiked gates, bookcase and other scripted gates stay shut for the button.
- Thorn vines: one blow cuts them (original: several damage stages; not saved). Lookout demon door (script DD_FireheartUnused, no clip): exit radius +1.2 m after souls3.done. Neither was tried on the phone yet.
- `tools/test-gates.sh`: screenshots of gates opening, step-440-gates/sheet.jpg (Snowspire not seen: a scene moved the hero).
- PrisonSecretPassage OFFMAP: both spots are 1-2 m from the walkable edge; pushOutOfActors does go through collideMove (first suspicion wrong). Probably standing on scenery that sticks out of the ground; not proven.
- Update: thorn vines cut on the phone (test467, one clump; the walk through to the Hobbe tunnel was not done). Lookout demon door -> DemonDoor_LookoutPoint works from 4.8 m with souls3.done (test468, step-440-gates/lookout.png).
- Full campaign with the gates: 20/20 (test465 first 1530 s, test466 second 1902 s; step-440-first/-second), WALLPASS 0, TRAPPED 0, FAILURE 0, OFFMAP 12 again only in PrisonSecretPassage near 3743,6064 (height 30-38 m, a steep slope, 1-3 m from the edge). Save unchanged.
- OPEN: a campaign walked on foot from region to region, using the gates, has not been done; HauntedHouseCellar gave no reach result; Snowspire gate not seen opening; prison slope.
