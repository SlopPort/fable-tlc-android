# TODO po skończeniu tygodni (SlopPort / Fable TLC na Androida)

Priorytety: **P1** = najważniejsze (mechaniki, animacje, sterowanie), **P2** = ważne, **P3** = dopieszczanie.
Utworzone 2026-12-12 na prośbę użytkownika. Wiele punktów to długi, które zostawały otwarte po drodze (patrz PROGRESS.md).

---

## 1. Migotanie krawędzi obiektów przy ruchu (zgłoszone przez użytkownika) – P1

Objaw: podczas ruchu kamery krawędzie obiektów „pływają”, ząbkują się i migoczą.
Prawdopodobne przyczyny (do potwierdzenia testem A/B na Huawei):

1. **Brak antyaliasingu (MSAA).** Bufor ramki jest prawdopodobnie bez próbek MSAA, więc każda krawędź geometrii zmienia schodki co klatkę.
   - Poprawka: konfiguracja EGL z `EGL_SAMPLES=4` (fallback 2 → 0). Mali/Adreno robią 4×MSAA prawie za darmo (tile-based). Koszt mierzyć FPS-em; cel 45–50 FPS.
2. **Liście, płoty i trawa z alpha-test (cutout).** `discard` daje twarde, migoczące krawędzie, których MSAA sam nie wygładza.
   - Poprawka: **alpha-to-coverage** (`glEnable(GL_SAMPLE_ALPHA_TO_COVERAGE)`) razem z MSAA dla materiałów cutout. Ewentualnie mipmapy alfa z zachowaniem pokrycia (alpha-coverage-preserving mips).
3. **Brak lub złe mipmapy albo filtrowanie tekstur.** Daleki teren i tekstury „mrowią”.
   - Sprawdzić `GL_LINEAR_MIPMAP_LINEAR` wszędzie, dodać filtrowanie anizotropowe (`GL_EXT_texture_filter_anisotropic`, 4×).
4. **Popping LOD / fade** (`batch fading=… fades=26m/45m/64m/110m`). Obiekty zmieniają poziom szczegółów albo pojawiają się skokowo.
   - Sprawdzić, czy przejścia LOD są płynne (dithered fade), i ewentualnie przesunąć progi dalej.
5. **Z-fighting** (decale, ścieżki na terenie): migotanie powierzchni leżących na sobie. Poprawka: `glPolygonOffset` dla decali, a także bliższy znear / dalszy zfar w proporcji.
6. **Rozdzielczość renderu.** Jeśli renderujemy w niższej rozdzielczości i skalujemy, krawędzie się rozmywają i migoczą. Sprawdzić skalowanie powierzchni.

**Stan (kroki 229–231, 237):** 1 ✔ (720p + 4×MSAA), 2 ✔ (A2C), 3 ✔ trilinear (aniso brak na Huawei), 6 ✔ (było 640×360). Opcja „Grafika” w pauzie ✔. Otwarte: 4 (LOD popping), 5 (z-fighting), test w ruchu.

Plan: zrobić przełącznik w ustawieniach (MSAA wył./2×/4×, A2C wł./wył., aniso wł./wył.), zrobić porównawcze zrzuty i nagrania w ruchu, zmierzyć FPS. Ewentualnie dodać FXAA jako tani post-process.

---

## 2. Mechaniki – P1

- **Walka:** prawdziwa walka w Maze (otwarte od dawna). Combo, blok, kontra, flourish, siła ciosu zależna od statystyk, trafienia w plecy, ogłuszenie.
- **AI potworów i NPC:** generatory stworzeń mają tylko spawn. Brakuje AI (patrol, agresja, ucieczka), losowania rodziny, prawdziwych wyzwalaczy aktywacji i respawnu.
- **Łuk / broń dystansowa:** celowanie, amunicja, zoom (na dotyku i na padzie).
- **Wola (magia):** rzucanie czarów, mana, wybór czaru (koło szybkiego wyboru).
- **Doświadczenie:** kule XP (źródło EXPERIENCE_GRANT_* nadal nieznane, zaparkowane), podział siła / umiejętności / wola, ulepszanie u Guildmastera.
- **Morale i wygląd bohatera:** dobro/zło, aureola/rogi, blizny, starzenie się, tatuaże, fryzury.
- **Ekwipunek:** zakładanie broni i pancerzy (widoczne na modelu), mikstury, jedzenie, prezenty, ekspresje.
- **Handel:** sklepy w Bowerstone/Oakvale, ceny, sprzedaż.
- **Zadania (questy):** tablica zadań w Gildii, przechwałki (boasts), karta zadania, nagrody, sekcje questów (Q_*), które już są w zapisie.
- **NPC w miastach:** zachowania mieszkańców (rozmowy, reakcje na bohatera, plotki), straż, kary za przestępstwa.
- **Demon Doors:** warunki otwarcia (teraz tylko przycisk „Otwórz drzwi”).
- **Teleporty Cullis Gate**, mapa świata, szybka podróż.
- **Pora dnia i pogoda:** pełny cykl (jest `hour`), deszcz/śnieg (np. ENVIRONMENT_SNOWSPIRE_SNOWING).
- **Wędkarstwo, kopanie skarbów, klucze srebrne, skrzynie.**
- **Zapis gry:** UI kopii zapasowych (save_backup), wiele slotów, autozapis przy przejściach.
- **Region-graf (krok 225–226):** jest już cały świat. Do zrobienia: przejścia do wnętrz budynków (HeroGuildComplexInside itp.), tytuły regionów z TXT_REGION_* zamiast nazw technicznych.

