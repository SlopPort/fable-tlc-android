# Tydzień 2 — powtarzalny APK ARM i JNI

Status: ODEBRANE. Autor: ChatGPT (Codex). Aktualizacja: 2026-11-23.

## Kryteria odbioru

- [x] Czysta budowa bibliotek libslopport.so dla ARM64 i ARMv7.
- [x] W APK są obie biblioteki z poprawnym ELF e_machine i klasą ELF oraz działający DEX.
- [x] Podpis APK przechodzi weryfikację.
- [x] APK instaluje się na Huawei, a biblioteka C++ rzeczywiście się ładuje.
- [x] Wywołanie JNI odczytuje frontend.big i zwraca PASS dla 394 wpisów.
- [x] Powtórzenie budowy nie korzysta ze starych plików klas i bibliotek.

## Przygotowane

Builder używa oddzielnego katalogu staging na każde uruchomienie, przechwytuje wyniki narzędzi i sprawdza kandydata przed aktualizacją stabilnego APK. Kompilator NDK działa teraz bezpośrednio w sesji agenta; wykonano kolejne czyste budowy.

Dodano tools/verify-apk.py: sprawdza ZIP/DEX i obie biblioteki ELF oraz wykrywa brak natywnego kodu w HostOnly. Nie weryfikuje podpisu kryptograficznego; to osobna próba apksigner. Test negatywny obecnego APK HostOnly poprawnie zgłosił brak obu bibliotek. Nie zalicza się tego jako pozytywnej próby natywnego pakietu.

## Polecenia

```powershell
./build-android.ps1
python ./tools/verify-apk.py ./build/android/SlopPort.apk --output ./build/apk-audit.json
./build-device-tests.ps1
./verify-device.ps1
```

## Wyniki urządzenia i granice

Osobny testowy APK uruchamia produkcyjny inspectBank przez JNI bez fallbacku Java. Huawei VNS-L21, API 29: ARM32 oraz ARM64 przeszły po 26 kontroli. Obejmują poprawny syntetyczny BIGB, cztery ucięcia, błędną sygnaturę, błędny footer, zachowanie deskryptora oraz pięć odczytów frontend.big z wynikiem 394 wpisy. Dwa odczyty wykonano po cyklach otwarcia/zamknięcia Activity. To spełnia także kryterium natywnego czytnika z tygodnia 4.

Pierwsze wymuszenie ARM32 bez właściwej instalacji ABI nie załadowało biblioteki. Android rozpakował bibliotekę głównego ABI. verify-device.ps1 instaluje jawnie każdy ABI i po próbach przywraca ARM64. Nie usuwa danych ani ustawień. Pierwotna nieudana próba nie została zaliczona.

Dowody bez identyfikatorów urządzenia: evidence/week-002-apk.json, evidence/week-002-device.json i evidence/week-002-sources.json. Przeszło też 6 testów Python i porównanie 390 mipmap Java/Pillow; cztery tekstury LZO pozostają nieobsługiwane.

Nie testowano tu utraty kontekstu GL ani pełnego odtworzenia procesu. Nie ma dekodowania tekstur w C++, świata ani rozgrywki; test nie jest benchmarkiem FPS.
