# SlopPort — plan 208 tygodni + 52 tygodnie rezerwy

Opracowano: 2026-11-23. Autor: ChatGPT (Codex); przegląd stanu 2026-11-28: Claude. Aktualne statusy wykonania znajdują się w PROGRESS.md; poniższa tabela określa plan i kryteria odbioru. Tydzień to jednostka efektywnej pracy, nie deklaracja działania agenta w tle ani zarezerwowany termin kalendarzowy.

## Estymacja

**208 tygodni planu bazowego, 260 tygodni budżetu z rezerwą.** Około 4–5 lat przy regularnej dostępności jednej osoby na poziomie 30 godzin pracy inżynierskiej tygodniowo, z pomocą AI i dostępem do testera. To około 6240 godzin bazowych i 1560 godzin rezerwy. Jest to wstępna ocena planistyczna, nie gwarancja ani statystyczny przedział ufności. Przy mniejszej dostępności kalendarz będzie dłuższy. Nowe ustalenia mogą wymagać przekroczenia 260 tygodni.

Stan po odbiorze pakietu 13 (2026-11-23): moduł C++ działa na ARMv7 i ARM64 Huawei; APK odczytuje zasoby natywnie i renderuje testowy sześcian z podłożem w GLES2. Działają stały krok, diagnostyka i odzyskanie kontekstu. Pierwotna blokada NDK została usunięta. Brakuje oryginalnego świata, fizyki, animacji, pełnego AI i rozgrywki; podgląd nie jest gotowym silnikiem. Szczegóły wykonania oraz ograniczenia są w PROGRESS.md i docs/WEEK_013.md.

Zakres 1.0: natywny ARM, osobno wskazane pliki Windows, główna kampania wraz z TLC, zadania poboczne z inwentaryzacji, dotyk, zapis/odczyt, dźwięk, poprawne zachowanie świata i wydajność potwierdzona na Huawei P9 lite. Multiplayer, nowa zawartość, edytor, Vulkan i ulepszanie grafiki są poza zakresem. Zgodność oznacza zachowanie gry; identyczne instrukcje x86 i ARM nie są celem.

REA jest narzędziem analizy, a FableDecomp źródłem ustaleń i ewentualnego kodu po sprawdzeniu licencji oraz przenośności. Nie zakładamy, że upstream ukończy silnik za nas. Największe ryzyko: logika questów jest skompilowanym C++, odrębnym od tekstowych komend scen. Same pliki danych nie zapewniają całej rozgrywki.

## Kamienie milowe

| Tydzień | Wymagany wynik |
|---|---|
| 4 | Powtarzalnie zbudowany moduł C++ uruchomiony na Huawei |
| 13 | Natywny odczyt zasobów i renderer testowy |
| 26 | Fragment oryginalnego świata; dowód wykonalności odtworzenia zadania |
| 39 | Sterowalna postać, kamera, kolizja i animacja |
| 52 | Jedno grywalne zadanie prologu z zapisem i wznowieniem |
| 78 | Walka, AI i przejścia między regionami |
| 104 | Powtarzalne przejście prologu i treningu Gildii |
| 143 | Przejście podstawowej głównej historii |
| 156 | Pierwsze pełne przejście głównej kampanii wraz z TLC |
| 182 | Beta z kompletnym zinwentaryzowanym zakresem funkcji |
| 195 | Kandydat wydania po testach wydajności i zgodności |
| 208 | Wydanie 1.0 po końcowych pełnych przejściach |

## Zasady

Każdy tydzień ma wynik i test odbioru. Orientacyjnie 60% czasu to implementacja/analiza, 25% testy/integracja, 15% profilowanie i utrwalenie ustaleń. Nie odkładamy optymalizacji do ostatniej fazy.

Pierwsze 13 tygodni to plan wykonawczy. Późniejsze pozycje opisują kolejność i oczekiwane wyniki; ich dokładność maleje wraz z odległością. Co 13 tygodni aktualizujemy zakres i szacunek na podstawie faktycznego tempa. W tygodniach 8 i 26 dodatkowo oceniamy ryzyko logiki zadań. Brak dowodu działania oznacza opóźnienie kamienia milowego, nie automatyczne zaliczenie.

Każdy odbiór wymaga działającego builda, scenariusza i wyniku. Film, makieta lub sam kod nie wystarczają. Dane gry, zdekodowane zasoby, numery urządzeń i dane osobowe nie trafiają do repozytorium ani dystrybucji. Testy dodatkowych GPU/API wykonujemy wyłącznie na faktycznie dostępnym sprzęcie.

## Przegląd po pakiecie 13 — 2026-11-23

Kamień milowy 13 odebrano w zakresie natywnego odczytu zasobów i renderera geometrii testowej. Dwie świeże budowy dały identyczne biblioteki ELF i DEX; obie architektury przeszły pomiary oraz odtworzenie kontekstu. Pierwszy profil podglądu to 640×360, 14 trójkątów i dwa draw calls. Krótkie wyniki nie potwierdzają wydajności sceny Fable ani odporności na throttling.

Doprecyzowanie kolejnego pakietu: 14 — zakresy sekcji LEV dla małej mapy StartOakVale, z negatywnymi próbami ucięcia i zakresów; 15 — osobno geometria terenu i zgodność wysokości; 16 — pierwsza statyczna siatka MBANK, bez animacji; 17 — oryginalne materiały i UV. Nie traktujemy odczytanego WAD/TNG jako rozwiązania formatów LEV/MBANK. Najpierw powstanie sprawdzony opis struktury i jej granic, potem integracja z rendererem.

Ryzyko logiki zadań pozostaje wysokie: odzyskana i porównana reguła ojca obejmuje jeden warunek oraz zapis bajtu, nie pełną rozmowę. Kamień milowy 26 nadal wymaga fragmentu świata i szerszego dowodu zachowania zadania. Nie skracamy szacunku 208/260 pakietów na podstawie szybkiego odbioru wąskich prób; brak jeszcze danych do wiarygodnej nowej estymacji całej gry.

## Przegląd stanu — 2026-11-28 (Claude, po krokach 13–21 z PROGRESS.md)

Legenda: ✅ odebrane na Huawei (ARM32+ARM64, verify-device PASS), 🟡 częściowo (zakres/ograniczenia w uwagach), ⬜ otwarte. Numery „krok N” odnoszą się do sekcji Claude w PROGRESS.md; tygodnie to pakiety tego planu.

Stan ogólny: Oakvale (3 poziomy + 9 poziomów tła) z teksturowanym terenem, 666/667 obiektami, mgłą i oryginalnym oświetleniem pory dnia; sterowalny, animowany młody bohater z kamerą TPP. 45–58 FPS na Huawei (cel uzgodniony z użytkownikiem: stabilne 45–50, nie 60). Brak: zadań w runtime, NPC, dialogów, dźwięku, zapisu.

