#pragma once
#include <vector>
#include <glm/glm.hpp>
#include "Block.h"
#include "../graphics/Mesh.h"

struct BlockRenderData {
    Mesh* mesh;
    BlockType type;
};

class Chunk {
public:
    static const int SIZE = 16;
    static const int HEIGHT = 16; // теперь 16 слоёв

    Chunk();
    ~Chunk();

    void generate();
    BlockType getBlock(int x, int y, int z) const;
    void setBlock(int x, int y, int z, BlockType type);

    const std::vector<BlockRenderData>& getBlockMeshes() const { return blockMeshes; }

private:
    BlockType blocks[SIZE][HEIGHT][SIZE];
    std::vector<BlockRenderData> blockMeshes;

    void buildMesh();
    void clearMeshes();
    std::vector<Vertex> createFaceVertices(const glm::vec3& center, float size,
                                           const glm::vec3& normal, const glm::vec3& upDir,
                                           const glm::vec2& uvTopLeft = glm::vec2(0,0),
                                           const glm::vec2& uvBottomRight = glm::vec2(1,1));
};