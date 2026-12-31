// =============================================================================
//  OpenGLTemplate - starter application
//
//  Opens an OpenGL 3.3 Core Profile window, loads the OpenGL functions with
//  GLAD 2 and draws a slowly rotating, colored triangle. Everything else
//  (GLFW, GLAD, GLM, CMake) is already wired up, so this file is the place
//  where your own rendering code starts.
//
//  Controls:
//    [Esc]  close the window
//    [W]    toggle wireframe rendering
// =============================================================================

// GLAD 2 must be included first: it declares the OpenGL functions. GLFW is
// included after it, otherwise GLFW would pull in the system GL headers too.
#include <glad/gl.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include <cstdlib>
#include <iostream>
#include <memory>
#include <stdexcept>

#include "paths.h"
#include "shader.h"

namespace {

constexpr int kInitialWidth = 1280;
constexpr int kInitialHeight = 720;
constexpr const char* kWindowTitle = "OpenGLTemplate";

// Triangle in local units, centered on the origin. Each vertex is
// x, y, z, r, g, b - the model matrix moves it into screen space.
constexpr float kTriangle[] = {
    //  x      y      z     r     g     b
     0.0f,  0.85f, 0.0f, 1.00f, 0.25f, 0.20f,
    -0.8f, -0.6f,  0.0f, 0.20f, 1.00f, 0.35f,
     0.8f, -0.6f,  0.0f, 0.25f, 0.45f, 1.00f,
};

// State shared with the GLFW callbacks (attached with glfwSetWindowUserPointer).
struct WindowState {
    int framebufferWidth = kInitialWidth;
    int framebufferHeight = kInitialHeight;
    bool wireframe = false;
};

// Initializes GLFW in the constructor and shuts it down in the destructor, so
// the window is always cleaned up, even when an exception is thrown.
struct GlfwContext {
    GlfwContext() {
        glfwSetErrorCallback([](int code, const char* description) {
            std::cerr << "[GLFW error " << code << "] " << description << '\n';
        });

        if (glfwInit() != GLFW_TRUE) {
            throw std::runtime_error("glfwInit() failed");
        }
    }

    ~GlfwContext() { glfwTerminate(); }

    GlfwContext(const GlfwContext&) = delete;
    GlfwContext& operator=(const GlfwContext&) = delete;
};

using WindowPtr = std::unique_ptr<GLFWwindow, decltype(&glfwDestroyWindow)>;

// Called by GLFW whenever the window is resized.
void framebufferSizeCallback(GLFWwindow* window, int width, int height) {
    auto* state = static_cast<WindowState*>(glfwGetWindowUserPointer(window));
    if (state != nullptr) {
        state->framebufferWidth = width;
        state->framebufferHeight = height;
    }
    // The viewport must follow the window, otherwise rendering is stretched.
    glViewport(0, 0, width, height);
}

// Called for every key event (GLFW processes it inside glfwPollEvents).
void keyCallback(GLFWwindow* window, int key, int /*scancode*/, int action, int /*mods*/) {
    auto* state = static_cast<WindowState*>(glfwGetWindowUserPointer(window));
    if (state == nullptr) {
        return;
    }

    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS) {
        glfwSetWindowShouldClose(window, GLFW_TRUE);
    }
    if (key == GLFW_KEY_W && action == GLFW_PRESS) {
        state->wireframe = !state->wireframe;
    }
}

}  // namespace