| Tydz. | Status | Uwagi / gdzie |
|---|---|---|
| 14 | ✅ | Kontener LEV, wiele poziomów naraz (`;`, `~` = tło), origin z WLD. |
| 15 | ✅ | Teren, tematy, mieszanie dwóch tekstur, klify; tło co 2. próbkę (krok 14–16). |
| 16 | ✅ | Statyczne siatki MBANK (typ 1) + skinned w bind pose (typ 5, krok 17). |
| 17 | 🟡 | Tekstury, UV, cutout alpha działają; bump/reflection tylko w podglądzie pojedynczego modelu. |
| 18 | ✅ | Rozmieszczenie instancji (oracle placement), 666/667 obiektów Oakvale. |
| 19 | 🟡 | Krok 21: oryginalna tabela oświetlenia (ENVIRONMENT + ENVIRONMENT_OAKVALE, kolumny 36–42, interpolacja godzin). Brak taniego wariantu do porównania; ×2 overbright i kierunek słońca przybliżone. |
| 20 | 🟡 | Limit rozmiaru tekstur, mipmapy; brak testu wielokrotnego otwierania sceny pod kątem pamięci. |
| 21 | 🟡 | Definicje obiektów, ENGINE, ENVIRONMENT, motywy dnia; NPC (CREATURE) nieczytane. |
| 22 | ✅ | Instancja → definicja → model → materiał, raport pominiętych (1 pominięty: strach na wróble, cloth). |
| 23 | 🟡 | Frustum culling grup + far plane = koniec mgły; LOD tylko dla terenu tła, brak LOD obiektów. |
| 24 | ⬜ | Logika zadania istnieje osobno (replay/oracle), niepodłączona do obiektu sceny. |
| 25 | ✅ | WalkActivity: ładowanie regionu bez kopiowania archiwów do RAM. |
| 26 | 🟡 | Scena z terenem i obiektami odebrana; dowód ścieżki questów nadal tylko poza sceną. |
| 27 | 🟡 | Kolizja: wysokość terenu + orientowane pudełka obiektów (ślizganie); brak dokładnych kształtów. |
| 28 | 🟡 | Podążanie za terenem; brak grawitacji/skoków i limitu stoków. |
| 29 | ⬜ | Schody, kroki, narożniki. |
| 30 | ✅ | Ruch skalowany dt (niezależny od FPS). |
| 31 | ✅ | Kamera TPP (krok 19) + omijanie przeszkód: odcinek vs pudełka obiektów i teren, przysuwanie/powrót (krok 23). Pudełka zgrubne. |
| 32 | ✅ | Szkielet: nazwy, rodzice, IBM (krok 20). |
| 33 | 🟡 | Skinning CPU działa; wariant GPU i porównanie kosztu otwarte. |
| 34 | 🟡 | Dekoder 3DAF/XSEQ, nlerp/lerp, pętla; brak porównania póz z Windows. |
| 35 | ✅ | Krok 22: idle/chód/bieg, prędkość z MovementVector klipu (2.67 / 6.5 m/s), crossfade 0.2 s. Ręczne porównanie z Windows otwarte. |
| 36 | 🟡 | Drążek + rozglądanie dwoma palcami; brak przycisków akcji. |
| 37 | ⬜ | Wybór obiektu i zasięg interakcji. |
| 38 | 🟡 | Dziecko-bohater (MESH_YOUNGHERO_02) chodzi po Oakvale; brak trasy prologu i tkaniny (cloth pomijany). |
| 39 | ⬜ | Pomiary p50/p95/p99 po rozgrzaniu — do zrobienia na bieżącej scenie. |
| 40–52 | ⬜ | Bez zmian względem planu. |

Zmiana kolejności (TODO na najbliższe pakiety, priorytet od góry):
1. ~~**35** — prędkość z MovementVector i blend~~ — zrobione (krok 22).
2. ~~**31** — kamera omijająca przeszkody~~ — zrobione (krok 23).
3. **33** — skinning na GPU (paleta kości w uniformach) i odzyskanie FPS po oświetleniu (56 → 47). ✅ ZROBIONE 2026-11-29 (krok 24: Mali maxVertexUniforms=1024, ~56 FPS stojąc i w biegu, fallback CPU zostaje).
4. **17/38** — tkanina (cloth) bohatera i stracha na wróble: rozpoznać układ, minimum statyczny fallback. ✅ minimum ZROBIONE 2026-11-29 (krok 25: dokładny układ rekordów, statyczny fallback, +36 meshy, strach na wróble widoczny). Symulacja — otwarte.
5. **19** — gradient nieba (SkyTop/Bottom), cieplejsze glow/bloom, region → temat z CRegionDef.EnvironmentTheme zamiast stałej. ✅ niebo + region→temat ZROBIONE 2026-11-29 (krok 26: tekstury SkyTexture0/1, DXT5, REGION_OAK_VALE_INTRO → ENVIRONMENT_THEME1). Otwarte: chmury, glow/bloom.
6. **21/49** — NPC: definicje CREATURE, wczytanie i rozstawienie mieszkańców Oakvale (idle). ✅ minimum ZROBIONE 2026-11-29 (krok 27: 30 mieszkańców, 13 rodzajów, idle z CAppearanceDef, GPU skinning, LOD1 >12 m, cull 45 m; 42–52 FPS). Ubrania ✅ krok 30 (2026-11-30). Otwarte: harmonogram idle z silnika.
7. **37/40** — interakcja z obiektem (drzwi, NPC) i pierwsze zdarzenie świata; potem **24** (logika zadania w scenie). ✅ minimum ZROBIONE 2026-11-29 (krok 28: rozmowa z NPC — przycisk w zasięgu 2.5 m, NPC i bohater obracają się do siebie, napis, zdarzenie FIRST_TALK). Drzwi ✅ krok 31 (2026-11-30: 7 drzwi Oakvale wyjętych z batcha, animacja OPEN, kolizja wyłączana). Kwestie NPC z text.big ✅ krok 32 (powitania wg głosu, heurystyka). Głos NPC ✅ krok 33 (Dialogue.lut, dekoder Xbox ADPCM). Lipsync ✅ krok 34 (wizemy z dialogue.big na kościach twarzy). Otwarte: ScriptDialogue, logika zadania (24).
8. **27–29** — dokładniejsza kolizja i schody; **39** — raport wydajności po rozgrzaniu. ✅ minimum ZROBIONE 2026-11-29 (krok 29: kolizja trójkątowa z geometrii renderu, schody/ganki do 0.45 m, ślizg po przeszkodach; raport 5 min: 40–60 FPS, PSS ~190 MB stabilnie). Otwarte: prawdziwe dane kolizji Fable, zjazd po stromiznach, pomiar z temperaturą w dłuższej sesji.

