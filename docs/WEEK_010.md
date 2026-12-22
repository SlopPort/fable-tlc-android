# Tydzień 10 — współrzędne i transformacje

Status: ODEBRANE dla kontraktu matematycznego PC/ARM. Wykonano: 2026-11-23.
Testy wykonują natywny kod na Huawei VNS-L21; nie renderują jeszcze modeli świata.

## Implementacja i konwencje

`native/coordinates.hpp` zawiera pozycje lokalne i globalne, przelicznik skali modeli,
macierz umieszczenia obiektu, składanie, transformowanie punktu, odwrotność afiniczną,
kamerę lookAt i perspektywę OpenGL ES. Są to własne implementacje C++.
Nagłówek jest przygotowany dla przyszłego renderera; obecny APK pozostaje podglądem tekstur.

- Świat używa Z jako pionu. Pozycję globalną wyliczamy jako `(MapX, MapY, 0) + PositionXYZ`.
  `InitialPosXYZ` jest osobnym polem AI: nie wolno nim zastępować aktualnej pozycji obiektu.
- Modele przeliczamy przez `(appearanceScale * instanceScale) * 0.01f`.
  Nie utożsamiamy jednostki świata z metrem bez dodatkowej kalibracji.
- Oryginalny RHS przechowuje najpierw Up, następnie Forward. Dla `R = Forward × Up`
  macierz umieszczenia ma kolumny `[-R*s, -Forward*s, Up*s, position]`.
  Zachowujemy surowe wektory i ich drobne odchylenia od jednostkowej długości.
- Macierze portu są 4×4, kolumnowe, mnożą wektory kolumnowe. Składamy `parent * local`;
  do OpenGL przekazujemy je bez transpozycji. To odrębny kontrakt od macierzy kości w plikach modeli.
- Kamera portu ma pion Z, układ prawoskrętny i patrzy w kierunku lokalnego −Z.
  Perspektywa przyjmuje pionowy kąt w radianach, dodatni aspect i `0 < near < far`;
  głębokość po podziale przez W mieści się w zakresie OpenGL `[-1,1]`.
  Nie jest to odzyskany kontroler kamery ani projekcja oryginalnego D3D.

## Dowód z oryginalnego PC

Badano wyłącznie EXE SHA-256 `41dc91090ae853715ac06d2e9fc96e5d545381d197ed55d624c642f34509ac10`.
Nazwy z upstream są wskazówkami; kolejność pól sprawdzono w instrukcjach EXE.

| Adres | Obserwacja |
| --- | --- |
| `0x004BC750` | Skala appearance i instance mnożona przez stałą przy `0x01230A5C` równą binary32 `0.01f`. |
| `0x00724290` | Serializacja `RHSetForwardXYZ` do pól fizyki `+0x5c..+0x64`, `RHSetUpXYZ` do `+0x50..+0x58`. |
| `0x00723C80` | GetRHSet wypisuje najpierw wektor z `+0x50`, potem z `+0x5c`; interpoluje i normalizuje każdy osobno. |
| `0x00A357B0` | Budowanie macierzy z RHS, pozycji i gotowej skali, bez normalizacji RHS. 318 B samodzielnego kodu. |

`tools/windows-placement-oracle.cpp` odczytuje ostatnią funkcję z własnego EXE użytkownika,
weryfikuje SHA całego pliku i uruchamia ją w osobnym procesie x86 Windows.
Pamięć kodu zmienia się z RW na RX; wejścia i strażniki bufora obiektu muszą pozostać niezmienione.
Nie uruchamiamy całego silnika. Bajty kodu i zasoby nie trafiają do repozytorium ani APK.
Wspólne sprawdzanie EXE/PE wydzielono z wcześniejszej próby ojca do `tools/windows-oracle-support.hpp`.

## Zasady liczb i wynik

Współrzędne i macierze przechowujemy jako IEEE binary32. Próby ARM kompilujemy bez fast-math
i bez łączenia mnożenia z dodawaniem (`-fno-fast-math -ffp-contract=off`).
Oryginalny x87 może używać szerszej precyzji pośredniej: zgodność oznacza
`abs(actual-expected) <= 2e-7 + 2e-6 * abs(expected)`, a nie identyczne bity.
Odwrotność afiniczna używa double pośrednio i odrzuca względnie osobliwą podstawę
(`abs(det) <= 1e-12 * iloczyn długości kolumn`). Test jej iloczynu z macierzą
dopuszcza błąd bezwzględny `1e-6`. NaN, nieskończoność, przepełnienie,
zdegenerowana kamera i niepoprawna projekcja są odrzucane.

`verify-coordinates.ps1` generuje wejścia z wszystkich trzech map regionu StartOakVale:
980 obiektów, 976 kompletnych orientacji; cztery światła bez orientacji pozostają pominięte,
ogród nie zawiera obiektów. Dodatkowe 131 przypadków bada asymetrię, niejednostkowe
wektory, zerową/ujemną skalę oraz losowe podstawy ze stałym ziarnem.

Na **armeabi-v7a i arm64-v8a** przeszło po **1107 porównań z oryginalnym PC**
i **18 875 asercji**. Sprawdzono także punkt niesymetryczny, przesunięcie ojca,
kolejność parent/local, odwrotność, osie kamery, środek projekcji oraz płaszczyzny near/far.
Każdy wariant odrzucił celowo zmienioną macierz wzorcową.
Regresja po wydzieleniu wspólnej obsługi EXE: 19 testów Python, 512 obserwacji Windows
oraz pięć scenariuszy/31 kroków po trzy powtórzenia Windows i obu ARM — bez rozbieżności.
Przebudowany APK i testy produkcyjnego JNI również przeszły na obu ARM.
Raporty i sumy wejść, oryginalnej funkcji oraz plików wykonywalnych: `docs/evidence/week-010-*.json`.
Raporty nie zawierają numeru telefonu ani ścieżek profilu użytkownika.

## Odtworzenie i granice

Uruchom `./verify-coordinates.ps1` z katalogu projektu przy podłączonym Huawei.
Wymagane: istniejące Visual C++ x86/Windows SDK, NDK 27.2.12479018, Python i ADB.
Skrypt automatycznie wybiera VNS-L21, używa własnego katalogu tymczasowego i usuwa
przesłane próby. Nie instaluje APK ani nie zmienia danych gry.

Odbiór obejmuje matematyczny kontrakt transformacji. Widoczna orientacja prawdziwych modeli,
macierze szkieletu, animacja, kontroler kamery i renderer świata wymagają dalszej pracy.
Następny etap roadmapy: natywna symulacja ze stałym krokiem, następnie pomiary i scena testowa GL.
