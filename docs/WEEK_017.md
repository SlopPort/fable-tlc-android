# Tydzień 17 — UV i materiały

Status: W TRAKCIE. Działają podglądy diffuse, cutout, transparentnych okien i monety z odbiciami oraz fading.
Scena stosuje tabelę oświetlenia do odbić przy jawnie stałej kolumnie podglądu; wybór czasu i kanału świata pozostaje otwarty.
Dalsze warianty materiałów pozostają otwarte. Cel całej roadmapy jest aktywny.

## Porównanie pixel shadera DP3 bump — 2026-11-24

Dodano moduł fragment shadera GLES `native/bump-shader.hpp` oraz odizolowaną próbę GPU. Moduł odtwarza ograniczony iloczyn skalarny wektorów zakodowanych w RGB, jego kwadrat, mnożenie przez próbkę cienia i połączenie kolorów ambient/direct. Obsługuje dwa warianty końcowego czynnika RGB. Nie jest jeszcze podłączony do materiału sceny; próba dostarcza własne, stałe wejścia zamiast pełnego vertex shadera i oświetlenia świata.

`python tools/verify_bump_shader.py` wykonuje oryginalne PSHADER_TEXTURE_DIFFUSE_DP3_BUMP_FOG_SHADOW (140 B) i OUTPUT_FACTOR (156 B) na Windows D3D9 HAL. Pełne hashe kodu są sprawdzane przed wykonaniem. Korpus1024 prób obejmuje8 mapowanych wektorów normalnych,8 zakodowanych kierunków światła,4 wartości RGB cienia i drawAlpha255/128 dla obu wariantów. Wszystkie tekstury są własne1×1, filtr punktowy, pełne textureAlpha; blending/cutout/fog wyłączone. Niezależne obliczenie CPU daje dokładnie te same kanały co oryginał PC we wszystkich przypadkach.

Na obu ABI Huawei:1022/1024 wyników dokładnych,2 z różnicą najwyżej1 na kanał, bez przekroczeń uprzedniej tolerancji1. Próba zachowuje wiązania samplerów1/3 i dotychczasowy stan GL; istniejące sceny oraz odzyskanie kontekstu przechodzą kontrole, a obraz czerwonej monety pozostaje CRC32 eeff8254. Pełne testy obu ABI, Pillow/replay i30 Python przeszły; przywrócono ARM64. APK SHA256:4f2ca2e12404fb762f3281cc4c5a2cb050a8189ecc601e44848e4f83865ce511. Dowody: evidence/week-017-bump-pixel-oracle.json oraz evidence/week-017-bump-shader-{device,textures,replay,summary}.json.

Nie odebrano jeszcze transformacji ramy stycznej w vertex shaderze, rzeczywistych wejść oświetlenia, powiązania materiału ani projekcji/filtrowania mapy cienia. Próba nie sprawdza bump cutout/blending ani mipmap. Główny renderer nadal odrzuca ten nieukończony materiał. Etap17 pozostaje W TRAKCIE. Dalsze prace mogą obejmować rozmieszczenie instancji z etapu18 przy zachowaniu otwartej listy braków materiałów i zależności od oświetlenia świata; nie oznacza to odbioru etapu17.

## Styczne powierzchni dla materiału bump — 2026-11-24

Oryginalny konstruktor strumienia0x00A90560 wiąże flagę2 ze styczną w slocie3: przy fladze kompresji4 wybiera typ11 (short4), bez niej typ3 (float4). Oryginalna stała0x0129EF88 ma wartość1/32768. Pierwsza rekonstrukcja używająca32767 nie przeszła porównania i została poprawiona przed budową APK. Znak W jest zachowywany bez normalizacji: -32768 daje dokładne-1, a32767 daje0.999969482421875.

Rozszerzony ograniczony helper wykonuje oryginalny ConvertFrom dla146 rekordów złotej monety i65536 własnych rekordów (pełny zakres short w pierwszych dwóch kanałach oraz skrajne wartości w pozostałych). Wszystkie65682 float4 są dokładnie zgodne z odtworzoną konwersją. Oddzielnie3417 normalnych pięciu modeli porównano z oryginałem. Powtórzenie normalnych na końcowym pliku helpera wiąże wynik z właściwym SHA256 tego pliku.

Parser C++ zachowuje styczne float4, sprawdza zakres w strumieniu, skończoność i granice wartości. JNI udostępnia je wraz z liczbami stycznych poszczególnych prymitywów; brak strumienia daje pustą tablicę. Własny trójkąt float4 potwierdza kolejność i znak W, a NaN/Inf/wartość2 są odrzucane. Testy obu ABI Huawei: po50705 kontroli pięciu modeli, w tym MESH_TG_COIN_GOLD_01 (146 wierzchołków,288 dekodowanych trójkątów), z dokładnym SHA256 wszystkich pozycji, indeksów, UV, routingu, normalnych i146 stycznych. Nie jest to odbiór rysowania złotej monety.

Audyt trzech shaderów wskazuje, że ścieżka DP3 używa ramy normalna/styczna/znakW i kwadratu ograniczonego iloczynu skalarnego, następnie próbki cienia. To analiza instrukcji, bez nowego porównania GPU tego shadera. Dowód: evidence/week-017-bump-inputs.json. Dane oryginalnych shaderów pozostają poza APK.

Pełne kontrole obu ABI, Pillow/replay i30 Python przeszły; przywrócono ARM64. Końcowe hashe geometrii i konwersji są identyczne z referencją zapakowaną do wykonanego testu urządzenia. APK SHA256:696c78f0a50723d15efe0cf3f7b3389dca7fc192c607822cc1cd00931e0b92f2. Dowody: evidence/week-017-tangent-{device,textures,replay,reference,summary}.json. Styczne nie są jeszcze przesyłane do VBO; shader bump i pełne cienie pozostają do wdrożenia. Etap17 i cel1–208 nadal aktywne.

## Natywny selektor materiału i powiązanie ścieżek cieni — 2026-11-24

`native/material-mode.hpp` odtwarza wybór trybu z pełnego uint32 features i osobnych flag wykonania. Walidacja zwykłego materiału reflection korzysta z tej wspólnej reguły (tryb7 przy jawnych flagach podglądu0), zamiast oddzielnego porównania features z5. Nowy ograniczony JNI udostępnia porcję par do kontroli zgodności. Na obu ABI Huawei wszystkie2560 wyniki są dokładnie zgodne z wykonanym oryginalnym blokiem PC, w tym bit31; cztery błędne wejścia odrzucono. Nie włączono nieobsługiwanych trybów GPU ani map bump.

Audyt `python tools/audit_shadow_material_modes.py` wiąże flagę0x200 z warunkiem kwalifikacji obiektu oraz bajtem włączenia managera; dodatkowa0x10 zależy od stanu managera oświetlenia+0x4694 równego2. Dla sprawdzonych początkowych aliasów tryb11 wybiera DP3_BUMP_FOG_SHADOW lub OUTPUT_FACTOR i ustawia cień na etapie3. Tryb13 wiąże reflection na samplerze1, wybiera ENV_FOG_SHADOW, ustawia cień na etapie2 oraz dodatkowe światło. Te flagi nie są prostym włączeniem ENV_BUMP. Nie zbadano wyczerpująco późniejszych zmian aliasów, pełnego wyliczania kwalifikacji obiektów ani wszystkich przebiegów materiału. Dowód: evidence/week-017-shadow-material-modes.json.

Pełne testy obu ABI, niezależne tekstury Pillow, replay i30 Python przeszły. CRC32 obrazu monety pozostaje eeff8254; przywrócono ARM64. APK SHA256:2d68b2dee163b62ed784150ae857f1dcc41b9d5f3432c0aa751e269926edcdce. Dowody: evidence/week-017-material-mode-native-{device,textures,replay,summary}.json. To odbiór selektora i zachowania dotychczasowych podglądów, bez odbioru renderowania bump/cieni. Etap17 oraz pełny cel1–208 pozostają aktywne.

## Wybór ścieżki materiału bump — 2026-11-24

Dodano powtarzalny `python tools/verify_material_modes.py` oraz ograniczony helper x86. Helper sprawdza pełny SHA256 pliku użytkownika, kopiuje wyłącznie zamknięty blok 111 bajtów selektora 0x00BA17BE–0x00BA182D do prywatnej strony RX i dołącza własny return. Wejściowe rekordy oraz canary pozostają niezmienione; nie uruchamia się całej gry. Kontrola statyczna odrzuca zewnętrzne skoki i wywołania w tym bloku. Wszystkie 2560 obserwacji oryginału dokładnie zgadzają się z niezależną regułą: maski 0–255 z/bez bit31, pięć wariantów flag wykonania.

Dla feature7 wyniki to tryb8 przy flags0/0x10, tryb11 przy0x200 i tryb13 przy0x210/0xffffffff. Zweryfikowano skok trybu8 i jego powiązanie z PSHADER_TEXTURE_DIFFUSE_FOG (wrapper0xfc, zasób0x100). Oddzielne ładowanie PSHADER_TEXTURE_DIFFUSE_ENV_BUMP_FOG zapisuje zasób0x110, lecz nie dowodzi użycia tego shadera dla złotej monety. Nie należy wdrażać tego wyboru wyłącznie na podstawie nazwy mapy lub feature7.

MAIN26/3941/3942 mają format31 (DXT1); mapa bump3941 ma256×256, diffuse3942 również256×256, reflection26 ma256×128. Sam odczyt metadanych nie rozstrzyga późniejszej konwersji i interpretacji kanałów. Następny krok to powiązanie rzeczywistych warunków flag wykonania z odpowiednim przebiegiem renderowania, a potem weryfikacja macierzy i próbkowania bump. Renderer nadal jawnie odrzuca tę nieobsługiwaną mapę.

Dowód: evidence/week-017-material-mode-oracle.json; oryginalne bajty i deasemblacja pozostają tylko w ignorowanym build. 30 testów Python przeszło. APK nie zmieniono (9d6d92d50d8592673835b2fb293a9f61656e8c22f9f76dd9f59114011c1e183e), nie wykonano nowego odbioru Huawei. Etap17 pozostaje W TRAKCIE, pełny cel1–208 aktywny.

## Próbkowanie mapy odbić — 2026-11-24

Rozszerzono oryginalny helper Windows i natywną próbę GLES o 48 przypadków z własnymi, asymetrycznymi teksturami 4×4. Dwie mapy mają niezależne współrzędne; Android wylicza współrzędne reflection z normalnej przez produkcyjny vertex shader. Korpus obejmuje 12 par UV, także ujemnych i większych od 1, filtrowanie punktowe/liniowe oraz clamp/repeat. Niezależny model CPU próbkowania i oryginalny pixel shader Windows różnią się najwyżej o 1 na kanał. Na każdym ABI Huawei 42/48 wyników są dokładne, pozostałe mają różnicę najwyżej 1; tolerancji nie zwiększono.

Pełne kontrole telefonu, odczyt tekstur Pillow, replay i 30 testów Python przeszły. Obraz monety nadal ma CRC32 eeff8254; przywrócono ARM64. APK SHA256: 9d6d92d50d8592673835b2fb293a9f61656e8c22f9f76dd9f59114011c1e183e. Dowody: evidence/week-017-environment-sampling-{oracle,device,textures,replay,summary}.json. Próba sprawdza jawne stany samplera; nie ustala wyboru tych stanów przez silnik gry. Stałe UV w obrębie trójkąta nie odbierają interpolacji perspektywicznej ani mipmap.

Inwentaryzacja `python tools/find_reflection_meshes.py --bump` znalazła 17 kandydatów w obsługiwanym profilu statycznych prefiksów. Najmniejszy to MESH_TG_COIN_GOLD_01: 2688 B LOD0, feature7, diffuse3942/bump3941/reflection26. To wskazanie danych do dalszej rekonstrukcji, bez odbioru geometrii ani implementacji bump. Dowód: evidence/week-017-bump-candidates.json. Dalszy krok: ustalić oryginalną konwersję mapy wypukłości oraz macierz i powiązania texbem. Etap 17 i pełny cel 1–208 pozostają aktywne.