Szacunek 208/260 tygodni bez zmian: postęp w grafice i animacji jest szybszy od planu, ale ryzyko logiki zadań (24, 40–52) nie zostało jeszcze zredukowane.

## Tygodnie 1–13 — narzędzia i natywny fundament

| Tydz. | TODO | Odbiór |
|---|---|---|
| 1 | Zdiagnozować odmowę uruchomienia NDK i błąd JDK dotyczący android.jar; ustalić działający zestaw narzędzi. | Minimalny program C++ kompiluje się od zera; jeśli blokada trwa, zależne prace pozostają zablokowane. |
| 2 | Uporządkować budowę APK, JNI i wariantów ARMv7/ARM64. | Oba warianty bibliotek zbudowane od zera; raport określa ABI faktycznie uruchomione na Huawei. |
| 3 | Zapewnić dostęp do przypiętych wersji REA/FableDecomp i sprawdzić warunki wykorzystania kodu. | Wynik jednej lokalnej analizy funkcji Fable.exe z adresem, dowodami i ograniczeniami. |
| 4 | Zintegrować natywny czytnik BIGB z Androidem i cyklem życia aplikacji. | JNI zwraca znaną liczbę wpisów i odrzuca ucięty plik na telefonie. |
| 5 | Przenieść GBANK i DXT/BGRA na C++, zachowując porównania z Java. | C++, Java i niezależny dekoder zwracają zgodne wyniki dla 390 mipmap. |
| 6 | Dodać sprawdzony LZO1X, framing Fable i bazową mipmapę. | Pozostałe cztery tekstury frontendu działają; błędny strumień jest bezpiecznie odrzucany. |
| 7 | Zinwentaryzować zależności jednego fragmentu prologu i rozpocząć analizę kodu jego zadania. | Lista wymaganych plików, definicji i funkcji; rozdzielone dane oraz logika. |
| 8 | Odtworzyć minimalny warunek i zmianę stanu rzeczywistego zadania. | Ten sam mały scenariusz daje zgodny wynik Windows/rekonstrukcja; przegląd wykonalności. |
| 9 | Zbudować narzędzia powtarzania wejść oraz porównania stanów. | Jeden scenariusz można wielokrotnie odtworzyć bez ręcznego ustawiania flag. |
| 10 | Ustalić jednostki, osie, transformacje i zasady obliczeń zmiennoprzecinkowych. | Testy kamer i modeli nie odwracają skali ani kolejności transformacji. |
| 11 | Uruchomić natywną pętlę ze stałym krokiem symulacji. | Limit 30/60 FPS nie zmienia prędkości testowego ruchu. |
| 12 | Podłączyć pomiary klatek, CPU, pamięci i I/O; obsłużyć pauzę i utratę kontekstu GL. | Brak aktywnej pętli w tle, poprawne wznowienie i raport z Huawei. |
| 13 | Zintegrować natywny podgląd i prostą geometrię testową. | Powtarzalny build, pierwsze zmierzone budżety i aktualizacja planu. |

## Tygodnie 14–26 — formaty i pierwsza scena świata

| Tydz. | TODO | Odbiór |
|---|---|---|
| 14 | Odtworzyć kontener poziomu dla małego regionu. | Parser wyjaśnia zakresy sekcji bez zgadywania długości. |
| 15 | Odtworzyć teren i jego podział na fragmenty. | Wysokości oraz granice zgadzają się z danymi odniesienia. |
| 16 | Wczytać pierwszą oryginalną statyczną siatkę MBANK. | Poprawne wierzchołki, indeksy i granice modelu; błędne indeksy odrzucone. |
| 17 | Podłączyć materiały, UV i mieszanie powierzchni. | Modele nie mają białych tekstur, odwróconych UV i błędnej przezroczystości. |
| 18 | Odtworzyć rozmieszczenie instancji w świecie. | Pozycje wybranego zestawu obiektów porównane z Windows. |
| 19 | Dodać podstawowe oświetlenie z tanim wariantem dla Huawei. | Czytelna scena i porównany koszt obu wariantów. |
| 20 | Wprowadzić zarządzanie zasobami i ograniczony cache tekstur. | Wielokrotne otwieranie sceny nie powoduje stałego wzrostu pamięci. |
| 21 | Odczytać definicje potrzebne dla jednego obiektu i NPC. | Parametry są pobierane z danych użytkownika. |
| 22 | Połączyć instancję, definicję, model i materiał. | Deterministyczne rozwiązywanie identyfikatorów i jawna diagnostyka braków. |
| 23 | Dodać frustum culling i podstawowy LOD. | Koszt rysowania spada bez znikania obiektów, które powinny być widoczne. |
| 24 | Podłączyć próbkę logiki zadania do rzeczywistego obiektu sceny. | Zdarzenie świata uruchamia odtworzoną zmianę stanu w runtime ARM. |
| 25 | Dodać kamerę testową i ładowanie wybranej sceny. | Można obejrzeć region bez kopiowania całych archiwów do RAM. |
| 26 | Odebrać pierwszą scenę i ponownie oszacować zadania. | Na Huawei działa teren z obiektami; istnieje dowód ścieżki odtworzenia questów. |

## Tygodnie 27–39 — ruch, kamera i animowana postać

| Tydz. | TODO | Odbiór |
|---|---|---|
| 27 | Odtworzyć kolizję terenu i statycznych obiektów. | Promienie i kontakty pokrywają się z widoczną geometrią. |
| 28 | Dodać kontroler postaci, grawitację i ograniczenia stoków. | Brak spadania przez podłoże i wchodzenia po niedozwolonych ścianach. |
| 29 | Dodać schody, kroki i kontakty ze ścianami. | Testowa trasa przechodzi przez schody oraz narożniki bez zakleszczenia. |
| 30 | Odtworzyć obrót i ruch niezależny od FPS. | Zgodna odległość w ustalonym czasie przy 20/30/60 FPS. |
| 31 | Dodać kamerę trzecioosobową i unikanie przeszkód. | Kamera nie przechodzi przez ściany na trasie testowej. |
| 32 | Odczytać szkielet bohatera i bind pose. | Zgodna hierarchia oraz położenia kości. |
| 33 | Zaimplementować skinning z wariantem odpowiednim dla GPU. | Poprawna deformacja i porównanie kosztu CPU/GPU. |
| 34 | Odtworzyć klipy animacji oraz interpolację. | Zgodne pozy kluczowe, czas i zapętlenie. |
| 35 | Zintegrować bezczynność, chód i bieg. | Brak podwójnego przesunięcia postaci i rażącego ślizgania stóp. |
| 36 | Dodać drążek dotykowy, kamerę i podstawowe przyciski. | Dwa palce jednocześnie sterują ruchem i widokiem. |
| 37 | Odtworzyć wybór obiektu oraz zasięg interakcji. | Powtarzalny wybór celu w kontrolowanych pozycjach. |
| 38 | Umieścić dziecko-bohatera w oryginalnym fragmencie prologu. | Gracz przechodzi wyznaczoną trasę na Huawei. |
| 39 | Naprawić ruch i zmierzyć scenę po rozgrzaniu telefonu. | Raport p50/p95/p99, pamięci oraz błędów sterowania. |

