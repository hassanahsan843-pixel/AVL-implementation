# AVL Tree Visualizer — SFML 2.6
**Ahsan & Mueed | Open-Ended Lab: Data Structure Visualization**

---

## Features

| Feature | Details |
|---|---|
| **AVL Tree** | Insert, Delete, Search, Clear with full rebalancing |
| **Animations** | Lerp node movement, color-state machine (IDLE / COMPARING / REBALANCING / MOVING / FOUND / NEW_INSERT) |
| **Layout** | Reingold-Tilford inspired recursive positioning (no overlaps) |
| **TextBox** | `sf::Event::TextEntered` — type numbers, press Enter to insert |
| **Buttons** | Hover + press color transitions via `sf::FloatRect::contains` |
| **Speed Slider** | Drag to control deltaTime multiplier (0.2× – 4×) |
| **Export** | Saves `tree_snapshot.png` via `sf::Texture::update(window)` |
| **Zoom/Pan** | Mouse wheel zoom, middle-mouse drag on tree canvas |
| **Status Log** | Last 3 operations shown; errors for duplicates/invalid input |

---

## Project Structure

```
AVLTreeVisualizer/
├── CMakeLists.txt
├── README.md
├── assets/
│   └── font.ttf              ← Place any TTF here (e.g. DejaVuSans.ttf)
├── include/
│   ├── AVLTree.hpp           ← Template class declaration
│   ├── AVLTree.tpp           ← Template implementation (included by .hpp)
│   ├── NodeVisualizer.hpp
│   ├── TreeVisualizer.hpp
│   ├── TextBox.hpp
│   ├── Button.hpp
│   ├── Slider.hpp
│   └── App.hpp
└── src/
    ├── main.cpp
    ├── App.cpp
    ├── NodeVisualizer.cpp
    ├── TreeVisualizer.cpp
    ├── TextBox.cpp
    ├── Button.cpp
    └── Slider.cpp
```

---

## Build Instructions

### Prerequisites
- CMake ≥ 3.18
- C++20 compiler (GCC 12+, Clang 14+, MSVC 2022)
- SFML 2.6 installed

### Linux / macOS
```bash
# Install SFML (Ubuntu/Debian example)
sudo apt install libsfml-dev

# Build
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
make -j$(nproc)
./AVLTreeVisualizer
```

### Windows (MSVC)
```powershell
mkdir build; cd build
cmake .. -DSFML_DIR="C:/SFML-2.6/lib/cmake/SFML"
cmake --build . --config Release
.\Release\AVLTreeVisualizer.exe
```

### Windows (MinGW)
```bash
mkdir build && cd build
cmake .. -G "MinGW Makefiles" -DSFML_DIR="C:/SFML-2.6/lib/cmake/SFML"
mingw32-make
AVLTreeVisualizer.exe
```

---

## Font Setup
Place any `.ttf` font file as `assets/font.ttf`.  
Recommended free options:
- [JetBrains Mono](https://www.jetbrains.com/lp/mono/)
- [Fira Code](https://github.com/tonsky/FiraCode)
- DejaVu Sans (usually pre-installed on Linux)

The application auto-falls-back to system DejaVu/Liberation Sans if `assets/font.ttf` is not found.

---

## Controls

| Control | Action |
|---|---|
| Type in box + Enter | Insert value |
| INSERT button | Insert typed value |
| DELETE button | Delete typed value |
| SEARCH button | Highlight found node |
| CLEAR button | Remove all nodes |
| EXPORT PNG | Save `tree_snapshot.png` |
| Speed slider | Control animation speed |
| Middle mouse drag | Pan tree view |
| Mouse wheel | Zoom in/out |

---

## Architecture

```
┌─────────────────────────────────────┐
│            App (Controller)         │
│  ┌──────────┐   ┌─────────────────┐ │
│  │ AVLTree  │──▶│ TreeVisualizer  │ │
│  │ (Model)  │   │    (View)       │ │
│  └──────────┘   └────────┬────────┘ │
│                          │          │
│              ┌───────────▼────────┐ │
│              │  NodeVisualizer[]  │ │
│              │  (per-node SFML)   │ │
│              └────────────────────┘ │
│  ┌──────────────────────────────┐   │
│  │  TextBox │ Button │ Slider   │   │
│  └──────────────────────────────┘   │
└─────────────────────────────────────┘
```

### Animation State Machine
```
NEW_INSERT ──▶ IDLE ──▶ COMPARING ──▶ REBALANCING
                 ▲           │              │
                 └───────────┴──────────────┘
                         MOVING
                           │
                         FOUND
```

### AVL Rotations
- **LL** → Right rotate
- **RR** → Left rotate  
- **LR** → Left rotate child → Right rotate root
- **RL** → Right rotate child → Left rotate root

Each rotation emits an `AnimEvent` that sets the pivot node to `REBALANCING` state (red highlight).
