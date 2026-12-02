#include "Input.h"
#include "Window.h"   // Здесь уже всё необходимое

void Input::update() {
    // Пока ничего
}

bool Input::isKeyPressed(int key) {
    auto* window = Window::getWindow();
    if (!window) return false;
    return glfwGetKey(window, key) == GLFW_PRESS;
}