## Tygodnie 40–52 — pierwszy grywalny fragment

| Tydz. | TODO | Odbiór |
|---|---|---|
| 40 | Dodać zdarzenia świata i stany obiektów dla jednego zadania. | Zdarzenia nie są emitowane wielokrotnie przez błąd pętli. |
| 41 | Wczytać teksty, fonty i potrzebne symbole UI. | Poprawne identyfikatory, znaki i łamanie dialogów. |
| 42 | Odtworzyć minimalną rozmowę oraz jej przejścia stanu. | Rozmowę można rozpocząć i zakończyć zgodnie z oryginałem. |
| 43 | Uruchomić pierwszy kanał audio i fragment banku dźwiękowego. | Właściwy dźwięk bez wczytywania całego banku. |
| 44 | Odtworzyć start, postęp i zakończenie wybranego zadania prologu. | Sekwencja zdarzeń porównana z Windows. |
| 45 | Podłączyć nagrodę oraz minimalny stan gracza. | Nagroda przyznaje się raz, także przy ponowieniu interakcji. |
| 46 | Dodać wersjonowany zapis prototypowy i bezpieczne zatwierdzanie. | Przerwany zapis nie niszczy poprzedniego slotu. |
| 47 | Odtworzyć z zapisu bohatera, obiekty i postęp zadania. | Wznowienie w trzech punktach prowadzi do poprawnego zakończenia. |
| 48 | Dodać UI zadania, pauzę i wszystkie potrzebne akcje dotykowe. | Cały fragment można przejść bez klawiatury i ADB. |
| 49 | Odtworzyć ograniczone zachowanie NPC potrzebne temu zadaniu. | NPC nie blokuje obowiązkowej interakcji lub przejścia. |
| 50 | Połączyć instalację, wybór danych i wejście do grywalnego fragmentu. | Nowy użytkownik nie musi ręcznie edytować konfiguracji. |
| 51 | Usunąć blokady i sprofilować najdroższe miejsca fragmentu. | Trzy kolejne próby kończą zadanie; znane jest wąskie gardło. |
| 52 | Odebrać pierwszy grywalny fragment i przeliczyć kolejny rok. | Jedno zadanie można rozpocząć, ukończyć, zapisać i wznowić na Huawei. |

## Tygodnie 53–65 — walka i stan bohatera

| Tydz. | TODO | Odbiór |
|---|---|---|
| 53 | Uporządkować encje, własność komponentów i usuwanie obiektów. | Tworzenie i niszczenie wrogów nie zostawia wiszących odwołań. |
| 54 | Odtworzyć zdrowie, obrażenia i stany śmierci. | Znany zestaw trafień daje zgodne wyniki i przejścia stanu. |
| 55 | Wczytać broń, parametry i wyposażanie. | Zmiana broni aktualizuje model i parametry bez utraty przedmiotu. |
| 56 | Odtworzyć atak wręcz i jego fazy animacji. | Okno zadawania obrażeń jest poprawne i niezależne od FPS. |
| 57 | Dodać wykrywanie trafienia i reakcje na uderzenie. | Jeden cios nie zadaje wielokrotnych obrażeń temu samemu celowi. |
| 58 | Odtworzyć blok, odrzut i przerywanie ataku. | Testy obejmują obronę, atak od tyłu i śmierć podczas animacji. |
| 59 | Dodać namierzanie celu i kamerę walki. | Dotykowa zmiana celu respektuje dystans i dozwolone cele. |
| 60 | Odtworzyć pociski oraz podstawowy łuk. | Lot i kolizja działają w tej samej kolejności przy różnych FPS. |
| 61 | Odtworzyć zasób magii i pierwszy czar. | Koszt, efekt i odnowienie porównane z Windows. |
| 62 | Dodać doświadczenie i wymagane statystyki. | Nagrody i rozwój nie zmieniają się po zapisie/odczycie. |
| 63 | Zintegrować HUD zdrowia, magii i celu. | Wskaźniki są zgodne ze stanem wewnętrznym po walce i wznowieniu. |
| 64 | Dodać porażkę i powrót do poprawnego stanu gry. | Porażka nie pozostawia aktywnych ataków ani duplikatów encji. |
| 65 | Odebrać małą arenę testową walki. | Powtarzalne starcia i pomiar kosztu systemów na Huawei. |

## Tygodnie 66–78 — AI i połączone regiony

| Tydz. | TODO | Odbiór |
|---|---|---|
| 66 | Odczytać nawigację i połączenia warstw wysokości. | Ścieżki uwzględniają schody oraz różne poziomy terenu. |
| 67 | Odtworzyć wyszukiwanie ścieżki i ruch do celu. | NPC dociera do zestawu punktów i omija przeszkody. |
| 68 | Dodać percepcję, widoczność i wybór przeciwnika. | Zgodna reakcja na dystans, przeszkodę i utratę celu. |
| 69 | Odtworzyć podstawowe stany zachowania wroga. | Patrol, pościg, atak i powrót nie zapętlają się. |
| 70 | Zintegrować atak AI oraz reakcje obronne. | Przeciwnik trafia tylko we właściwych fazach i kończy walkę. |
| 71 | Dodać pierwsze różne archetypy przeciwników. | Każdy ma test swojego zachowania, zamiast wspólnej atrapy AI. |
| 72 | Dodać przyjaznych NPC, podążanie i eskortę. | Eskorta przechodzi drzwi oraz granicę regionu bez blokady. |
| 73 | Odtworzyć trwałe identyfikatory i powiązania encji. | Po wczytaniu regionu quest odnajduje właściwe obiekty. |
| 74 | Dodać przejście między dwoma regionami. | Zachowane przedmioty, zdrowie oraz stan zadania. |
| 75 | Odtworzyć spawn, despawn i zasady powrotu obiektów. | Powrót nie duplikuje nagród, celów zadania i otwartych skrzyń. |
| 76 | Dodać doczytywanie i zwalnianie zasobów między regionami. | Kilkanaście przejść nie powoduje stałego wzrostu pamięci. |
| 77 | Zintegrować walkę, eskortę i zmianę regionu. | Scenariusz kończy się po zapisie w jednym i wznowieniu w drugim regionie. |
| 78 | Odebrać AI i ograniczyć koszt odległych NPC. | Profil pokazuje poprawę bez utraty ważnych zdarzeń zadania. |

