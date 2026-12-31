cmake_minimum_required(VERSION 3.22)

# =============================================================================
#  Project
#
#  The project name below is the single place where the project is named.
#  To rename the project, change this name, delete the build/ folder and
#  reconfigure (see the "Renaming the project" section of the README).
# =============================================================================
project(OpenGLTemplate
    VERSION 1.0.0
    DESCRIPTION "C++ / OpenGL 3.3 Core Profile starter template"
    LANGUAGES C CXX
)

# =============================================================================
#  Build configuration
# =============================================================================
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Emit compile_commands.json (used by VS Code / clangd for code completion).
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Single-config generators (Ninja, Makefiles): default to Release when the
# caller did not pass -DCMAKE_BUILD_TYPE=... Multi-config generators ignore this.
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE "Release" CACHE STRING "Build type" FORCE)
    set_property(CACHE CMAKE_BUILD_TYPE PROPERTY STRINGS Debug Release RelWithDebInfo MinSizeRel)
endif()

# =============================================================================
#  Dependencies – downloaded and configured automatically by FetchContent.
#  Versions are pinned to specific tags so builds stay reproducible.
# =============================================================================
include(FetchContent)

# --- GLFW 3.4: window, context and input handling ---------------------------
FetchContent_Declare(glfw
    GIT_REPOSITORY https://github.com/glfw/glfw.git
    GIT_TAG        3.4
    GIT_SHALLOW    TRUE
    GIT_PROGRESS   TRUE
)
# Only build the library itself - not GLFW's docs, tests, examples or install rules.
set(GLFW_BUILD_DOCS     OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS    OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(GLFW_INSTALL        OFF CACHE BOOL "" FORCE)
# X11/XWayland only: the Wayland backend would need extra system packages
# (libwayland-dev, wayland-protocols, ...). XWayland runs this app on Wayland
# desktops as well, so nothing is lost by keeping it off.
set(GLFW_BUILD_WAYLAND  OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(glfw)

# --- GLM 1.0.3: math (vectors, matrices, transformations) -------------------
FetchContent_Declare(glm
    GIT_REPOSITORY https://github.com/g-truc/glm.git
    GIT_TAG        1.0.3
    GIT_SHALLOW    TRUE
    GIT_PROGRESS   TRUE
)
set(GLM_BUILD_TESTS OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(glm)

# --- GLAD 2: OpenGL function loader -----------------------------------------
# The glad repository keeps its CMake integration in cmake/, so SOURCE_SUBDIR
# points FetchContent at it. glad_add_library() generates the loader sources
# at build time (needs Python 3 + Jinja2) for OpenGL 3.3 Core Profile.
# REPRODUCIBLE uses the specification files bundled in the repository instead
# of downloading the latest ones from Khronos, so the build is deterministic.
FetchContent_Declare(glad
    GIT_REPOSITORY https://github.com/Dav1dde/glad.git
    GIT_TAG        v2.0.8
    GIT_SHALLOW    TRUE
    GIT_PROGRESS   TRUE
    SOURCE_SUBDIR  cmake
)
FetchContent_MakeAvailable(glad)
glad_add_library(glad STATIC API gl:core=3.3 REPRODUCIBLE)

# --- OpenGL ------------------------------------------------------------------
find_package(OpenGL REQUIRED)

# =============================================================================
#  Application target
# =============================================================================
add_executable(${PROJECT_NAME}
    src/main.cpp
    src/paths.cpp
    src/shader.cpp
)

target_include_directories(${PROJECT_NAME} PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

target_link_libraries(${PROJECT_NAME} PRIVATE
    OpenGL::GL   # the system OpenGL library
    glfw         # window / context / input
    glad         # OpenGL function pointers
    glm::glm     # math
)

# Absolute path to the project root, used as the last fallback when locating
# shaders and assets at runtime (see src/paths.cpp).
target_compile_definitions(${PROJECT_NAME} PRIVATE
    PROJECT_ROOT_DIR="${CMAKE_CURRENT_SOURCE_DIR}"
)

# Warnings for our own code only (never for the fetched dependencies).
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra)
endif()

# Copy shaders/ and assets/ next to the executable so the program finds them
# no matter which folder it is started from.
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${CMAKE_CURRENT_SOURCE_DIR}/shaders"
            "$<TARGET_FILE_DIR:${PROJECT_NAME}>/shaders"
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${CMAKE_CURRENT_SOURCE_DIR}/assets"
            "$<TARGET_FILE_DIR:${PROJECT_NAME}>/assets"
    COMMENT "Copying shaders/ and assets/ next to the executable"
)
