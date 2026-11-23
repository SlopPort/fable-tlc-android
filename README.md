# SlopPort

Lokalne laboratorium testów przenośności i wydajności natywnego kodu dla Windows i Androida. Pierwszy test wykonuje deterministyczne operacje na syntetycznych danych i wypisuje sumę kontrolną oraz czas CPU. Oczekiwana suma `5b97d82c` została wyliczona niezależnie w Pythonie. Wynik czasu opisuje tylko tę operację na danym urządzeniu.

Kod i dokumentację przygotował ChatGPT (Codex). Historia Git używa technicznej tożsamości SlopPort AI. W raportach z urządzeń wystarczą model, ABI, poziom API i wynik testu. Identyfikatory ADB, nazwa konta i ścieżki z profilu użytkownika powinny zostać lokalnie.

## Uruchomienie

W PowerShell wskaż GCC dla Windows i katalog konkretnej wersji Android NDK. Skrypt kompiluje test dla Windows, sprawdza jego wynik i buduje pliki wykonywalne dla ARMv7 i ARM64 (Android API 23). Parametr `-Adb` dodatkowo uruchamia zgodny plik na jednym autoryzowanym urządzeniu i usuwa go po próbie.

```powershell
./build.ps1 -WindowsCompiler <gcc.exe> -Ndk <katalog-NDK>
./build.ps1 -WindowsCompiler <gcc.exe> -Ndk <katalog-NDK> -Adb <adb.exe>
```

## Odniesienia

- [morluto/rea](https://github.com/morluto/rea) dostarcza CLI i MCP do analizy binariów. Integracja nie jest jeszcze dostępna w SlopPort.
- [BuffJesus/FableDecomp](https://github.com/BuffJesus/FableDecomp) dokumentuje porównywanie bajtów funkcji z Windows x86. Na Androidzie ARM zgodność sprawdzamy na poziomie wyniku i zachowania.
