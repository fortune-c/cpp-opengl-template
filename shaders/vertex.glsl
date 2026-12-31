#version 330 core

// One vertex: position (location 0) + color (location 1).
layout (location = 0) in vec3 aPosition;
layout (location = 1) in vec3 aColor;

// Passed to the fragment shader.
out vec3 vertexColor;

// Set from C++ (see src/main.cpp): local -> screen transformation.
uniform mat4 uModel;
uniform mat4 uProjection;

void main() {
    vertexColor = aColor;
    gl_Position = uProjection * uModel * vec4(aPosition, 1.0);
}
