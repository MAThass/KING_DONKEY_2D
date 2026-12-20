# King Donkey

A simple 2D platform game in **C++** with **SDL2**, inspired by classic arcade platformers. The player climbs ladders and jumps over barrels thrown by the donkey to reach the top of the level. Made in 2024 as the second project for the Programming Fundamentals course (1st semester) at Gdańsk University of Technology. The in-game texts are in Polish.

![Level 1 layout](docs/level1.png)

## Features

- **3 levels** loaded from text maps (`maps/level*_map.txt`): a grid of digits that places platforms, ladders and other objects.
- **Movement and physics:** running, jumping with gravity, climbing ladders, standing on platforms, falling off the board.
- **Barrels** (up to 6 at once) roll along the platforms and fall to the levels below. Touching a barrel costs one of 3 lives.
- **Points** for jumping over barrels and for picking up trophies.
- **Frame-rate control** (target 100 FPS) and frame-based animations for the player and the barrels.
- **High score list** saved to `lista_wynikow.txt`: after the game the player types a nickname, and the list is shown sorted.
- **Menu:** choose a level, view the scores, start a new game.

## Controls

| Key | Action |
|---|---|
| ← → / A D | Move left and right |
| ↑ ↓ / W S | Climb a ladder |
| Space | Jump (in the menu: new game) |
| 1, 2, 3 | Choose a level (menu) |
| W | High scores (menu) |
| N | New game |
| M / 0 | Back to the menu |
| Esc | Quit |

## Build and run (Windows)

1. Open `szablon2vs17.sln` in **Visual Studio 2022** (toolset v143).
2. Choose the **x86 (Win32)** platform. The SDL2 libraries in `SDL2-2.0.10/lib/` are 32-bit only.
3. Build (Debug or Release).
4. Put `SDL2-2.0.10/lib/x86/SDL2.dll` next to the built `.exe` (or in the project folder).
5. Run the game from the **project folder**, because graphics, maps and scores are loaded with relative paths (`./grafiki/`, `maps/`, `lista_wynikow.txt`). Running from Visual Studio does this by default.

## Files

| Path | Contents |
|---|---|
| `main.cpp` | The whole game: initialisation, game loop, physics, collisions, menu, high scores |
| `stale.h` | Constants: screen size, FPS, speeds, start positions, number of barrels |
| `grafiki/` | Sprites and level backgrounds (BMP) |
| `maps/` | Level maps |
| `lista_wynikow.txt` | High score list (`nick;points`) |
| `SDL2-2.0.10/` | SDL2 headers and 32-bit libraries |

## Credits

- The project is based on the SDL2 template provided by the course. The drawing helpers (`DrawString`, `DrawSurface`, `DrawPixel`, `DrawLine`, `DrawRectangle`) and the `cs8x8.bmp` bitmap font come from that template.
- [SDL2](https://www.libsdl.org/) 2.0.10 is distributed under the zlib license (see `SDL2-2.0.10/COPYING.txt`).