## Wykonane

`StaticPrimitive` zachowuje UV oraz slot materiału każdego trójkąta. Dekoder obsługuje
UV short2 (`signed / 2048 - 8`) i float2 w obsługiwanych statycznych układach vertex.
Zakres wiersza jest sprawdzany przed odczytem; NaN w UV jest błędem.
Nie odwracamy V przy wysyłaniu nieodwróconych wierszy RGBA do OpenGL.
Referencja Blender zwraca V odwrócone dla własnego obrazu; do porównania cofamy
wyłącznie tę konwersję. SHA-256 sprawdza UV każdego narożnika wszystkich trójkątów
trzech dotychczasowych modeli, nie tylko kilku przykładowych punktów.

Rekordy materiałów zachowują sloty map, two-sided, transparent, BooleanAlpha
i flagę DegenerateTriangles. Test sprawdza routing każdego trójkąta do slotu,
nie do pola ID (które nie musi być unikalne — sentinel może mieć ID 0).
Indeks tekstur GBANK zachowuje teraz rzeczywisty identyfikator wpisu.

Posąg niedźwiedzia ma materiały:

| Slot | Rola | Diffuse ID | Trójkąty po rozwinięciu |
| --- | --- | ---: | ---: |
| 0 | head | 238, BROWNBEAR_HEAD_32.TGA | 1849 |
| 1 | body | 237, BROWNBEAR_BODY_32.TGA | 1406 |
| 2 | DegenerateTriangles | brak | 3341, wszystkie o zerowym polu |

Blok sentinel pozostaje w dekodowanej geometrii i testach etapu 16, ale nie jest
rysowany w wariancie teksturowanym. To nie usuwanie widocznej geometrii ani LOD.
Pozostałe trójkąty są grupowane po rzeczywistych slotach materiałów.
Wspólny VBO jest używany z dwoma IBO; nie kopiujemy wierzchołków dla każdego materiału.

## Podgląd diffuse

Przycisk modelu niedźwiedzia domyślnie otwiera teraz wariant teksturowany.
Wczytanie MBANK i odpowiadających obrazów z `textures.big` odbywa się poza UI;
GPU otrzymuje RGBA oraz UV na wątku GL. CPU zachowuje obrazy do odzyskania kontekstu.
Oświetlenie nadal jest poglądowe, z normalnych wyliczonych z geometrii.
Nie jest to pełne oświetlenie ani zestaw efektów oryginalnego silnika.

Profil obrazu: dwie tekstury DXT1 512×512, bez odwrócenia wierszy, GL_REPEAT,
filtrowanie linear. W tym wariancie wymagamy tekstur POT i alfa 0/255.
Testuje on binary cutout; shader odrzuca alfa poniżej 0.5. Dla danych 0/255
nie jest to dowód odzyskania dokładnej wartości oryginalnego AlphaRef.
Materiały z `IsTransparent` lub pośrednimi wartościami alfa są obecnie jawnie
odrzucane zamiast udawać gotowe mieszanie. Brak diffuse ID również zgłasza błąd,
bez cichej białej tekstury. Limit to 16 obrazów i 16 MiB RGBA dla materiałów podglądu.

Budżet wybranego posągu: 2 draw calls, 3255 niezdegenerowanych trójkątów,
114 986 B VBO+IBO oraz 2 097 152 B RGBA po stronie CPU i osobny upload GPU.
Są to liczniki zasobów, nie całkowita pamięć sterownika/procesu.
Podstawowy podgląd etapu 16 nadal pozostaje osobnym trybem testowym.

## Dowody i kolejne bramki

`tools/make_mesh_manifest.py` rozszerza niezależne porównanie o SHA UV narożników
i slotów materiałów. `tools/make_material_manifest.py` generuje wyłącznie metadata
i hashe dwóch rzeczywistych obrazów przez niezależne lzokay i Pillow DDS.
Test kopiuje jawnie obrazy już załadowane do sesji C++ (poza pętlą klatek) i porównuje
ich pełne RGBA, sprawdza brakujący ID i zachowanie starego obrazu po błędzie reloadu.

Podgląd wymaga jawnego trybu materiałów oraz prawidłowych liczników: nie może
zaliczyć się na obrazie kolorowego modelu z poprzedniego etapu. Obraz musi się
od niego różnić; cały readback jest porównywany przed i po utracie kontekstu.

Do odbioru całego etapu nadal wymagane: potwierdzone reguły blend/depth dla materiałów
przezroczystych, kontrolowane próby GPU płynnego mieszania alfa, dalsze materiały oraz
określenie zakresu niezaimplementowanych map bump/reflection/illumination. Oryginalne
materiały terenu także nie są jeszcze podłączone. Nie przenosimy tych braków do statusu ukończonego.

## Wynik części diffuse — 2026-11-23

Na obu ARM przeszło po **37 668 kontroli geometrii/UV/routingu materiałów** trzech
modeli. Każdy narożnik UV oraz slot każdego z 6983 trójkątów zgodził się z odniesieniem.
Oba załadowane obrazy po 1 048 576 B RGBA zgodziły się w całości z lzokay/Pillow.
Błąd odczytu nowego deskryptora nie uszkodził już załadowanego obrazu.

Podgląd teksturowany dał CRC32 `67b461a9` przed i po utracie kontekstu oraz na obu ABI;
wynik różnił się od nieoteksturowanego trybu etapu 16. Lokalny zrzut jest w
`build/materials/view-arm64.png`, nie w repozytorium ani APK.

| ABI / limit | Rysowania | Mediana odstępu (ms) | p95 / p99 (ms) | Mediana pracy renderera (ms) | PSS (KiB) |
| --- | ---: | ---: | ---: | ---: | ---: |
| ARMv7 / 30 | 121 | 33.280 | 33.636 / 35.011 | 0.956 | 78 648 |
| ARMv7 / 60 | 122 | 16.632 | 16.829 / 17.097 | 3.232 | 78 712 |
| ARM64 / 30 | 121 | 33.288 | 33.510 / 33.629 | 0.863 | 57 786 |
| ARM64 / 60 | 122 | 16.630 | 16.922 / 17.335 | 0.917 | 57 854 |

To krótkie okna pod instrumentacją, bez pomiaru GPU i długiego obciążenia.
Przeszły także 23 testy Python, dotychczasowe testy parserów/terenu/symulacji,
porównania tekstur z Pillow oraz replay oryginalnej reguły ojca.
Dowody tej części: `docs/evidence/week-017-diffuse-*.json` i referencja UV obok.
**Nie oznaczają one odbioru całego etapu 17.**

## Dalszy postęp — kontrolowana próba GPU i wybór przezroczystego obiektu

`native/material-probe.hpp` rysuje własny czterokolorowy wzorzec w FBO 64×64
przez ten sam program shaderów materiału, którego używa podgląd niedźwiedzia.
Cztery odczyty potwierdzają top-left UV bez odwrócenia V. Następne dwa odczyty
używają czerwieni alfa 0, zieleni alfa 255 i niebieskiego tła: pierwszy ma pozostać
niebieski, drugi zielony. Nie mierzymy w tym teście FPS ani blendu częściowego alfa.

Na ARMv7 i ARM64 wszystkie sześć RGBA było dokładnie zgodnych: `ff0000ff`,
`00ff00ff`, `0000ffff`, `ffff00ff`, `0000ffff`, `00ff00ff`.
Po próbie renderer nadal rysował poprawnie, a pełny obraz przed/po utracie kontekstu
zachował CRC32 `67b461a9`. Przeszły też 23 testy Python, porównania tekstur
lzokay/Pillow, istniejące kontrole urządzenia oraz replay.

Próba wykonuje się wyłącznie na wątku GL i na żądanie diagnostyki, poza pomiarami
klatek. Własne FBO, tekstury i VBO są zwalniane, bindingi/viewport/program i podstawowe
stany są przywracane. Atrybuty wierzchołków są ponownie ustawiane przez następny
normalny draw renderera. Dane wzorca są własne, nie pochodzą z gry.

`tools/audit_transparent_materials.py` zbadał 59 wybranych statycznych siatek
z nazwami szkła/okien/wody/kurtyn: 46 ma niezdegenerowany materiał z flagą transparent.
To wybrany podzbiór, nie pełna inwentaryzacja wszystkich modeli gry.
`tools/audit_alpha_textures.py` potwierdził rzeczywiste dane do dalszej implementacji:

| Diffuse ID | Format | Poziomy alfa | Piksele 0 < alfa < 255 |
| --- | --- | ---: | ---: |
| 357 | DXT1 | 2 | 0 |
| 2681 | DXT3 | 16 | 194 373 |
| 3685 | DXT3 | 8 | 23 169 |
| 3686 | DXT3 | 16 | 13 799 |

Pierwszy wybrany przypadek blendu to `MESH_WINDOW_6_NOTBROKEN`: LOD0 10 027 B,
bez kości, jeden prymityw, materiał slot 0 z diffuse 3685, two-sided=1,
transparent=1, BooleanAlpha=0 i bez map bump/reflection/illumination.

Oryginalne instrukcje `C3DMeshMaterial::LoadBinary` przy `0x00ABF100` potwierdzają
normalizowane flagi w obiekcie przy +0x28/+0x29/+0x2a/+0x2b. Zbadano też
`0x00BA2350` i `0x00BA50A0`, ale dekompilacja nie rozwiązała całej tablicy skoków
wyboru trybów. Nie uznajemy jej za dowód wartości AlphaRef, blend factors ani depth-write.
Wygenerowane układy klas z donor PDB nie są traktowane jako zweryfikowany layout retail.
Oryginalny kod/dekompilacje pozostają w build; dowody repo zawierają adresy i hashe.

**Następna bramka nadal otwarta:** ustalenie blend/depth oryginału oraz uruchomienie
mieszania częściowego alfa na wybranym oknie i kontrolowanej próbie GPU.
Transparent materiały są nadal jawnie odrzucane przez bieżący podgląd diffuse.
Etap 17 pozostaje W TRAKCIE.

## Oryginalna ścieżka przezroczystych statycznych materiałów

W kolejnej analizie retail PC odnaleziono inicjalizację stanów `0x00A04630`,
przygotowanie materiału `0x00BA115C`, pakowanie kolejki `0x00B84580` i rysowanie
statycznej siatki `0x00BA5260`. Flagi dochodzą do rekordu rysowania przy +4 bez
zmiany; bajt alfa jest zapisywany przy +8. Bez BooleanAlpha flaga Transparent
dodaje maskę `0x5`; BooleanAlpha dodaje `0x2`. To istotne rozróżnienie dla okna
3685 i materiałów binarnego wycięcia, nie wspólna reguła dla wszystkich szkieł.

Normalna gałąź rysowania z maską `0x1` wyłącza ZWRITEENABLE, włącza
ALPHABLENDENABLE i ustawia SRCBLEND=5 (SRCALPHA), DESTBLEND=6 (INVSRCALPHA).
Identyfikatory stanów potwierdzono w inicjalizacji rzeczywistego cache retail;
wartości obu globalnych stałych odczytano bezpośrednio z EXE. Maska `0x2`
steruje testem alfa, a jego reference jest skalowane przez bajt alfa rysowania.
Gałąź specjalna `param_3 == 1` ma inne ustawienia: zapis głębokości włączony,
blend wyłączony, test alfa włączony. Nie należy rozciągać reguły normalnej gałęzi
na wszystkie przebiegi renderowania.

Kolejka dla maski `0x1` odwraca klucz wyprowadzony z odległości względem
gałęzi nieprzezroczystej. Nie zweryfikowano jeszcze końcowego przejścia sortowania,
funkcji porównania alfa i początkowego reference. Nie uruchomiono oryginalnego
renderera; są to ustalenia statycznej analizy kodu PC, nie dowód zgodności Xbox.