int main() {
    try {
        // --- Window and OpenGL context -------------------------------------
        GlfwContext glfw;

        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
        glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
        // Required on macOS, harmless elsewhere.
        glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);

        WindowPtr window(
            glfwCreateWindow(kInitialWidth, kInitialHeight, kWindowTitle, nullptr, nullptr),
            &glfwDestroyWindow);
        if (!window) {
            throw std::runtime_error(
                "Failed to create a window with an OpenGL 3.3 Core Profile context");
        }

        glfwMakeContextCurrent(window.get());
        glfwSwapInterval(1);  // sync to the monitor (vsync)

        // --- Load the OpenGL function pointers ------------------------------
        const int glVersion = gladLoadGL(glfwGetProcAddress);
        if (glVersion == 0) {
            throw std::runtime_error("gladLoadGL() failed - could not load the OpenGL functions");
        }

        // --- Callbacks -------------------------------------------------------
        WindowState state;
        glfwSetWindowUserPointer(window.get(), &state);
        glfwSetFramebufferSizeCallback(window.get(), framebufferSizeCallback);
        glfwSetKeyCallback(window.get(), keyCallback);

        std::cout << "OpenGL " << GLAD_VERSION_MAJOR(glVersion) << "."
                  << GLAD_VERSION_MINOR(glVersion) << " | "
                  << reinterpret_cast<const char*>(glGetString(GL_RENDERER)) << " | "
                  << reinterpret_cast<const char*>(glGetString(GL_VENDOR)) << '\n';

        // --- Initial viewport ----------------------------------------------
        int framebufferWidth = 0;
        int framebufferHeight = 0;
        glfwGetFramebufferSize(window.get(), &framebufferWidth, &framebufferHeight);
        state.framebufferWidth = framebufferWidth;
        state.framebufferHeight = framebufferHeight;
        glViewport(0, 0, framebufferWidth, framebufferHeight);

        glClearColor(0.06f, 0.07f, 0.09f, 1.0f);

        // --- Shaders (see shaders/*.glsl) ----------------------------------
        Shader shader("shaders/vertex.glsl", "shaders/fragment.glsl");

        // --- Triangle geometry ---------------------------------------------
        GLuint vao = 0;
        GLuint vbo = 0;
        glGenVertexArrays(1, &vao);
        glGenBuffers(1, &vbo);

        glBindVertexArray(vao);
        glBindBuffer(GL_ARRAY_BUFFER, vbo);
        glBufferData(GL_ARRAY_BUFFER, sizeof(kTriangle), kTriangle, GL_STATIC_DRAW);

        constexpr GLsizei kStride = 6 * sizeof(float);
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, kStride, nullptr);
        glEnableVertexAttribArray(1);
        glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, kStride,
                              reinterpret_cast<void*>(3 * sizeof(float)));

        glBindVertexArray(0);

        std::cout << "Controls: [Esc] close window | [W] toggle wireframe\n";

        // --- Render loop ----------------------------------------------------
        while (glfwWindowShouldClose(window.get()) == GLFW_FALSE) {
            glfwPollEvents();

            // The framebuffer size can change at any moment (resize, HiDPI, ...).
            glfwGetFramebufferSize(window.get(), &framebufferWidth, &framebufferHeight);
            state.framebufferWidth = framebufferWidth;
            state.framebufferHeight = framebufferHeight;
            glViewport(0, 0, framebufferWidth, framebufferHeight);

            glPolygonMode(GL_FRONT_AND_BACK, state.wireframe ? GL_LINE : GL_FILL);
            glClear(GL_COLOR_BUFFER_BIT);

            // Skip the draw while the window has no framebuffer (minimized).
            if (framebufferWidth > 0 && framebufferHeight > 0) {
                // Rotating model matrix, kept centered and proportional to the
                // window so the triangle never gets stretched on resize.
                const float time = static_cast<float>(glfwGetTime());
                const float scale =
                    0.3f * static_cast<float>(framebufferWidth < framebufferHeight
                                                  ? framebufferWidth
                                                  : framebufferHeight);

                glm::mat4 model(1.0f);
                model = glm::translate(
                    model, glm::vec3(framebufferWidth * 0.5f, framebufferHeight * 0.5f, 0.0f));
                model = glm::rotate(model, time, glm::vec3(0.0f, 0.0f, 1.0f));
                model = glm::scale(model, glm::vec3(scale));

                // Maps framebuffer pixels to the screen, recomputed on resize.
                const glm::mat4 projection =
                    glm::ortho(0.0f, static_cast<float>(framebufferWidth), 0.0f,
                               static_cast<float>(framebufferHeight), -1.0f, 1.0f);

                shader.use();
                shader.setMat4("uModel", model);
                shader.setMat4("uProjection", projection);

                glBindVertexArray(vao);
                glDrawArrays(GL_TRIANGLES, 0, 3);
                glBindVertexArray(0);
            }

            glfwSwapBuffers(window.get());
        }

        // --- Cleanup --------------------------------------------------------
        glDeleteBuffers(1, &vbo);
        glDeleteVertexArrays(1, &vao);
        // `shader` and `window` clean themselves up, then GlfwContext calls
        // glfwTerminate() when it goes out of scope.
        return EXIT_SUCCESS;
    } catch (const std::exception& error) {
        std::cerr << "Fatal error: " << error.what() << '\n';
        return EXIT_FAILURE;
    }
}
