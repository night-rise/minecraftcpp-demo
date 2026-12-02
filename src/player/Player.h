#pragma once
#include <glm/glm.hpp>
#include "../world/Chunk.h"

class Player {
public:
    Player(const glm::vec3& startPos);
    void update(float deltaTime, const Chunk& chunk);
    glm::vec3 getPosition() const { return position; }
    void setPosition(const glm::vec3& pos) { position = pos; }
    void jump();

    void setVelocity(const glm::vec3& vel) { velocity = vel; }
    glm::vec3 getVelocity() const { return velocity; }

    // Проверка пересечения с блоком (для предотвращения установки блока на игрока)
    bool isBlockIntersecting(const glm::vec3& blockPos) const;

    static const float WIDTH;
    static const float HEIGHT;
    static const float DEPTH;

private:
    glm::vec3 position;
    glm::vec3 velocity;
    bool onGround;

    void resolveCollisions(const Chunk& chunk);
    bool isOnGround(const Chunk& chunk) const;
    bool collidesWithBlock(const glm::vec3& pos, const Chunk& chunk) const;
};