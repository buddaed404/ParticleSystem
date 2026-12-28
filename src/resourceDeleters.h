#pragma once

#include "../wolf/wolf.h"

namespace particle_rendering
{
namespace detail
{
struct TextureDeleter
{
    void operator()(wolf::Texture *texture) const
    {
        if (texture)
        {
            wolf::TextureManager::DestroyTexture(texture);
        }
    }
};

struct ProgramDeleter
{
    void operator()(wolf::Program *program) const
    {
        if (program)
        {
            wolf::ProgramManager::DestroyProgram(program);
        }
    }
};

struct BufferDeleter
{
    void operator()(wolf::Buffer *buffer) const
    {
        if (buffer)
        {
            wolf::BufferManager::DestroyBuffer(buffer);
        }
    }
};

struct MaterialDeleter
{
    void operator()(wolf::Material *material) const
    {
        if (material)
        {
            wolf::MaterialManager::DestroyMaterial(material);
        }
    }
};
}
}
