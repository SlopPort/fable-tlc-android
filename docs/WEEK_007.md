# Tydzień 7 — zależności pierwszego fragmentu prologu

Status: ODEBRANE jako inwentaryzacja, bez grywalnej sceny. Wykonano: 2026-11-23. Autor: ChatGPT (Codex).

## Wybrany fragment

Pierwszy cel to rozmowa z żywym ojcem przed atakiem. Mapa StartOakValeWest, sekcja Q_NewOakValeIntro_PreAttack, binding NOVI_LiveFather, UID 18446741874686306563. Definicja CREATURE_HERO_FATHER: globalny wpis 1569 game.bin, klasa CREATURE, indeks klasy 290. Nie mylić z OVI_DeadFather używającym tej samej definicji w późniejszej sekcji.

W WLD region StartOakVale ma definicję REGION_OAK_VALE_INTRO (globalny wpis 7128) i trzy główne mapy:

| Mapa | Obiekty TNG | Nazwane bindingi | Różne definicje |
|---|---:|---:|---:|
| StartOakValeWest | 874 | 167 | 177 |
| StartOakvaleMemorialGarden | 0 | 0 | 0 |
| StartOakValeEast | 106 | 27 | 39 |

Łącznie 980 obiektów, 194 bindingi i 183 różne definicje obiektów; wszystkie nazwy rozwiązały się w game.bin. Pusty TNG MemorialGarden nie oznacza braku terenu: jego LEV ma 306489 B. Region widzi dodatkowo dziewięć map tła/morza. Współrzędne TNG oraz początki map są zachowane osobno; jednostki, osie i transformacje wymagają etapu 10.

Sekcje mają znaczenie: West zawiera NULL=700, Q_NewOakValeIntro=24, Q_NewOakValeIntro_PreAttack=31, Q__OakValeIntro_PostAttack=119; East zawiera NULL=86 i PreAttack=20. Nazwy bindingów nie są unikalne: np. NOVI_Barrel występuje wielokrotnie. Przyszły runtime musi zachować UID i sekcję, zamiast nadpisywać obiekty w słowniku samej nazwy. UID zapisujemy jako tekst, bez konwersji przez zmiennoprzecinkowy JSON.

## Pliki i granice zależności

| Plik / zasób | Ustalona rola | Stan |
|---|---|---|
| Levels/FinalAlbion.wld | region, mapy, widoczność, początkowe questy | sparsowany |
| Levels/FinalAlbion.wad | po trzy LEV/TNG map prologu | katalog i wybiórczy odczyt sprawdzone |
| Levels/FinalAlbion_RT.stb | runtime cache geometrii świata | obecny; interpretacja później |
| Levels/FinalAlbion.qst | deklaracje questów, w tym Q_SunnyvaleMaster | rozpoznana warstwa danych |
| CompiledDefs/names.bin | wspólne 13593 nazwy | indeks odczytany |
| CompiledDefs/game.bin | 14761 definicji, w tym region i NPC | indeks odczytany; payloady komponentów jeszcze nie |
| CompiledDefs/script.bin | 611 definicji scen i skryptów | indeks odczytany; treść scen jeszcze nie |
| CS_OAKVALE_INTRO_FATHER | CCutsceneDef, globalny wpis 481, indeks klasy 479 | kandydat sceny pierwszej rozmowy |
| graphics/graphics.big | modele, szkielety i materiały | dalsze rozwiązanie grafu wymagane |
| graphics/pc/textures.big | tekstury świata i postaci | format znany, zależności konkretnego NPC jeszcze nie |
| lang/English/text.big | teksty z lokalnego wydania | dalsze odwołania z dialogu wymagane |
| banki dźwięku | konkretne wypowiedzi ojca | nazwy/indeksy do ustalenia po odczycie sceny |

Lista rozdziela stwierdzone wejścia od dalszej analizy. Nie jest pełnym grafem wszystkich modeli, animacji i wypowiedzi kampanii. To zakres dalszych etapów, nie przemilczane gotowe zależności.

