# Wydajność jako warunek projektu

Wymóg użytkownika: możliwie wysoki FPS na możliwie słabym sprzęcie od początku implementacji. Urządzenie bazowe: Huawei P9 lite / VNS-L21; API 29, ARM64 oraz ARMv7. Nie publikować numeru seryjnego, danych konta ani lokalnych ścieżek profilu.

## Już zastosowane

- Brak zewnętrznego frameworka UI, przeglądarki, WebView i sieci w aplikacji; standardowy host Android.
- Oryginalne archiwa jako wejście tylko do odczytu. Dostęp przez deskryptory SAF, bez pełnej kopii i bez dekompresji całego banku.
- Praca plikowa poza wątkiem UI; jeden worker ogranicza konkurencję o pamięć i nośnik.
- Czytnik C++ trzyma jeden TOC na raz, maksymalnie 32 MiB. Katalog Java ograniczony do 1 MiB. Nie są to limity RAM całej przyszłej gry.
- Limity liczby plików, banków, wpisów i długości nazw; kontrola zakresów przed alokacją i odczytem.
- Oddzielne ABI ARMv7 i ARM64; build C++ z optymalizacją O2. Oba wykonano na Huawei; natywny odczyt i dekodowanie 390 tekstur dają zgodne wyniki. To nie jest pomiar FPS świata.

- Podgląd tekstur działa przez OpenGL ES 2; jeden quad i rysowanie wyłącznie po zmianie, zmianie rozmiaru lub wznowieniu. Brak alokacji w kodzie pojedynczego wywołania rysowania.
- Bezpośredni odczyt surowej mipmapy z archiwum, limit rozmiaru podglądu 512, dekodowanie poza UI. Dla tła odczyt 64 KiB danych blokowych zamiast całego archiwum 13,8 MB; RGBA 512 KiB. Nie jest to budżet całego procesu: dochodzą indeks, bufory przejściowe, JVM, UI i sterownik GPU.
- Tekstura jest wysyłana na GPU raz na zmianę lub odtworzenie kontekstu, bez generowania dodatkowych mipmap. Jeden aktualny obraz CPU zostaje do odtworzenia po utracie kontekstu.

## Kontrakt dla przyszłego renderera świata — jeszcze niezaimplementowany

Najpierw minimalny backend OpenGL ES z wykrywaniem możliwości urządzenia. Nie uzależniać działania od Vulkan. Początkowy profil niskiej jakości: bufor 640x360, proste oświetlenie, ograniczone cienie i efekty, dobór poziomu mipmap. Rozdzielczość i detale mają być parametrami; zwiększać je tylko po pomiarach.

Sortowanie po materiale, łączenie wywołań rysowania, odrzucanie poza frustum, LOD i limity zasięgu widzenia. Początkowo proste rozwiązania, następnie optymalizacje potwierdzone profilem. Nie implementować kosztownego occlusion query albo wielowątkowości tylko na podstawie założenia, że będą szybsze.

Strumieniować potrzebne fragmenty świata i mipmapy; ograniczony cache LRU z oddzielnym budżetem CPU/GPU i reakcją na trim-memory. Unikać alokacji, JNI i otwierania plików w pętli renderera. Wysyłać sterowanie i polecenia do C++ zbiorczo.

Symulacja ze stałym krokiem i ograniczeniem nadrabiania, rendering z interpolacją. Nie przyspieszać logiki gry przez wzrost FPS. Wstrzymywać pętlę po utracie aktywności aplikacji; prawidłowo odtwarzać zasoby po utracie kontekstu GL.

## Kryteria pomiaru

Cel bazowy do weryfikacji: stabilne 30 FPS (33,3 ms na klatkę) na Huawei w porównywalnej scenie. 60 FPS jest dodatkowym celem przy zapasie CPU/GPU. Żaden z tych wyników nie jest obecnie osiągnięty ani zagwarantowany.

Mierzyć medianę oraz p95/p99 czasu klatki, CPU, GPU jeśli dostępne, liczbę draw calls, trójkątów, alokacji, PSS/RSS, pamięć tekstur i opóźnienia doczytywania. Raportować zimny start i wynik po minimum 15 minutach obciążenia, aby wykryć throttling. Porównywać tę samą scenę, kamerę, ustawienia i stan zasilania.

Każda zmiana optymalizacyjna wymaga porównania zachowania lub obrazu oraz pomiaru przed/po. Syntetyczny checksum, responsywne menu i szybki odczyt indeksu nie dowodzą FPS rozgrywki. Zgodność zachowania i stabilność mają pozostać mierzalne przy obniżaniu jakości grafiki.

## Diagnostyka z etapu 12

RuntimeMetrics zbiera po 256 ostatnich odstępów i czasów pracy, CPU wątku/procesu, PSS/RSS, sterty oraz logiczne bajty mipmap. Oddzielne okna dla 30/60 FPS są w docs/evidence/week-012-device.json; definicje i ograniczenia: docs/WEEK_012.md. Krótkie próby pod instrumentacją nie stanowią benchmarku gry ani 15-minutowego testu throttlingu. Podgląd GL odzyskuje kontekst w tym samym Activity bez ponownego dekodowania, z porównaniem fragmentu obrazu.
