#pragma once
#include <string>

enum class BlockType {
    AIR,
    GRASS,
    COBBLESTONE
};

class Block {
public:
    Block(BlockType type = BlockType::AIR);
    BlockType getType() const { return type; }

    std::string getTopTexturePath() const;
    std::string getBottomTexturePath() const;
    std::string getSideTexturePath() const;

    // Fallback colors (R,G,B)
    unsigned char getTopFallbackR() const;
    unsigned char getTopFallbackG() const;
    unsigned char getTopFallbackB() const;
    unsigned char getBottomFallbackR() const;
    unsigned char getBottomFallbackG() const;
    unsigned char getBottomFallbackB() const;
    unsigned char getSideFallbackR() const;
    unsigned char getSideFallbackG() const;
    unsigned char getSideFallbackB() const;

private:
    BlockType type;
};