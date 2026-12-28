#pragma once

#include "../wolf/wolf.h"
#include "../src/resourceDeleters.h"
#include <memory>

class Square
{
public:
    Square(float scale);
    ~Square() = default;

    void render(const glm::mat4 &viewMatrix, const glm::mat4 &projMatrix);

    glm::vec3 getPos() const;

private:

    struct Vertex
    {
        float x, y, z, u, v;

        Vertex()
        {
        }

        Vertex(float inX, float inY, float inZ, float inU, float inV)
        {
            x = inX;
            y = inY;
            z = inZ;
            u = inU;
            v = inV;
        }
    };
    // object space vertices before transformations
    Vertex vertices[6] = {
        {-1.0f, -1.0f, 0, 0, 0}, // bottom left
        {-1.0f, 1.0f, 0, 0, 1},  // top left
        {1.0f, -1.0f, 0, 1, 0},  // bottom right
        {1.0f, -1.0f, 0, 1, 0},  // bottom right
        {1.0f, 1.0f, 0, 1, 1},   // top right
        {-1.0f, 1.0f, 0, 0, 1}   // top left
    };

    std::unique_ptr<wolf::VertexBuffer, particle_rendering::detail::BufferDeleter> m_pVB;
    std::unique_ptr<wolf::VertexDeclaration> m_pDecl;

    glm::vec3 pos = glm::vec3(0, 0, 0);
    glm::vec3 scale = glm::vec3(1, 1, 1);

    std::unique_ptr<wolf::Texture, particle_rendering::detail::TextureDeleter> m_pTexture;
    std::unique_ptr<wolf::Material, particle_rendering::detail::MaterialDeleter> m_pMat;
};