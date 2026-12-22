# Tydzień 5 — natywny GBANK i dekodery tekstur

Status: ODEBRANE. Wykonano: 2026-11-23. Autor: ChatGPT (Codex).

## Implementacja

Własny kod C++ w native/textures.hpp odczytuje indeks GBANK, sprawdza deskryptor 34 B, wybiera surową mipmapę i dekoduje BGRA, DXT1 oraz DXT3. native/texture-jni.cpp udostępnia operacje przez JNI, duplikuje deskryptor i zamyka własną kopię. Nie kopiuje całego archiwum do RAM. Cursor/Input współdzielone z istniejącym czytnikiem BIGB znajdują się teraz w bigb.hpp.

NativeTextureBank udostępnia istniejące obiekty Entry/Image. TextureActivity używa tej ścieżki po załadowaniu biblioteki; Java służy do HostOnly oraz porównań. Błąd C++ nie uruchamia cichego fallbacku. Napis podglądu identyfikuje użyty backend. Wywołania GL pozostają w Java, a dekodowanie odbywa się w workerze.

## Odbiór na Huawei VNS-L21 / API 29

Oddzielne instalacje i procesy ARMv7 oraz ARM64, przywrócono ARM64, bez usuwania danych:

- Po 1302 kontrole tekstur w każdym ABI.
- Indeks: wszystkie 394 wpisy, kolejność, nazwy i pola zgodne C++/Java.
- 390 tekstur: identyczne wymiary, mip, liczba odczytanych bajtów oraz bezpośrednie porównanie wszystkich bajtów RGBA z Java.
- Niezależne Pillow: zgodne CRC32 wszystkich 390 obrazów; identyczne raporty pomiędzy ABI. CRC32 nie jest bezpośrednim porównaniem bajtów Pillow.
- 96 deterministycznie wygenerowanych przypadków pikseli, obejmujących trzy formaty oraz niepełne bloki.
- Syntetyczny GBANK 1x1 zwraca znane RGBA. Odrzucono uszkodzony footer, statystyki, zakres payloadu, zależności, długość Info, wymiary, alignment i mip przekraczający payload.
- Rysowanie obrazu z C++ przez OpenGL ES bez błędu GL, również po odtworzeniu TextureActivity. Test weryfikuje wykonanie rysowania i backend; nie porównuje screenshotu z oryginalną grą.
- Nadal przechodzą istniejące testy BIGB/JNI oraz 6 testów Python i testy dekodera Java.

## Powtórzenie

```powershell
./build-android.ps1
./build-device-tests.ps1
./test-native-textures.ps1
```

Oddzielny APK testowy używa klas aplikacji jako classpath; nie pakuje ich drugi raz. Dane frontend.big dostarcza użytkownik, zgodnie ze ścieżką w README. test-native-textures.ps1 sprawdza SHA-256 aktualnego APK, wykonanie obu ABI i niezależne dekodowanie Pillow. Raporty z sumami źródeł i artefaktów: evidence/week-005-*.json.

## Ograniczenia i następny etap

Cztery tekstury mają wyłącznie skompresowany mip bazowy. Odrzucane są zgodnie z dotychczasowym kontraktem; wymagają LZO1X/framingu w tygodniu 6. Nie ma jeszcze obsługi tekstur wieloklatkowych, świata ani rozgrywki. Czas w raporcie obejmuje oba dekodery i testy, więc nie stanowi porównania szybkości C++/Java ani benchmarku FPS. Rekonstrukcja Activity nie potwierdza wszystkich wariantów utraty kontekstu, ubicia procesu i SAF.

Pochodzenie: własna implementacja kontraktów istniejącego TextureBank.java i opisów FableDecomp BIG.md/TEXTURE.md, przypiętych jak w WEEK_003.md. Nie skopiowano kodu silnika upstream.
