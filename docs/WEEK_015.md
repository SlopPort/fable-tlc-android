# Tydzień 15 — wysokości terenu i fragmenty

Status: ODEBRANE dla siatki wysokości LEV i podglądu fragmentów; 2026-11-23.
Cel całego portu pozostaje otwarty. Nie ma jeszcze materiałów, obiektów, kolizji ani rozgrywki.

## Odczyt i geometria

`native/level.hpp` udostępnia teraz zweryfikowany `LevelLayout` bez ponownego
parsowania JSON. `native/terrain.hpp` czyta float32 przy +5 każdego 21-bajtowego
rekordu komórki i przelicza `worldZ = rawHeight * 2048.0f`.
Wysokości przechowywane są w wierszach, z krokiem `width+1`; oba końce siatki są obecne.
NaN, nieskończoności i przepełnienie przeliczenia są odrzucane.

Fragment obejmuje do 16×16 pól, czyli do 17×17 próbek. Fragmenty na granicy
niepodzielnej przez 16 mają odpowiednio mniejszy rozmiar. Sąsiadujące fragmenty
korzystają z tych samych globalnych próbek i współrzędnych krawędzi.
Każdy ma własny VBO i indeksy uint16; nie wymagamy indeksów 32-bitowych od GLES2.

Tworzymy dwa trójkąty na pole ze stałym windingiem CCW w płaszczyźnie XY.
Diagnostyka sprawdza liczbę i pozycje wierzchołków, zakres każdego indeksu oraz dodatnie
pole rzutowane każdego trójkąta. To własna regularna triangulacja podglądu, nie dowód
odzyskania oryginalnych przekątnych/LOD zapisanych w runtime STB. Ich zgodność pozostaje
do sprawdzenia przed uznaniem kolizji i obrazu terenu za wierne oryginałowi.

API produkcyjnego JNI: `NativeWorldBank.terrainHeights` i `terrainChunks`.
Druga metoda zwraca wymiary, min/max Z, granice fragmentów, liczniki oraz wynik
kontroli faktycznie wygenerowanych siatek. Payload LEV podlega wcześniejszym
kontrolom sekcji i limitowi 8 MiB. Dekoder nie interpretuje przeszkód ani navmesha.

## Natywny podgląd

Przycisk **Pokaż teren ogrodu Oakvale** wczytuje wyłącznie odpowiedni LEV z
`FinalAlbion.wad`, już używanego przez testy ADB. Odczyt pliku odbywa się poza UI.
NativeScene przechowuje wysokości i fragmenty CPU; upload i rysowanie wykonuje
wątek GL. Kolory są własnym gradientem wysokości z prostym cieniowaniem,
bez używania oryginalnych materiałów, UV i tekstur gruntu.

Wierzchołki są w jednostkach świata i nie przechodzą modelowego mnożnika 0.01.
Podgląd stosuje współrzędne lokalne mapy oraz kamerę Z-up. Globalny origin z WLD
nie jest jeszcze składany z pozostałymi mapami. Dwie pozycje TNG — ojciec na West
i bully na East — potwierdzają kierunek +Y: diagnostyczna wysokość biliniowa
różni się od ich Z odpowiednio o około 0.00018 i 0.00239, wyraźnie mniej niż po
odwróceniu Y. Nie uznajemy tego za odzyskanie interpolacji kolizji.

Po utracie EGL zasoby fragmentów są tworzone na nowo z zachowanego terenu CPU.
Nieużywany VBO sześcianu jest usuwany w trybie terenu. Pauza zatrzymuje callbacki
i wątek rysowania; odtworzenie nie odczytuje ponownie LEV.

## Dane odniesienia i testy

`tools/make_terrain_manifest.py` używa niezależnego czytnika `lev_rw.py` z FableDecomp
`3a03a83e406951c6c3d87b0ba03946b02676ad71`. Kod referencyjny pozostaje w ignorowanym build,
nie trafia do aplikacji. Manifest testowy zawiera SHA-256 wszystkich float32 wysokości
w kolejności little endian i metadane fragmentów, bez tablic wysokości gry.

