# C++ OpenGL Template

[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](LICENSE)

A clean, reusable starter template for OpenGL 3.3 (Core Profile) projects on Ubuntu with C++17, CMake and Ninja.

Clone it, rename it, build it — and start writing rendering code. **GLFW, GLAD 2 and GLM are downloaded and configured automatically by CMake**, so there is no manual dependency setup.

The template comes with a small working demo: an OpenGL window showing a slowly rotating, colored triangle, with keyboard input, window-resizing handling and shader loading already wired up.

---

## Table of contents

1. [What each dependency does](#1-what-each-dependency-does)
2. [Requirements (Ubuntu installation)](#2-requirements-ubuntu-installation)
3. [VS Code setup](#3-vs-code-setup)
4. [Build and run](#4-build-and-run)
5. [Debugging with GDB](#5-debugging-with-gdb)
6. [Project structure](#6-project-structure)
7. [How the build works](#7-how-the-build-works)
8. [Adding new source files](#8-adding-new-source-files)
9. [Adding and loading shaders](#9-adding-and-loading-shaders)
10. [Using assets](#10-using-assets)
11. [Starting a new project from the template](#11-starting-a-new-project-from-the-template)
12. [Renaming the project](#12-renaming-the-project)
13. [Troubleshooting](#13-troubleshooting)
14. [License](#14-license)

---

## 1. What each dependency does

| Library | Pinned version | What it is for |
| --- | --- | --- |
| **OpenGL** | 3.3 Core (system) | The graphics API itself. Provided by your GPU driver (Mesa on most Ubuntu systems). Fetched from the system with `find_package(OpenGL)`. |
| **GLFW** | `3.4` | Creates the window, the OpenGL context and handles input (keyboard, mouse, resizing). It does not draw anything itself. |
| **GLAD 2** | `v2.0.8` | Loads the OpenGL function pointers at runtime. OpenGL functions are not linked directly — GLAD looks them up from the driver. The sources are **generated at build time** by a small Python program that ships inside GLAD (this is why Python 3 + Jinja2 are required). |
| **GLM** | `1.0.3` | Mathematics for graphics: `glm::vec3`, `glm::mat4`, `glm::rotate()`, `glm::ortho()` and so on. Header-style math library. |

All three libraries are declared in `CMakeLists.txt` with **exact version tags** (`GIT_TAG`), so builds are reproducible — nothing silently updates to a "latest" version.

---

## 2. Requirements (Ubuntu installation)

Install the system packages:

```bash
sudo apt update
sudo apt install build-essential cmake ninja-build git pkg-config libgl1-mesa-dev gdb
```

| Package | Needed for |
| --- | --- |
| `build-essential` | the C/C++ compiler (`g++`) |
| `cmake` | configuring the project |
| `ninja-build` | the build tool used by the presets |
| `git` | downloading the dependencies with FetchContent |
| `pkg-config` | dependency detection |
| `libgl1-mesa-dev` | OpenGL headers and libraries (`find_package(OpenGL)`) |
| `gdb` | debugging |

Two more groups of packages are needed:

```bash
# GLAD 2 generates its loader code at build time with Python.
sudo apt install python3 python3-jinja2

# GLFW's window backend needs the X11 development headers.
sudo apt install libx11-dev libxrandr-dev libxinerama-dev libxcursor-dev libxi-dev
```

> **Tip:** `sudo apt install xorg-dev` installs all of the X11 headers in one line, if you prefer.
>
> **Wayland:** the template builds GLFW's X11 backend only (this keeps the package list short). On a Wayland desktop the application runs through **XWayland**, which is included in every stock Ubuntu session.

Check that your OpenGL works before anything else (optional, needs `mesa-utils`):

```bash
sudo apt install mesa-utils
glxinfo -B        # should print your GL version and renderer
```

---

## 3. VS Code setup

### Recommended extensions

The template already recommends them: when you open the folder, VS Code shows **"This workspace recommends extension X"** — just accept it.

Or install them from the terminal:

```bash
code --install-extension ms-vscode.cmake-tools
code --install-extension ms-vscode.cpptools
```

- **CMake Tools** — configures and builds the project with the presets from `CMakePresets.json`, provides the run/debug target path.
- **C/C++ (cpptools)** — IntelliSense, code completion and GDB debugging.

### What the VS Code configuration does

| File | Purpose |
| --- | --- |
| `.vscode/extensions.json` | recommends the two extensions above |
| `.vscode/settings.json` | enables preset integration, configures on open, feeds IntelliSense with `compile_commands.json` |
| `.vscode/tasks.json` | `build` (debug), `build-release`, `configure` and `run` tasks |
| `.vscode/launch.json` | **F5** starts a GDB debug session and builds first (`preLaunchTask`) |

Everything is preset-based, and the executable path comes from `${command:cmake.launchTargetPath}` — no file contains a hard-coded target name, so the setup keeps working after a rename.

### Select the preset (once per project)

CMake Tools remembers the active preset per project. Open the folder and choose **`debug`** when CMake Tools asks for a Configure Preset — or select it yourself via **CMake: Select Configure Preset** in the Command Palette (or the status bar). The build task and the F5 configuration assume the `debug` preset; you can switch to `default` any time if you only want to run the optimized build.

---

## 4. Build and run

From the project root:

```bash
cmake --preset default
cmake --build --preset default
./build/OpenGLTemplate
```

That is the whole terminal workflow. The first configure downloads GLFW, GLAD and GLM (a few seconds, only once — later runs reuse `build/_deps/`).

Expected output:

```text
OpenGL 3.3 | Mesa ... | ...
Controls: [Esc] close window | [W] toggle wireframe
```

### Presets

| Configure preset | Build preset | Build type | Output |
| --- | --- | --- | --- |
| `default` | `default` | `Release` (`-O3`, no symbols) | `build/OpenGLTemplate` |
| `debug` | `debug` | `Debug` (`-O0`, full symbols) | `build/OpenGLTemplate` |

```bash
cmake --preset debug          # switch the build/ folder to Debug
cmake --build --preset debug  # build it
```

Both presets use the same `build/` folder, so switching simply reconfigures it (CMake keeps the downloaded dependencies either way).

### Controls of the demo

| Key | Action |
| --- | --- |
| <kbd>Esc</kbd> | close the window |
| <kbd>W</kbd> | toggle wireframe rendering |

---

## 5. Debugging with GDB

### In VS Code

1. Open the folder in VS Code and select the `debug` preset when CMake Tools asks (see [VS Code setup](#3-vs-code-setup)).
2. Set a breakpoint in `src/main.cpp` (click left of a line number).
3. Press <kbd>F5</kbd> and choose **"Debug the application (GDB)"** if asked.

The task runner builds the debug executable first, then GDB starts it.

### On the command line

```bash
cmake --preset debug
cmake --build --preset debug
gdb ./build/OpenGLTemplate
```

Inside GDB:

```text
(gdb) break main
(gdb) run
(gdb) next        # step line by line
(gdb) print state # inspect a local variable once main() has started
(gdb) continue
(gdb) quit
```

---

## 6. Project structure

```text
/
├── CMakeLists.txt          # project definition, dependencies, targets
├── CMakePresets.json       # "default" (Release) and "debug" (Debug) presets
├── README.md               # this file
├── LICENSE                 # MIT license
├── .gitignore              # ignores build/, compile_commands.json, ...
├── .vscode/                # VS Code: extensions, settings, tasks, launch
├── include/
│   ├── paths.h             # resolves "shaders/..." and "assets/..." at runtime
│   └── shader.h            # Shader class (compile, link, set uniforms)
├── src/
│   ├── main.cpp            # entry point: window, GL init, render loop
│   ├── paths.cpp           # implementation of the path resolver
│   └── shader.cpp          # implementation of the Shader class
├── shaders/
│   ├── vertex.glsl         # vertex shader (positions -> clip space)
│   └── fragment.glsl       # fragment shader (pixel color)
├── assets/                 # put your textures, models, audio, ... here
└── build/                  # generated: binaries, CMake files, dependencies
```

`build/` is generated and ignored by git. It contains:

- `build/OpenGLTemplate` — the executable
- `build/shaders/`, `build/assets/` — copies made after every build
- `build/_deps/` — the downloaded GLFW / GLAD / GLM sources
- `build/gladsources/` — the generated GLAD loader code

---

## 7. How the build works

`CMakeLists.txt` is split into four blocks:

1. **Project + build settings** — `project(OpenGLTemplate ...)`, C++17, `compile_commands.json`, default build type.
2. **Dependencies** — `FetchContent_Declare()` + `FetchContent_MakeAvailable()` for GLFW, GLM and GLAD. Each is pinned with a `GIT_TAG`. Options such as `GLFW_BUILD_TESTS OFF` keep the dependencies lean.
3. **GLAD generation** — `glad_add_library(glad STATIC API gl:core=3.3 REPRODUCIBLE)` generates a loader for exactly OpenGL 3.3 Core. `REPRODUCIBLE` uses the specification files bundled with GLAD instead of downloading the newest ones from Khronos.
4. **Application target** — sources, include folder, linked libraries (`OpenGL::GL`, `glfw`, `glad`, `glm::glm`), warnings (`-Wall -Wextra`, only for your code) and a step that copies `shaders/` and `assets/` next to the executable.

### Changing a dependency version

Edit the `GIT_TAG` line of that dependency in `CMakeLists.txt`, then delete the cached copy so it is re-downloaded:

```bash
rm -rf build/_deps/<name>-src build/_deps/<name>-subbuild
cmake --preset default
```

(or simply `rm -rf build` for a completely fresh start).

---

## 8. Adding new source files

1. Create the files, e.g. `include/camera.h` and `src/camera.cpp`.
2. Add the `.cpp` file to the executable in `CMakeLists.txt`:

   ```cmake
   add_executable(${PROJECT_NAME}
       src/main.cpp
       src/camera.cpp      # <-- new
       src/paths.cpp
       src/shader.cpp
   )
   ```

3. Rebuild — `cmake --build --preset default`. Headers in `include/` are on the include path already, so `#include "camera.h"` just works.

> Headers do not need to be listed in CMake; only translation units (`.cpp`, `.c`) do.

---

## 9. Adding and loading shaders

Drop the GLSL files into `shaders/` — they are copied next to the executable after every build, so they are always found at runtime.

```glsl
// shaders/vertex.glsl
#version 330 core
layout (location = 0) in vec3 aPosition;
void main() { gl_Position = vec4(aPosition, 1.0); }
```

Load and use them with the `Shader` class (see `src/shader.cpp` for the implementation):

```cpp
Shader shader("shaders/vertex.glsl", "shaders/fragment.glsl");

shader.use();
shader.setMat4("uModel", model);            // uniform from vertex.glsl
shader.setMat4("uProjection", projection);  // uniform from vertex.glsl
```

Useful details:

- Paths are **relative to the project**, never absolute — `resolveProjectPath()` searches the current working directory, then the folder of the executable, then the project root recorded at compile time.
- Shader and link errors throw a `std::runtime_error` containing the OpenGL info log, so a typo in a shader is reported with the exact line.
- Setting a uniform that does not exist throws with a helpful message (this catches spelling mistakes early).
- Uniform setters for the common cases are ready to use: `setInt`, `setFloat`, `setVec3` and `setMat4`.

---

## 10. Using assets

Put files in `assets/` and resolve them the same way:

```cpp
#include "paths.h"

const std::filesystem::path texturePath = resolveProjectPath("assets/textures/brick.png");
```

`assets/` is copied next to the executable after every build, exactly like `shaders/`.

---

## 11. Starting a new project from the template

### Publishing this repository (one time)

This repository is already initialized with an initial commit. Add your GitHub remote and push:

```bash
git remote add origin https://github.com/<your-name>/<your-repo>.git
git push -u origin main
```

(For a fresh copy of the template files, run `git init`, `git add .` and `git commit -m "OpenGL project template"` first.)

Then on GitHub: **Settings → General → Template repository → tick "Template repository"**.

### Creating a new project from it

1. On GitHub, open the template repository and click **"Use this template" → "Create a new repository"**.
2. Clone your new repository and open it:

   ```bash
   git clone https://github.com/<your-name>/<your-new-project>.git
   cd <your-new-project>
   ```

3. [Rename the project](#12-renaming-the-project) (two lines, one minute).
4. Build:

   ```bash
   cmake --preset default
   cmake --build --preset default
   ./build/OpenGLTemplate
   ```

There is nothing else to configure: dependencies, presets and VS Code settings all travel with the template.

---

## 12. Renaming the project

The project name lives in **one place** — the `project()` call at the top of `CMakeLists.txt`:

```cmake
project(OpenGLTemplate
```

Rename it there, then optionally change the window title in `src/main.cpp`:

```cpp
constexpr const char* kWindowTitle = "OpenGLTemplate";
```

Finally, start from a clean build folder:

```bash
rm -rf build
cmake --preset default
cmake --build --preset default
```

**Why nothing else needs editing:** the executable name comes from `${PROJECT_NAME}`, VS Code resolves the binary with `${command:cmake.launchTargetPath}`, and no `.vscode` file or preset contains the target name. A rename cannot break the build or the debug configuration.

---

## 13. Troubleshooting

**`Could NOT find X11` (or similar) while configuring GLFW**
Install the X11 headers: `sudo apt install libx11-dev libxrandr-dev libxinerama-dev libxcursor-dev libxi-dev`.

**GLAD fails with a Python or `jinja2` error**
`sudo apt install python3 python3-jinja2` — GLAD generates its C sources at build time with Python.

**`Failed to create a window with an OpenGL 3.3 Core Profile context`**
Your driver does not provide OpenGL 3.3. Check what you have: `glxinfo -B` (from `mesa-utils`). On a VM or remote desktop, 3D acceleration may be disabled. Also make sure `glxinfo` itself works — if it fails too, the problem is the display/driver setup, not this project.

**`Could not find 'shaders/vertex.glsl'`**
The shader files are missing. They are copied next to the executable on every build, so a plain `cmake --build --preset default` restores them. The error message lists every folder that was searched.

**CMake errors after switching branches or editing dependencies**
A stale cache is the usual cause: `rm -rf build` and configure again. The downloaded sources are re-fetched only when `build/_deps` is gone.

**The window opens but nothing is visible**
Check the terminal output: it prints the OpenGL version, renderer and any shader compile/link error. Also try <kbd>W</kbd> (wireframe) to confirm the triangle is being drawn.

**Preset `X` was not found**
Presets require CMake ≥ 3.22 (`sudo apt install cmake` on Ubuntu 22.04 or newer). Run `cmake --list-presets` to see the available presets.

---

## 14. License

This project is licensed under the MIT License — see [LICENSE](LICENSE) for the full text.

You are free to use it as the base of your own projects, including commercial ones, as long as the copyright notice is kept.