## 3. Animacje – P1

- **Bohater:** przejścia (blending) między idle, chodem, biegiem i walką. Teraz zmiany mogą być skokowe. Dodać crossfade 0.1–0.25 s.
- ~~**Prędkość animacji chodu dopasowana do prędkości ruchu**~~ (krok 236: już jest – prędkość = root motion klipu 2.67/6.5 m/s) (eliminacja „ślizgania” stóp), plus bieg przy pełnym wychyleniu gałki.
- ~~**Obrót bohatera:**~~ (krok 235) płynny obrót w kierunku ruchu zamiast natychmiastowego.
- **Animacje walki:** zamachy, trafienia, upadek, wstawanie, blok, unik (roll), śmierć.
- **Stworzenia:** pełne zestawy (atak, trafienie, śmierć, chód) dla bandytów, hobbesów, balverine, os, żuków. Dziś głównie idle.
- **NPC:** chodzenie po ścieżkach, gesty w rozmowie, animacje pracy.
- **Cutscenki:** CS_LOOK_LEFT i reszta komend kamery i aktorów, synchronizacja z dźwiękiem.
- **Twarz i usta** przy dialogach (jeśli dane na to pozwalają).
- **IK stóp na nierównym terenie** (P2).

## 4. Sterowanie – UI dotykowe – P1

Obecnie: lewa połowa ekranu = ruch, prawa = rozglądanie, przyciski Blok / Kopnij / Uderz / Otwórz drzwi.
Propozycja:

- **Wirtualna gałka** po lewej (pojawia się tam, gdzie dotknięto), z martwą strefą. Przesunięcie do krawędzi = bieg.
- **Kamera:** przeciąganie prawą połową. Opcje czułości i odwrócenia osi, auto-wyrównanie za bohaterem.
- **Prawy dolny róg – układ „łuku” przycisków** (jak w grach akcji na telefony): duży „Atak” (przytrzymanie = mocny cios), wokół „Blok”, „Unik”, „Wola” (czar), „Łuk”.
- **Przycisk kontekstowy** (Rozmawiaj / Otwórz / Podnieś / Kopnij), który pojawia się tylko, gdy coś jest w zasięgu, zamiast stałych przycisków.
- **Szybki wybór:** koło przedmiotów i czarów (przytrzymanie przycisku → przeciągnięcie palcem).
- **HUD:** pasek życia, woli i doświadczenia (kule), minimapa lub kompas, licznik złota. Wszystko poza obszarem kciuków.
- **Menu pauzy** dotykowe: ekwipunek, zadania, mapa, ustawienia. Duże pola dotyku (min. 48 dp).
- **Edytor układu** (przesuwanie i skalowanie przycisków, przezroczystość). P2.
- Haptyka przy trafieniu i bloku. P3.
- Obsługa safe-area i wycięć ekranu, różne proporcje (19.5:9, tablety).

## 5. Pad (kontroler) – P1

- Obsługa `InputDevice.SOURCE_GAMEPAD` / `SOURCE_JOYSTICK` w WalkActivity: `onGenericMotionEvent` (gałki AXIS_X/Y, AXIS_Z/RZ, spusty AXIS_LTRIGGER/RTRIGGER lub AXIS_BRAKE/GAS) oraz `onKeyDown/onKeyUp` (KEYCODE_BUTTON_A/B/X/Y, L1/R1, START, SELECT, DPAD).
- **Domyślny układ** (styl Xbox / oryginału Fable na Xboxie):
  - Lewa gałka: ruch. Prawa: kamera. L3: przełączenie celowania. R3: wyśrodkowanie kamery.
  - A: akcja kontekstowa. X: atak (przytrzymanie = mocny). Y: Wola. B: unik/rola.
  - LT: blok. RT: łuk / strzał. LB/RB: szybkie przedmioty / czary.
  - D-pad: wyrażenia / szybkie sloty. START: menu pauzy. SELECT/BACK: mapa / zadania.