## Tygodnie 79–91 — ekwipunek, rozwój i interakcje

| Tydz. | TODO | Odbiór |
|---|---|---|
| 79 | Rozszerzyć definicje na przedmioty i kontenery. | Kompletne zależności wymaganych typów, jawne błędy braków. |
| 80 | Dodać ekwipunek, stosy i przenoszenie przedmiotów. | Użycie, sprzedaż i zapis nie tworzą ani nie gubią przedmiotów. |
| 81 | Odtworzyć mikstury, jedzenie i efekty czasowe. | Efekt kończy się prawidłowo po pauzie i zapisie. |
| 82 | Dodać skrzynie, drzwi, klucze i warunkowe interakcje. | Stan obiektu i zużycie klucza pozostają trwałe. |
| 83 | Odtworzyć handel, walutę i wymagane modyfikatory cen. | Kontrolowane transakcje zachowują zgodne salda i przedmioty. |
| 84 | Dodać rozwój umiejętności w Gildii. | Poprawny koszt, wymagania i wpływ zakupionej umiejętności. |
| 85 | Rozszerzyć czary o reprezentantów różnych klas efektów. | Efekt obszarowy, pocisk i wzmocnienie mają test porównawczy. |
| 86 | Odtworzyć pancerz, ubrania i parametry wyposażenia. | Model i statystyki poprawnie zmieniają się również po odczycie. |
| 87 | Dodać niezbędną morfologię i zmiany wyglądu bohatera. | Skrajne konfiguracje nie rozrywają siatki i punktów mocowania. |
| 88 | Odtworzyć reputację, moralność i skutki działań. | To samo zdarzenie zmienia właściwe liczniki jednokrotnie. |
| 89 | Dodać wymagane gesty i interakcje społeczne. | NPC reaguje według zasięgu i stanu; działa wybór dotykowy. |
| 90 | Połączyć handel, wyposażanie, rozwój, UI i zapis. | Pętla kup–wyposaż–użyj–zapisz–wczytaj zachowuje stan. |
| 91 | Odebrać systemy RPG i katalog brakujących definicji. | Typy potrzebne kolejnym questom nie są zastępowane cichymi atrapami. |

## Tygodnie 92–104 — infrastruktura questów i początek kampanii

| Tydz. | TODO | Odbiór |
|---|---|---|
| 92 | Zinwentaryzować rejestrację zadań i graf zależności. | Każdy wymagany quest ma lokalizację kodu, wejścia, zależności i status analizy. |
| 93 | Odtworzyć wspólny cykl życia, sukces i porażkę zadania. | Dwie różne klasy questów używają działających wspólnych mechanizmów. |
| 94 | Dodać serializację stanów questów i odwołań do encji. | Zapis w trakcie zadania odtwarza cele i blokady. |
| 95 | Odtworzyć makra scen, kolejkę komend i synchronizację. | Tekstowe polecenia wykonują się w prawidłowej kolejności. |
| 96 | Dodać kamerę scen, pomijanie i powrót do sterowania. | Pominięta scena daje wymagany stan zgodny ze sceną obejrzaną. |
| 97 | Domknąć dialogi, napisy i obowiązkowe audio. | Pominięcie lub przerwanie rozmowy nie zawiesza zadania. |
| 98 | Rozszerzyć prolog o wszystkie obowiązkowe warunki przejścia. | Działa ścieżka od nowej gry do końca dzieciństwa. |
| 99 | Odtworzyć alternatywy i wybory moralne prologu. | Każda zinwentaryzowana ścieżka daje właściwy stan. |
| 100 | Odtworzyć przejście do Gildii i zmianę etapu życia. | Poprawne flagi, nowy model i sterowanie bohatera. |
| 101 | Odtworzyć trening ruchu oraz walki wręcz. | Trening można ukończyć dotykiem i wznowić z zapisu. |
| 102 | Odtworzyć trening łucznictwa i magii. | Warunki trafień oraz zaliczenia porównane z oryginałem. |
| 103 | Połączyć treningi, nagrody i wejście w dorosłą kampanię. | Nowa gra dochodzi do odblokowania podstawowej pętli questów. |
| 104 | Odebrać prolog i Gildię jako ciągły fragment kampanii. | Dwa przejścia z różnymi wyborami i zapisami pośrednimi na Huawei. |

## Tygodnie 105–117 — pierwsza część kampanii

Nazwy i grupowanie rozdziałów służą planowaniu. Faktyczna kolejność odblokowania musi wynikać z grafu questów ustalonego w tygodniu 92, a nie z ręcznego wymuszania stanu według tej tabeli.

| Tydz. | TODO | Odbiór |
|---|---|---|
| 105 | Domknąć tablicę questów, przyjmowanie i wymagania reputacji. | Nie da się ominąć warunków ani uruchomić dwóch kopii zadania. |
| 106 | Odtworzyć Wasp Menace i wymagany cel bojowy. | Zadanie kończy się bez ręcznego ustawiania flag. |
| 107 | Domknąć regiony początkowe i brakujące obiekty ich zadań. | Cała wymagana trasa ma działające przejścia i zapisy. |
| 108 | Odtworzyć zadanie Orchard Farm z ochroną lub atakiem na cel. | Sukces i porażka zależą od rzeczywistego stanu obiektów i NPC. |
| 109 | Domknąć przeciwne wybory i rozgałęzienia tej grupy questów. | Obie strony wyboru przeszły test oraz zapis/odczyt. |
| 110 | Odtworzyć Trader Escort i wymagane zachowania eskorty. | Kupcy przekraczają regiony i zachowują powiązania po odczycie. |
| 111 | Zintegrować kolejne wymagane regiony oraz ich definicje. | Brak niewidocznych ścian i brakujących obowiązkowych przejść. |
| 112 | Odtworzyć drogę do obozu bandytów i warunki dostępu. | Stan świata oraz ekwipunek rzeczywiście sterują dostępem. |
| 113 | Odtworzyć starcie z Twinblade i jego fazy. | Działają walka, zakończenie i nagroda na Huawei. |
| 114 | Zintegrować wymagane spotkania i odkrycia fabularne etapu. | Rozmowy odblokowują poprawną dalszą grupę zadań. |
| 115 | Przejść cały pierwszy odcinek kampanii z nowej gry. | Postęp nie wymaga komend deweloperskich. |
| 116 | Poprawić rozbieżne stany i błędy zapisów tego odcinka. | Powtórzone przejście nie odtwarza zgłoszonych blokad. |
| 117 | Odebrać pierwszy odcinek i przeliczyć koszt kolejnych questów. | Raport pokrycia opisuje rzeczywiście rozegrane ścieżki. |