`tools/audit_static_render_states.py` weryfikuje tożsamość EXE, siedem mapowań
stanów w raporcie analizy, zachowanie flag w kolejce i obie stałe blendu w PE.
Zapisuje hashe czterech analizowanych zakresów i raportów, bez oryginalnych bajtów
kodu. Wynik: `docs/evidence/week-017-static-render-states.json`.
Dotychczasowe odrzucanie transparent w rendererze Android nadal obowiązuje;
następna praca to implementacja tej ścieżki i próba częściowego alfa na GPU.

## Kontrolowane częściowe alfa na Huawei

Dodano `native/material-state.hpp`: normalna ścieżka blendu ustawia FUNC_ADD,
SRC_ALPHA / ONE_MINUS_SRC_ALPHA i wyłącza zapis głębokości. Funkcję współdzielą
renderer i próba GPU. Renderer nadal odrzuca wczytywanie transparent materiałów;
podłączenie ustawień nie jest jeszcze odbiorem rzeczywistego okna ani sortowania.

Rozszerzona próba 64×64 rysuje przez produkcyjny shader czerwony piksel alfa 85
i zielony alfa 170 na niebieskim tle o alfa 255. Niezależne oczekiwania RGBA to
`5500aac6` i `00aa55c6`; oba ABI Huawei zwróciły dokładnie te wartości. Test
dopuszcza odchylenie jednego poziomu kanału dla zaokrągleń GPU. Sprawdza też
GL_BLEND włączony i GL_DEPTH_WRITEMASK wyłączony. To odczyt ustawienia zapisu
głębokości, **nie test wzajemnego zasłaniania geometrii**. Próba przywraca również
poprzednie czynniki/równania blendu i maskę zapisu głębokości.

APK SHA-256: `0145c343f6cee6869d3ec44c1858765d51ce7129db8b92774c0b51f808335eb2`.
Weryfikacja urządzenia przeszła na ARMv7 i ARM64, razem z istniejącymi kontrolami
UV/wycięcia, podglądem diffuse, utratą kontekstu i profilami 30/60 FPS.
Przeszły niezależne porównania dekodera z Pillow, replay reguły ojca oraz 23 testy
Python. Telefon przywrócono do ARM64 i ekranu głównego aplikacji.
Dowody: `docs/evidence/week-017-fractional-*.json`.

Etap 17 pozostaje W TRAKCIE: rzeczywiste okno z DXT3, kolejność przezroczystych
powierzchni i właściwe porównanie alfa nadal wymagają wdrożenia i odbioru.

## Próba geometrii z buforem głębokości

Próba materiału ma teraz własny depth16 renderbuffer. Używa tego samego shadera
i helpera blendu oraz trzech par nakładających się płaszczyzn:

1. Nieprzezroczysta zielona płaszczyzna z przodu odrzuca czerwone szkło z tyłu.
2. Czerwone szkło z przodu nie zapisuje głębokości: późniejsze nieprzezroczyste
   zielone rysowanie za nim nadal przechodzi. Ta diagnostyczna kolejność celowo
   sprawdza brak zapisu, nie jest zalecaną kolejnością sceny.
3. Czerwone szkło z przodu miesza się z wcześniej narysowaną zieloną powierzchnią.

Odczyty RGBA na obu ABI Huawei: `00ff00ff`, `00ff00ff`, `55aa00c6`, zgodne
z oczekiwaniami. Próba przywraca także binding renderbuffer, depth function i clear
depth, a własny bufor zwalnia. Nie sprawdza jeszcze sortowania rzeczywistych siatek.
Podgląd posągu zachował CRC32 `67b461a9` przed/po odtworzeniu kontekstu.
APK SHA-256: `8ba9d15f4d0d16539128e218ae3542c3b5127bea2193109e0d19f98cfd47184e`.
Pełna dotychczasowa kontrola urządzenia, porównanie Pillow i replay oraz 23 testy
Python przeszły. Dowody: `docs/evidence/week-017-depth-*.json`.

Nowsza analiza `0x00B849F0` (301 B) ustaliła też ustawienie ALPHAFUNC przed
dispatch kolejki: globalna stała `0x01396de8` ma wartość 5, czyli D3DCMP_GREATER.
Nie należy używać jako tej reguły domyślnej inicjalizacji stanów, gdzie występuje
inna wartość porównania. Rozszerzono skrypt audytu i dowód static-render-states.
Źródło początkowego AlphaRef materiału i pełna kolejność nadal wymagają zbadania.
Transparent materiały pozostają odrzucane przy ładowaniu; etap 17 nie jest odebrany.

## Pierwsze rzeczywiste przezroczyste okno

Nowsza implementacja dopuszcza pojedynczą przezroczystą grupę diffuse bez
BooleanAlpha i dodatkowych map. Złożone warianty oraz wiele przezroczystych grup
są nadal jawnie odrzucane. Usunięto ograniczenie dekodowanych obrazów do alfa
0/255. Opaque grupy są rysowane przed transparent; trójkąty transparent sortowane
po głębokości ich środków, od dalekich do bliskich, dla stałej kamery podglądu.
Nie jest to jeszcze dynamiczna kolejka świata ani rozwiązanie przecinających się
powierzchni. Przy ruchomej kamerze trzeba ponownie wyznaczać kolejność.

`SceneActivity` z dodatkami `mesh=true`, `textured=true`, `window=true` ładuje
`MESH_WINDOW_6_NOTBROKEN` oraz diffuse 3685. Test urządzenia uruchamia ten wariant
osobno od posągu. Wariant emituje 640 widocznych trójkątów w jednym draw,
VBO+IBO 26 112 B i teksturę RGBA 262 144 B. Odrębny czytnik referencyjny wykazał
696 wierzchołków i 1676 trójkątów łącznie z materiałem degenerate; nie jest to
jeszcze porównanie każdego bajtu geometrii tego okna z C++.

SHA-256 wszystkich pikseli diffuse jest zgodny z niezależnym lzokay/Pillow DXT3;
liczba pikseli 0 < alfa < 255 wynosi 23 169. Na obu ABI Huawei obraz miał CRC32
`261a31df`, również po odtworzeniu kontekstu. Zrzut `build/materials/window-arm64.png`
obejrzano: widoczne są rama, podział szyby i tekstura szkła. To nie porównanie
obrazu z oryginalnym rendererem PC/Xbox. Bieżący wariant bez BooleanAlpha nie
odrzuca fragmentów testem alfa; przy wyłączonym zapisie głębokości piksel alfa 0
nie zmienia tła. Docelowa reguła AlphaRef i pozostałe przebiegi są nadal otwarte.

Przeszły oba ABI, profile 30/60 FPS, próby GPU, odtwarzanie kontekstu, wszystkie
dotychczasowe kontrole, niezależny dekoder/replay i 23 testy Python.
APK SHA-256: `0aa24da43b685e795da11631b1dccef3fffece1572877a9f77845b4fc601cc58`.
Telefon przywrócono do ARM64 i MainActivity. Dowody: `docs/evidence/week-017-window-*.json`.
Etap 17 pozostaje W TRAKCIE: nie odebrano ogólnego mieszania materiałów świata.

## Kolejność zależna od kamery

Zastąpiono stały kierunek sortowania funkcją `transparentOrder` korzystającą
z macierzy model-view. W prawoskrętnych współrzędnych oka bardziej ujemne Z
oznacza dalszą powierzchnię. Funkcja sortuje środki trójkątów stabilnie od dalekich
do bliskich, sprawdza rozmiary, indeksy i skończoność danych. To przybliżenie dla
nieprzecinających się powierzchni, nie rozwiązanie przecinających się trójkątów.

Renderer zachowuje pierwotne indeksy transparent grupy; po zmianie model-view
wyznacza je ponownie i aktualizuje IBO. Przy niezmienionej kamerze nie sortuje
ponownie ani nie wysyła indeksów. Odtworzenie kontekstu odbudowuje także ten cache.
API `reverseCamera` przełącza dwie strony podglądu bez przeładowania modelu.
Nie dodano jeszcze swobodnej kamery ani kolejki wielu przezroczystych grup świata.

Próba GPU używa **tej samej funkcji sortującej** dla dwóch własnych warstw:
czerwonej alfa 85 i zielonej alfa 170 nad niebieskim tłem. Po zmianie strony
kamery otrzymuje odpowiednio `557139a0` i `1caa39b3`; na obu ABI były to dokładne
wartości niezależnego wzoru kompozycji alfa (test dopuszcza ±1 poziom kanału).
Rzeczywiste okno daje CRC32 `261a31df` w pierwszym widoku i `d1743e14` z drugiej
strony. Powrót kamery przywraca dokładnie pierwszy obraz; kontekst także odtwarza
ten sam obraz. Oba ABI mają te same wyniki. Test nie potwierdza sortowania retail.

APK SHA-256: `e96373e50930eaf628c4adfa94ba20156676c6ab1d14d99a82dd40a50fe6594c`.
Przeszły kontrole obu ABI, próby UV/blendu/głębokości, profile, niezależne Pillow
i replay oraz 23 testy Python. Telefon przywrócono do ARM64/MainActivity.
Dowody: `docs/evidence/week-017-camera-order-*.json`. Etap 17 nadal W TRAKCIE.

## Wspólna kolejka wielu grup materiałów

`transparentQueue` sortuje teraz trójkąty ze wszystkich przekazanych źródeł,
każdego z własną macierzą model-view. Zwraca uporządkowane indeksy osobno dla
każdego IBO oraz listę fragmentów rysowania: źródło, pierwszy indeks i liczba.
Sąsiadujące trójkąty tego samego źródła są łączone; źródła rozdzielone głębokością
innego materiału pozostają osobnymi draw. Limity: 4096 źródeł i 1 048 576 trójkątów.
To nadal sortowanie środków, bez dzielenia przecinających się powierzchni.

Renderer podłącza tę listę do IBO wszystkich transparent grup statycznego modelu,
rysując najpierw opaque. Przy zmianie kamery odświeża indeksy i zakresy; w stałym
widoku używa cache. Statystyki liczą rzeczywiste fragmenty draw, a pamięć buforów
liczona jest raz na bufor. Usunięto odrzucanie wielu transparent slotów/prymitywów
w loaderze diffuse. BooleanAlpha+Transparent i dodatkowe mapy nadal są odrzucane.
W tej scenie istnieje nadal jeden model — kolejka obiektów świata to dalsza integracja.

Kontrolowana próba GPU tworzy dwie grupy: czerwone warstwy z przodu i tyłu oraz
zieloną pomiędzy. Weryfikuje trzy fragmenty kolejki (źródła 0,1,0), offset drugiego
fragmentu czerwieni i kompozycję trzech warstw. Oba ABI dały `68712694` zgodnie
z niezależnym wzorem alfa. Próba używa wspólnej funkcji kolejki i produkcyjnego
shadera, lecz same płaszczyzny wysyła przez diagnostyczne draw arrays; nie jest
jeszcze odrębną próbą wielu materiałów przez pełną ścieżkę IBO sceny.

Oba ABI przeszły komplet kontroli, w tym niezmieniony obraz okna `261a31df`,
powrót kamery i odtworzenie kontekstu. Przeszły Pillow/replay i 23 testy Python.
APK SHA-256: `053e81e5e45a0df540a181ce2563a3cfd0b27ec1f76e24f91dda90664c2c3723`.
Dowody: `docs/evidence/week-017-multi-order-*.json`. Telefon ARM64/MainActivity.
Nie znaleziono w dotychczasowym wybranym audycie rzeczywistego modelu z wieloma
prostymi transparent materiałami bez dodatkowych map. Odbiór pełnej ścieżki IBO
wielu grup i złożonych materiałów nadal otwarty; etap 17 W TRAKCIE.