- Martwa strefa, krzywa czułości, odwracanie osi, **zmiana przypisań w ustawieniach**.
- **Automatyczne przełączanie UI:** gdy pad jest aktywny, chowamy przyciski dotykowe i pokazujemy podpowiedzi przycisków (ikony A/B/X/Y). Po dotknięciu ekranu UI dotykowe wraca.
- Nawigacja padem po wszystkich menu (focus, D-pad, A = wybierz, B = wstecz), także w menu głównym MainActivity.
- Wibracje pada (`InputDevice.getVibratorManager`) przy trafieniu. P3.
- Testy: pad Bluetooth (Xbox, DualShock/DualSense, tani klon) na Huawei. Sprawdzić mapowanie spustów na różnych padach.

---

## 6. Grafika / wydajność – P2

- Rozwiązać problem z punktu 1 (migotanie). Najpierw MSAA + alpha-to-coverage.
- Kamera zbyt blisko pleców bohatera w małych regionach (kolizja kamery przy ścianie, krok 227). Płynniejsze dosuwanie i półprzezroczystość bohatera przy bliskiej kamerze.
- Wnętrza (ENVIRONMENT_INTERNALS): różowe niebo placeholder (krok 228 w toku). Ogólnie: tło wnętrz czarne, bez nieba.
- Bardzo ciemne regiony (jaskinie, Darkwood). Porównać z PC, ewentualnie gamma lub suwak jasności.
- Światła w kopule (dome lights), cienie postaci (blob shadow albo shadow map). Woda: odbicia i fale.
- Wydajność: Snowspire 43 FPS, Greatwood Entrance 45 FPS. Celujemy w stabilne 45–50 (nie gonimy 60). Profilowanie draw calli, łączenie batchy, LOD dla dalekich obiektów.
- Termika i bateria: ograniczanie FPS w menu i na pauzie, tryb oszczędny 30 FPS.

## 7. Dźwięk i muzyka – P2

- Muzyka regionów (zgodnie z motywami), przejścia muzyki przy walce. Ambient (las, miasto, jaskinia).
- Dialogi z dźwiękiem (pliki głosowe) i napisy. Głośności w ustawieniach.

## 8. Pozostałe / techniczne – P3

- Pełne polskie teksty (TXT_*), ustawienia języka.
- Testy automatyczne: objazd regionów (krok 226/227) jako regresja po każdej większej zmianie.
- Porządek w kodzie: WalkActivity jest bardzo duże. Wydzielić sterowanie, HUD, regiony i walkę do osobnych klas.
- Rozmiar APK i danych, wybór lokalizacji danych (karta SD /storage/SDCARD-ID przy braku miejsca).
- Kopie zapasowe zapisu użytkownika przed każdą aktualizacją.

## Status po krokach 242–253 (2026-12-12)
- [x] CS_LOOK_LEFT dla HERO (krok 242).
- [x] Pierwsze AI stworzeń: żuki z generatora w Greatwood błądzą, atakują, blok chroni (245–247). Koszt ~3 FPS (246).
- [x] Bohater rani i zabija żuki; śmierć = przewrócenie (FLIP_01) i zniknięcie po 1,2 s (248, 251, 252).
- [x] Śmierć bohatera: odrodzenie z pełnym HP + 5 s nietykalności, żuki wracają (249–250).
- [x] Dotyk: widoczna wirtualna gałka ruchu (253).
- [ ] Natywne „zagraj raz i zatrzymaj na ostatniej klatce” (leżące ciała, pozy śmierci).
- [x] Szerszenie: latanie HOVER_FORWARD, atak, śmierć FALL_DEAD (256). Nimfa — jeszcze nie.
- [~] XP za zabicie: licznik (257), zapis globalny save/hero_xp (260) i bez 3 rodzajów XP; łup — brak; ekran/animacja śmierci bohatera; sprawdzenie linii wzroku przy ugryzieniu.
- [ ] Pad: gałki i spusty — tylko z prawdziwym padem (pytanie do użytkownika otwarte).
- [ ] LOD popping / z-fighting, migotanie krawędzi przy ruchu (wciąż do zbadania).
- [x] Spadek FPS 55→47: przyczyna — marker() (File.exists) wiele razy na klatkę; cache 1 s → 58 FPS (259).
