# Tydzień 9 — powtarzanie wejść i porównywanie stanów

Status: ODEBRANE dla dotychczas odzyskanej reguły. Wykonano: 2026-11-23. Autor: ChatGPT (Codex).

## Wykonane

replay_quest.py wczytuje scenariusz JSON v1, przygotowuje wejścia i uruchamia stanową próbę oryginalnych bloków Windows z etapu 8. Flaga jest ustawiana tylko raz na początku scenariusza. Każdy następny krok używa faktycznego stanu pozostawionego w tym samym buforze obiektu przez wcześniejszy krok. Przykładowe scenariusze są w tests/scenarios/father_intro; nie zawierają zasobów ani kodu gry.

replayFatherIntro w native/prologue.hpp wykonuje całe wejście po stronie C++, przenosząc stan wewnątrz jednej pętli i jednego wywołania JNI. Java podaje tylko stan początkowy i listę zdarzeń. Nie ustawia ani nie poprawia stanu pomiędzy krokami.

compare_replay.py porównuje pełne ślady i wskazuje pierwszą różnicę: ABI, scenariusz, krok, pole, oczekiwaną i rzeczywistą wartość. Weryfikuje również identyczność powtórzeń, sumy śladów, wersję i kolejność pól, stan końcowy oraz tożsamość aktualnego APK. Zmiana liczby kroków jest błędem, także gdy wszystkie wspólne kroki pasują.

## Kontrakt scenariusza

```json
{
  "schema": 1,
  "id": "intro_resume_repeat",
  "rule": "father_intro_boundary",
  "initial_state": {"intro_flag": 0},
  "events": [
    {"reached_commit_boundary": false},
    {"reached_commit_boundary": true},
    {"reached_commit_boundary": true}
  ]
}
```

Aktualnie obsługiwana jest jedna reguła father_intro_boundary. reached_commit_boundary oznacza osiągnięcie oryginalnej granicy zapisu, a nie odtworzone zdarzenie powodzenia lub anulowania dialogu. Nie nazywamy tych wejść nagraniem gry.

Stan początkowy musi być liczbą całkowitą 0..255, zdarzenie prawdziwą wartością JSON boolean. Nadmiarowe pola, reset flagi w zdarzeniu, duplikaty kluczy JSON, nieznana reguła i niewspierana wersja są odrzucane. Limit: 4096 zdarzeń i 1 MiB scenariusza. Pusta lista jest poprawnym scenariuszem. JNI waliduje własne wejścia niezależnie od parsera Python.

Ślad kroku ma sześć pól: step, before, reached_commit_boundary, needs_intro, after, needs_intro_after. Do sumowania każde pole jest bez znaku, 32-bit little-endian. Nie sumujemy zależnej od platformy reprezentacji tekstowej. Oddzielna suma scenariusza wiąże wynik z wejściami; suma całego pakietu scenariuszy jest związana z raportem urządzenia i APK.

## Odbiór

| Scenariusz | Stan początkowy | Kroki | Sprawdzany przebieg |
|---|---:|---:|---|
| intro_resume_repeat | 0 | 6 | zatrzymania przed zapisem, zapis i ponowne wejścia |
| already_seen | 1 | 4 | pomijanie początkowej ścieżki |
| noncanonical_255 | 255 | 3 | brak normalizacji nietypowej wartości |
| empty | 0 | 0 | pusta sekwencja i pusty ślad |
| repeated_before_store | 0 | 18 | wielokrotne zatrzymania i stabilny stan po zapisie |

Pięć scenariuszy, łącznie 31 kroków. Każdy wykonano trzy razy na Windows i trzy razy w każdym ABI Huawei VNS-L21/API 29. Na ABI: 15 uruchomień scenariuszy i 93 porównane kroki; wszystkie wartości oraz sumy śladów są zgodne. Windows używa tych samych dwóch oryginalnych fragmentów co w etapie 8, w kontrolowanym otoczeniu, bez resetowania obiektów pomiędzy krokami.

Dodatkowo sprawdzono odrzucanie błędnych wejść JNI i limitu 4097 zdarzeń oraz akceptację 4096 zdarzeń. Przeszło 19 testów Python. Test na kopii rzeczywistego raportu celowo zmienia wynik kroku; porównywarka zgłasza dokładną pierwszą różnicę zamiast przejść na podstawie samego końcowego stanu. To test diagnostyki; nie jest zmiana kodu oryginalnej gry ani danych telefonu.

Przeszły także dotychczasowe kontrole tekstur, LZO, WAD i 512 pojedynczych przypadków reguły ojca. Nowy APK z natywnym replay zainstalowano na telefonie; przywrócono ARM64 bez usuwania danych.

## Powtórzenie

```powershell
./verify-quest-replay.ps1
./verify-quest-replay.ps1 -Scenario ./tests/scenarios/father_intro/intro_resume_repeat.json
python -m unittest discover -s tests
```

Komenda buduje oba APK, generuje wzorzec Windows dla wybranego pliku lub katalogu, uruchamia testy obu ABI i zapisuje build/father-replay/comparison.json. Dotychczasowe wymagania Windows Build Tools, danych na telefonie i podpisu pozostają opisane w WEEK_008.md/README. Scenariusze można zmieniać i ponawiać bez ręcznej edycji flag pomiędzy krokami.

Dla samego przechwycenia Windows można wywołać replay_quest.py z parametrami --oracle, --executable, --output oraz opcjonalnym --repetitions (1..10). Tożsamość EXE nadal weryfikuje natywny program wzorcowy przed wykonaniem oryginalnych fragmentów.

Dowody: evidence/week-009-corpus.json, week-009-device.json, week-009-comparison.json, week-009-negative.json, week-009-apk.json i week-009-sources.json. Zachowano wcześniejsze dowody; surowe payloady gry nie są publikowane.

## Granice

Wykonano narzędzie replay i porównania dla jednej małej reguły. Nie odtworzono jeszcze gracza, zegara symulacji, dialogów, zapisu całego świata ani pozostałych questów. Dodanie nowej reguły wymaga jej osobnej analizy i wzorca. Brak pełnej rozmowy na Windows i Androidzie pozostaje jawny. Następny etap roadmapy dotyczy jednostek, osi i transformacji, a potem stałego kroku symulacji.
