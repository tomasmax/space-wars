# Space Wars

A vertical-scrolling 2D shoot 'em up. I first wrote it in 2010 as a university project for my Computer Science degree. Years later I recovered it and rewrote it in modern C++17 on top of [raylib](https://www.raylib.com/).

## History

The original version was a university assignment written in C++ with **Borland C++ Builder 6**. Like the rest of the course work, its code, comments and asset folders were in **Basque**. It only built on Windows with a toolchain that has been discontinued for a long time.

In 2026 I found the project folder again: the sources, the sprites I had gathered back then, and the presentation slides. I rewrote it so it would build and run on today's machines. The rewrite has three goals:

- **Keep the game as it was:** same levels, enemies, weapons, items and art.
- **Replace the platform layer:** Borland/Windows-specific code gives way to raylib, which is a single dependency and runs on Windows, macOS and Linux.
- **Clean up the design:** clear ownership, no raw-pointer juggling, a save format that is checked when it is loaded, and frame-rate-independent movement.

The Basque folder names from 2010 are kept in `data/` on purpose. They are part of the project's history.

| Folder | Meaning |
|---|---|
| `Pertsonaia` | Player character (the ship) |
| `Gaiztoak` | Enemies ("the bad guys"); `Finala` = final boss |
| `Tiroak` | Shots / bullets |
| `Leherketak` | Explosions (`LHandia` = large explosion) |
| `Itemak` | Pickups (`Iarma` = weapon, `Ibizitza` = life) |
| `Bizitza` | Life bar |
| `Izarrak` | Stars (`Txikia`/`Ertaina`/`Handia` = small/medium/large) |
| `Fondoak` | Backgrounds |
| `fuentes` | Fonts |

## Gameplay

You fly through 3 levels. Each level has waves of simple enemies and enemies that shoot back, and it ends with a boss. Destroyed enemies sometimes drop items: an extra life, or a weapon upgrade. If you beat the level-3 boss you win; if your life bar runs out the game is over.

### Controls

| Key | Action |
|---|---|
| Arrow keys | Move |
| Space | Fire (also starts the game from a menu) |
| Enter | Start / continue from a menu |
| 1 / 2 | Switch to single shot / double shot |
| F5 | Quick-save |
| F6 | Quick-load |

## Building

You need CMake 3.20 or newer and a C++17 compiler (Clang, GCC or MSVC). The first configure downloads raylib automatically with CMake `FetchContent`; you don't have to install anything else.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
```

Run it:

- **macOS:** `open build/SpaceWars.app`
- **Linux:** `./build/SpaceWars`
- **Windows:** `build\Release\SpaceWars.exe`

After each build, `data/` is copied next to the executable. Asset paths are relative, so start the game from the executable's folder; on macOS, `open` takes care of that.

On Linux, raylib needs the usual X11/OpenGL development packages. On Debian/Ubuntu: `sudo apt install libx11-dev libxrandr-dev libxinerama-dev libxcursor-dev libxi-dev libgl1-mesa-dev`.

## Project layout

```
src/
  core/       Game loop, window, virtual resolution (800x600 letterboxed), asset cache
  scene/      Scene stack: main menu, game, end screen (win / game over)
  entity/     Player, enemies (simple, shooter, boss) and their manager
  weapons/    Bullets and the weapon system shared by player and enemies
  items/      Pickups (life, weapon) and their manager
  animation/  Frame animations and per-state animation controller
  world/      Scrolling background and star field
  hud/        Score, level and life bar
  save/       Versioned, validated binary save format
  math/       Small 2D vector type
data/         Game assets
```

Some design decisions:

- **Fixed virtual resolution:** the game renders at 800x600 and is scaled with letterboxing to any window size.
- **Frame-rate independence:** all movement uses delta time, and delta time is clamped so a stall can't teleport entities.
- **Shared assets:** each texture is loaded once through `AssetCache` and released before the window closes.
- **Safe saves:** the save file stores fixed-size little-endian fields and is validated field by field when loaded. A corrupt or tampered file is rejected instead of crashing the game.

## Known limitations

- **No background music:** the original music is a MIDI file (`data/musica.mid`) and raylib can't play MIDI. The game detects this and runs without music. To get music back, convert the file to OGG and point `GameScene` at it.
- **Save file location:** the save goes to `data/savegame.dat` next to the executable. On some systems that folder isn't writable, for example inside a signed `.app` or under Program Files.
- **Tested only on macOS:** the code is written to be portable, but so far it has only been built and run on macOS (Clang, Apple Silicon).

## License

The **source code** is released under the [MIT License](LICENSE).

The **game art** in `data/` (sprites, explosions, backgrounds and music) was put together in 2010 for a non-commercial student project, and some of it comes from third parties. It isn't covered by the MIT License. It's included only so the game can be built and played for educational, non-commercial purposes. If you own any of these assets and want them credited or removed, please open an issue.

The font `data/fuentes/Anton-Regular.ttf` is © The Anton Project Authors and licensed under the [SIL Open Font License 1.1](data/fuentes/OFL.txt). It replaces the Impact font used in the original, which can't be redistributed.
