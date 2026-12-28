#define GL_SILENCE_DEPRECATION
#define GLFW_INCLUDE_GLCOREARB
#include <GLFW/glfw3.h>
#include <iostream>
#include <vector>
#include <utility>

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
uniform sampler2D plate;

void main() {
    
    float T = texture(plate, uv).r;
    float t = (T - 20.0) / 80.0;
    float r = clamp(t * 3.0, 0.0, 1.0);
    float g = clamp(t * 3.0 - 1.0, 0.0, 1.0);
    float b = clamp(t * 3.0 - 2.0, 0.0, 1.0);
    float cold = clamp(t * -4.0, 0.0, 1.0);
    color = vec4(r, g, b + cold, 1.0);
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

void step(const std::vector<std::vector<double>>& a, std::vector<std::vector<double>>& b, const double alpha) {
    int N = a.size();
    for (int i = 1; i < N-1; i++) {
        for (int j = 1; j < N-1; j++) {
            b[i][j] = a[i][j] + alpha * (a[i-1][j] + a[i+1][j] + a[i][j-1] + a[i][j+1] - 4*a[i][j]);
        }
    }
}

int main() {
    if (!glfwInit()) {
        std::cout << "glfw didn't start\n";
        return 1;
    }

    const int N = 200;
    const double alpha = 0.1;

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
    glfwSwapInterval(1);

    GLuint program = glCreateProgram();
    glAttachShader(program, compileShader(GL_VERTEX_SHADER, vertexCode));
    glAttachShader(program, compileShader(GL_FRAGMENT_SHADER, fragmentCode));
    glLinkProgram(program);

    GLuint vao;  // empty, but needed to draw
    glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);

    std::vector<std::vector<double>> a(N, std::vector<double>(N, 20.0));
    std::vector<std::vector<double>> b = a;

    std::vector<float> pixels(N * N);

    GLuint texture;
    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

    
    while (!glfwWindowShouldClose(window)) {
        bool heat = glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS;
        bool cool = glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_RIGHT) == GLFW_PRESS;

        if (heat || cool) {
            double x, y;
            glfwGetCursorPos(window, &x, &y);

            int col = x * N / 600;
            int row = N-1 - y * N / 600;

            for (int i = row - 5; i <= row + 5; i++) {
                for (int j = col - 5; j <= col + 5; j++) {
                    if (i > 0 && i < N-1 && j > 0 && j < N-1) {
                        a[i][j] = heat ? 100.0 : 0.0;
                    }
                }
            }
        }
        for (int s = 0; s < 20; s++) {
            step(a, b, alpha);
            std::swap(a,b);
        }

        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                pixels[N*i + j] = a[i][j];
            }
        }
        glTexImage2D(GL_TEXTURE_2D, 0, GL_R32F, N, N, 0, GL_RED, GL_FLOAT, pixels.data());
        glUseProgram(program);
        glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}