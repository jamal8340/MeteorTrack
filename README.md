# MeteorTrack

**Automatyczne wykrywanie i analiza trajektorii meteorów na nagraniach nocnego nieba.**

## O projekcie

MeteorTrack to projekt aplikacji w języku C++, której celem jest automatyczna analiza nagrań nocnego nieba, wykrywanie potencjalnych meteorów oraz wyodrębnianie fragmentów zawierających ich przeloty.

Aplikacja ma ułatwiać analizę wielogodzinnych obserwacji astronomicznych bez konieczności ręcznego przeglądania całego materiału wideo.

## Planowane funkcjonalności

- Automatyczne wykrywanie meteorów na nagraniach ze statycznej kamery.
- Wyodrębnianie i katalogowanie nagrań poszczególnych przelotów.
- Wyznaczanie trajektorii 2D oraz kierunku ruchu na obrazie.
- Obliczanie czasu i długości widocznego przelotu oraz prędkości pozornej.
- Analiza zmian względnej jasności meteoru w czasie.
- Generowanie wizualizacji trajektorii i nakładek z parametrami przelotu.
- Tworzenie zbiorczych statystyk, wykresów aktywności oraz mapy trajektorii meteorów z całego analizowanego nagrania.

Forma prezentacji wyników zostanie doprecyzowana podczas realizacji projektu.

Pomiary będą dotyczyły ruchu widocznego na obrazie. Bez dodatkowej kalibracji i obserwacji nie będą określały rzeczywistej prędkości przestrzennej ani wysokości meteoru.

## Planowane technologie

- **C++23** – logika aplikacji i algorytmy analizy danych.
- **OpenCV** – przetwarzanie obrazu i materiału wideo.
- **Boost.Accumulators** – obliczanie statystyk pomiarowych.
- **CMake** – konfiguracja i budowanie projektu.

### Wybrane zagadnienia z zajęć

| Nr | Zagadnienie | Planowane zastosowanie |
| --- | --- | --- |
| 2 | Czas (`std::chrono`) | Obsługa czasu przelotów i pomiar wydajności. |
| 9 | Zakresy (`std::ranges`) | Przetwarzanie i sortowanie danych pomiarowych. |
| 10 | Expected (`std::expected`) | Obsługa błędów wczytywania i przetwarzania danych. |
| 14 | Porównywanie (`operator<=>`) | Porządkowanie zdarzeń według znaczników czasowych. |

Dodatkowo projekt przewiduje wykorzystanie biblioteki Boost (zagadnienie 16) oraz testy jednostkowe (zagadnienie 15).

## Plan implementacji

1. Przygotowanie środowiska C++23, konfiguracja CMake i integracja bibliotek OpenCV oraz Boost.
2. Przygotowanie nagrań testowych i implementacja wczytywania materiału wideo.
3. Opracowanie algorytmu wykrywania i śledzenia potencjalnych meteorów na kolejnych klatkach.
4. Wyodrębnianie fragmentów nagrań zawierających poszczególne przeloty oraz tworzenie katalogu zdarzeń.
5. Obliczanie parametrów przelotów: trajektorii, czasu, długości, prędkości pozornej i względnej jasności.
6. Generowanie nakładek analitycznych, wizualizacji oraz zbiorczych statystyk dla całego nagrania.
7. Testowanie algorytmów, ograniczanie fałszywych detekcji i optymalizacja wydajności.
8. Dopracowanie sposobu prezentacji wyników, dokumentacji i instrukcji uruchamiania.

## Możliwości dalszego rozwoju

- Zwiększenie skuteczności detekcji i ograniczenie fałszywych wykryć, np. samolotów i satelitów.
- Optymalizacja przetwarzania wielogodzinnych nagrań.
- Kalibracja kamery i wyznaczanie parametrów kątowych przelotów.
- Rozbudowa interaktywnych wizualizacji i porównywanie obserwacji z różnych nocy.
- Rekonstrukcja trajektorii 3D na podstawie zsynchronizowanych obserwacji z wielu skalibrowanych kamer.

## Status projektu

Projekt na etapie planowania. Powyższa lista opisuje planowany zakres, a nie gotowe funkcjonalności. Instrukcja budowania i uruchamiania zostanie uzupełniona wraz z implementacją.
