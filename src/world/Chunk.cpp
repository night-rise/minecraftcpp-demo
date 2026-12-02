#include "Chunk.h"
#include <iostream>

Chunk::Chunk() {
    for (int x = 0; x < SIZE; ++x)
        for (int y = 0; y < HEIGHT; ++y)
            for (int z = 0; z < SIZE; ++z)
                blocks[x][y][z] = BlockType::AIR;
}

Chunk::~Chunk() {
    clearMeshes();
}

void Chunk::generate() {
    // 2 слоя: y=0 булыжник, y=1 трава, остальное воздух
    for (int x = 0; x < SIZE; ++x) {
        for (int z = 0; z < SIZE; ++z) {
            blocks[x][0][z] = BlockType::COBBLESTONE;
            blocks[x][1][z] = BlockType::GRASS;
        }
    }
    buildMesh();
}

BlockType Chunk::getBlock(int x, int y, int z) const {
    if (x < 0 || x >= SIZE || y < 0 || y >= HEIGHT || z < 0 || z >= SIZE)
        return BlockType::AIR;
    return blocks[x][y][z];
}

void Chunk::setBlock(int x, int y, int z, BlockType type) {
    if (x >= 0 && x < SIZE && y >= 0 && y < HEIGHT && z >= 0 && z < SIZE) {
        blocks[x][y][z] = type;
        buildMesh();
    }
}

void Chunk::clearMeshes() {
    for (auto& data : blockMeshes) {
        delete data.mesh;
    }
    blockMeshes.clear();
}

void Chunk::buildMesh() {
    clearMeshes();

    for (int x = 0; x < SIZE; ++x) {
        for (int y = 0; y < HEIGHT; ++y) {
            for (int z = 0; z < SIZE; ++z) {
                BlockType type = blocks[x][y][z];
                if (type == BlockType::AIR) continue;

                glm::vec3 center = glm::vec3(x, y, z) + glm::vec3(0.5f);
                float size = 1.0f;

                // Собираем вершины только для открытых граней
                std::vector<Vertex> allVerts;
                std::vector<unsigned int> allIndices;

                auto addFace = [&](const std::vector<Vertex>& verts) {
                    unsigned int baseIndex = allVerts.size();
                    allVerts.insert(allVerts.end(), verts.begin(), verts.end());
                    allIndices.push_back(baseIndex + 0);
                    allIndices.push_back(baseIndex + 1);
                    allIndices.push_back(baseIndex + 2);
                    allIndices.push_back(baseIndex + 0);
                    allIndices.push_back(baseIndex + 2);
                    allIndices.push_back(baseIndex + 3);
                };

                // Верх (y+1)
                if (y + 1 >= HEIGHT || blocks[x][y+1][z] == BlockType::AIR) {
                    auto verts = createFaceVertices(center, size, glm::vec3(0,1,0), glm::vec3(0,0,-1));
                    addFace(verts);
                }
                // Низ (y-1)
                if (y - 1 < 0 || blocks[x][y-1][z] == BlockType::AIR) {
                    auto verts = createFaceVertices(center, size, glm::vec3(0,-1,0), glm::vec3(0,0,1));
                    addFace(verts);
                }
                // Перед (z+1)
                if (z + 1 >= SIZE || blocks[x][y][z+1] == BlockType::AIR) {
                    auto verts = createFaceVertices(center, size, glm::vec3(0,0,1), glm::vec3(0,1,0));
                    addFace(verts);
                }
                // Зад (z-1)
                if (z - 1 < 0 || blocks[x][y][z-1] == BlockType::AIR) {
                    auto verts = createFaceVertices(center, size, glm::vec3(0,0,-1), glm::vec3(0,1,0));
                    addFace(verts);
                }
                // Лево (x-1)
                if (x - 1 < 0 || blocks[x-1][y][z] == BlockType::AIR) {
                    auto verts = createFaceVertices(center, size, glm::vec3(-1,0,0), glm::vec3(0,1,0));
                    addFace(verts);
                }
                // Право (x+1)
                if (x + 1 >= SIZE || blocks[x+1][y][z] == BlockType::AIR) {
                    auto verts = createFaceVertices(center, size, glm::vec3(1,0,0), glm::vec3(0,1,0));
                    addFace(verts);
                }

                if (!allVerts.empty()) {
                    Mesh* mesh = new Mesh(allVerts, allIndices);
                    blockMeshes.push_back({mesh, type});
                }
            }
        }
    }
}

std::vector<Vertex> Chunk::createFaceVertices(const glm::vec3& center, float size,
                                              const glm::vec3& normal, const glm::vec3& upDir,
                                              const glm::vec2& uvTopLeft, const glm::vec2& uvBottomRight) {
    glm::vec3 rightDir = glm::normalize(glm::cross(normal, upDir));
    glm::vec3 up = glm::normalize(glm::cross(rightDir, normal));

    float half = size / 2.0f;
    glm::vec3 centerOffset = center + normal * half;

    glm::vec3 p0 = centerOffset - rightDir * half - up * half;
    glm::vec3 p1 = centerOffset + rightDir * half - up * half;
    glm::vec3 p2 = centerOffset + rightDir * half + up * half;
    glm::vec3 p3 = centerOffset - rightDir * half + up * half;

    glm::vec2 uv0(uvTopLeft.x, uvBottomRight.y);
    glm::vec2 uv1(uvBottomRight.x, uvBottomRight.y);
    glm::vec2 uv2(uvBottomRight.x, uvTopLeft.y);
    glm::vec2 uv3(uvTopLeft.x, uvTopLeft.y);

    std::vector<Vertex> verts = {
        {p0, uv0},
        {p1, uv1},
        {p2, uv2},
        {p3, uv3}
    };
    return verts;
}