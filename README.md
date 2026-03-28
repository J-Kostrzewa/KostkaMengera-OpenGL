# C++ OpenGL: Kostka Mengera i Czworościan Sierpińskiego

Zrealizowany w C++ za pomocą OpenGL projekt, którego głównym celem jest generowanie oraz przestrzenne renderowanie popularnej bryły fraktalnej (Kostka Mengera)

Projekt został utworzony jako zadanie z grafiki komputerowej m.in. z użyciem biblioteki [ImGui](https://github.com/ocornut/imgui) do zarządzania ustawieniami i renderowania interfejsu graficznego podczas pracy programu.

## Funkcjonalności

- Renderowanie trójwymiarowych budowli fraktalnych bazujących na geometrii rekurencyjnej.
- Prosty i intuicyjny interfejs GUI zbudowany w oparciu o *Dear ImGui*.
- Łatwe zarządzanie obiektami OpenGL za sprawą wbudowanych abstracji podstawowych elementów (np. odpowiednie klasy i moduły dla VAO, VBO, EBO, a także klasa obsługująca shadery).

## Wymagania i Technologie

- **C++** (kompilator wspierający nowsze standardy logiki)
- **OpenGL**
- **CMake** (jako główny system budowania)

## Środowisko i Budowanie projektu

Aplikacja opiera się na plikach *CMakeLists*. Do jej skompilowania wymagany jest zainstalowany program [CMake](https://cmake.org/download/). Dla systemu Windows poleca się upewnić, że włączona jest opcja "Trybu programisty (Developer Mode)".

### Instrukcja kompilacji:

1. Pobierz lub sklonuj repozytorium projektu:
   ```bash
   git clone <adres-repozytorium>
   cd <folder-projektu>
   ```

2. Aby wygenerować pliki systemowe solucji posłuż się wierszem poleceń terminala lub wykorzystaj specjalny skrypt `setup_project.bat`:
   ```bash
   cmake -B build
   ```
3. Zostanie utworzony nowy folder `build`. W swoim zintegrowanym środowisku programistycznym IDE (np. Visual Studio) otwórz tam wygenerowaną solucję `OpenGLGP.sln`, wskaż aplikację na startową kompilację budowania, a program powinien uruchomić renderowanie grafiki.
   
*Uwaga: Jeżeli korzystasz z nowoczesnego IDE jak m.in. CLion, często wystarczy tylko wskazać główny plik `CMakeLists.txt` dla automatycznego przygotowania procesów projektu.*

## Struktura Plików

* Główny kod koncepcyjny znajdziesz w folderze: `/src/`
* Definicje graficzne (*shadery*, ewentualnie zasoby materialne) są odpowiednio dołączane po zbudowaniu.
* Oparte licencjonowanie i inne materiały deweloperskie znajdują się w adekwatnych plikach katalogu domowego (root).