## Rysowanie zakresów IBO wielu grup na GPU

Wyodrębniono `drawMaterialRange` do `native/material-draw.hpp`; tej samej funkcji
używają renderer sceny oraz nowa próba. Wiąże ona VBO/IBO, ustawia atrybuty i
wykonuje draw elements z przesunięciem `first * sizeof(uint16_t)`.

Próba ma dwa osobne VBO i dwa IBO. Indeksy pochodzą z `transparentQueue`.
Rysuje kolejno fragment czerwonej grupy, zieloną grupę, a następnie dalszy fragment
czerwonego IBO z niezerowym przesunięciem. Wierzchołki zawierają rzeczywiste
pozycje trzech własnych trójkątów, białe oświetlenie i UV. Odczyt w ich wspólnym
obszarze wyniósł `68712694` na obu ABI, zgodnie ze wzorem trzech warstw alfa.
Obejmuje to przełączenie buforów i offsety przez produkcyjną funkcję draw.
Próba przywraca także wcześniejszy binding IBO i zwalnia cztery własne bufory.

Oba ABI przeszły wszystkie kontrole, w tym okno `261a31df`, powrót kamery,
odtworzenie kontekstu i wcześniejsze próby. Przeszły Pillow/replay i 23 testy Python.
APK SHA-256: `e40f42f5cd57c4bc4b46d8347b431f10432a067f78a0371fa5e0250e1c803598`.
Dowody: `docs/evidence/week-017-indexed-groups-*.json`. Telefon ARM64/MainActivity.

Ta bramka kontrolowanego rysowania IBO jest spełniona. Nadal brak odbioru
rzeczywistego modelu/sceny z wieloma transparent materiałami, dodatkowych map,
wariantu Transparent+BooleanAlpha, źródła AlphaRef i zgodności pełnego obrazu
z rendererem oryginału. Etap 17 pozostaje W TRAKCIE.

## Odzyskane źródło AlphaRef

Nowsza analiza retail ustaliła, że próg nie pochodzi z materiału MBANK. Konstruktor
`CEngineInternalPrimitiveBase` przy `0x00B8FF00` (102 B) kopiuje bajt z globalnej
definicji ENGINE przy +0x64 do obiektu renderowania przy +0x28. Konstruktor wpisu
rysowania `0x00B9CB10` zachowuje ten obiekt przy +0xc. Normalna gałąź BooleanAlpha
w `0x00BA5260` używa `(drawAlpha * objectAlphaRef) >> 8` i porównania GREATER.

`CEngineDef::Transfer` przy `0x00433FE0` (244 B) potwierdza +0x64 dla pola
DefaultPrimitiveAlphaRef i +0x60 dla LocalDetailBooleanAlphaDefaultAlphaRef.
Nie użyto bezpośrednio układu z wygenerowanego nagłówka donor PDB — jest przesunięty.
Wcześniejsze sprawdzanie C3DPrimitive2/VideoOptions nie określało właściwego źródła.

`tools/audit_engine_alpha.py` odczytuje z oryginalnego game.bin rekord ENGINE
(global index 1795), ogranicza inflację wybranego zlib chunk do 65536 B i sprawdza
tablicę zakresów, sentinel, rozmiar, offsety payloadów, prefix i wszystkie 17 tagów
crc0 w kolejności schematu przypiętej referencji. Payload 141 B pozostaje lokalny.
Odczytane wartości: **DefaultPrimitiveAlphaRef=240**, **LocalDetailBooleanAlphaDefaultAlphaRef=160**.
Przy zwykłym drawAlpha=255 efektywny AlphaRef wynosi zatem 239, a nie 128.
Próg 0.5 w podglądzie był uproszczeniem; wymaga teraz zastąpienia zweryfikowaną regułą.

Dowód: `docs/evidence/week-017-engine-alpha.json`, zawierający hashe EXE,
trzech zakresów kodu, danych użytkownika, wybranego payloadu, schematu i raportów.
Nie uruchomiono oryginalnego renderera. Nie wdrożono jeszcze tej reguły w Androidzie.
Parser wybranego chunk przeszedł własne próby dwóch payloadów, pustego wpisu,
ucięć, złych indeksów/offsetów/sentineli i nadmiarowego/za dużego strumienia zlib.
Wszystkie **30 testów Python** przeszły. APK i stan telefonu pozostają z poprzedniej
zweryfikowanej próby; nie wykonano nowego testu urządzenia dla tej analizy.

## Wdrożony próg normalnego BooleanAlpha

`materialAlphaReference` wykonuje mnożenie bajtów i przesunięcie o 8 zgodnie
z odzyskaną normalną gałęzią. Dla obecnego profilu niezmodyfikowanego retail PC
renderer stosuje base=240, drawAlpha=255, czyli GREATER 239. Shader przyjmuje
ujemną wartość jako wyłączenie testu, a dla aktywnego testu porównuje zaokrąglone
do 8 bitów alfa próbki z całkowitym progiem. Zastępuje to dawny próg 0.5.

Kontrolowana próba produkcyjnego shadera używa trzech białych pikseli o alfa
238/239/240, bez blendu, nad niebieskim tłem. Na obu ABI Huawei wyniki wyniosły
`0000ffff`, `0000ffff`, `fffffff0`: 238 i 239 odrzucone, 240 przyjęte.
Jest to kontrola próbkowania nearest; dokładność oryginalnego filtrowania i jego
kwantyzacji wymaga nadal porównania z oryginalnym rendererem.

Nowy podgląd posągu ma CRC32 `669b890d` na obu ABI, również po utracie kontekstu.
Zmiana względem wcześniejszego obrazu wynika z nowej reguły filtrowanych krawędzi.
Okno bez BooleanAlpha nadal ma CRC32 `261a31df`. Przeszły wszystkie próby GPU,
profile, kamera/kontekst, niezależne Pillow/replay, audyt ENGINE oraz 30 testów Python.
APK SHA-256: `d4a23c47fe4baabfc6ea66035041731fa6661665a533db237c07ad030028357f`.
Dowody: `docs/evidence/week-017-alpha-reference-*.json`. Telefon ARM64/MainActivity.

Stała 240 to jawny profil zweryfikowanych niezmodyfikowanych danych PC, nie
runtime parser ustawień. Odczyt zmodyfikowanej definicji ENGINE przez Android,
local detail=160, nadpisania obiektu, fading i Transparent+BooleanAlpha nadal
wymagają integracji. Etap 17 pozostaje W TRAKCIE.

## Rzeczywisty materiał Transparent + BooleanAlpha

`normalMaterialBlendRequired` rozdziela flagę Transparent od rzeczywistego
wyboru blendu w normalnym przebiegu przy pełnej widoczności. BooleanAlpha wybiera
wycięcie GREATER 239, blend wyłączony i zapis głębokości włączony, także gdy
Transparent jest ustawione. Renderer używa tej reguły przy kolejkowaniu, kolejności
opaque/transparent oraz ustawianiu stanów. Usunięto odrzucanie połączonych flag
w loaderze diffuse; dodatkowe mapy transparent materiałów pozostają odrzucane.

Osobny wariant SceneActivity `mesh=true`, `textured=true`, `cutout=true` ładuje
`MESH_VILLAGE_WINDOW_TYPE_03`. Świeży audyt referencyjny potwierdza slot 0:
two-sided=0, transparent=1, BooleanAlpha=1, diffuse=357, bez dodatkowych map.
Rysowane są 4 trójkąty, jeden draw, VBO+IBO 280 B, RGBA 262 144 B. To geometria
wycinanych szprosów, nie pełna rama okna. Zrzut `build/materials/cutout-window-arm64.png`
obejrzano i potwierdzono widoczność ukośnych szprosów oraz wycięte przestrzenie.

Każdy piksel DXT1 jest zgodny SHA-256 z lzokay/Pillow; alfa ma 46 217 zer
i 19 319 wartości 255. Na obu ABI obraz CRC32 `c3adb9b7` odtwarza się po utracie
kontekstu. Próba GPU używa wspólnego wyboru dla obu flag i sprawdza blend wyłączony,
depth write włączony oraz granicę 238/239/240. To normalny przebieg bez fadingu,
nie odbiór wszystkich kombinacji stanów obiektu i przebiegów specjalnych.

Przeszły pełne kontrole obu ABI, profile 30/60 FPS, wcześniejsze sceny/próby GPU,
Pillow/replay oraz 30 testów Python. APK SHA-256:
`69571072e0b96534fb14ba358eb0786d1017a72cb9889696c6cb9f7459a1cb75`.
Dowody: `docs/evidence/week-017-combined-cutout-*.json`. Telefon ARM64/MainActivity.
Etap 17 W TRAKCIE: dodatkowe mapy, konfiguracja runtime, dalsze przebiegi oraz
porównanie pełnego obrazu oryginału nadal wymagają pracy.

## Natywny odczyt ustawień ENGINE z plików użytkownika

`native/engine-policy.hpp` odczytuje names.bin oraz wybrany rekord ENGINE z game.bin.
Weryfikuje CRC0 wszystkich nazw, jednoznaczne odwołanie ENGINE, zakresy/sentinele
tablicy chunków, dokładne zakończenie strumienia zlib, offsety payloadów, prefix,
17 tagów pól i zakres obu wartości alfa. Limity: names 8 MiB, game 64 MiB,
100 000 nazw/wpisów, wybrany skompresowany chunk 1 MiB i inflacja 65 536 B.
Nie wczytuje całego game.bin do pamięci i nie jest parserem wszystkich klas definicji.
Zlib jest biblioteką platformy Android; oryginalny kod gry nie jest linkowany.

SceneActivity wczytuje ustawienia przed materiałami poza UI. Renderer korzysta
z odczytanego primitiveAlphaRef zamiast stałej 240. Brak lub uszkodzenie ustawień
jest jawnym błędem, bez automatycznej zamiany na profil. Odczyt jest transakcyjny:
błąd nie zmienia poprzednio gotowych ustawień. Dwa pliki definicji skopiowano
do katalogu danych aplikacji Huawei, a zgodność SHA-256 host/telefon sprawdzono.
Nie włączono oryginalnych payloadów do APK/test APK ani repozytorium.

Na obu ABI odczytano [primitive=240, localDetail=160]. Własne kontenery testowe
ustawiły [32,64]; obraz posągu zmienił się z CRC32 `669b890d` na `d95b9f8b`.
Po przywróceniu oryginalnych plików obraz i odtworzenie kontekstu wróciły do
`669b890d`. Cztery uszkodzenia (CRC nazwy, tag pola, nadmiar zlib, próg 256)
zostały odrzucone i zachowały poprzednie poprawne [32,64].

Pierwsza próba zatrzymała się na katalogu cache pakietu testów, niedostępnym dla
UID uruchomionej instrumentacji. Próbki przeniesiono do cache aplikacji docelowej,
bez zmiany uprawnień; powtórzono pełne sprawdzenie obu ABI. Wynik końcowy: pass.
Przeszły także wcześniejsze sceny/próby GPU, profile, Pillow/replay, audyt ENGINE
i 30 testów Python. APK SHA-256:
`8d5501ef1ba323432b9885133ef6f9473075aad75a69be7e8974d1feffd111b5`.
Dowody: `docs/evidence/week-017-runtime-policy-*.json`. Telefon ARM64/MainActivity.

Wartość localDetail jest odczytywana, lecz jej zastosowanie do obiektów otoczenia
i nadpisania per obiekt/fading nadal wymagają integracji. Stała retail w próbie GPU
pozostaje własną konfiguracją diagnostyczną, nie źródłem ustawień renderera sceny.
Etap 17 nadal W TRAKCIE.

## Dalsza analiza zanikania obiektów

