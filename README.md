# 3D Soccer Tactics Board — Phase 0

Scaffolding for a 3D soccer tactics board. This phase stands up the rendering
skeleton only: a portable build, an OpenGL 4.3 core context, a glad loader, and
a single flat-green quad drawn as a soccer pitch (105 × 68 meters, centered at
the origin) under an orthographic camera with ~10% padding.

No interactivity beyond ESC / window-close. No ImGui, players, picking, or
save/load yet — those arrive in later phases (Phase 1 adds player instances and
per-team colors).

## Dependencies

All dependencies are fetched automatically at configure time via CMake
`FetchContent` — nothing to install or vendor manually:

- [GLFW](https://github.com/glfw/glfw) 3.4
- [glm](https://github.com/g-truc/glm) 1.0.1
- [glad](https://github.com/Dav1dde/glad) 2.0.8 (GL 4.3 core loader, generated)

You need: a C++17 compiler, CMake ≥ 3.16, git, and OpenGL 4.3-capable drivers.
The first configure downloads the dependencies, so an internet connection is
required for the initial build.

## Build

```sh
cmake -S . -B build
cmake --build build
```

## Run

```sh
# Windows (multi-config generators put the exe in a config subdir)
./build/Debug/tactics_board.exe

# Linux / macOS (single-config)
./build/tactics_board
```

## Expected result

- Console prints the OpenGL version string on startup, e.g.
  `OpenGL version: 4.3.0 ...`.
- A window opens showing a green rectangle at a 105:68 aspect ratio (not
  stretched or cropped) on a dark backdrop. Resizing the window keeps the pitch
  aspect ratio correct (letterboxed).
- **ESC** or the window **X** button closes the app cleanly.
