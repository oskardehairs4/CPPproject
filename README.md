Project met als doel het maken van een basis weer applicatie met data zoals temperatuur, locatie en grafieken
<img width="1156" height="974" alt="Schermafbeelding 2026-12-05 101205" src="https://github.com/user-attachments/assets/0060e6cf-0b77-4200-823e-708c9c898460" />

Working build manual:
## Vereisten

- **C++ compiler** met C++17-ondersteuning (bijv. MinGW 64-bit op Windows, GCC/Clang op Linux/macOS)
- **CMake** `3.16+`
- **Qt 6** (getest met Qt 6.11.x) met de modules:
  - `Widgets`
  - `Network`
  - `Test`
- **OpenWeather API-key** (indien live data wordt opgehaald)

## Projectstructuur (globaal)

- `CMakeLists.txt` — buildconfiguratie voor `CppProject` en `WeerTests`
- `main.cpp`, `mainwindow.*`, `weerscherm.*` — UI en netwerkintegratie
- `basisplaats.*`, `hasselt.*`, `zoutleeuw.*` — domeinklassen en overerving
- `temperatuurgrafiek.*` — `QPainter`-widget
- `tests_weer.cpp` — Qt Test unit tests

## Bouwen vanaf een schone machine (CLI)

1. Repository klonen
`git clone <URL_VAN_JOUW_GITHUB_REPO>`
`cd CppProject`
2. CMake configureren
`cmake -S . -B build -G "MinGW Makefiles" -DCMAKE_PREFIX_PATH="C:/Qt/6.11.2/mingw_64"`
3. Applicatie en tests bouwen
`cmake --build build --target CppProject`
`cmake --build build --target WeerTests`
4. Unit tests
`ctest --test-dir build --output-on-failure`
5. Applicatie starten
Start build/CppProject
