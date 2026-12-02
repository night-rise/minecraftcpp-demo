#pragma once

#define GLFW_INCLUDE_NONE   // Запрещаем GLFW включать gl.h самостоятельно
#include <GL/glew.h>        // GLEW будет единственным, кто определяет типы
#include <GLFW/glfw3.h>     // Теперь GLFW не включает gl.h

class Window {
public:
    static bool init(int width, int height, const char* title);
    static void shutdown();

    static bool shouldClose();
    static void swapBuffers();
    static void pollEvents();
    static void clear(float r, float g, float b, float a);

    static GLFWwindow* getWindow() { return s_window; }

private:
    static GLFWwindow* s_window;
};