Odzyskana normalna ścieżka nie sprowadza fadingu do zmiany przezroczystości
tekstury. Przy drawAlpha < 255 dodaje do flag wartość 5, gdy flaga runtime 0x200
jest wyłączona, albo 10, gdy jest włączona. Następnie BooleanAlpha dodaje maskę 2;
bez BooleanAlpha materiał Transparent dodaje maskę 5. Gałęzie te nie mają tych
samych ustawień depth-write/blendu i nie powinny być zastąpione jedną regułą.

Przygotowanie shadera w `0x00BA2350` odczytuje bajt drawAlpha z rekordu +8,
normalizuje go przez float32(1/255) z `0x01231724`, po czym zapisuje do składowej
alfa stałej shadera (+0x2c) lub texture factor ścieżki fixed function. Wartość
float32 wynosi `0.003921568859368563`. Próg AlphaRef jest skalowany osobno przez
całkowite mnożenie i przesunięcie. Pełnej operacji łączenia alfa z teksturą oraz
wyboru trybu dla poszczególnych materiałów jeszcze nie potwierdzono.

`tools/audit_material_fade.py` sprawdza tożsamość EXE, stałą normalizacji i osiem
pierwszych adresów tablicy trybów przy `0x00BA48A8`, zapisując hashe zakresów kodu
i ograniczenia analizy w `docs/evidence/week-017-material-fade-policy.json`.
Adresy trybów są punktami dalszej analizy, nie dowodem odtworzenia shaderów.
30 testów Python przeszło. W tej części nie zmieniono APK ani nie uruchamiano
nowej próby telefonu. Fading na Androidzie pozostaje niezaimplementowany.

## Oryginalna operacja alfa w shaderach diffuse

Odczytano dwa wpisy PIXEL_SHADERS z oryginalnego `data/shaders/pc/shaders.big`:
PSHADER_TEXTURE_DIFFUSE i PSHADER_TEXTURE_DIFFUSE_FOG. Każdy zawiera 64 B kodu
pixel shader 1.1. Systemowy D3DXDisassembleShader z Windows zdekodował oba; ich
operacja wyjściowej alfa jest identyczna:
`texture0.a * vertexDiffuse.a * pixelConstant0.a`.
Metadane obu wpisów zawierają jedną nazwaną stałą PSCONST_OUTPUT_FACTOR.
Operacja RGB ma dodatkowy mnożnik 2; nie utożsamiamy jej z obecnym poglądowym
oświetleniem geometrii w porcie ani nie zmieniamy go na podstawie samej alfa.

Kod inicjalizacji przy `0x00B348B2` odwołuje się do nazwy PSHADER_TEXTURE_DIFFUSE
przy `0x012A1960` i zapisuje uchwyt przy +0xf8 wrappera +0xf4. Zwykły tryb 2
z tablicy `0x00BA48A8` przekazuje wrapper +0xf4 do ApplyPixelShader. Są to
kotwice powiązania, nie dowód wykonania oryginalnego GPU. Wartość alfa koloru
wierzchołka i mapowanie stałej wymagają jeszcze jawnego podłączenia w porcie.

Powtarzalny audyt: `tools/audit_diffuse_shader.py`. Sprawdza framing, instrukcje
i metadane obu shaderów oraz zapisuje wyłącznie hashe i semantykę w
`docs/evidence/week-017-diffuse-shader-alpha.json`. Oryginalny kod i disassembly
pozostają w ignorowanym build; nie trafiają do repo ani APK.
Audyt oraz 30 testów Python przeszły. APK nie zmieniono i nie wykonano nowej
próby urządzenia w tej części. Implementacja fadingu nadal otwarta.

## Wdrożone sterowanie końcowym drawAlpha

W zwykłym przebiegu diffuse (runtime flags=0, vertex alpha=1) można teraz zmienić
końcowy drawAlpha 0..255 przez NativeScene. Shader mnoży alfa tekstury przez
drawAlpha/255, a próg BooleanAlpha obliczany jest jako `(baseRef * drawAlpha) >> 8`.
Przy drawAlpha < 255 grupy korzystają z globalnej kolejki transparent, blendu
SRCALPHA/INVSRCALPHA i wyłączonego zapisu głębokości. BooleanAlpha zachowuje test
wycięcia ze skalowanym progiem. Przy 0 żadne rysowania materiału nie są wysyłane,
ale zasoby pozostają gotowe. Przejście do/z 255 odświeża przypisanie do przebiegów.
Nie odtworzono jeszcze funkcji odległość→drawAlpha ani specjalnej gałęzi 0x200.

Próba GPU dla drawAlpha=128, baseRef=240 i czerwonych próbek alfa 239/241/255
uzyskała na obu ABI `0000ffff`, `790086bf`, `80007fbf`: wycięcie, częściowy blend
i blend nieprzezroczystej tekstury. Potwierdza też blend on/depth-write off.
To kontrola przyjętej 8-bitowej kwantyzacji; dokładność względem oryginalnego GPU
na wszystkich filtrowanych granicach pozostaje nieodebrana.

Rzeczywiste obrazy na obu ABI:

| Model | Pełny drawAlpha 255 | DrawAlpha 128 |
| --- | --- | --- |
| Posąg diffuse | `669b890d` | `9288435c` |
| Okno DXT3 | `261a31df` | `3503ea1a` |
| Okno Transparent+BooleanAlpha | `c3adb9b7` | `45ffcb6a` |

Dla 0 wszystkie trzy sceny miały zero pikseli geometrii, zero draw i zero trójkątów.
Powrót do 255 odtworzył dokładny obraz początkowy. Wartości -1/256 odrzucono.
Dotychczasowe odtworzenie kontekstu sprawdzono po powrocie do pełnego drawAlpha;
odrębny test utraty kontekstu w trakcie zanikania pozostaje do wykonania.
Przeszły komplet kontroli obu ABI, Pillow/replay i 30 testów Python.
APK SHA-256: `09bdbb70549220b94dcc35a48d7efa6729c4e175cb705d6ac80edfe4a6efdadd`.
Dowody: `docs/evidence/week-017-fade-*.json`. Telefon ARM64/MainActivity.
Etap 17 nadal W TRAKCIE.

## Porównanie z wykonanym oryginalnym shaderem DirectX 9

`tools/windows-shader-oracle.cpp` tworzy niewidoczne okno i mały render target
Direct3D9 HAL, odczytuje przypięte 64 B oryginalnego PSHADER_TEXTURE_DIFFUSE
z lokalnego build i wykonuje shader. Nie uruchamia Fable.exe. Własne wejścia:
czerwona tekstura 1×1 point-sampled, vertex alpha=1, stała c0.a=drawAlpha/255,
GREATER `(240*drawAlpha)>>8`, niebieskie tło. RGB wierzchołka kompensuje oryginalny
mnożnik 2, aby porównać czystą czerwień z produkcyjnym shaderem Androida.

Wykonano 28 kombinacji drawAlpha {255,128,64,1} i textureAlpha
{0,128,238,239,240,241,255}. Wzorzec zawiera rzeczywiste odczyty GPU Windows,
nie wynik ponownego obliczenia wzoru portu. `verify-shader-oracle.ps1` buduje
i wykonuje helper; `shader_oracle_manifest.py` wiąże kod z SHA-256 i generuje
asset z własnymi parametrami i obserwowanymi RGBA. Oryginalny shader nie trafia
do APK testowego/repo. Referencję dowodową pobrano bezpośrednio z test APK.

Na obu ABI Huawei **27/28 wyników było dokładnych**. Jedyna różnica:
drawAlpha=1, textureAlpha=128 — Windows `[0,0,255,255]`, Android `[0,0,254,254]`.
Maksymalna różnica kanału to 1. Kontrola przechodzi z jawną tolerancją jednego
poziomu kanału; nie potwierdza identycznej decyzji odrzucania piksela w tym
skrajnym przypadku. Pełna siatka alfa oraz filtrowane tekstury nadal wymagają
porównania, więc nie uznajemy tego za pełną zgodność kwantyzacji.

Przeszły komplet kontroli urządzenia, profile i sceny, Pillow/replay oraz 30 testów
Python. APK SHA-256: `20c7a0cee86f64176e517305ff67d234911d77fae66f8fdb8137b5b4c4bd3f76`.
Dowody: `docs/evidence/week-017-dx9-alpha-*.json`, w tym pełne 28 własnych obserwacji.
Telefon ARM64/MainActivity. Etap 17 pozostaje W TRAKCIE.

## Pełna siatka alfa i poprawka kwantyzacji

Rozszerzono Windows oracle do wszystkich 256×256 par drawAlpha/textureAlpha.
Oryginalny shader rysuje rampę 256 próbek w 256 przebiegach; macierz RGBA ma
262 144 B. Wybrane 28 pozycji sprawdzono przeciw wcześniejszym niezależnym
teksturom 1×1. Dodatkowy przebieg bez blendu i bez alpha-test odczytuje samą alfę
wyjściową oryginalnego shadera, aby rozdzielić obliczenia od odrzucania pikseli.

Pierwsza próba Androida ujawniła **55 przypadków poza tolerancją 1**, z maksymalną
różnicą kanału **232**. Zachowano dowód niepowodzenia:
`docs/evidence/week-017-alpha-grid-initial.json`. Nie zwiększano tolerancji.
Odczyty źródłowej alfa Windows odpowiadają modelowi obcięcia iloczynu do 12 bitów
części ułamkowej: 65 526 dokładnych wyników i 10 różnic o jeden poziom bajtu.
To ustalenie empiryczne dla badanego Windows HAL, nie uniwersalny wymóg DX9.

Shader Androida używa teraz highp i obcina wynik mnożenia alfa do 12 bitów części
ułamkowej przed testem i blendem. Highp jest potrzebne, aby nie zgubić tej
precyzji w samych obliczeniach; obsługę potwierdzono na Huawei. Dotychczasowego
wyniku nie odtworzono przez tabelę konkretnych przypadków ani przez obejście testu.

`native/material-grid-probe.hpp` rysuje pełną macierz przez produkcyjny program
materiału w osobnym FBO 256×256, poza profilowaniem. Wspólny guard odtwarza stany
GL; próba przywraca również uniformy. Test APK zawiera tylko własną rampę wyników
Windows i metadane — bez oryginalnego bytecode. Oryginalny shader pozostaje w build.

Na ARMv7 i ARM64: **64 842/65 536 dokładnych**, pozostałe **694** z różnicą najwyżej
**1**; **0 poza tolerancją**. Wyniki obu ABI są takie same. Porównanie hosta
`tools/compare_alpha_grid.py` niezależnie potwierdziło odczytane pliki RGBA telefonu.
Ta bramka jest odebrana dla point sampling, baseRef=240, vertexAlpha=1 i zwykłej
gałęzi. Nie obejmuje wszystkich progów obiektu, filtracji liniowej, gałęzi 0x200
ani zgodności pełnego obrazu sceny.

Po podniesieniu precyzji i zmianie alfa obrazy mają nowe CRC32 na obu ABI:
posąg `5fa79470`, okno DXT3 `451e7eac`, okno wycinane `ca95bb8f`. Odtwarzanie
kontekstu i roundtrip widoczności nadal przeszły. Przeszły wszystkie wcześniejsze
kontrole, Pillow/replay i 30 testów Python. APK SHA-256:
`4220f1cd6ad721185f60931a06d58145318ed307be049a4f82bf138e05f61105`.
Dowody: `docs/evidence/week-017-alpha-grid-*.json`. Telefon ARM64/MainActivity.
Etap 17 i pełna roadmapa nadal W TRAKCIE.


## Normalne wierzchołków statycznych — 2026-11-24

Oryginalne ConvertFrom 0x00AC44D0 (typ 12) odczytuje podpisane 11/11/10 bitów, mnożąc X/Y przez float32 1/1023, Z przez float32 1/511. Format statyczny A90560 potwierdza tę ścieżkę dla flagi 4 i float3 dla nieskompresowanego profilu. Parser zachowuje źródłowe wartości, w tym minimalne ujemne wartości poniżej -1; odrzuca NaN, nieskończoność i wartości poza zakresem 1.01. Niejednoznaczny układ 24-bajtowy jest odrzucany, nie zgadywany.

