#pragma once

class Application {
public:
    Application();
    ~Application();

    void run();          // Главный цикл
    void shutdown();     // Завершение

private:
    bool m_running;
};