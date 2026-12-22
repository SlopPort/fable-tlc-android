# Tydzień 16 — oryginalna statyczna siatka MBANK

Status: ODEBRANE dla wybranych siatek statycznych; 2026-11-23.

Zakres: odczyt i podgląd LOD0 wybranych statycznych modeli typu 1.
To nie jest jeszcze obsługa wszystkich rodzin MBANK, animacji i materiałów.

## Kontener i parser

`native/mesh.hpp` znajduje wybrany wpis w bankach `MBANK_*` pliku `graphics.big`,
kontroluje zakresy TOC/payloadu oraz bajtowe długości LOD z deskryptora.
Odczytuje tylko LOD0 wybranego modelu, nie cały bank 243 MB.
Wymaga zgodności nazwy w TOC i nagłówku skompilowanej siatki oraz dojścia parsera
dokładnie do końca zadeklarowanego LOD0.

Własny parser obsługuje nagłówek, kompresowane dane pomocnicze i bind tables,
tożsamościowy root matrix, rekordy materiałów, statyczne bloki rysowania,
parametry kompresji pozycji oraz bufory wierzchołków i indeksów.
Dekompresja używa własnego LZO1X i nowego ograniczonego kursora framingu Fable:
u16 długości, escape u32, bloki stored oraz trzy oryginalne bajty końcowe.
W odróżnieniu od tekstur granicę kolejnego bufora wyznacza zadany rozmiar wyjścia.

Pozycje mogą być float32 albo pakowane 11/11/10 bitów ze znakiem, skalą i offsetem.
Listy i pasy trójkątów są zamieniane na listę uint16. Dla pasów obsługujemy
parzystość, degeneraty i restart `0xffff`; dla list sentinel nie jest poprawnym indeksem.
Każdy zwykły indeks musi mieścić się w buforze, a liczba uzyskanych trójkątów
musi zgadzać się z nagłówkiem. Routing materiału każdego trójkąta jest zachowany
dla późniejszego podłączenia tekstur.

Nie zakładamy, że typ 1 oznacza brak kości: statyczny posąg niedźwiedzia ma 38
wpisów bind tables. Ich framing jest sprawdzany, ale nie uruchamiamy skinningu;
wszystkie obsługiwane bloki renderowania pozostają statyczne.
AnimatedFlag, bloki animated/cloth, powtórzenia instancji, inny root oraz typy
2/3/4/5/6/7/9 pozostają poza tym profilem i są odrzucane jawnie.

Ograniczenia: LOD0 do 8 MiB, blok rozpakowany do 4 MiB, do 256 materiałów i prymitywów,
65535 wierzchołków na prymityw, 262144 łącznie, maksymalnie 3 Mi indeksów po triangulacji
łącznie oraz 512 kości w statycznych bind tables. Rozmiary i zakresy są sprawdzane
przed kopiowaniem/odczytem. Dane są dekodowane, nie wykonywane jako struktury z adresami x86.

## Granice modelu

Raport rozdziela AABB nagłówka LOD oraz AABB obliczone z rozpakowanych pozycji.
Każda pozycja musi być skończona i mieścić się w nagłówku z tolerancją 0.001 jednostki
modelu. Deskryptor TOC i nagłówek LOD również porównujemy z tolerancją 0.001:
w oryginale różnią się dla wybranych modeli nawet o około 0.0000153, więc nie są
tym samym polem i nie należy wymagać ich bitowej identyczności.
Odniesienie testowe przechowuje oba zestawy osobno.

## Podgląd w aplikacji

Przycisk **Pokaż model niedźwiedzia z Fable** wczytuje `MESH_OBJECT_STATUE_BEAR`
z osobnego, oryginalnego `data/graphics/graphics.big` użytkownika.
Plik jest odczytywany poza UI. C++ zachowuje geometrię CPU i tworzy VBO/IBO
na wątku GL. Kamera używa AABB, Z-up i modelPlacement z przelicznikiem 0.01.

Model jest pokazany we własnym gradiencie kolorów i oświetleniu z normalnych
wyliczonych z geometrii, bez oryginalnych normalnych artystycznych, materiałów i tekstur gry.
To geometria posągu, nie animowany niedźwiedź ani działająca postać.
Po utracie kontekstu VBO/IBO powstają ponownie z danych CPU, bez ponownego
wczytania modelu. Pauza zatrzymuje rysowanie, a zniszczenie Activity zwalnia sesję CPU.

## Odniesienie i testy

