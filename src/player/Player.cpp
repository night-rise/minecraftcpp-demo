#include "Player.h"
#include <algorithm>

const float Player::WIDTH = 0.6f;
const float Player::HEIGHT = 1.8f;
const float Player::DEPTH = 0.6f;

Player::Player(const glm::vec3& startPos)
    : position(startPos), velocity(0.0f), onGround(false) {}

void Player::update(float deltaTime, const Chunk& chunk) {
    const float gravity = -20.0f;
    velocity.y += gravity * deltaTime;
    if (velocity.y < -30.0f) velocity.y = -30.0f;

    // Движение по X
    glm::vec3 testPos = position;
    testPos.x = position.x + velocity.x * deltaTime;
    if (!collidesWithBlock(testPos, chunk)) {
        position.x = testPos.x;
    } else {
        velocity.x = 0.0f;
    }

    // Движение по Y
    testPos = position;
    testPos.y = position.y + velocity.y * deltaTime;
    if (!collidesWithBlock(testPos, chunk)) {
        position.y = testPos.y;
    } else {
        velocity.y = 0.0f;
        if (velocity.y < 0) onGround = true;
    }

    // Движение по Z
    testPos = position;
    testPos.z = position.z + velocity.z * deltaTime;
    if (!collidesWithBlock(testPos, chunk)) {
        position.z = testPos.z;
    } else {
        velocity.z = 0.0f;
    }

    onGround = isOnGround(chunk);
}

void Player::jump() {
    if (onGround) {
        velocity.y = 8.0f;
        onGround = false;
    }
}

bool Player::collidesWithBlock(const glm::vec3& pos, const Chunk& chunk) const {
    float halfW = WIDTH / 2.0f;
    float halfD = DEPTH / 2.0f;
    float minX = pos.x - halfW;
    float maxX = pos.x + halfW;
    float minY = pos.y;
    float maxY = pos.y + HEIGHT;
    float minZ = pos.z - halfD;
    float maxZ = pos.z + halfD;

    int minBlockX = floor(minX);
    int maxBlockX = floor(maxX);
    int minBlockY = floor(minY);
    int maxBlockY = floor(maxY);
    int minBlockZ = floor(minZ);
    int maxBlockZ = floor(maxZ);

    for (int x = minBlockX; x <= maxBlockX; ++x) {
        for (int y = minBlockY; y <= maxBlockY; ++y) {
            for (int z = minBlockZ; z <= maxBlockZ; ++z) {
                BlockType block = chunk.getBlock(x, y, z);
                if (block != BlockType::AIR) {
                    float blockMinX = x;
                    float blockMaxX = x + 1.0f;
                    float blockMinY = y;
                    float blockMaxY = y + 1.0f;
                    float blockMinZ = z;
                    float blockMaxZ = z + 1.0f;
                    if (minX < blockMaxX && maxX > blockMinX &&
                        minY < blockMaxY && maxY > blockMinY &&
                        minZ < blockMaxZ && maxZ > blockMinZ) {
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

bool Player::isOnGround(const Chunk& chunk) const {
    glm::vec3 footPos = position;
    footPos.y -= 0.01f;
    return collidesWithBlock(footPos, chunk);
}

// Новый метод
bool Player::isBlockIntersecting(const glm::vec3& blockPos) const {
    float halfW = WIDTH / 2.0f;
    float halfD = DEPTH / 2.0f;
    float minX = position.x - halfW;
    float maxX = position.x + halfW;
    float minY = position.y;
    float maxY = position.y + HEIGHT;
    float minZ = position.z - halfD;
    float maxZ = position.z + halfD;

    float blockMinX = blockPos.x;
    float blockMaxX = blockPos.x + 1.0f;
    float blockMinY = blockPos.y;
    float blockMaxY = blockPos.y + 1.0f;
    float blockMinZ = blockPos.z;
    float blockMaxZ = blockPos.z + 1.0f;

    return (minX < blockMaxX && maxX > blockMinX &&
            minY < blockMaxY && maxY > blockMinY &&
            minZ < blockMaxZ && maxZ > blockMinZ);
}