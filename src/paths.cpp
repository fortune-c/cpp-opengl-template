#include "paths.h"

#include <stdexcept>
#include <string>
#include <system_error>
#include <vector>

#ifndef PROJECT_ROOT_DIR
#define PROJECT_ROOT_DIR "."
#endif

std::filesystem::path executableDirectory() {
#ifdef __linux__
    std::error_code ec;
    const std::filesystem::path executable = std::filesystem::read_symlink("/proc/self/exe", ec);
    if (!ec) {
        return executable.parent_path();
    }
#endif
    return std::filesystem::current_path();
}

std::filesystem::path resolveProjectPath(const std::filesystem::path& relativePath) {
    const std::vector<std::filesystem::path> roots = {
        std::filesystem::current_path(),
        executableDirectory(),
        std::filesystem::path(PROJECT_ROOT_DIR),
    };

    for (const auto& root : roots) {
        const std::filesystem::path candidate = root / relativePath;
        std::error_code ec;
        if (std::filesystem::is_regular_file(candidate, ec)) {
            return candidate;
        }
    }

    std::string message = "Could not find '" + relativePath.string() + "'. Searched in:";
    for (const auto& root : roots) {
        message += "\n  - " + (root / relativePath).string();
    }
    throw std::runtime_error(message);
}
