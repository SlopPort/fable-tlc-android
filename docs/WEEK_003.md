# Tydzień 3 — REA i upstream

Status: ODEBRANE — dostęp do przypiętych źródeł, przegląd licencji i lokalna analiza funkcji. Autor: ChatGPT (Codex). Aktualizacja: 2026-11-23.

## Wykonane

- Pobrano REA do ignorowanego upstream/rea; commit ca26f2ac8499fa06af59f2590ec071af8a020094.
- Pobrano FableDecomp do ignorowanego upstream/FableDecomp; commit 3a03a83e406951c6c3d87b0ba03946b02676ad71. Sparse checkout obejmuje dokumentację formatów i silnika.
- Sprawdzono LICENSE obu repozytoriów: MIT. Licencja FableDecomp dotyczy opracowanego kodu, narzędzi i dokumentacji; oryginalne dane gry nie są nią objęte. Przy kopiowaniu kodu zachować noty licencyjne i sprawdzić zależności konkretnego pliku. W tej sesji nie kopiowano kodu silnika upstream.
- Zainstalowano lokalnie rea-agents@6.10.1 w build/rea-runtime. Node 26.13.0 uruchamia CLI; sprawdzono wersję i doctor. Nie uruchamiano setup ani nie zmieniano globalnych rejestracji MCP i skills.

## Dalsze wykonanie

Pobrano do ignorowanego build/tools oficjalne Ghidra 12.2 i Temurin JDK 25; sumy archiwów porównano z metadanymi wydawców. Starsze narzędzia pozostały bez zmian. REA doctor potwierdził wymagania Ghidra/JDK i natywne kontrole Windows. Nie zmieniono globalnych rejestracji agenta.

Pełny import Fable.exe przez REA function przekroczył limit 300000 ms. Wynik provider_timeout pozostał jawny; nie uznano go za poprawną analizę. Wykonano zamiast tego lokalną analizę wskazanych funkcji przez Ghidra 12.2, w bazie należącej do projektu, bez pełnej autoanalizy i bez uruchamiania EXE. analyze-prologue.ps1 sprawdza tożsamość pliku przed ponownym użyciem bazy i wymaga wyniku każdej funkcji. Kryterium tygodnia 3 wymaga lokalnej analizy funkcji z dowodami; nie wymaga pełnego importu wszystkich funkcji przez REA. Wydajna ścieżka REA dla tego EXE pozostaje osobnym zadaniem narzędziowym.

## Wynik lokalnej analizy

- Oryginalny EXE: SHA-256 41dc91090ae853715ac06d2e9fc96e5d545381d197ed55d624c642f34509ac10.
- 0x00CBFAB8, funkcja nazwana SetScriptActiveStatus w przypiętej dokumentacji upstream: 18 bajtów zidentyfikowanego ciała. Lokalna dekompilacja pokazuje wywołanie 0x00CD39B1 i zapis wartości do zwróconego slotu. Typy i kontrakt wyszukiwania nadal nieodtworzone; nie jest to wykonany test zmiany stanu zadania.
- 0x00CDD360: Main koordynatora Q_SunnyvaleMaster, 24 bajty. Wywołuje wirtualną metodę obiektu z pola +0x40 i sprawdza zakończenie przez 0x00CB7940. To nie cały prolog.
- 0x00DABAC0: Main Q_NewOakValeIntro, 2018 bajtów ciała. Dekompilacja ukończona, ale pozostają nieznane typy, wywołania wirtualne i ostrzeżenie o usuniętym nieosiągalnym bloku 0x00DAC137. Nie stwierdzono zgodności zachowania rekonstrukcji.
- tools/prologue_code_anchors.py potwierdza lokalne odwołania do nazw, allocatorów i vtable. Rozpoznaje 136 typowych rejestracji, nie deklaruje pełnego odzyskania wszystkich 161 wpisów opisywanych upstream.

Odbiór i dowody: evidence/week-003-analysis.json i evidence/week-007-code-anchors.json. Surowe dekompilacje, logi ze ścieżkami użytkownika i baza pozostają wyłącznie w ignorowanym build. Kod oryginalnej gry nie jest częścią APK.
