#pragma once

#include <filesystem>

// Resolves a path that is relative to the project, for example
// "shaders/vertex.glsl" or "assets/textures/brick.png".
//
// The file is searched for in this order:
//   1. the current working directory
//   2. the directory containing the running executable
//   3. the project root recorded at compile time
//
// This is what lets the application run from the project root, from build/,
// from VS Code or from an installed location without hard-coded absolute
// paths. Throws std::runtime_error (with every searched location) if the
// file does not exist.
[[nodiscard]] std::filesystem::path resolveProjectPath(const std::filesystem::path& relativePath);

// Directory that contains the running executable.
[[nodiscard]] std::filesystem::path executableDirectory();
