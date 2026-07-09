# Gravitar

A small SFML clone of the classic *Gravitar* arcade game, written in modern C++.

Originally a Windows-only Visual Studio project, it was rewritten and
reorganized to build and run on **macOS, Windows and Linux** from a single
cross-platform CMake build.

## Project layout

```text
Gravitar/
├── CMakeLists.txt     # cross-platform build
├── include/           # headers
├── src/               # implementation (Engine, Ship, Planet, Bunker, …)
├── assets/            # textures + font (loaded at runtime)
└── legacy/            # old Visual Studio project & bundled DLLs (safe to delete)
```

## Requirements

- A C++17 compiler (Clang, GCC or MSVC)
- [CMake](https://cmake.org/) 3.16+
- SFML **2.x** (2.5 or 2.6). If it isn't installed, CMake will automatically
  download and build SFML 2.6.2 for you — no manual setup needed.
  (SFML 3.x is **not** compatible: it changed the API this game uses.)

## Build & run

From the project root:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
```

The executable is written to `build/` (or `build/Release/` with Visual Studio),
with the game's assetsw copied next to it. Run it with:

```bash
# macOS / Linux
./build/gravitar

# Windows (Visual Studio generator)
build\Release\gravitar.exe
```

### Installing SFML 2 (optional — speeds up the first build)

- **macOS:** `brew install sfml@2`
- **Debian/Ubuntu:** `sudo apt install libsfml-dev` (if it's the 2.x series)
- **Windows:** use [vcpkg](https://vcpkg.io) (`vcpkg install sfml`) and pass
  `-DCMAKE_TOOLCHAIN_FILE=...` to CMake, or just let CMake fetch SFML itself.

If no system SFML 2 is found, the build fetches and compiles SFML 2.6.2
automatically (this makes the first build take a few minutes longer).

## Controls

| Key           | Action                        |
| ------------- | ----------------------------- |
| Arrow keys    | Move the ship                 |
| Space         | Fire                          |
| C             | Tractor beam (collect fuel)   |
| R             | Restart after game over       |
| Esc           | Quit                          |

The game opens in a resizable window (true fullscreen is unreliable on modern
macOS). The whole game world is rendered through an `sf::View`, so it stays
correctly laid out at any window size — drag a corner to resize, or use the
green button to maximize.
