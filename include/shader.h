#pragma once

#include <glad/gl.h>

#include <glm/glm.hpp>

#include <filesystem>
#include <string>

// Compiles, links and owns an OpenGL shader program.
//
// Usage:
//     Shader shader("shaders/vertex.glsl", "shaders/fragment.glsl");
//     shader.use();
//     shader.setMat4("uModel", model);
//
// The paths are resolved with resolveProjectPath(), so they are relative to
// the project ("shaders/vertex.glsl"), not to an absolute location.
class Shader {
public:
    // Throws std::runtime_error if a file cannot be read, a shader fails to
    // compile or the program fails to link - the error message contains the
    // OpenGL info log, so shader bugs show up immediately.
    Shader(const std::string& vertexPath, const std::string& fragmentPath);
    ~Shader();

    Shader(const Shader&) = delete;
    Shader& operator=(const Shader&) = delete;
    Shader(Shader&& other) noexcept;
    Shader& operator=(Shader&& other) noexcept;

    // Makes this program the active one (glUseProgram).
    void use() const;

    // Uniform setters. They throw if the uniform name does not exist in the
    // linked program, which catches typos early.
    void setInt(const std::string& name, int value) const;
    void setFloat(const std::string& name, float value) const;
    void setVec3(const std::string& name, const glm::vec3& value) const;
    void setMat4(const std::string& name, const glm::mat4& value) const;

    [[nodiscard]] GLuint id() const noexcept { return m_id; }

private:
    [[nodiscard]] static std::string readTextFile(const std::filesystem::path& path);
    [[nodiscard]] static GLuint compileStage(GLenum stage, const std::string& source, const std::string& origin);
    [[nodiscard]] static GLint uniformLocation(GLuint program, const std::string& name);

    GLuint m_id = 0;
};
