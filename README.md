# Design Patterns Demo - Space Shooter

A simple space shooter game demonstrating 5 core design patterns in C++ with Raylib. Created for the Game Programming course at Forsbergs Skola.

## Overview

This project showcases practical implementation of design patterns in game development through a playable demo. Students learn how professional game architecture works by seeing patterns in action.

**Duration:** Developed over ~6 hours of lectures  
**Focus:** Learning patterns, not production polish

## Design Patterns Demonstrated

1. **Singleton Pattern** - `GameManager` for centralized game state
2. **Object Pool Pattern** - `BulletPool` and `EnemyPool` for efficient memory management
3. **State Pattern** - Clean state transitions (Menu → Playing → GameOver)
4. **Factory Pattern** - `EnemyFactory` for centralized enemy creation and configuration
5. **Observer Pattern** - Event system for decoupled game systems

## Features

- **360° Directional Shooting** - Player rotates and shoots in facing direction
- **Circle Spawn Pattern** - Enemies spawn in a ring and track the player with random aim offset
- **Particle System** - Visual feedback for explosions and collisions
- **Player-Enemy Collision** - Lose lives when enemies hit you
- **State-Driven Architecture** - All game logic contained within states

## Note on Code Quality

This is **educational demonstration code** developed in one days lecture time (~6 hours). Some corners were cut for clarity and time constraints:

- Simplified collision detection (circle-based)
- No audio system
- Basic particle effects
- Minimal error handling
- Limited gameplay features

The focus is on **understanding design patterns**, not creating a polished game.

## Dependencies

- **[Raylib](https://www.raylib.com/)** (v5.5+) - Graphics and input library
    - Licensed under zlib/libpng license
    - Cross-platform (Windows, Linux, macOS)

## Building

### Visual Studio (Windows)

1. Install Raylib (see [setup guide](https://github.com/raysan5/raylib/wiki))
2. Create new C++ Console Project
3. Add all `.h` files and `main.cpp`
4. Configure include/library paths for Raylib
5. Build and run

### Command Line (Windows with MinGW)

```bash
g++ main.cpp -o DesignPatternsDemo -I"C:/raylib/include" -L"C:/raylib/lib" -lraylib -lopengl32 -lgdi32 -lwinmm -std=c++17
```

### Command Line (Linux)

```bash
g++ main.cpp -o DesignPatternsDemo -lraylib -lGL -lm -lpthread -ldl -lrt -lX11 -std=c++17
```

### Command Line (macOS)

```bash
g++ main.cpp -o DesignPatternsDemo -I/opt/homebrew/include -L/opt/homebrew/lib -lraylib -std=c++17
```

## Controls

- **A/D or Left/Right** - Rotate ship
- **W/S or Up/Down** - Move forward/backward
- **Space** - Shoot
- **Enter** - Start game / Return to menu

## Usage for Students

This code is provided for educational purposes. You are free to:

- Study and learn from the code
- Use it in your portfolio
- Modify and extend it for your projects
- Build upon it for assignments

Attribution is appreciated but not required.

## License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.

---

**Course:** Game Programming, Forsbergs Skola  
**Purpose:** Educational demonstration of design patterns in game development