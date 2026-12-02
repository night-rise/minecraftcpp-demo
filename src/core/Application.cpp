#include "Application.h"
#include "Window.h"
#include "Input.h"

Application::Application() 
    : m_running(true) 
{
    // Инициализация окна (создание GLFW окна) происходит в Window::init()
    if (!Window::init(800, 600, "Minecraft C++")) {
        m_running = false;
    }
}

Application::~Application() {
    Window::shutdown();
}

void Application::run() {
    while (m_running && !Window::shouldClose()) {
        // Обработка ввода
        Input::update();

        // Закрытие по ESC
        if (Input::isKeyPressed(GLFW_KEY_ESCAPE)) {
            shutdown();
        }

        // Отрисовка (пока просто очищаем экран)
        Window::clear(0.2f, 0.3f, 0.8f, 1.0f);
        Window::swapBuffers();
        Window::pollEvents();
    }
}

void Application::shutdown() {
    m_running = false;
}