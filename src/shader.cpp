#include "shader.h"

#include "paths.h"

#include <glm/gtc/type_ptr.hpp>

#include <fstream>
#include <sstream>
#include <stdexcept>
#include <utility>

namespace {

const char* stageName(GLenum stage) {
    switch (stage) {
        case GL_VERTEX_SHADER:   return "vertex";
        case GL_FRAGMENT_SHADER: return "fragment";
        default:                 return "unknown";
    }
}

}  // namespace

Shader::Shader(const std::string& vertexPath, const std::string& fragmentPath) {
    const std::string vertexSource = readTextFile(resolveProjectPath(vertexPath));
    const std::string fragmentSource = readTextFile(resolveProjectPath(fragmentPath));

    const GLuint vertexShader = compileStage(GL_VERTEX_SHADER, vertexSource, vertexPath);

    GLuint fragmentShader = 0;
    try {
        fragmentShader = compileStage(GL_FRAGMENT_SHADER, fragmentSource, fragmentPath);
    } catch (...) {
        glDeleteShader(vertexShader);
        throw;
    }

    m_id = glCreateProgram();
    glAttachShader(m_id, vertexShader);
    glAttachShader(m_id, fragmentShader);
    glLinkProgram(m_id);

    GLint linked = GL_FALSE;
    glGetProgramiv(m_id, GL_LINK_STATUS, &linked);

    // The shader objects are no longer needed once they are linked in.
    glDetachShader(m_id, vertexShader);
    glDetachShader(m_id, fragmentShader);
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    if (linked != GL_TRUE) {
        GLint logLength = 0;
        glGetProgramiv(m_id, GL_INFO_LOG_LENGTH, &logLength);
        std::string log(static_cast<std::size_t>(logLength), '\0');
        glGetProgramInfoLog(m_id, logLength, nullptr, log.data());

        glDeleteProgram(m_id);
        m_id = 0;

        throw std::runtime_error("Failed to link shader program ('" + vertexPath + "' + '" +
                                 fragmentPath + "'):\n" + log);
    }
}

Shader::~Shader() {
    if (m_id != 0) {
        glDeleteProgram(m_id);
    }
}

Shader::Shader(Shader&& other) noexcept : m_id(std::exchange(other.m_id, 0)) {}

Shader& Shader::operator=(Shader&& other) noexcept {
    if (this != &other) {
        if (m_id != 0) {
            glDeleteProgram(m_id);
        }
        m_id = std::exchange(other.m_id, 0);
    }
    return *this;
}

void Shader::use() const {
    glUseProgram(m_id);
}

void Shader::setInt(const std::string& name, int value) const {
    glUniform1i(uniformLocation(m_id, name), value);
}

void Shader::setFloat(const std::string& name, float value) const {
    glUniform1f(uniformLocation(m_id, name), value);
}

void Shader::setVec3(const std::string& name, const glm::vec3& value) const {
    glUniform3fv(uniformLocation(m_id, name), 1, glm::value_ptr(value));
}

void Shader::setMat4(const std::string& name, const glm::mat4& value) const {
    glUniformMatrix4fv(uniformLocation(m_id, name), 1, GL_FALSE, glm::value_ptr(value));
}

std::string Shader::readTextFile(const std::filesystem::path& path) {
    std::ifstream file(path, std::ios::in | std::ios::binary);
    if (!file) {
        throw std::runtime_error("Could not open shader file '" + path.string() + "'");
    }

    std::ostringstream contents;
    contents << file.rdbuf();
    return contents.str();
}

GLuint Shader::compileStage(GLenum stage, const std::string& source, const std::string& origin) {
    const GLuint shader = glCreateShader(stage);
    const char* sourcePtr = source.c_str();
    glShaderSource(shader, 1, &sourcePtr, nullptr);
    glCompileShader(shader);

    GLint compiled = GL_FALSE;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &compiled);
    if (compiled == GL_TRUE) {
        return shader;
    }

    GLint logLength = 0;
    glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &logLength);
    std::string log(static_cast<std::size_t>(logLength), '\0');
    glGetShaderInfoLog(shader, logLength, nullptr, log.data());

    glDeleteShader(shader);

    throw std::runtime_error(std::string("Failed to compile ") + stageName(stage) + " shader '" +
                             origin + "':\n" + log);
}

GLint Shader::uniformLocation(GLuint program, const std::string& name) {
    const GLint location = glGetUniformLocation(program, name.c_str());
    if (location == -1) {
        throw std::runtime_error("Uniform '" + name +
                                 "' was not found in the shader program. Check the spelling, or "
                                 "make sure the uniform is actually used - unused uniforms are "
                                 "removed by the compiler.");
    }
    return location;
}
