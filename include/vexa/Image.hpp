#pragma once
#include "core/vec.hpp"
#include "core/memory.hpp"
#include "core/Angle.hpp"
VX_NAMESPACE_BEGIN(vexa)


/* Image TODO (pasted from vendored code) */
// SDL_SurfaceFlags flags;     /**< The flags of the surface, read-only */
// SDL_PixelFormat format;     /**< The format of the surface, read-only */
// int w;                      /**< The width of the surface, read-only. */
// int h;                      /**< The height of the surface, read-only. */
// int pitch;                  /**< The distance in bytes between rows of pixels, read-only */
// void *pixels;               /**< A pointer to the pixels of the surface, the pixels are writeable if non-NULL */
// int refcount;               /**< Application reference count, used when freeing surface */


class VX_NODISCARD Image
{
    friend class Window;
    friend class Font;

    struct M {
        void* surface = {};
        const char* path = {};
    } m;

    static constexpr const char* MSG_LOAD_FAIL_PATH = {
        "Failed to load image from path: '{}'"
    };

    static constexpr const char* MSG_NULL_RESOURCE = {
        "Image resource is not loaded"
    };


    void m_check();

public:

    enum class VX_NODISCARD Resize {
        NONE = -1,  //match sdl3's values
        LINEAR = 1,
        NEAREST = 0,
        PIXELS = 2
    };


public:
    Image() = default;
    Image(Image&& other);
    Image& operator= (Image&& other);
    // delete copy
    Image(const Image&) = delete;
    Image& operator= (const Image&) = delete;
    //
    ~Image();


    // Load and return a image from path
    static Image Load(const char* path);

    // Unload referenced image from memory
    static void Unload(RefMut<Image> image_ref);

    VX_NODISCARD bool operator== (const Image& other) const;


    VX_NODISCARD void* data();
    VX_NODISCARD const char* path() const;
    Vec2i size() const;
    VX_NODISCARD int32 pitch() const;

    Image& resize(Vec2i new_size, Resize resize_mode = Resize::LINEAR);
    Image& rotate(Angle radians);
    Image& mirror();
    Image& flip();

    Image clone();
};


VX_NAMESPACE_END(vexa)