Nowy ograniczony helper Windows wykonuje wyłącznie konwerter typu 12 z EXE użytkownika zweryfikowanego SHA-256. Prywatne strony pamięci i sprawdzone relokacje tablicy oraz stałych usuwają zależność od zajętych adresów Windows. Ochrona RX/RO i canary sprawdzają granice zapisu. Kod gry i zdekodowane normalne nie są dystrybuowane w APK; test zawiera wyłącznie oczekiwane hashe.

JNI przekazuje normalne do Java, a podgląd używa ich zamiast normalnych wyliczanych z geometrii. Nie zmienia to układu VBO ani budżetu pamięci GPU. Dotychczasowe oświetlenie podglądu pozostaje przybliżeniem; normalne są fundamentem dalszej pracy nad materiałami, bez odbioru reflection/bump czy światła oryginalnej gry.

APK SHA-256: 3406b5ef60fcb868741a1f6cf734a74f6fd26df969d9bbb102c9ff3b2aef27b4. Obie architektury Huawei przeszły 47 341 kontroli siatek; wszystkie 3221 normalnych trzech modeli mają dokładny hash float32 oryginalnego konwertera PC. Własna nieskompresowana próbka i uszkodzone normalne również sprawdzone. Pełne testy urządzenia, niezależne Pillow/replay i 30 testów Python przeszły. Przywrócono ARM64. Dowody: evidence/week-017-source-normals-{device,reference,texture-oracle,replay}.json. Etap 17 nadal w trakcie.


## Analiza shaderów environment i bump — 2026-11-24

Odczytano systemowym D3DX cztery oryginalne shadery statyczne environment/bump. Potwierdzono dodawanie reflection do diffuse, zachowanie alfa diffuse oraz współrzędne z normalnej i c9/c10. Powtarzalny audyt: tools/audit_environment_shaders.py; hashe i ograniczenia: docs/evidence/week-017-environment-shaders.json. Konstrukcja stałych i macierzy bump nadal wymaga analizy. Bez zmiany APK i nowego odbioru GPU; 30 testów Python przeszło. Etap 17 i pełny cel pozostają aktywne.

Zwykły PSHADER_TEXTURE_DIFFUSE_ENV_FOG oblicza RGB jako 2*texture0*vertexDiffuse*c0 + texture1*c1, alfa pozostaje texture0.a*vertexDiffuse.a*c0.a. Wariant bump używa texbem t2,t1 oraz osobnych operacji x2/saturate; nie można zastąpić go zwykłym dodaniem drugiej tekstury. VSHADER_STATIC_ENV_DIRLIGHT_FOG emituje oT1.xy przez dp4 normalnej v1 ze stałymi c9/c10. Wariant bump kieruje UV diffuse także na oT1, a współrzędne environment na oT2. Metadata shaderów wierzchołków wskazuje LayoutLightsBones; nie jest to lista nazw stałych pixel shadera. Audyt sprawdza tę różnicę zamiast zgadywać format.

Pełny disassembly pozostaje w ignorowanym build/materials. Dowody repozytorium zawierają hashe i opis reguł. Nie dowodzą jeszcze ustawień c9/c10, składowej w normalnej w formacie GPU, siły reflection, stanów texbem ani zgodności obrazu Androida. Następny krok: prześledzić przygotowanie LayoutLightsBones i przypisania tekstur/stałych w wybranej zwykłej ścieżce renderera.


## Powiązanie sphere mapping — 2026-11-24

Analiza sphere mapping PC potwierdziła c9/c10: dwie osie z view*world, normalizacja przybliżonym reciprocal sqrt, skala 0.5 i przesunięcie w=0.5. Odnaleziono także inicjalizator 128-elementowej tablicy oraz nadpisanie elementu 64 wartością 255. Audyt tools/audit_sphere_mapping.py przeszedł; dowody: docs/evidence/week-017-sphere-mapping.json. Rekonstrukcja tablicy jest kandydatem do porównania z oryginalnym x87, bez nowej implementacji/odbioru Androida. Etap 17 pozostaje otwarty.

Layout bazowy BDBB70 ustawia rekord +0x9c na 9 i liczbę +0xa0 na 2; dziedziczą go Lights i LightsBones. UpdateLocalisedSphereMapping 988E80 mnoży macierze view (+0x230) i world (+0x1f0), normalizuje pierwszą oś i ujemną drugą oś oraz wysyła dwa float4 z w=0.5 przez SetVertexShaderConstantF (+0x178). Normalizacja używa tablicy 13CE558 i jednego kroku Newtona z oryginalnymi stałymi 3.0/0.5. GFInitVectorMath A5B850 ustawia tylko flagę SSE — nie inicjalizuje tej tablicy. Właściwy inicjalizator A0DB60 tworzy tablicę przez x87 fsqrt i double 1.0, a potem nadpisuje element 64 na 255. To istotne dla zgodności przy długości osi równej 1.

Audyt sprawdza tożsamość EXE, instrukcje i rozmiary ograniczonych zakresów; zapisuje ich hashe. Python odtwarza kandydat tablicy, lecz jego hash nie jest jeszcze dowodem zgodności z x87. Następna bramka: ograniczone wykonanie oryginalnego inicjalizatora i funkcji przygotowania współrzędnych, porównanie macierzy kontrolowanych oraz odzyskanie siły reflection i normal.w. Shader oraz APK pozostają bez zmian. Nie zaliczono odbić ani pełnego etapu materiałów.


## Wykonanie oryginalnego sphere mapping — 2026-11-24

Wykonano ograniczony oryginalny inicjalizator x87: wszystkie 128 elementów tablicy reciprocal sqrt dokładnie zgodne. Następnie oryginalne UpdateLocalisedSphereMapping przeszło 537 własnych macierzy w dwóch ścieżkach (1074 wykonania). Rekonstrukcja daje maksymalny błąd bezwzględny 8.940696716308594e-08 przy tolerancji 1e-6; 209 pełnych wektorów dokładnych float32. Powtarzalny test: python tools/verify_sphere_mapping.py. Dowody: docs/evidence/week-017-sphere-{mapping,oracle}.json. Bez zmiany APK i nowego odbioru Huawei; siła reflection, powiązanie materiału i Android nadal otwarte. Etap 17 pozostaje w trakcie.

Helper windows-sphere-table-oracle.cpp wykonuje tylko pierwsze 90 bajtów inicjalizatora A0DB60, po czym własny epilog równoważy stos i wraca. Nie uruchamia dalszej inicjalizacji silnika. Relokowane są trzy sprawdzone odwołania do prywatnej pamięci; canary poza 512 bajtami tablicy i prawa RX/RO sprawdzają granice. Tablica ma SHA-256 ac4ee1728e55a70a902e34e4c4238219c50cab3077aec033c94c13e233ff4e9f. Poprzednia niepewność dotycząca zgodności tablicy z x87 została rozstrzygnięta pozytywnie.

Helper windows-sphere-oracle.cpp wykonuje ograniczone 917 bajtów 988E80 na własnych rekordach manager/layout i przechwytuje wyłącznie SetVertexShaderConstantF. Sprawdza rejestr początkowy 9, liczbę 2 i wyczyszczenie flagi dirty 0x8000. Cztery klasy odwołań absolutnych mają sprawdzone liczności; oryginalny plik EXE jest weryfikowany pełnym SHA-256 przed wykonaniem. Brak pełnego uruchamiania gry.

Korpus: 25 osiowych/przeskalowanych obrotów i 512 deterministycznych macierzy afinicznych; osobno flaga scalar i SSE. Porównanie używa dokładnie float32 wejścia przekazanego oryginałowi i jego przybliżenia reciprocal sqrt, bez zastępowania go dokładnym 1/sqrt. Różnice zaokrągleń pozostają, mimo zgodnej tablicy. Zerowe osie, macierze osobliwe i pełny zakres transformacji świata nie są odebrane. Dane syntetyczne i oryginalne wyniki pozostają w build; repo zawiera hashe, metryki oraz opis ograniczeń.

30 testów Python przeszło. Kolejna implementacja powinna przenieść sprawdzoną regułę do natywnego kodu i porównać ją na obu ABI Huawei, a następnie powiązać ją z właściwą ścieżką materiału i siłą odbicia. Nie odbiera to jeszcze reflection ani etapu 17.


## Natywne współrzędne sphere mapping na Huawei — 2026-11-24

Natywna reguła sphere mapping jest wdrożona i sprawdzona przez JNI na obu ABI Huawei. Każde przeszło 1074 porównania z oryginalną funkcją PC: 209 wektorów dokładnych, maksymalny błąd 8.940696716308594e-08 przy tolerancji 1e-6. Kontrole niepoprawnych macierzy, pełne testy urządzenia, Pillow/replay i 30 Python przeszły. Dowody: docs/evidence/week-017-sphere-native-*.json. To funkcja przygotowania współrzędnych; renderer nie rysuje jeszcze odbić. Etap 17 i pełny cel pozostają aktywne.

Nowy native/sphere-mapping.hpp rekonstruuje sprawdzoną tablicę, mnoży macierze w jawnym układzie retail row-major i stosuje seed + krok Newtona zamiast dokładnej normalizacji. NativeScene.sphereCoordinates przekazuje dwie macierze float32 i odbiera dwa float4. Odrzucane są niewłaściwe długości, null, nieafiniczne macierze, NaN/infinity, komponenty powyżej 1e6 i zdegenerowane osie. Publiczny helper CPU nie wymaga kontekstu GL. Nie jest jeszcze wywoływany przez rysowanie materiałów.

Budowa testów regeneruje 537 własnych macierzy i 1074 wyniki oryginalnej ograniczonej funkcji Windows. APK testów zawiera tylko własne wejścia i obserwacje liczbowe, bez kodu gry. Obie architektury uzyskały te same metryki błędu, a odtwarzanie scen i pozostałe próby nie wykazały regresji. APK SHA-256: ac6321d4bd5c16165895500ea32e640357987a1b92a6de571f377678523bc651. Przywrócono ARM64.

Otwarta integracja: właściwy tryb shadera i mapy reflection, siła odbicia, składowa w normalnej w GPU, konwersja macierzy obecnego renderera i rzeczywisty materiał testowy. Dodatkowe mapy nie mogą być uznane za obsługiwane przez samą poprawność współrzędnych. Brak odbioru pełnego etapu 17.


## Powiązanie zwykłego materiału reflection — 2026-11-24

Powiązano zwykły tryb odbić 7 z PSHADER_TEXTURE_DIFFUSE_ENV_FOG (wrapper +0x104), teksturą materiału w samplerze 1 i wejściowym czynnikiem koloru z kanału oświetlenia otoczenia (+0x30 w rekordzie 0x70). Audyt tools/audit_reflection_binding.py przeszedł; hashe i ograniczenia: docs/evidence/week-017-reflection-binding.json. Wybór trybu i pochodzenie wartości kanału nadal wymagają integracji; bez nowej zmiany APK ani odbioru GPU. Etap 17 pozostaje w trakcie.

Tablica skoków BA48A8 kieruje tryb 7 do BA2B4F. Ta gałąź pobiera teksturę przez GetReflectionTexture BA9830, ustawia D3D sampler 1 i korzysta z wrappera pixel shadera +0x104. Inicjalizacja B349C2 wiąże ten wrapper z nazwą PSHADER_TEXTURE_DIFFUSE_ENV_FOG; sam wskaźnik zasobu jest pod +0x108. Nie należy mylić tych dwóch offsetów.

