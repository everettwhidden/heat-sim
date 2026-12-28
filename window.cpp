#define GL_SILENCE_DEPRECATION
#define GLFW_INCLUDE_GLCOREARB
#include <GLFW/glfw3.h>
#include <iostream>
#include <algorithm>

int main() {
    if (!glfwInit()) {
        std::cout << "glfw didn't start\n";
        return 1;
    }

    // ask for opengl 3.3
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

    while (!glfwWindowShouldClose(window)) {
        double seconds = glfwGetTime();
        double t = std::min(seconds / 5.0, 1.0);
        glClearColor(t, 0.0, 1 - t, 1.0);
        glClear(GL_COLOR_BUFFER_BIT);
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}