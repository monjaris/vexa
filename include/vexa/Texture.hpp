#pragma once
#include "Image.hpp"
VX_NAMESPACE_BEGIN(vexa)


class VX_NODISCARD Texture
{
    friend class Renderer;

    struct {
        void* texture = nullptr;
        const char* path = nullptr;
    } m;


    static constexpr const char* MSG_NULL_RESOURCE = {
        "Image resource is not loaded"
    };


    static Texture M_Load(void* renderer_ptr, Image& image);

public:
    Texture() = default;
    ~Texture();
    // move ctor/op
    Texture(Texture&& other);
    Texture& operator= (Texture&& other);
    // delete copy ctor/op
    Texture(const Texture&) = delete;
    Texture& operator= (const Texture&) = delete;

    bool exists() const;
    const char* path() const;
    Vec2 size() const;
};


VX_NAMESPACE_END(vexa)