Gałąź kopiuje float4 z lightingManager.themeArray + channelByte*0x70 +0x30 do logicznego slotu 0 tablicy stałych. Kolejność nazw stałych managera to INPUT_FACTOR_0, INPUT_FACTOR_1, OUTPUT_FACTOR; metadata wybranego pixel shadera ma OUTPUT_FACTOR, INPUT_FACTOR_0, zatem czynnik wejściowy trafia do c1, a końcowy do c0. Współczynnik reflection nie jest potwierdzony jako pojedyncza liczba w materiale; obserwowana gałąź korzysta z float4 kanału otoczenia. Nie wprowadzono arbitralnej stałej do renderera.

Ograniczenia: brak jeszcze dowodu doboru trybu 7 dla wybranego rzeczywistego modelu, odczytu źródłowych wartości kanału otoczenia, transformacji normal.w i odbioru GPU. Pozostałe tryby reflection/bump mogą mieć inne przypisania. Native loader nadal wymaga pracy nad kompletną obsługą dodatkowych map. Audyt jest statyczny i nie rozszerza zakresu wcześniejszego odbioru diffuse.


## Cechy materiału i rzeczywisty kandydat odbić — 2026-11-24

Parser zachowuje teraz pełne 32-bitowe pole features materiału. Na obu ABI Huawei sześć syntetycznych masek (także bit31) oraz rzeczywista czerwona moneta przeszły: feature5, diffuse1749/reflection27, 50 wierzchołków/96 trójkątów. Łącznie cztery modele i 3271 normalnych zgodnych z oryginalnym konwerterem; 48 054 kontrole siatek na ABI. Pełne kontrole, Pillow/replay i 30 Python przeszły. Dowody: docs/evidence/week-017-reflection-features-*.json. Odbicia nadal nierenderowane; wykryto kolizję ID27 między MAIN i GUI, wymagającą poprawy resolvera. Etap 17 pozostaje otwarty.

Oryginalny loader ABF100 wczytuje pole runtime +0x20 bezpośrednio po pięciu mapach. Native parser wcześniej je pomijał; obecnie MeshMaterial.features i raport JNI zachowują je bez utraty bitów. W zwykłej gałęzi BA17BE–BA182D bit0 oraz pozostała maska równa 4 wybierają tryb7 przy braku specjalnego runtime0x200. Nie jest to reguła zgadywana z obecności tekstur. Audyt reflection-binding rozszerzono o tę gałąź.

Narzędzie find_reflection_meshes.py przejrzało prefiksy 2584 wpisów rodzaju1, znajdując 272 kandydatów z cechami5, diffuse/reflection i bez innych map. To inwentaryzacja prefiksów, nie odbiór ich geometrii. Najmniejszy MESH_TG_REDCOIN_01 ma 1308 bajtów LOD0. Ten jeden model dodatkowo przeszedł natywny parser i niezależne pozycje/indeksy/UV/material slots oraz oryginalne normalne na Huawei. Testy nadal obejmują wcześniejsze trzy modele.

Niezależne lzokay/Pillow potwierdziło tekstury MAIN: diffuse1749 128x128 DXT1 i reflection27 256x128 DXT1. ID27 występuje też w GBANK_GUI_PC jako ikona13x13. Native TextureEntry nie zachowuje banku, a resolver zgłasza niejednoznaczne ID; przed odbiciami trzeba wprowadzić jawny wybór banku świata i sprawdzić kolizje. Dowody: reflection-candidates i reflection-candidate-textures. Nie uznaje się tego za dekodowanie tych tekstur przez nowy renderer.

APK SHA-256: 532f2d7ce3a000e796583f79ed78a0818c348988478ebc3820e3867c289be60f. Przywrócono ARM64. Dalsze bramki: bank tekstur, normal.w, czynnik otoczenia i pełne rysowanie odbicia z porównaniem GPU.


## Rozdzielenie banku świata i interfejsu — 2026-11-24

Naprawiono bank tekstur materiałów: TextureEntry zachowuje bank, a wspólny resolver wybiera wyłącznie GBANK_MAIN_PC i odrzuca duplikaty w tym banku. Na obu ABI Huawei MAIN27 (256x128) i MAIN1749 (128x128) są dokładnie zgodne RGBA z lzokay/Pillow; kolidująca ikona GUI27 jest pomijana. Dwa własne archiwa (duplicate MAIN/GUI-only) odrzucono właściwymi błędami. Pełne kontrole, Pillow/replay i 30 Python przeszły. Dowody: docs/evidence/week-017-world-bank-*.json. Sam materiał odbijający nadal nierenderowany; etap 17 otwarty.

textureIndex zachowuje nazwę banku każdego wpisu. worldTextureEntry rozwiązuje ID tylko w GBANK_MAIN_PC, bez wyboru pierwszego wpisu ani powrotu do GUI. loadMaterialImages używa tego samego helpera co NativeTextureBank.worldPixels. Dotychczasowy ogólny podgląd tekstur zachowuje indeks wszystkich banków; bezpośrednie odczyty przez descriptor pozostają dostępne. Duplikat MAIN i brak MAIN dają odrębne błędy, co testy sprawdzają przed próbą dekodowania własnych, celowo nieużywanych payloadów.

Dwie własne próbki banków mają 216 i 136 bajtów; nie zawierają danych gry. Testy sprawdzają rzeczywistą kolizję MAIN/GUI w textures.big, wymiary oraz pełne SHA RGBA obu tekstur, a także odrzucanie ID 0/-1/brakującego. Nie ma dowodu rysowania reflection: loader materiałów nadal pobiera tylko obsługiwane diffuse. Następna bramka to potwierdzenie normal.w i czynnika otoczenia, po czym podłączenie mapy odbicia do właściwego shadera.

APK SHA-256: c89206a92970e55e846f181d0d6570de4a1511440f86f18971de9e576ac0e8e6. Przywrócono ARM64. Wszystkie wcześniejsze scenariusze, w tym współrzędne sphere mapping i cztery modele, przeszły bez regresji.


## Składowa normal.w w oryginalnym shaderze — 2026-11-24

Oryginalny VSHADER_STATIC_ENV_DIRLIGHT_FOG wykonano na Windows D3D9 HAL ze sprzętowym przetwarzaniem wierzchołków. 63 próby wykazały normal.w=1 dla deklaracji FLOAT3, z kontrolami FLOAT4/w0 i FLOAT4/w1; maksymalna różnica od oczekiwanych kanałów wynosi1. Narzędzie tools/verify_normal_w.py i dowody docs/evidence/week-017-normal-w.json. To kontrolowana deklaracja i własny shader odczytu UV, nie pełny materiał retail. Bez zmiany APK/nowej próby Huawei; 30 Python przeszło. Etap17 pozostaje otwarty.

Tabela deklaracji 129E9CC mapuje typ2 na D3DDECLTYPE_FLOAT3, a skompresowany typ12 na -1 (brak bezpośredniej deklaracji). GenerateD3DDeclaration AB3870 ustawia semantykę TEXCOORD i indeks elementu. ConvertToVBFormatStatic A92740 przygotowuje nieskompresowaną ścieżkę z wyczyszczonym bitem4. Pełne powiązanie wszystkich runtime deklaracji dla modelu nadal wymaga potwierdzenia; nie rozszerza się wyniku FLOAT3 na wszystkie formaty.

Nowy helper używa zweryfikowanych 392 bajtów oryginalnego vertex shadera oraz własnego pixel shadera odczytującego oT1.xy jako RG. Sprawdza siedem normalnych, trzy przesunięcia stałych i trzy deklaracje: FLOAT3 z pozostawionym zerowym paddingiem, FLOAT4 z w0 oraz FLOAT4 z w1. Wariant FLOAT3 zgadza się z w1, a kontrola w0 usuwa przesunięcie. Próba na sprzętowym przetwarzaniu ma identyczny hash63 odczytów jak wcześniejsza próba programowa. Brak fallbacku ze sprzętowego trybu w końcowym helperze.

Korpus jest syntetyczny; oryginalny shader pozostaje tylko w ignorowanym build/normal-w-oracle. Test nie używa oryginalnego pixel shadera materiału, rzeczywistej tekstury ani oświetlenia. Ustala zachowanie wejścia i współrzędnych. Następna praca: powiązać wybrany profil normalnych i rzeczywisty czynnik otoczenia z renderowaniem Androida oraz porównać cały materiał.


## Źródło i dokładny odczyt koloru reflection — 2026-11-24

Odzyskano źródło koloru odbić: ENVIRONMENT.ColourLookupTexture=lighting_colours.tga, ReflectionLookupRow=4 (+0x4c). Oryginalny D3DX25 potwierdził wszystkie3990 pikseli i orientację tabeli190x21; oryginalne LookupFloatColour dało dokładną zgodność190 float4 wiersza odbić. Reguła to float32((bajt+0.5)/255) z zachowaniem precyzji do końcowego zapisu; wcześniejsze zaokrąglenie skali nie było zgodne. Dowody: docs/evidence/week-017-lighting-lookup.json. Bez nowej zmiany APK/Huawei; 30 Python przeszło. Integracja kanału/czasu i renderowanie odbić nadal otwarte.

Odczytano pięć kolejnych tagów definicji ENVIRONMENT, sprawdzając CRC nazw oraz zgodność offsetów z przypiętym schematem i Transfer4558DF. Plik użytkownika data/LightingTable/lighting_colours.tga jest nieskompresowanym24-bitowym TGA190x21. Pole ReflectionLookupRow ma4. BuildFromSource8865C0 używa wartości z ENV+0x4c w LookupFloatColour8860D0 i zapisuje float4 do blendedTheme+0x34. RenderUpdate6B42F0 kopiuje kolorowe pola od blendedTheme+4 do sześciu kanałów danych rysowania o kroku0x1f0, więc wybrany kolor odpowiada kanałowi+0x30. FrameStartB484B0 kopiuje ten float4 do mniejszego rekordu oświetlenia o kroku0x70, którego używa wcześniej odzyskany tryb7. Różne adresy bazowe interfejsów wymagają jawnego traktowania; nie zakładamy jednego layoutu this we wszystkich metodach.

LookupTexture ładuje obraz przez oryginalny import D3DXLoadSurfaceFromFileW z d3dx9_25.dll. Nowy helper używa tej wersji DLL do odczytu całego rzeczywistego TGA oraz ograniczonych134 bajtów oryginalnego LookupFloatColour na prywatnej pamięci RX/RO. Sprawdza relokacje dwóch stałych, pełny SHA EXE i canary wyniku. Wszystkie3990 BGRA pikseli odpowiadają niezależnemu Pillow w orientacji od góry. Wszystkie190 float4 wiersza4 zgadzają się bajtowo z rekonstrukcją; jest w nim50 unikalnych kolorów.

Pierwsza hipoteza z wcześniejszym float32(1/255) nie przeszła. Oryginalne x87 zachowuje precyzję stałej i dopiero wynik zapisuje jako float32. Zgodna reguła nie ogranicza zakresu do1: kanał255 daje około1.00196075. Nie wolno zastępować jej zwykłym bajt/255 ani clampem. Oryginalne piksele i liczby pozostają tylko w ignorowanym build; repo zawiera hashe i metryki.

Powtarzalny test: python tools/verify_lighting_lookup.py. To dowód Windows/danych, bez nowej próby Androida. Do natywnego renderera pozostają parser TGA i definicji otoczenia, wybór/interpolacja kolumny czasu i kanału oraz podłączenie faktora do właściwego materiału. Pełny etap17 nadal nieodebrany.


## Natywny odczyt tabeli oświetlenia na Huawei — 2026-11-24

Wdrożono natywny odczyt lighting_colours.tga i wierszy float4. Na obu ABI Huawei wszystkie 3990 pikseli i190 kolorów odbić są dokładnie zgodne z oryginalnym D3DX25/LookupFloatColour; cztery własne orientacje z ID obrazu oraz uszkodzone dane przeszły kontrole. Pełne testy urządzenia, Pillow/replay i30 Python przeszły. Dowody: docs/evidence/week-017-lighting-native-*.json. Dane gry pozostają osobno; odczyt ENV, wybór kanału/czasu i podłączenie odbić do renderera nadal otwarte. Etap17 pozostaje w trakcie.