## Tygodnie 118–130 — środkowa kampania i Arena

| Tydz. | TODO | Odbiór |
|---|---|---|
| 118 | Odtworzyć kolejną obowiązkową grupę zadań, w tym powiązania archeologa według grafu. | Każdy warunek wejścia i zakończenia ma potwierdzone zdarzenie. |
| 119 | Odtworzyć White Balverine i brakujące zachowania przeciwników. | Zgodne obrażenia, nawigacja i warunki szczególnej walki. |
| 120 | Zintegrować wymagane wydarzenia Knothole Glade i obronę celu. | Fazy i fale przeciwników startują we właściwej kolejności. |
| 121 | Odtworzyć przygotowanie oraz wejście na Arenę. | Zachowane wyposażenie, wymagania i stan bohatera. |
| 122 | Odtworzyć pierwsze rundy Areny. | Poprawne zaliczenie, rozliczenie i dozwolone przerwanie. |
| 123 | Odtworzyć kolejne rundy i specjalnych przeciwników. | Nie ma atrap pomijających brakujące mechaniki. |
| 124 | Odtworzyć finał Areny, wybór gracza i nagrody. | Każda wymagana alternatywa daje właściwe flagi fabularne. |
| 125 | Dodać następstwa Areny w reputacji, dialogach i questach. | Świat reaguje na faktyczny wynik gracza. |
| 126 | Odtworzyć dalsze obowiązkowe rozmowy i ratunek archeologa zgodnie z grafem. | Prawidłowe przejście do następnego rozdziału. |
| 127 | Domknąć mechaniki oraz dane wymagane w środkowym rozdziale. | Brak nierozstrzygniętych zależności blokujących jego ukończenie. |
| 128 | Rozegrać rozdział różnymi zestawami broni i czarów. | Postęp nie zależy od jednego przypadkowo działającego sposobu walki. |
| 129 | Poprawić sceny oraz zapis w trakcie serii wydarzeń. | Zapisy przed i po wydarzeniu prowadzą do zgodnego następnego stanu. |
| 130 | Odebrać środkowy rozdział i profil Areny. | Znane najgorsze czasy klatek i lista rozstrzygniętych braków. |

## Tygodnie 131–143 — zakończenie podstawowego Fable

| Tydz. | TODO | Odbiór |
|---|---|---|
| 131 | Odtworzyć warunki wejścia na późną trasę, w tym Graveyard Path. | Bramy, przedmioty i rozmowy respektują stan kampanii. |
| 132 | Odtworzyć zagadki i otwarcia dalszych przejść. | Zła kolejność działań nie niszczy możliwości rozwiązania. |
| 133 | Odtworzyć ratunek Scarlet Robe i przejście do uwięzienia. | Właściwe powiązania postaci, przedmiotów oraz następnego etapu. |
| 134 | Odtworzyć ograniczenia więzienia i związane sekwencje. | Ograniczenia nie przenoszą się na grę po wyjściu z tego etapu. |
| 135 | Odtworzyć ucieczkę i odzyskanie wyposażenia. | Ekwipunek wraca bez duplikacji; ponowienie sekwencji jest bezpieczne. |
| 136 | Odtworzyć starcie z Krakenem i wymagane zachowania specjalne. | Fazy działają przy różnych FPS i po wznowieniu aplikacji. |
| 137 | Odtworzyć późne spotkania Hook Coast i walkę z Maze zgodnie z grafem. | Poprawna zmiana dostępności świata oraz kolejnych zadań. |
| 138 | Odtworzyć sekwencję celów rozłożonych między regionami. | Dozwolona kolejność odwiedzin nie pozostawia błędnych znaczników. |
| 139 | Odtworzyć stan Gildii i świata przed finałem. | Obowiązkowe sceny oraz blokady wejścia porównane z odniesieniem. |
| 140 | Odtworzyć finałową walkę podstawowej historii z Jack of Blades. | Działają fazy, porażka, zwycięstwo i rozliczenie. |
| 141 | Odtworzyć końcowy wybór dotyczący miecza i jego skutki. | Obie gałęzie poprawnie zapisują się i umożliwiają dalszy postęp. |
| 142 | Przejść podstawową główną historię od nowej gry. | Brak ręcznych flag oraz pomijania niedziałających questów. |
| 143 | Naprawić blokady i odebrać podstawową kampanię. | Powtórzone krytyczne próby dają poprawny stan wejściowy TLC. |

## Tygodnie 144–156 — The Lost Chapters

| Tydz. | TODO | Odbiór |
|---|---|---|
| 144 | Odtworzyć uruchomienie kampanii TLC po podstawowej historii. | Obie wspierane gałęzie poprzedniego finału poprawnie kontynuują. |
| 145 | Wczytać północne regiony oraz materiały środowiska. | Brak brakujących powierzchni, tekstur i obowiązkowych przejść. |
| 146 | Odtworzyć nowe archetypy wrogów i ich szczególne efekty. | Zgodne zachowanie, nawigacja, obrażenia i nagrody. |
| 147 | Odtworzyć obowiązkową trasę dostępu do nowej części świata. | Bohater dociera do następnego zadania bez komend deweloperskich. |
| 148 | Odtworzyć nowe interakcje, Oracle i wymagane dialogi TLC. | Warunki fabularne i dostępność celów pozostają po odczycie. |
| 149 | Odtworzyć pierwszą grupę obowiązkowych późnych celów. | Zaliczenie jednokrotne, prawidłowa nagroda i zmiana świata. |
| 150 | Odtworzyć pozostałe cele oraz alternatywne rozwiązania. | Każda wymagana przez graf gałąź ma test przejścia. |
| 151 | Domknąć warunki wejścia do finału TLC. | Do finału prowadzi prawidłowy zestaw stanów i wyposażenia. |
| 152 | Odtworzyć smoczą postać końcowego bossa TLC. | Kamera, fazy, porażka i ponowna próba działają na telefonie. |
| 153 | Odtworzyć finałowe wybory, maskę i sceny zakończenia. | Wymagane zakończenia tworzą poprawne końcowe zapisy. |
| 154 | Zintegrować dozwoloną rozgrywkę po zakończeniu historii. | Nie przywracają się zakończone obowiązkowe zadania. |
| 155 | Przejść główną kampanię wraz z TLC od nowej gry. | Pierwszy kompletny zapis testu wszystkich obowiązkowych rozdziałów. |
| 156 | Naprawić blokady i odebrać główną historię z TLC. | Powtórzone krytyczne fragmenty potwierdzają poprawki; to jeszcze nie 1.0. |

