# Tydzień 13 — natywna scena testowa

Status: ODEBRANE dla geometrii syntetycznej; 2026-11-23.

Zakres: sześcian i podłoże generowane przez własny kod. Nie są to modele ani mapa Fable.
Raport odbioru: `docs/evidence/week-013-device.json`.

## Implementacja

Przycisk **Pokaż scenę 3D C++** otwiera `SceneActivity`. Java zarządza powierzchnią EGL,
cyklem życia i limitem 30/60 FPS. `native/scene-jni.cpp` tworzy shadery, VBO i rysuje
całą geometrię przez OpenGL ES 2. JNI jest wywoływany raz na rysowaną klatkę;
budowanie macierzy i krok ruchu pozostają w C++.

Scena używa kamery Z-up, projekcji perspektywicznej i `modelPlacement` z etapu 10,
włącznie z przelicznikiem model/world 0.01 i oryginalnymi znakami osi.
Sześcian ma bok 100 jednostek modelu, czyli jedną jednostkę świata.
Ruch pochodzi z interpolacji natywnej symulacji 60 Hz z etapu 11; do demonstracji
jest skalowany i zawijany w obrębie podłoża. Nie jest to ruch postaci ani fizyka gry.

Profil minimalny:

| Zasób | Wielkość |
| --- | --- |
| Bufor powierzchni | 640×360, RGBA8, głębokość co najmniej 16 bitów |
| Geometria | 42 wierzchołki, 14 trójkątów |
| VBO | 1008 B, pozycja XYZ + kolor RGB |
| Rysowanie | 2 draw calls na klatkę, test głębokości |
| Tekstury sceny | 0 |
| Domyślny limit | 30 FPS, przełącznik 60 FPS |

Nie przypisujemy tych liczb przyszłej scenie świata. Rozmiar bufora nie określa
całej pamięci GPU: sterownik i system mogą utrzymywać więcej buforów i kopii.
Powierzchnia zachowuje proporcje 16:9, zamiast rozciągać bufor na pionowy ekran telefonu.
Odczyt oryginalnych tekstur pozostaje dostępny w dotychczasowym podglądzie tego samego APK.

## Czas życia zasobów

Wszystkie operacje GL wykonuje wątek GLSurfaceView. Sesja Java synchronizuje dostęp
do obiektu C++; zamknięcie jest idempotentne i odrzuca dalsze wywołania.
Pauza usuwa callback Choreographer, zatrzymuje GLSurfaceView i resetuje kotwicę zegara.
Po utracie kontekstu stare nazwy GL są zapominane, a shadery i VBO powstają od nowa.
Stan symulacji pozostaje w tej samej sesji CPU. Zniszczenie Activity zwalnia sesję
po zatrzymaniu wątku powierzchni; zasoby GPU należą do niszczonego kontekstu EGL.

## Testy i budowa

`NativeSceneChecks` uruchamia produkcyjny renderer C++ na obu ABI Huawei.
Sprawdza postęp ruchu, oba przyciski limitu i co najmniej 120 klatek na ustawienie.
Raport pamięci jest pobierany po oknie pomiarowym, nie w każdej klatce.
Metryki obejmują czas CPU/ścienny wywołań GL i JNI; nie mierzą zakończenia pracy GPU.

Następnie próba zatrzymuje ruch i odczytuje pełne 640×360 RGBA przed swapem.
Wymaga widocznego podłoża i kolorowego sześcianu, zapisuje PNG, zasłania ekran,
sprawdza zatrzymanie rysowania, przywraca ten sam ekran i wymaga nowej generacji
kontekstu oraz identycznych pikseli całej sceny. Po zamknięciu sprawdza zwolnienie sesji.
Nie wymagamy równości pikseli pomiędzy różnymi sterownikami lub ruchomymi klatkami.

Builder tworzy świeży katalog staging. Dwie budowy tych samych źródeł porównujemy
przez SHA-256 `classes.dex` i obu bibliotek ELF. Nie wymagamy identycznego SHA całego
podpisanego APK, ponieważ kontener może zawierać różne znaczniki czasu.

Odtworzenie: `./build-android.ps1`, `./build-device-tests.ps1`,
`./verify-device.ps1 -ReportPath build/scene/device.json`.
Test wymaga poprzednich plików danych wyłącznie dla istniejących testów regresji;
sama scena nie potrzebuje zasobów gry. Numer telefonu nie trafia do raportów.

## Wynik i pierwsze budżety

Na obu ARM przeszły próby ruchu, pauzy, zamknięcia sesji i zgodności pełnego obrazu
przed/po odtworzeniu kontekstu. Każde okno pomiarowe zawiera 121 rysowań i 120 odstępów.
Zrzut RGBA z ARM64: `docs/evidence/week-013-scene.png`; geometria zajmuje 13 264 piksele
klatki, a test wyróżnia 979 jasnych pikseli sześcianu. Pozycje zatrzymania zależą od
czasu przebiegu, dlatego CRC między oddzielnymi przebiegami nie musi się zgadzać.

| ABI / limit | Mediana odstępu (ms) | p95 / p99 odstępu (ms) | Mediana pracy CPU/GL submission (ms) | PSS procesu (KiB) |
| --- | ---: | ---: | ---: | ---: |
| ARMv7 / 30 | 33.292 | 33.508 / 33.561 | 0.794 | 75 607 |
| ARMv7 / 60 | 16.645 | 16.944 / 17.224 | 0.997 | 75 667 |
| ARM64 / 30 | 33.330 | 33.587 / 49.615 | 0.767 | 62 937 |
| ARM64 / 60 | 16.639 | 16.836 / 17.218 | 0.938 | 62 989 |

To krótkie próby pod instrumentacją, bez pomiaru GPU i rozgrzewania przez 15 minut.
PSS obejmuje cały proces testowy; nie stanowi pamięci samego renderera. Odstępy
nie potwierdzają stałego czasu każdej klatki ani wydajności oryginalnego świata.
Pierwsze limity konstrukcyjne podglądu to 640×360, jeden VBO 1008 B, dwa draw calls
i 14 trójkątów. Przed zwiększaniem obciążenia będziemy porównywać tę samą scenę.

Dwie świeże budowy dały identyczne SHA-256 DEX i obu bibliotek ELF. Przeszły też
19 testów Python i dotychczasowe próby BIGB/WAD/LZO/GL, niezależne porównania tekstur
oraz pięć scenariuszy replay reguły ojca. Raporty zawierają tożsamość obu APK;
telefon pozostawiono z ARM64.

## Granice i następny pakiet

Ten etap zamyka pierwszy podgląd geometrii, nie renderer oryginalnego świata.
Nadal brakuje terenu, oryginalnych siatek, materiałów, animacji, kolizji i rozgrywki.
Krótkie próby nie zastępują 15-minutowego pomiaru temperatury/throttlingu.
Następny pakiet to rozpoznanie i walidacja sekcji kontenera poziomu dla małego regionu.
