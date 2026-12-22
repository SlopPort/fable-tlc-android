# Checkpoint tekstur — 2026-11-23

To podgląd rzeczywistych zasobów Fable w OpenGL ES 2 na Androidzie. Nie rekonstruuje układu menu gry i nie uruchamia świata ani rozgrywki. Host i wywołania OpenGL pozostają w Java; indeks GBANK i dekodowanie działają w C++ w natywnym APK. Java pozostaje dla HostOnly i testów porównawczych. Odbiór C++: WEEK_005.md.

## Odtworzenie

1. `./build-android.ps1`, następnie zainstaluj `build/android/SlopPort.apk` na wybranym urządzeniu ADB. Opcja -HostOnly buduje oddzielny wariant bez C++.
2. Wskaż folder danych Windows albo użyj istniejącej ścieżki testowej ADB opisanej w README.
3. Sprawdź archiwa. Po odnalezieniu `frontend.big` wybierz podgląd tekstur. Domyślny zasób: `FRONTEND_BACKDROP_01`.
4. Przycisk wyboru tekstury otwiera listę z indeksu archiwum. Powrót wraca do hosta.

Wszystkie dane pochodzą z oddzielnego archiwum użytkownika; APK nie zawiera obrazów gry. Indeks jest czytany przy otwarciu podglądu, a przy wyborze obrazu tylko potrzebna mipmapa. Maksymalny wymiar podglądu: 512. Gdy mieści się baza, C++ rozpakowuje region MipSize0 i zachowuje trzy oryginalne bajty ogona. Dla większych tekstur odczytuje mniejszy surowy mip, bez rozpakowywania bazy. Java/HostOnly pozostaje przy surowych mipach.

## Weryfikacja

`./test-textures.ps1` kompiluje niezależny od Androida czytnik i testy Java. Testy obejmują kolejność BGRA, paletę i przezroczystość DXT1, krawędź częściowego bloku, nible alfa DXT3, czterokolorową paletę DXT3 oraz ucięte i nadmiernie duże metadane. Dla 390 tekstur frontend.big wylicza CRC32 wszystkich bajtów RGBA. Osobny skrypt Python buduje strumienie DDS i porównuje CRC32 wyniku Pillow. To zgodność sum, a nie bezpośrednie porównanie bajtów Pillow. test-native-textures.ps1 dodatkowo potwierdza na Huawei bezpośrednią zgodność bajtów Java/C++ dla wszystkich 390 obrazów w ARM32 i ARM64.

Na Huawei VNS-L21, API 29, potwierdzono ekran OpenGL z tłem Fable, zmianę na FRONTEND_TITLE_01_SPRITE i ponowne wyświetlenie tej tekstury po przejściu na ekran główny Androida i wznowieniu aplikacji. Dla tła podgląd ma 512×256, odczyt pikseli 65 536 B i bufor RGBA 524 288 B. Widoczny czas CPU obejmuje otwarcie pliku, odczyt, dekodowanie i przygotowanie bufora; nie obejmuje uploadu GPU ani całego startu ekranu. Nie należy przeliczać go na FPS.

## Ograniczenia

- Wszystkie 394 tekstury działają w natywnym APK; cztery tekstury zawierające wyłącznie skompresowaną bazę nadal nie działają w osobnym wariancie HostOnly/Java.
- Wieloklatkowe tekstury, nietypowy stride i nieznane formaty są odrzucane. Nie ma cache świata. Odbiór LZO i bazowych mipów: WEEK_006.md.
- To statyczny podgląd rysowany na żądanie. Nie dowodzi FPS gry, tempa symulacji ani zgodności renderera Fable.
- Wcześniejsza odmowa NDK została usunięta przez zmianę środowiska wykonania. Natywny APK buduje się i działa dla obu ABI. Dla klas aplikacji nadal używany jest JDK 8; builder odrzuca wewnętrzną awarię javac nawet z kodem wyjścia 0.
- Testy urządzenia obejmują lokalną ścieżkę ADB. Pełny przepływ SAF, inne API i inne GPU wymagają osobnych prób.

Format opisano w https://github.com/BuffJesus/FableDecomp/blob/main/docs/formats/BIG.md oraz https://github.com/BuffJesus/FableDecomp/blob/main/docs/formats/TEXTURE.md. Implementacja jest własna, przygotowana przez AI; nie importowano kodu upstream.