## Tygodnie 157–169 — zawartość poboczna

| Tydz. | TODO | Odbiór |
|---|---|---|
| 157 | Zamknąć inwentaryzację pobocznych zadań i wydarzeń 1.0. | Każda pozycja ma identyfikator, zależności, status kodu i scenariusz. |
| 158 | Odtworzyć pierwszą grupę pobocznych questów według wspólnej mechaniki. | Każdy quest ma ścieżkę sukcesu i dozwolonej porażki. |
| 159 | Odtworzyć poboczne zadania eskorty i ochrony. | Wspólne poprawki nie psują głównej kampanii. |
| 160 | Odtworzyć poboczne zadania bojowe i dodatkowe fale. | Działają cele, nagrody i właściwe reguły powtórzeń. |
| 161 | Odtworzyć questy zależne od reputacji i wyborów. | Sprawdzone warunki dostępności oraz wzajemnego wykluczania. |
| 162 | Odtworzyć poboczne zadania wymagające szczególnych interakcji. | Brakująca mechanika jest wykonana, nie zastąpiona automatycznym zaliczeniem. |
| 163 | Domknąć sekrety, klucze i warunkowe wejścia objęte inwentaryzacją. | Odkrycie i wykorzystanie pozostają trwałe po odczycie. |
| 164 | Odtworzyć zagadki drzwi oraz próby zależne od bohatera. | Każdy rodzaj warunku ma dodatni i ujemny test. |
| 165 | Odtworzyć dodatkowe aktywności i minigry wymagane w 1.0. | Poprawne wyniki, stawki, nagrody, wyjście i zapis. |
| 166 | Odtworzyć poboczne questy oraz wydarzenia specyficzne dla TLC. | Granice regionów i finał kampanii nie usuwają aktywnych celów. |
| 167 | Testować konflikty zadań głównych i pobocznych. | Równoczesne questy nie przejmują błędnie tych samych NPC. |
| 168 | Rozegrać pełną listę zawartości pobocznej i naprawić blokady. | Każda pozycja ma wynik testu lub jawny brak blokujący betę. |
| 169 | Odebrać pokrycie zawartości i przeliczyć potrzebną rezerwę. | Braki pozostają widoczne; szacunek zależy od rzeczywistej listy. |

## Tygodnie 170–182 — kompletność systemów i beta

| Tydz. | TODO | Odbiór |
|---|---|---|
| 170 | Domknąć zachowanie miast, NPC i upływu czasu. | Testowa doba oraz opuszczenie regionu nie psują harmonogramów. |
| 171 | Domknąć reakcje społeczne, przestępstwa i straż. | Właściwa reakcja na czyn, naliczona jednokrotnie. |
| 172 | Odtworzyć wymagane relacje i interakcje z mieszkańcami. | Stan relacji zachowuje się po zapisach i przejściach. |
| 173 | Domknąć nieruchomości i związane transakcje. | Własność oraz opłaty nie duplikują pieniędzy po odczycie. |
| 174 | Domknąć fryzury, tatuaże i trwałe zmiany wyglądu. | Skrajne reprezentatywne zestawy wyglądają i zapisują się poprawnie. |
| 175 | Rozszerzyć audio o muzykę, pozycjonowanie i priorytety kanałów. | Gęsta scena nie blokuje dialogów i nie przekracza budżetu buforów. |
| 176 | Dodać brakujące obowiązkowe filmy z danych użytkownika. | Poprawna kolejność, pomijanie, wznowienie i powrót do gry. |
| 177 | Domknąć menu, mapę, dziennik i konieczne ekrany. | Każda funkcja potrzebna do przejścia jest dostępna dotykowo. |
| 178 | Domknąć kontroler i konfigurację przypisań w deklarowanym zakresie. | Można grać i zapisywać z kontrolera; jego brak nie blokuje dotyku. |
| 179 | Zintegrować języki wydania i polskie znaki, gdy są w dostarczonych danych. | Test fontów, tekstów i ścieżek nie zakłada jednego układu wszystkich wydań. |
| 180 | Ustalić finalny format zapisów portu i migracje wspieranych wersji. | Każdy wspierany zapis wczytuje się lub jest bezpiecznie odrzucony. |
| 181 | Zamknąć listę braków i wykonać przekrojowe scenariusze gry. | Brak otwartych pozycji uniemożliwiających deklarowane funkcje bety. |
| 182 | Odebrać betę i zamrozić dodawanie nowych funkcji. | Pełen zakres zinwentaryzowany; dalsze prace dotyczą napraw i jakości. |

## Tygodnie 183–195 — wydajność i zgodność Androida

To końcowa intensywna faza optymalizacji. Profilowanie i naprawy kosztów trwają również we wszystkich poprzednich fazach.

| Tydz. | TODO | Odbiór |
|---|---|---|
| 183 | Zmierzyć miasta, walki, Arenę, bossów i granice regionów na rozgrzanym Huawei. | Raporty klatek, PSS, buforów GPU i I/O; lista rzeczywistych wąskich gardeł. |
| 184 | Zoptymalizować najdroższe miejsca CPU wykazane profilem. | Zmierzona korzyść bez zmian wyników symulacji i questów. |
| 185 | Zoptymalizować GPU: materiały, kolejność rysowania, LOD i efekty. | Mniejszy koszt przy porównanym obrazie bez utraty istotnych obiektów. |
| 186 | Zoptymalizować cache, doczytywanie i piki pamięci. | Trasa przez ciężkie regiony mieści się w budżecie bez narastania PSS. |
| 187 | Dopracować profil niski i adaptację rozdzielczości, jeśli uzasadniona pomiarami. | Profil nie zmienia tempa gry; porównanie w identycznej scenie. |
| 188 | Zmierzyć temperatury i throttling podczas dłuższej sesji. | Minimum 30 minut ciężkiego scenariusza z raportem spadku wydajności. |
| 189 | Zweryfikować ABI, alignment, serializację i różnice obliczeń. | Zgodne stany referencyjne w faktycznie przetestowanych wariantach ARM. |
| 190 | Testować SAF, cofnięcie uprawnień, brak miejsca i zmianę folderu. | Brak uszkodzeń zapisów i czytelne komunikaty zamiast zawieszeń. |
| 191 | Testować uśpienie, audio focus, powrót z tła i odtworzenie procesu. | Wraca poprawna gra albo bezpieczny ekran wczytania. |
| 192 | Rozszerzyć testy na dostępne GPU/API i rozmiary ekranów. | Lista wsparcia wynika z faktycznych prób, nie z założeń. |
| 193 | Testować wspierane wydania danych Windows i niepełne instalacje. | Import odróżnia zgodne dane od konkretnych braków. |
| 194 | Usunąć regresje i ponowić najważniejsze pomiary. | Naprawy kompatybilności nie pogarszają zgodności i wydajności. |
| 195 | Odebrać kandydata wydania i wynik na Huawei. | Brak blokad postępu i znanych uszkodzeń zapisów; osiągnięte uzgodnione progi. |

