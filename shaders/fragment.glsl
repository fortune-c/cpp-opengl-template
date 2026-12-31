#version 330 core

// Interpolated per-vertex color coming from the vertex shader.
in vec3 vertexColor;

// The one and only output: the pixel color.
out vec4 fragColor;

void main() {
    fragColor = vec4(vertexColor, 1.0);
}
