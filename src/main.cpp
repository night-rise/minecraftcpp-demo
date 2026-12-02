#include <iostream>
#include <vector>
#include <cmath>
#include <unordered_map>
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "core/Window.h"
#include "core/Input.h"
#include "graphics/Shader.h"
#include "graphics/Texture.h"
#include "graphics/Mesh.h"
#include "graphics/Camera.h"
#include "world/Block.h"
#include "world/Chunk.h"
#include "player/Player.h"

// ImGui
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"

// ------------------------------------------------------------
// 1. ОПРЕДЕЛЕНИЯ ПРЕДМЕТОВ (без изменений)
// ------------------------------------------------------------
enum class ItemID {
    AIR,
    GRASS_BLOCK,
    COBBLESTONE,
    WOODEN_PICKAXE,
    STONE_PICKAXE,
    IRON_PICKAXE,
    DIAMOND_PICKAXE
};

ItemID hotbar[9] = {
    ItemID::GRASS_BLOCK,
    ItemID::COBBLESTONE,
    ItemID::WOODEN_PICKAXE,
    ItemID::STONE_PICKAXE,
    ItemID::IRON_PICKAXE,
    ItemID::DIAMOND_PICKAXE,
    ItemID::AIR,
    ItemID::AIR,
    ItemID::AIR
};

int selectedSlot = 0;
bool showMenu = false;
double lastX, lastY;

struct Vec3iHash {
    std::size_t operator()(const glm::ivec3& v) const {
        std::size_t h1 = std::hash<int>()(v.x);
        std::size_t h2 = std::hash<int>()(v.y);
        std::size_t h3 = std::hash<int>()(v.z);
        return h1 ^ (h2 << 1) ^ (h3 << 2);
    }
};
std::unordered_map<glm::ivec3, float, Vec3iHash> breakingProgress;

// ------------------------------------------------------------
// 2. ВСПОМОГАТЕЛЬНЫЕ ФУНКЦИИ (без изменений)
// ------------------------------------------------------------
std::string getItemName(ItemID id) { /* ... */ }
BlockType itemToBlockType(ItemID id) { /* ... */ }
bool isBlock(ItemID id) { /* ... */ }
bool isPickaxe(ItemID id) { /* ... */ }
float getPickaxeSpeedMultiplier(ItemID id) { /* ... */ }
float getBreakTime(BlockType blockType, ItemID tool) { /* ... */ }
glm::ivec3 raycastBlock(const glm::vec3& origin, const glm::vec3& direction, const Chunk& chunk, float maxDistance = 10.0f) { /* ... */ }
bool isBlockIntersectingPlayer(const glm::ivec3& blockPos, const Player& player) { /* ... */ }

// ------------------------------------------------------------
// 3. СОЗДАНИЕ МЕШЕЙ
// ------------------------------------------------------------
Mesh* createCrackMesh(const glm::vec3& blockPos) { /* ... */ }
Mesh* createHandMesh() { /* ... */ }
Mesh* createItemMesh(ItemID id) { /* ... */ }

// === НОВОЕ: создание меша для обводки (12 линий) ===
Mesh* createOutlineMesh() {
    // Куб с центром в (0,0,0) и размером 1
    float s = 0.5f; // половина размера
    glm::vec3 vertices[8] = {
        {-s, -s, -s}, { s, -s, -s}, { s, -s,  s}, {-s, -s,  s},
        {-s,  s, -s}, { s,  s, -s}, { s,  s,  s}, {-s,  s,  s}
    };
    // 12 линий: каждая линия – 2 вершины
    std::vector<Vertex> verts;
    std::vector<unsigned int> indices;
    int edges[12][2] = {
        {0,1}, {1,2}, {2,3}, {3,0},
        {4,5}, {5,6}, {6,7}, {7,4},
        {0,4}, {1,5}, {2,6}, {3,7}
    };
    for (int i = 0; i < 12; ++i) {
        verts.push_back({vertices[edges[i][0]], glm::vec2(0,0)});
        verts.push_back({vertices[edges[i][1]], glm::vec2(0,0)});
        indices.push_back(i*2);
        indices.push_back(i*2+1);
    }
    return new Mesh(verts, indices);
}