## Tygodnie 196–208 — pełne przejścia i 1.0

| Tydz. | TODO | Odbiór |
|---|---|---|
| 196 | Rozpocząć pełne przejście dobrej ścieżki na czystym profilu. | Zachowane punkty kontrolne i wszystkie napotkane błędy. |
| 197 | Dokończyć dobrą ścieżkę wraz z TLC. | Pełna kampania przechodzi na kandydacie wydania. |
| 198 | Rozpocząć pełne przejście alternatywnej lub złej ścieżki. | Poprawne alternatywne stany i zapisy kontrolne. |
| 199 | Dokończyć alternatywną ścieżkę wraz z TLC. | Drugie pełne przejście bez ręcznej interwencji deweloperskiej. |
| 200 | Przejść inwentaryzację pobocznych zadań na zgodnych zapisach. | Wszystkie deklarowane pozycje mają potwierdzenie i właściwe nagrody. |
| 201 | Naprawić błędy pełnych przejść oraz sprawdzić wpływ na zapisy. | Naprawy mają test odtworzenia i zachowują poprawny postęp. |
| 202 | Powtórzyć krytyczne fragmenty po naprawach. | Brak regresji bossów, rozgałęzień, przejść i scen. |
| 203 | Sprawdzić długą sesję i wielokrotne zapisy/odczyty. | Brak utraty postępu, narastającej pamięci i degradacji klatek. |
| 204 | Przetestować czystą instalację i aktualizację APK. | Aktualizacja zachowuje wspierane zapisy i dostęp do danych. |
| 205 | Zamknąć instrukcję importu, listę wspieranych danych i ograniczeń. | Osoba z własną instalacją Windows uruchamia grę według instrukcji. |
| 206 | Przygotować powtarzalny build wydania, podpis, sumy i informacje licencyjne. | Brak danych gry i danych osobowych w pakiecie; build odtwarzalny. |
| 207 | Sprawdzić finalny APK na Huawei i wszystkie warunki GOAL.md. | Każdy warunek ma dowód; niespełniony wstrzymuje wydanie. |
| 208 | Przygotować oznaczone wydanie 1.0 i listę błędów nieblokujących. | Działający natywny port spełnia odbiór; publiczna publikacja wymaga osobnej decyzji użytkownika. |

## Rezerwa 52 tygodni

Rezerwa nie jest obowiązkowymi 52 tygodniami pracy po wydaniu. Wstawiamy ją przed opóźniony kamień milowy, kiedy pojawi się konkretny problem. Nie udajemy dziś wiedzy o tym, co dokładnie zajmie tydzień 209 lub 247. Każdy wykorzystany tydzień otrzyma osobne TODO i test odbioru po rozpoznaniu problemu.

| Pula | Tygodnie | Warunek wykorzystania |
|---|---:|---|
| Questy i ukryte zależności stanów | 20 | Brakująca logika C++ albo nieznany warunek blokuje kampanię. |
| Formaty, kompresja i warianty danych | 8 | Parser lub dekoder nie obsługuje danych koniecznych do gry. |
| Wydajność, pamięć i sterownik Huawei | 8 | Profil niski nie osiąga uzgodnionej jakości działania. |
| Animacje, kolizje i AI | 6 | Błąd wspólnej mechaniki blokuje wiele scenariuszy. |
| Zapisy, integracja i regresje kampanii | 6 | Naprawa musi usunąć rozbieżny stan i zachować postęp. |
| Narzędzia, ABI i Android | 4 | Środowisko nie pozwala powtarzalnie budować lub uruchamiać portu. |
| Razem | 52 | 208 + 52 = 260 tygodni efektywnej pracy. |

Jeżeli po wykorzystaniu rezerwy nadal nie da się przejść gry, potrzebny jest nowy szacunek, większe zasoby albo jawna zmiana zakresu. 260 tygodni nie stanowi technicznego górnego limitu. Nie nazywamy demonstracji pełnym portem, żeby zaliczyć termin.

## Warunki wydajności

Cel roboczy: stabilna rozgrywka blisko 30 FPS na Huawei w profilu niskim, 60 FPS jako dodatkowy cel przy zapasie sprzętu. Obecnie nie zostało to osiągnięte w świecie gry. Szczegółowe progi mediany, p95/p99 i RAM ustalamy na realnej scenie w tygodniach 13 i 26. Nie wymyślamy dziś budżetu MB dla silnika, którego jeszcze nie mamy.

Stała trasa, kamera, rozdzielczość i stan świata są warunkiem porównania. Raport obejmuje czas CPU, GPU jeśli dostępny, pamięć, draw calls i I/O oraz test po rozgrzaniu. Oddzielamy ładowanie regionu od aktywnej gry i raportujemy przycięcia, zamiast ukrywać je w średnim FPS. Wydajność statycznego podglądu nie jest wydajnością rozgrywki.

## Aktualizacja i definicja ukończenia

Po każdym tygodniu dopisać rzeczywistą datę wykonania, wersję kodu, dane referencyjne bez danych osobowych, scenariusz, wynik, pomiary i znane braki. Statusy: DO ZROBIENIA, W TOKU, ZABLOKOWANE, ODEBRANE. Tylko ODEBRANE pomniejsza listę prac.

Nie wymagamy pełnej zgodności każdego nieużywanego fragmentu Windows ani identycznych bajtów instrukcji. Wymagamy działania całego zadeklarowanego zakresu gry i sprawdzonych ścieżek zakończenia. Import oryginalnych zapisów Windows jest osobnym rozszerzeniem, nie warunkiem zapisu i odczytu postępu w porcie.

## Źródła i charakter planu

- GOAL.md, README.md, docs/PERFORMANCE.md i docs/TEXTURE_CHECKPOINT.md: rzeczywisty stan SlopPort.
- https://github.com/morluto/rea : narzędzia analizy.
- https://github.com/BuffJesus/FableDecomp : rekonstrukcja i granice gotowości silnika.
- https://github.com/BuffJesus/FableDecomp/blob/main/docs/engine/QUEST_SCRIPTS.md : skompilowana logika questów oraz oddzielne tekstowe komendy scen.

Estymacja i harmonogram są oceną planistyczną AI, nie terminem obiecanym przez autorów repozytoriów.
