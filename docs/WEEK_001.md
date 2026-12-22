# Tydzień 1 — odebrany fundament narzędzi

Data: 2026-11-23. Status: ODEBRANE. Autor: ChatGPT (Codex).

## Wynik

Minimalny C++ został zbudowany dla ARMv7 i ARM64 oraz uruchomiony w obu wariantach na Huawei VNS-L21, API 29. Oba wykonania zwróciły slopport-cpp-smoke 468acf02. Agent sprawdził rzeczywiste pliki ELF, ich SHA-256, architekturę oraz raport wykonania. Każdy krok, także sprzątanie, miał kod 0.

Kompilację wykonał użytkownik przygotowanym verify-native.ps1 w zwykłym PowerShellu. NDK działa w tym środowisku; odmowa uruchomienia w poleceniach agenta pozostaje ograniczeniem. Nie zmieniano ACL ani nie przenoszono kompilatora w celu obejścia odmowy.

## Dowody odbioru

| Próba | Wynik |
|---|---|
| NDK | 27.2.12479018, clang 18.0.3, poprawnie uruchomiony poza Work Mode |
| Minimalny C++ ARM64 | ELF machine 183, 5976 B; wykonanie z oczekiwanym wynikiem |
| Minimalny C++ ARMv7 | ELF machine 40, 4368 B; wykonanie z oczekiwanym wynikiem |
| Weryfikacja plików przez agenta | SHA-256 obu ELF zgodne z raportem; właściwe nagłówki i ABI |
| Sprzątanie telefonu | Kody 0; usunięto własne pliki i pusty katalog testowy |
| JDK 8 | javac 1.8.0_462 zbudował wszystkie 12 klas bez błędu android.jar |
| Budowa HostOnly | Podpisany APK zbudowany i sprawdzony |
| Test urządzenia po tej budowie | Start i FRONTEND_BACKDROP_01 przez OpenGL ES 2 |
| Ochrona stabilnego APK | Rzeczywista awaria JDK 21 zatrzymuje pakowanie mimo kodu 0; poprzedni SHA-256 bez zmiany |
| Dotychczasowe testy Python | 6 testów PASS |

Raport syntetycznego testu C++ bez numeru seryjnego: evidence/week-001-native.json. Poprawna suma tego programu nie dowodzi zgodności silnika Fable ani FPS gry.

## Wprowadzone zmiany

build-android.ps1 wybiera zainstalowany JDK 8 dla klas aplikacji albo przyjmuje -Javac. JDK 8 używa -source 8 -target 8, nowsze wersje --release 8. Narzędzia D8 i podpisywanie pozostają przy istniejącym JAVA_HOME. Globalna konfiguracja systemu nie została zmieniona.

Builder przechwytuje stdout/stderr także w sposób zgodny z Windows PowerShell 5.1. Sprawdza kod wyjścia, wewnętrzne błędy javac oraz obecność głównych klas. Kandydat APK jest podpisany i zweryfikowany przed zastąpieniem stabilnego pliku.

native/toolchain-smoke.cpp to minimalny deterministyczny program do sprawdzania narzędzi. verify-native.ps1 kompiluje obie architektury, sprawdza ELF i wybiera Huawei bez zapisywania numeru seryjnego w raporcie. tools/probe-toolchain.py pozwala osobno raportować odmowę narzędzia w ograniczonym środowisku.

Sprawdzono składnię skryptu oraz brakujące NDK: kod 1, status=fail i brak fałszywego potwierdzenia kompilacji lub wykonania. Pozytywna próba została następnie wykonana i zweryfikowana.

## Ustalenia diagnostyczne

JDK 21.0.13 generował klasy, po czym zgłaszał AccessDeniedException podczas zamykania android.jar w zipfs i nadal zwracał kod 0. Pierwotny builder ufał temu kodowi. Działająca ścieżka z JDK 8 i kontrola diagnostyki rozwiązują problem bieżącej budowy, bez deklarowania naprawy samego JDK 21.

NDK w poleceniach agenta odmawia nawet --version. Podstawowe ACL pliku nie pokazały jawnej odmowy, ale nie dowodzi to praw efektywnych całego środowiska. Działanie tego samego kompilatora w zwykłym PowerShellu potwierdziło różnicę środowisk. Nie ustalono dokładnego mechanizmu ograniczenia; nie jest ono błędem źródeł Fable.

Dodatkowa próba GCC Windows utknęła na cc1plus i nie dała poprawnego programu. Własne procesy tej próby zatrzymano. Nie używa się jej jako alternatywy dla zweryfikowanego NDK.

## Powtórzenie i następny etap

```powershell
./verify-native.ps1
./build-android.ps1 -HostOnly
```

Pierwsze polecenie wymaga obecnie zwykłego PowerShella, w którym NDK działa. Drugie potwierdza ścieżkę hosta. Kolejny pakiet TODO to tydzień 2: zbudować APK z bibliotekami ARM obu ABI, sprawdzić paczkę oraz uruchomić natywny odczyt archiwum przez JNI na Huawei. Sam minimalny program C++ nie zalicza tego następnego etapu.
