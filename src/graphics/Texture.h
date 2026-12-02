#pragma once
#include <string>
#include <GL/glew.h>

class Texture {
public:
    Texture();
    ~Texture();

    bool loadFromFile(const std::string& path, unsigned char fallbackR, unsigned char fallbackG, unsigned char fallbackB);
    void bind(unsigned int slot = 0) const;
    void unbind() const;
    unsigned int getID() const { return ID; }

    int getWidth() const { return width; }
    int getHeight() const { return height; }
    bool isValid() const { return ID != 0; }

private:
    unsigned int ID;
    int width, height, channels;
    void createFallbackTexture(unsigned char r, unsigned char g, unsigned char b);
};

