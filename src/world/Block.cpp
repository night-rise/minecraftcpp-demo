#include "Block.h"

Block::Block(BlockType t) : type(t) {}

std::string Block::getTopTexturePath() const {
    switch (type) {
        case BlockType::GRASS:     return "assets/textures/blocks/grass_block/top.png";
        case BlockType::COBBLESTONE: return "assets/textures/blocks/cobblestone/top.png";
        default: return "";
    }
}

std::string Block::getBottomTexturePath() const {
    switch (type) {
        case BlockType::GRASS:     return "assets/textures/blocks/grass_block/bottom.png";
        case BlockType::COBBLESTONE: return "assets/textures/blocks/cobblestone/bottom.png";
        default: return "";
    }
}

std::string Block::getSideTexturePath() const {
    switch (type) {
        case BlockType::GRASS:     return "assets/textures/blocks/grass_block/side.png";
        case BlockType::COBBLESTONE: return "assets/textures/blocks/cobblestone/side.png";
        default: return "";
    }
}

unsigned char Block::getTopFallbackR() const {
    switch (type) {
        case BlockType::GRASS:     return 0;
        case BlockType::COBBLESTONE: return 150;
        default: return 255;
    }
}
unsigned char Block::getTopFallbackG() const {
    switch (type) {
        case BlockType::GRASS:     return 200;
        case BlockType::COBBLESTONE: return 150;
        default: return 255;
    }
}
unsigned char Block::getTopFallbackB() const {
    switch (type) {
        case BlockType::GRASS:     return 0;
        case BlockType::COBBLESTONE: return 150;
        default: return 255;
    }
}
unsigned char Block::getBottomFallbackR() const {
    switch (type) {
        case BlockType::GRASS:     return 139;
        case BlockType::COBBLESTONE: return 150;
        default: return 255;
    }
}
unsigned char Block::getBottomFallbackG() const {
    switch (type) {
        case BlockType::GRASS:     return 69;
        case BlockType::COBBLESTONE: return 150;
        default: return 255;
    }
}
unsigned char Block::getBottomFallbackB() const {
    switch (type) {
        case BlockType::GRASS:     return 19;
        case BlockType::COBBLESTONE: return 150;
        default: return 255;
    }
}
unsigned char Block::getSideFallbackR() const {
    switch (type) {
        case BlockType::GRASS:     return 0;
        case BlockType::COBBLESTONE: return 150;
        default: return 255;
    }
}
unsigned char Block::getSideFallbackG() const {
    switch (type) {
        case BlockType::GRASS:     return 150;
        case BlockType::COBBLESTONE: return 150;
        default: return 255;
    }
}
unsigned char Block::getSideFallbackB() const {
    switch (type) {
        case BlockType::GRASS:     return 0;
        case BlockType::COBBLESTONE: return 150;
        default: return 255;
    }
}