Ważne ustalenie formatu: bajt +1 compiled definitions nie jest uniwersalną flagą platformy. Lokalne game.bin/script.bin/frontend.bin mają tam odpowiednio 0x21/0x99/0xDE, przy wspólnej sygnaturze od +5. Czytnik sprawdza nagłówek i referencje nazw, nie odrzuca poprawnego script.bin przez założenie z opisu game.bin.

## Kod i logika

WLD wybiera Q_SunnyvaleMaster. Lokalna analiza potwierdza jego allocator 0x00CDD550 i vtable 0x012C2F64. Jego Main 0x00CDD360 jest koordynatorem.

Właściwa klasa Q_NewOakValeIntro ma allocator 0x00DBEF70, kandydat konstruktora 0x00DAAC00, vtable 0x012D7A28 i Main 0x00DABAC0. Pozostałe sloty: destructor 0x00DBEFA0, RegisterMain 0x00DAACE0, Init 0x00DAADD0, OnPersist 0x00DAADA0. Wskazania potwierdzono na lokalnym EXE; nazwy ról slotów opierają się również na przypiętej dokumentacji upstream.

TNG/definicje dostarczają obiekty i sceny. Logika warunków, postępu i nagród pozostaje skompilowanym kodem. Sama obecność plików nie uruchamia zadania. Wykonano lokalną dekompilację wskazanych funkcji; nie odtworzono jeszcze rozmowy ani żadnej zmiany stanu z porównaniem Windows/ARM. Szczegóły narzędzi i nieudanej pełnej próby REA w WEEK_003.md.

## Implementacja i test telefonu

world_inventory.py czyta tylko metadane WAD i wybrane TNG, WLD oraz indeksy definicji. Dla WAD odczytuje 143320 B metadanych z archiwum 173940664 B. Nie eksportuje całego świata. Obsługuje komponenty PhysicsStandard, PhysicsNavigator i PhysicsLight.

NativeWorldBank/world.hpp to natywny ograniczony czytnik WAD. Weryfikuje oba liczniki, statystyki, alignment, zakresy, nazwy, zależności i końce rekordów. Kopia deskryptora należy do JNI; deskryptor wywołującego pozostaje otwarty. Odczyt wpisu ograniczono do 8 MiB. To zaplecze dostępu do danych, nie parser geometrii ani renderer.

Na Huawei VNS-L21/API 29, osobno ARM32 i ARM64: po 30 kontroli WAD. Sprawdzono wszystkie 796 nazw i kolejność przez SHA-256, sześć LEV/TNG przez rozmiar i SHA-256 względem niezależnego czytnika Python, liczby 874/0/106 obiektów TNG oraz błędne nagłówki, liczniki, alignment, zakresy, zależności, ucięcia i wewnętrzny NUL. Testy tekstur i LZO nadal przechodzą; testy Python rozszerzono do 12. Dane na telefon skopiowano z osobnej instalacji użytkownika, bez zawierania ich w APK. Po testach przywrócono ARM64.

## Powtórzenie

```powershell
python world_inventory.py ../data --output build/prologue-inventory.json
python tools/prologue_code_anchors.py ../Fable.exe --objdump <NDK-bin>/llvm-objdump.exe --output build/prologue-code-anchors.json
./analyze-prologue.ps1
./build-android.ps1
./build-device-tests.ps1
./test-native-textures.ps1
python -m unittest discover -s tests
```

Na urządzeniu wymagany Levels/FinalAlbion.wad w katalogu danych aplikacji, obok poprzedniego frontend.big. analyze-prologue.ps1 wymaga lokalnych narzędzi opisanych w WEEK_003.md; nie pobiera ich ani nie uruchamia EXE. Raporty evidence/week-007-* zawierają fakty, sumy i ograniczenia, bez oryginalnych payloadów i dekompilacji.

Następny odbiór: mały rzeczywisty warunek i zmiana stanu zadania, ze scenariuszem porównującym oryginalny Windows i rekonstrukcję. Nie został zaliczony w tym etapie.
