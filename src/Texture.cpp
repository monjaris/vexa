#include <SDL3/SDL.h>
#include "vexa/core/log.hpp"
#include "vexa/Texture.hpp"
VX_NAMESPACE_BEGIN(vexa)

#define EXTERN_CAST($OBJ) (static_cast<SDL_Texture*>($OBJ))

#define FN_ERR($MSG, ...) VX_FMT_FN_ERR(Texture, $MSG __VA_OPT__(,) __VA_ARGS__)


using This = Texture;


This::Texture(Texture&& other)
{
    m = std::move(other.m);
    other.m = {};
}

Texture& This::operator= (Texture&& other) {
    if (this != address(other)) {
        SDL_DestroyTexture(EXTERN_CAST(m.texture));
        m = other.m;
        other.m = {};
    }
    return *this;
}

Texture This::M_Load(void* renderer_ptr, Image& image) {
    SDL_Texture* texture_handle = SDL_CreateTextureFromSurface(
        VX_CAST<SDL_Renderer*>(renderer_ptr), VX_CAST<SDL_Surface*>(image.data())
    );
    Texture build;

    if (texture_handle == nullptr) {
        FN_ERR("Failed to create a texture from image [&={}]", image.data());
    }
    else {
        build.m.is_loaded = true;
        build.m.id = ++M_id_counter;
    }

    build.m.path = image.path();
    build.m.texture = texture_handle;

    return build;
}


This::operator bool() const {
    return m.is_loaded;
}

bool This::exists() const {
    return operator bool();
}

uint32 This::id() const {
    return m.id;
}

const char* This::path() const {
    return m.path;
}

Vec2 This::size() const {
    return {
        VX_CAST<fp32>(EXTERN_CAST(m.texture)->w),
        VX_CAST<fp32>(EXTERN_CAST(m.texture)->h)
    };
}


This::~Texture() {
    SDL_DestroyTexture(EXTERN_CAST(m.texture));
    m = {};
}

#undef EXTERN_CAST

VX_NAMESPACE_END(vexa)