lighting-lookup.hpp obsługuje ograniczony profil rzeczywistego pliku: nieskompresowany24-bitowy TGA bez palety, wymiary1..1024, wejście do4MiB, ID obrazu, cztery kierunki zapisu pikseli i opcjonalny standardowy footer z zerowymi offsetami. Nietypowe rozszerzenia/palety/origins, zły footer i ucięte piksele są jawnie odrzucane. Kanoniczne RGBA ma początek w lewym górnym rogu. row(y) stosuje double do (byte+0.5)/255 i zapisuje float32 bez clampowania.

NativeTextureBank.lightingPixels i lightingRow wystawiają ten CPU parser przez JNI. Nie wywołuje go jeszcze renderer materiału. Testy odczytują rzeczywisty TGA z osobnych plików użytkownika; SHA hosta i Huawei:35992669d98ba50526586d00cbe19c14bfa4f01ec2da57055b3cd2a01cdc025c. W APK testów są wyłącznie własne małe obrazy orientacji i hashe oczekiwań; TGA gry nie jest dystrybuowany.

Obie architektury:3990 dokładnych pikseli,190 dokładnych float4 wiersza4 (hash1bc965712a15a10cfa57cf5254cf70ee3a1c833273c26075fcae9488847ab85c), cztery orientacje potwierdzone przez niezależne Pillow. Próby negatywne obejmują null, ucięcia, nagłówki, footer oraz indeksy wiersza. APK SHA-256:88240619c27a39ecb22b6514053cc469e39aa9fb9a5babd8ef85657ca903f894. Przywrócono ARM64.

Kolejna praca: wspólny bounded loader definicji, odczyt62 tagów ENVIRONMENT i czterech indeksów wierszy oraz wybór kolumny/kanału. Dopiero po ich integracji można odebrać rzeczywiste odbicia. Nie zaliczono materiałów reflection ani pełnego etapu17.


## Natywna definicja ENVIRONMENT — 2026-11-24

Natywny parser ENVIRONMENT sprawdza wszystkie62 tagi i pobiera nazwę tabeli oraz cztery indeksy wierszy. Oba ABI Huawei: retail lighting_colours.tga/0,1,3,4 i własne own_lighting.tga/1,2,3,5 zgodne; siedem uszkodzonych kontenerów odrzuconych. Wspólny bounded loader definicji obsługuje teraz także dotychczasowe ENGINE, którego regresje przeszły. Pełne kontrole, Pillow/replay i30 Python przeszły. Dowody: docs/evidence/week-017-environment-native-*.json. Podłączenie polityki do sceny, kolumny/kanały i odbicia nadal otwarte; etap17 w trakcie.

Nowy definition-payload.hpp wydziela odczyt names/game, CRC nazw, wybór definicji, weryfikację zakresów i sentineli chunków, ograniczone zlib oraz zakres wybranego payloadu. Zastępuje tę samą część ENGINE bez zwiększenia limitów. environment-policy.hpp waliduje prefix, nazwę pliku, kolejność wszystkich62 tagów, skończoność16 pól float i dokładny koniec payloadu. Z62 pól45 jest int32,16 float, jedno CCharString. Dla używanych czterech wierszy obowiązuje zakres0..1023; po wczytaniu tabeli potrzebna jest jeszcze kontrola względem jej wysokości. Nazwa jest bezpieczną pojedynczą nazwą pliku, bez separatorów i .. .

Test JNI porównuje dane użytkownika z niezależnym hostem i sprawdza własną definicję o zmienionej nazwie/wierszach. Błędy: CRC names, ostatni tag, nadmiar payloadu, trailing zlib, próba ścieżki poza katalog, wiersz1024 i NaN. Weryfikacja ostatniego tagu zapobiega pozornemu zaliczeniu tylko pierwszych pól. Nie są to pełne parametry świata zaimplementowane w runtime; nieużywane wartości są walidowane i pomijane. NativeTextureBank.environmentPolicy zwraca wybrane ustawienia, lecz renderer jeszcze ich nie przechowuje.

APK SHA-256:74349ea92494683c6b8df720d2c882aee025219cb04875a6e226aba18c9506f6. Przywrócono ARM64. Następny krok: powiązać tę politykę z tabelą w scenie i rzeczywistym materiałem, sprawdzając wiersze przy ładowaniu. Pełna logika czasu/światła i kanałów pozostaje dalszą pracą w zakresie roadmapy.


## Dane oświetlenia w sesji sceny i korekta macierzy — 2026-11-24

SceneLighting łączy politykę i kanoniczny obraz, sprawdzając nazwę oraz cztery wiersze względem wysokości. SceneActivity odczytuje nazwę z ENV i wskazany plik użytkownika z limitem 4 MiB, przed wczytaniem materiałów. Sesja wymienia dane dopiero po pełnym sukcesie. Brak zastępnika dla błędnego pliku. Nowy JNI getter udostępnia wymiary, indeksy i wybrany wiersz kolorów. Shader jeszcze tych danych nie stosuje.

Na obu ABI Huawei sprawdzono retail 190x21/0,1,3,4 oraz własne 190x21/1,2,3,5 i dokładne przełączenie wiersza reflection. Sześć błędów (nazwa, ucięcie, zbyt niska tabela, tag, deskryptory, null) zachowuje kompletny poprzedni stan i wartości float32. Powrót do retail jest dokładny. Dane przetrwały odtworzenie kontekstu w trzech teksturowanych scenach. Dowody: evidence/week-017-scene-lighting-{device,reference,texture-oracle,replay}.json.

Znaleziono i poprawiono wcześniejszy walidator sphere mapping. Poprzedni korpus miał przesunięcie w 12/13/14, więc potwierdzał arytmetykę osi dla własnych danych, lecz nie pochodzenie layoutu. Oryginalne SetWorldTransform 9881F0 i SetViewTransform 988350 używają przesunięcia w 3/7/11 i końcowego wiersza 0/0/0/1. Rozszerzony helper wykonuje oba settery i sprawdza ich wyniki bajtowo przed sphere mapping. Native akceptuje ten układ, a test sprawdza także niezmienność osi pod samym przesunięciem. 537 par daje 2148 wykonań setterów i 1074 porównania współrzędnych na ABI: 209 dokładnych wektorów, max 8.940696716308594e-08 przy niezmienionej tolerancji 1e-6. Dowód: evidence/week-017-sphere-retail-layout.json. Wcześniejszy udany raport sceny zachowano osobno jako initial-device; końcowy obejmuje poprawkę.

Końcowy APK SHA-256: 1e57d7b2c6c307768e63312f7cf94423425f802c9783d779db785fc227b5081f. Pełne kontrole, Pillow/replay i 30 testów Python przeszły. Przywrócono ARM64. Nadal otwarte: wybór/interpolacja kolumn i kanałów, adapter macierzy renderera i właściwy shader reflection z rzeczywistą mapą i porównaniem obrazu. Etap 17 oraz pełny cel pozostają aktywne.


## Oryginalny pixel shader environment kontra GLES — 2026-11-24

Wdrożono moduł GLES environment shader i porównano go z oryginalnym pixel shaderem PC dla224 własnych prób RGB/alpha. Oba ABI Huawei:210 dokładnych,14 różnic najwyżej1,zero poza tolerancją1. Próby obejmują8 faktorów (także >1 i ujemny), fading oraz cutout. Potwierdzono ograniczenie składowych c1 powyżej1 w badanym przebiegu oryginału. Pełne kontrole, Pillow/replay i30 Python przeszły. Dowody: docs/evidence/week-017-environment-shader-*.json. Moduł nie jest jeszcze podłączony do rzeczywistego modelu; UV reflection, filtracja i pełny materiał nadal otwarte.

Windows helper wykonuje zweryfikowany PSHADER_TEXTURE_DIFFUSE_ENV_FOG (104 bajty, SHA179b22db86781579f0a248d8e829c58120b1be3ad09ea92983478694e933b21c) na D3D9 HAL. Wszystkie tekstury i dane wejściowe są własne: diffuse RGB120/50/30, reflection100/160/220, vertexRGB128, c0.rgb0.5. Osiem c1, cztery drawAlpha i siedem textureAlpha daje224 przypadki. Materiał używa GREATER ze skalowanym ENGINE/base240 i SRCALPHA/INVSRCALPHA podczas fadingu. Alfa0 pozostawia niebieskie tło niezależnie od koloru reflection. Oryginalny shader pozostaje tylko w build; APK testów zawiera własne obserwacje i hashe.

Faktor(2,1.5,0.5) dał ten sam R/G co(1,1,1), a B jak(0.5,0.5,0.5). To potwierdza górne ograniczenie do1 w tej ścieżce. Moduł GLES ogranicza stałe, dodaje wkład reflection do2*diffuse*vertexRGB*c0 i zachowuje uprzednio zweryfikowaną kwantyzację alfa4096 przed cutout. Negatywny testowy faktor obejmuje minimum -0.5; wartości poniżej tego zakresu nie zostały odebrane.

createEnvironmentProgram udostępnia wspólny moduł z osobną mapą reflection i współrzędnymi z normal.xyz/w1 oraz dwiema osiami sphere. Kontrolowana próba używa tekstur1x1 i stałej normalnej; jej wynik nie dowodzi poprawności współrzędnych ani filtrowania. Probe zachowuje wiązanie jednostki1 i atrybutu normalnej, usuwa własne zasoby i odtwarza stany. Dotychczasowe obrazy scen oraz odzyskanie kontekstu przeszły bez regresji.

APK SHA-256:2f26bb6db869a778d52ca53f1c73560f63acc7217c2c0fda85886d95e6c6b12a. Przywrócono ARM64. Dalszy krok: rzeczywista mapa reflection monety, normalne w VBO, adapter widoku, powiązany kolor oświetlenia i sprawdzenie obrazu z obu stron. Etap17 nadal w trakcie.


## Odbicia na rzeczywistym modelu monety — 2026-11-24

Podłączono materiał feature5 (diffuse MAIN1749, reflection MAIN27), normalne i sphere mapping do produkcyjnego renderera GLES2. Podgląd czerwonej monety działa na Huawei w ARM32 i ARM64; oba ABI dają pełny obraz CRC32 eeff8254. Obraz sprawdzono także wizualnie. Odtworzenie kontekstu EGL zachowuje obraz; zmiana azymutu kamery, zmiana kolumny oświetlenia i wygaszanie mają sprawdzony powrót, a praca w tle ustaje. Każdy profil 30/60 FPS zebrał 121 klatek. Budżet: 1 draw, 54 rysowane trójkąty, 2524 B buforów, 2 tekstury / 196608 B RGBA. Pierwsza próba ujawniła błędne oczekiwanie testu 96 tri /2776 B; niezależny czytnik potwierdził 42 trójkąty materiału sentinel, więc skorygowano oczekiwanie, bez zmiany renderera.

Pełna kontrola obu ABI, niezależny odczyt tekstur Pillow, replay i 30 testów Python przeszły. APK SHA256: 50a832e7280166c2c1f3b62a1316e9ab2cac2e9e04eff03b17bbd0058651f15a. Dowody: docs/evidence/week-017-reflection-coin-{device,textures,replay,counts,initial-failure,summary}.json. Kod odrzuca pozostałe nieobsługiwane mapy zamiast je pomijać.

Zakres pozostaje podglądem: kolumna oświetlenia 0 jest jawnie stała, bez wyboru czasu/kanału świata; podstawowy kolor wierzchołków nadal pochodzi z przybliżonego oświetlenia podglądu. Dwa azymuty nie dowodzą obu stron monety. Nie wykonano pełnego porównania obrazu tego modelu z Windows ani odbioru filtrowania i oświetlenia świata. Etap 17 pozostaje W TRAKCIE; tygodnie 18–208 i cel wydania 1.0 pozostają otwarte.
