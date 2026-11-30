#pragma once
#include "Image.hpp"
VX_NAMESPACE_BEGIN(vexa)


class VX_NODISCARD Texture
{
    friend class Renderer;


    static inline uint32 M_id_counter = 0;

    struct {
        uint32 id = 0;
        bool is_loaded = false;
        void* texture = nullptr;
        const char* path = nullptr;
    } m;

    static Texture M_Load(void* renderer_ptr, Image& image);

public:
    Texture() = default;
    Texture(Texture&& other);
    Texture& operator= (Texture&& other);
    // delete copy
    Texture(const Texture&) = delete;
    Texture& operator= (const Texture&) = delete;
    //
    ~Texture();

    explicit operator bool() const;
    bool exists() const;
    uint32 id() const;
    const char* path() const;
    Vec2 size() const;
};


VX_NAMESPACE_END(vexa)
