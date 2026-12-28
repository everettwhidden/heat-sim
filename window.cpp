#define GL_SILENCE_DEPRECATION
#define GLFW_INCLUDE_GLCOREARB
#include <GLFW/glfw3.h>
#include <iostream>

const char* vertexCode = R"(
#version 330 core
out vec2 uv;

void main() {
    uv = vec2(gl_VertexID % 2, gl_VertexID / 2);
    gl_Position = vec4(uv * 2.0 - 1.0, 0.0, 1.0);
}
)";

const char* fragmentCode = R"(
#version 330 core
in vec2 uv;
out vec4 color;

void main() {
    float d = distance(uv, vec2(0.5, 0.5));
    float t = 1.0 - d * 2.0;
    color = vec4(t, 0.0, 1.0 - t, 1.0);
}
)";



GLuint compileShader(GLenum type, const char* code) {
    GLuint shader = glCreateShader(type);
    glShaderSource(shader, 1, &code, nullptr);
    glCompileShader(shader);

    GLint ok;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        char log[1024];
        glGetShaderInfoLog(shader, 1024, nullptr, log);
        std::cout << "shader error:\n" << log << "\n";
    }
    return shader;
}

int main() {
    if (!glfwInit()) {
        std::cout << "glfw didn't start\n";
        return 1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);  // macs need this

    GLFWwindow* window = glfwCreateWindow(600, 600, "heat plate", nullptr, nullptr);
    if (!window) {
        std::cout << "no window\n";
        glfwTerminate();
        return 1;
    }
    glfwMakeContextCurrent(window);

    GLuint program = glCreateProgram();
    glAttachShader(program, compileShader(GL_VERTEX_SHADER, vertexCode));
    glAttachShader(program, compileShader(GL_FRAGMENT_SHADER, fragmentCode));
    glLinkProgram(program);

    GLuint vao;  // empty, but needed to draw
    glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);

    while (!glfwWindowShouldClose(window)) {
        glUseProgram(program);
        glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}