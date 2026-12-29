#pragma once
/**
 * @file
 * @brief Custom deleters for Wolf graphics resources.
 */

#include "../wolf/wolf.h"

namespace particle_rendering
{
namespace detail
{
/** @brief Destroys a Wolf texture through its resource manager. */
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

/** @brief Destroys a Wolf program through its resource manager. */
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

/** @brief Destroys a Wolf buffer through its resource manager. */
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

/** @brief Destroys a Wolf material through its resource manager. */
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
