# SlopPort

Lokalne laboratorium testów przenośności i wydajności natywnego kodu dla Windows i Androida. Pierwszy test wykonuje deterministyczne operacje na syntetycznych danych i wypisuje sumę kontrolną oraz czas CPU. Oczekiwana suma `5b97d82c` została wyliczona niezależnie w Pythonie. Wynik czasu opisuje tylko tę operację na danym urządzeniu.

Kod i dokumentację przygotował ChatGPT (Codex). Historia Git używa technicznej tożsamości SlopPort AI. W raportach z urządzeń wystarczą model, ABI, poziom API i wynik testu. Identyfikatory ADB, nazwa konta i ścieżki z profilu użytkownika powinny zostać lokalnie.

## Cel zgodności kodu maszynowego 1:1 na Androidzie

Punktem odniesienia jest konkretne wydanie Windows x86, identyfikowane przez SHA-256 pliku wykonywalnego. Na Androidzie ARM celem jest uruchamianie identycznych bajtów x86 jako kodu gościa przez warstwę emulacji lub translacji instrukcji. Kod ARM generowany podczas translacji ma własne kodowanie instrukcji.

Warunek zgodności 1:1 dla badanego zakresu to porównanie bajt po bajcie z kodem referencyjnym i podanie pokrycia. Relokacje wymagane przez loader należy wykazywać osobno. Testy wykonania mają dodatkowo porównywać wyniki dla tych samych wejść. Natywny benchmark ARM poniżej mierzy czas CPU syntetycznego obciążenia. Wykonanie kodu x86 na Androidzie pozostaje celem projektu.

## Identyfikacja pliku referencyjnego

Skrypt zapisuje na standardowym wyjściu SHA-256 całego PE32 x86 oraz zakresy i SHA-256 sekcji kodu w pliku. Porównanie dwóch raportów pozwala zweryfikować kopię przed uruchomieniem na Androidzie. Raport pomija ścieżkę pliku. Pomiar dotyczy bajtów na dysku, w tym dopełnienia sekcji, i poprzedza relokacje w pamięci.

```powershell
python ./fingerprint.py ../Fable.exe
```

## Uruchomienie

W PowerShell wskaż GCC dla Windows i katalog konkretnej wersji Android NDK. Skrypt kompiluje test dla Windows, sprawdza jego wynik i buduje pliki wykonywalne dla ARMv7 i ARM64 (Android API 23). Parametr `-Adb` dodatkowo uruchamia zgodny plik na jednym autoryzowanym urządzeniu i usuwa go po próbie.

```powershell
./build.ps1 -WindowsCompiler <gcc.exe> -Ndk <katalog-NDK>
./build.ps1 -WindowsCompiler <gcc.exe> -Ndk <katalog-NDK> -Adb <adb.exe>
```

## Odniesienia

- [morluto/rea](https://github.com/morluto/rea) dostarcza CLI i MCP do analizy binariów. Integracja nie jest jeszcze dostępna w SlopPort.
- [BuffJesus/FableDecomp](https://github.com/BuffJesus/FableDecomp) dokumentuje porównywanie bajtów funkcji z Windows x86. Na Androidzie ARM zgodność sprawdzamy na poziomie wyniku i zachowania.