`tools/make_mesh_manifest.py` pobiera czytniki z przypiętego FableDecomp
`3a03a83e406951c6c3d87b0ba03946b02676ad71` do ignorowanego build.
Wykorzystuje `_parse_mesh_primitives` i `_prim_geometry` niezależnego `fable_core.py`.
Kod referencyjny i oryginalne bufory modeli nie są dołączane do APK/repozytorium.
Manifest zawiera metadane i SHA-256 spłaszczonych float32 XYZ oraz indeksów uint32
w little endian. Sztuczny trójkąt w assets jest własną geometrią, nie zasobem gry.

| Model | Wierzchołki | Trójkąty | LOD0 (B) | Przypadek |
| --- | ---: | ---: | ---: | --- |
| MESH_OBJECT_STATUE_BEAR | 2983 | 6596 | 54 929 | pasy, restart/degeneraty, statyczne bind tables |
| MESH_OLD_VILLAGE_SIGN | 212 | 339 | 3173 | listy i dwa bloki materiałowe |
| MESH_OBJECT_PLATE | 26 | 48 | 971 | dane dummy i packed names, pas + lista |

Testy produkcyjnego JNI porównują każdą pozycję i każdy wynikowy indeks z tym
odniesieniem, liczby, rozmiar LOD, granice nagłówka i granice obliczone z geometrii.
Własny trójkąt sprawdza pozycje float i konwersję windingu, a mutacje obejmują
indeksy poza buforem, sentinel w liście, NaN/infinity, przekroczenie AABB, błędny
zakres bloku i ucięcia. Brak wpisu musi zgłaszać błąd.

Podgląd posągu jest dodatkowo testowany w dwóch oknach po co najmniej 120 klatek
(30 i 60 FPS), z readbackiem pełnego RGBA przed swapem, pauzą i odtworzeniem EGL
w tym samym Activity. Nie mylimy obrazu sześcianu ze spełnieniem tego testu:
test wymaga jawnego trybu MBANK i budżetu oryginalnej geometrii.

Odtworzenie: skopiuj oryginalny `graphics.big` obok dotychczasowych danych testowych
w katalogu aplikacji, zbuduj oba APK i uruchom `verify-device.ps1 -ReportPath build/mesh/device.json`.
Sam parser nie wymaga EXE Windows ani upstream; są one potrzebne wyłącznie do
niektórych narzędzi referencyjnych/regresji budowy APK testowego.

## Wynik na Huawei

Na ARMv7 i ARM64 przeszło po **30 675 kontroli siatek**. Wszystkie 3221 pozycji XYZ
(float32) i 6983 trójkąty trzech modeli zgodziły się bitowo z niezależnym odniesieniem.
Podgląd niedźwiedzia przeszedł pauzę, wznowienie i zgodność pełnego obrazu po utracie
kontekstu. CRC32 RGBA po obu stronach próby i na obu ABI wyniosło `271a04b8`.
Widoczna geometria zajmowała 11 126 pikseli.

Lokalny obraz: `build/mesh/view-arm64.png` — bez dołączania renderu oryginalnego
modelu do repozytorium lub APK. Plik `graphics.big` na telefonie ma tę samą SHA-256
co instalacja hosta; odnotowano wyłącznie hash i rozmiar, nie numer telefonu.

Budżet podglądu: **1 draw call, 6596 trójkątów, 111 168 B VBO+IBO**, bufor 640×360.
Własne oświetlenie geometrii jest obliczane podczas uploadu, nie w każdej klatce.

| ABI / limit | Mediana odstępu (ms) | p95 / p99 odstępu (ms) | Mediana wywołania renderera (ms) | PSS (KiB) |
| --- | ---: | ---: | ---: | ---: |
| ARMv7 / 30 | 33.283 | 33.611 / 33.844 | 0.868 | 82 753 |
| ARMv7 / 60 | 16.637 | 16.891 / 17.007 | 0.945 | 82 813 |
| ARM64 / 30 | 33.285 | 33.610 / 34.146 | 0.836 | 64 792 |
| ARM64 / 60 | 16.640 | 16.882 / 17.283 | 0.918 | 64 852 |

Każde okno: 121 rysowań, 120 odstępów, instrumentacja testowa. To krótkie pomiary
pojedynczego obiektu; nie dowodzą wydajności świata ani zachowania po throttlingu.
Przeszły także 23 testy Python, wcześniejsze testy LEV/terenu/scen/metryk oraz
niezależne porównania tekstur i replay reguły ojca. Raporty i SHA źródeł: `docs/evidence/week-016-*.json`.

Następny pakiet: materiały, UV i mieszanie powierzchni. Nadal otwarte są dalsze LOD,
skin/animacja, oryginalna triangulacja STB, obiekty świata, kolizje i rozgrywka.