| Mapa | Próbki wysokości | Fragmenty | Zakres Z |
| --- | ---: | ---: | --- |
| StartOakValeWest | 29 025 | 112 | 0 .. 45.1214523 |
| MemorialGarden | 9409 | 36 | 14.4625101 .. 37.2946053 |
| StartOakValeEast | 12 513 | 48 | 0 .. 26.0883617 |

Na każdym ABI Huawei wszystkie **50 947 float32** zgodziły się bitowo z odniesieniem.
Przeszło po **1962 kontrole terenu**, w tym metadata 196 fragmentów, syntetyczna
niesymetryczna pochylnia 17×19, fragmenty brzegowe 1×3, poprawność topologii oraz
odrzucanie niepoprawnych wysokości i uciętego pliku.

Test rzeczywistego podglądu wymaga załadowania trybu LEV, a nie samej sceny sześcianu.
Mierzy co najmniej 120 klatek na limit 30/60 FPS, zapisuje pełny readback RGBA,
sprawdza pauzę oraz zgodność całego obrazu po utracie kontekstu. Oba ABI dały
CRC32 `e2bd3753`, 30 622 piksele geometrii oraz identyczny obraz przed/po utracie kontekstu.
Obraz renderowanego terenu jest lokalnym artefaktem w `build/terrain/view-arm64.png`,
nie jest dołączany do repozytorium ani APK jako zasób gry.

Budżet podglądu ogrodu: **36 draw calls, 18 432 trójkąty, 360 288 B VBO+IBO**,
bufor 640×360. Wysokości CPU zajmują 37 636 B, do tego dochodzą struktury i sterownik.

| ABI / limit | Mediana odstępu (ms) | p95 / p99 odstępu (ms) | Mediana wywołania renderera (ms) | PSS (KiB) |
| --- | ---: | ---: | ---: | ---: |
| ARMv7 / 30 | 33.301 | 33.560 / 34.009 | 1.255 | 77 224 |
| ARMv7 / 60 | 16.643 | 16.875 / 17.028 | 1.304 | 77 924 |
| ARM64 / 30 | 33.286 | 33.566 / 35.230 | 1.253 | 54 099 |
| ARM64 / 60 | 16.634 | 16.859 / 17.156 | 3.415 | 54 759 |

Każde okno zawiera 121 rysowań / 120 odstępów. To krótkie próby pod instrumentacją,
bez pomiaru GPU i throttlingu; nie stanowią wyniku wydajności gry.
Przeszły również 23 testy Python i istniejące testy parserów, tekstur, replay,
symulacji, metryk oraz syntetycznej sceny GL.

## Odtworzenie i otwarte prace

```
python tools/make_terrain_manifest.py ../data build/terrain/expected.json
python tools/audit_terrain_axes.py
./build-android.ps1
./build-device-tests.ps1
./verify-device.ps1 -ReportPath build/terrain/device.json
```

Otwarte: oryginalna triangulacja/LOD STB, materiały/UV, sąsiadujące mapy i streaming,
kolizje, obiekty oraz animacja. Następny pakiet roadmapy to pierwsza statyczna siatka MBANK.

Późniejsze ustalenie, krok105 (2026-12-05): produkcyjne groundHeight zastępuje biliniowy prototyp oryginalnym samplerem0x81EA50 z naprzemiennymi przekątnymi. Odebrano8192 własne porównania oraz384 zapytania na trzech rzeczywiście załadowanych mapach na każdym ABI Huawei, ze świeżym pełnym verify-device. Dowód: evidence/week-096-terrain-height-sampling.json. Nie jest to odbiór oryginalnej siatki renderowania, LOD ani pełnej kolizji. Szczegóły i aktualny APK są w PROGRESS.md, krok105.
