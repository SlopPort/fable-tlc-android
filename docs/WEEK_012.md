# Tydzień 12 — pomiary i cykl życia grafiki

Status: ODEBRANE dla diagnostyki i cyklu życia podglądu; 2026-11-23.

Zakres: diagnostyka ruchu syntetycznego i podglądu tekstur. Wyniki odbioru zapisujemy
w `docs/evidence/week-012-device.json`; nie jest to benchmark świata Fable.

## Pomiary

`RuntimeMetrics` przechowuje najwyżej 256 ostatnich odstępów między klatkami
i 256 czasów pracy. Raportuje medianę oraz p95/p99 metodą nearest rank
(mediana dolna dla parzystej liczby próbek). Zbieranie próbki nie alokuje nowych tablic.
Kopie i sortowanie wykonujemy dopiero przy żądaniu raportu. Zmiana limitu 30/60 FPS
rozpoczyna osobne okno pomiarowe; pauza usuwa kotwicę odstępu, zachowując zebrane dane.

Raport zawiera:

- odstępy callbacków prezentacji i czas ich pracy w próbie symulacji;
- czas pracy wątku z `Debug.threadCpuTimeNanos` oraz ścienny czas z zegara monotonicznego;
- przyrost czasu CPU całego procesu z `Process.getElapsedCpuTime`, długość okna oraz
  procent CPU względem jednego rdzenia (może przekroczyć 100% przy wielu wątkach);
- PSS z `Debug.MemoryInfo`, RSS z `VmRSS` procesu, zajętą stertę Java i przydzieloną
  stertę natywną. To różne miary; nie należy ich sumować;
- liczbę dekodowań tekstur, bajty odczytanego payloadu mipmap, rozmiar RGBA oraz
  czasy ścienny i CPU wczytywania/dekodowania/przygotowania bufora;
- liczbę utworzeń kontekstu GL, wysłań tekstury i poprawnych wywołań rysowania.

I/O oznacza tutaj logiczny payload tekstury, nie fizyczne operacje nośnika,
liczbę wywołań systemowych ani wszystkie odczyty indeksu. Licznik RGBA jest sumą
rozmiarów uzyskanych obrazów, nie szczytem pamięci ani bieżącą pamięcią GPU.
Pomiar wczytywania obejmuje również otwarcie pliku i kopiowanie do bufora bezpośredniego.

Podgląd GL rysuje na żądanie: odstępy jego rysowań nie są miarą FPS.
Czas pracy GL to czas CPU/ścienny wywołań renderera i przesłania poleceń, bez oczekiwania
na GPU. Odczyt pikseli służący weryfikacji jest wykonywany poza tym pomiarem.
Próba Canvas mierzy callback symulacji/UI, nie cały koszt rysowania Canvas i kompozytora.
Próbki pamięci i raporty są zbierane na żądanie poza pętlą klatek i mogą wpływać na krótkie próby.

W `SimulationActivity` tekst stanu jest odświeżany co 250 ms zamiast przy każdej
prezentacji. Punkt i symulacja nadal aktualizują się zgodnie z wybranym limitem.
Nie przedstawiamy tej zmiany jako zmierzonego przyrostu wydajności gry.

## Pauza i rzeczywista utrata kontekstu

`TextureActivity` jawnie ustawia `setPreserveEGLContextOnPause(false)`.
Po utracie kontekstu `onSurfaceCreated` tworzy od nowa program i teksturę,
a zachowany obraz CPU jest wysyłany do nowej tekstury przy następnym rysowaniu.
Nie używamy starych identyfikatorów GL w nowym kontekście.

`MetricsLifecycleChecks` sprawdza tę samą instancję Activity i renderera:

1. Wczytuje `FRONTEND_BACKDROP_01` i potwierdza 65 536 B payloadu oraz 524 288 B RGBA.
2. Rysuje przez produkcyjny renderer i odczytuje środkowy fragment 32×32 RGBA przed swapem.
3. Zasłania podgląd innym Activity, czeka na pauzę i potwierdza brak dalszych rysowań.
4. Przywraca podgląd i wymaga wzrostu liczników utworzeń kontekstu i wysłań tekstury.
5. Wymaga zachowania tego samego obrazu CPU oraz zgodności CRC32 fragmentu po wznowieniu.
6. Potwierdza brak dodatkowego dekodowania i brak ponownego odczytu payloadu archiwum.

Odczyt po swapie nie byłby miarodajny, ponieważ zawartość backbuffera może być wtedy
nieokreślona. Weryfikujemy fragment obrazu, nie całą klatkę ani świat gry.
Próba nie zastępuje testu śmierci procesu: po niej Activity może ponownie odczytać archiwum.

Testy `SimulationScreenChecks` nadal sprawdzają zatrzymanie callbacków w pauzie,
wznowienie i zwolnienie sesji C++ przy zniszczeniu ekranu. Raportują osobne krótkie
okna dla przycisków 30 i 60 FPS. Istniejące testy tekstur nadal odtwarzają całe Activity.

## Wynik na Huawei

Na ARMv7 i ARM64 przeszło po **19 kontroli pomiarów i cyklu życia GL**,
19 kontroli ekranu symulacji oraz dotychczasowe 68 522 kontrole symulacji.
W obu ABI licznik kontekstów wzrósł z 1 do 2 w tym samym Activity,
a CRC32 fragmentu przed i po utracie kontekstu wyniosło `807b2c63`.
Payload został odczytany tylko raz. Przeszły również wcześniejsze testy
BIGB/WAD/LZO, porównania tekstur z Pillow/lzokay, replay ojca i 19 testów Python.

Krótkie okna ARM64: mediana odstępu prezentacji 33.289 ms przy limicie 30 FPS
i 16.644 ms przy 60 FPS; mediana pracy callbacku odpowiednio 0.174 i 0.149 ms.
Każde okno zawiera tylko siedem odstępów i osiem czasów pracy. P95 odstępów
wyniosło odpowiednio 49.933 i 33.289 ms — nie potwierdzamy stabilnego 30/60 FPS.
PSS procesu podczas podglądu tekstury wyniosło 48 355 KiB dla ARM64
i 71 978 KiB dla ARMv7; obejmuje również uruchomioną instrumentację testową.
To obserwacje z tej próby, nie budżety przyszłego silnika.

Raport zawiera sumy SHA-256 obu APK, pomiary każdego ABI oraz skróty źródeł.
Telefon pozostawiono z instalacją ARM64.

## Odtworzenie

Zbuduj `./build-android.ps1` i `./build-device-tests.ps1`, następnie uruchom
`./verify-device.ps1 -ReportPath build/metrics/device.json` przy podłączonym Huawei.
Skrypt wymaga sekcji pomiarów i odzyskania GL na obu ABI. Nie kasuje danych użytkownika;
po testach przywraca instalację ARM64.

Metryki są krótkimi próbkami diagnostycznymi. Brakuje jeszcze porównywalnej sceny świata,
pomiaru GPU i próby co najmniej 15 minut pod obciążeniem. Cel 30 FPS rozgrywki pozostaje
niezweryfikowany. Następny pakiet: natywny podgląd i prosta geometria testowa OpenGL ES.