// ------------------------------------------------------------
// 4. ОСНОВНАЯ ФУНКЦИЯ
// ------------------------------------------------------------
int main() {
    if (!Window::init(1024, 768, "Minecraft C++ - Tools & Breaking")) {
        return -1;
    }

    GLFWwindow* window = Window::getWindow();

    // ImGui
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    ImGui::StyleColorsDark();
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 330");

    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    int winWidth, winHeight;
    glfwGetWindowSize(window, &winWidth, &winHeight);
    lastX = winWidth / 2.0;
    lastY = winHeight / 2.0;
    glfwSetCursorPos(window, lastX, lastY);

    // Основной шейдер (для блоков, трещин, руки)
    Shader shader("assets/shaders/vertex.glsl", "assets/shaders/fragment.glsl");

    // === НОВОЕ: шейдер для обводки (простой, без текстур) ===
    // Создаём минимальные шейдеры прямо в коде (можно вынести в файлы позже)
    const char* outlineVertexSource = R"(
        #version 330 core
        layout (location = 0) in vec3 aPos;
        uniform mat4 model;
        uniform mat4 view;
        uniform mat4 projection;
        void main() {
            gl_Position = projection * view * model * vec4(aPos, 1.0);
        }
    )";
    const char* outlineFragmentSource = R"(
        #version 330 core
        out vec4 FragColor;
        void main() {
            FragColor = vec4(0.0, 0.0, 0.0, 1.0); // чёрный
        }
    )";
    // Создаём временные шейдеры вручную (чтобы не создавать файлы)
    // Загружаем их через Shader? Мы не можем использовать Shader напрямую для разных типов.
    // Вместо этого я создам отдельный класс Shader для обводки, используя тот же конструктор, но передавая строки.
    // Но проще создать отдельный простой шейдер из строк.
    // Так как Shader ожидает пути к файлам, я создам файлы .glsl и буду их использовать.
    // Но чтобы не создавать файлы, я реализую создание шейдера из строк отдельно.
    // Я просто создам отдельный шейдер с помощью glCreateShader, но для простоты я добавлю в проект ещё один файл шейдера.
    // Создадим файлы assets/shaders/outline_vertex.glsl и outline_fragment.glsl.

    // === ВРЕМЕННОЕ РЕШЕНИЕ: используем тот же шейдер, но с отдельной текстурой чёрного цвета ===
    // Создаём текстуру 1x1 чёрного цвета
    Texture blackTexture;
    glBindTexture(GL_TEXTURE_2D, blackTexture.getID());
    unsigned char black[] = {0, 0, 0, 255};
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, 1, 1, 0, GL_RGBA, GL_UNSIGNED_BYTE, black);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glBindTexture(GL_TEXTURE_2D, 0);

    // Текстуры блоков и т.д. (как раньше)
    // ... (загрузка grassTop, cobbleTop, destroyTextures, pickaxeTexture, crosshair) ...

    Camera camera(glm::vec3(8.0f, 8.0f, 8.0f), glm::vec3(0,1,0), -90.0f, 0.0f, 75.0f);
    Chunk chunk; chunk.generate();
    Player player(glm::vec3(8.0f, 2.5f, 8.0f));

    // Меши
    Mesh* handMesh = createHandMesh();
    Mesh* itemMesh = nullptr;
    ItemID currentItem = hotbar[selectedSlot];
    itemMesh = createItemMesh(currentItem);

    // === НОВОЕ: меш для обводки ===
    Mesh* outlineMesh = createOutlineMesh();

    // Текстура кожи (как раньше)
    Texture skinTexture; // ... создаём цвет кожи ...

    glEnable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    float lastTime = 0.0f, deltaTime = 0.0f;
    bool leftMousePressed = false, rightMousePressed = false;
    glm::ivec3 currentBreakingBlock(-1, -1, -1);
    float breakTimer = 0.0f, breakTimeNeeded = 1.0f;
    std::unordered_map<glm::ivec3, Mesh*, Vec3iHash> crackMeshes;

    // === НОВОЕ: переменная для хранения блока под прицелом (для обводки) ===
    glm::ivec3 highlightedBlock(-1, -1, -1);

    while (!Window::shouldClose()) {
        float currentTime = glfwGetTime();
        deltaTime = currentTime - lastTime;
        lastTime = currentTime;

        Input::update();

        // Управление FOV
        if (Input::isKeyPressed(GLFW_KEY_KP_ADD) || Input::isKeyPressed(GLFW_KEY_EQUAL)) {
            float newFov = camera.getFov() + 5.0f;
            if (newFov > 120.0f) newFov = 120.0f;
            camera.setFov(newFov);
        }
        if (Input::isKeyPressed(GLFW_KEY_KP_SUBTRACT) || Input::isKeyPressed(GLFW_KEY_MINUS)) {
            float newFov = camera.getFov() - 5.0f;
            if (newFov < 30.0f) newFov = 30.0f;
            camera.setFov(newFov);
        }

        // ESC, управление игроком, выбор слота (как раньше)
        // ...

        // Физика
        player.update(deltaTime, chunk);
        camera.setPosition(player.getPosition() + glm::vec3(0, 1.6f, 0));

        // ---- Raycast ----
        glm::vec3 origin = camera.getPosition();
        glm::vec3 direction = camera.getFront();
        glm::ivec3 hitBlock = raycastBlock(origin, direction, chunk, 8.0f);

        // === НОВОЕ: запоминаем блок для обводки ===
        highlightedBlock = hitBlock;

        // ---- Ломание и установка (как раньше) ----
        // ... (весь код ломания и установки) ...

        // ---- ОТРИСОВКА ----
        Window::clear(0.2f, 0.3f, 0.8f, 1.0f);

        int width, height;
        glfwGetWindowSize(window, &width, &height);
        float aspect = (width > 0 && height > 0) ? (float)width / (float)height : 1.0f;

        glm::mat4 view = camera.getViewMatrix();
        glm::mat4 projection = camera.getProjectionMatrix(aspect);

        // ---- Рендерим мир (блоки, трещины) ----
        shader.use();
        shader.setMat4("view", view);
        shader.setMat4("projection", projection);

        // Блоки
        const auto& blockMeshes = chunk.getBlockMeshes();
        for (const auto& data : blockMeshes) {
            // ...
        }

        // Трещины
        if (!breakingProgress.empty()) {
            // ...
        }

        // ---- Рендерим обводку (поверх блоков) ----
        if (highlightedBlock.x != -1) {
            // Отключаем тест глубины, чтобы обводка была поверх
            glDisable(GL_DEPTH_TEST);
            glDepthMask(GL_FALSE);
            // Используем тот же шейдер, но с чёрной текстурой
            shader.use();
            shader.setMat4("view", view);
            shader.setMat4("projection", projection);

            // Модельная матрица для обводки: смещение на 0.002, чтобы избежать z-fighting
            glm::mat4 outlineModel = glm::translate(glm::mat4(1.0f), glm::vec3(highlightedBlock.x, highlightedBlock.y, highlightedBlock.z));
            // Немного увеличиваем размер, чтобы линии были видны
            outlineModel = glm::scale(outlineModel, glm::vec3(1.002f));
            shader.setMat4("model", outlineModel);
            blackTexture.bind(0);
            shader.setInt("texture1", 0);
            outlineMesh->draw();

            // Восстанавливаем тест глубины
            glEnable(GL_DEPTH_TEST);
            glDepthMask(GL_TRUE);
        }

        // ---- ViewModel (рука и предмет) ----
        // ... (как раньше) ...

        // ---- ImGui ----
        // ... (прицел, хотбар, меню) ...

        Window::swapBuffers();
        Window::pollEvents();
    }

    // Очистка
    delete outlineMesh;
    // ... (остальное) ...

    return 0;
}