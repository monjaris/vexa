#include <SDL3/SDL.h>
#include "vexa/core/log.hpp"
#include "vexa/Image.hpp"
VX_NAMESPACE_BEGIN(vexa)

#define EXTERN_CAST($OBJ) (static_cast<SDL_Surface*>($OBJ))

#define FN_ERR($MSG, ...) VX_FMT_FN_ERR(Image, $MSG __VA_OPT__(,) __VA_ARGS__)


using This = Image;



This::~Image() {
    Unload(RefMut{*this});
}

This::Image(Image&& other) : m(other.m) {
    other.m = {};
}

Image& This::operator= (Image&& other) {
    if (this != address(other)) {
        if (!IS_NULL(m.surface)) SDL_DestroySurface(EXTERN_CAST(m.surface));
        m = other.m;
        other.m = {};
    }
    return *this;
}


Image This::Load(const char* path) {
    Image build = {};

    build.m.surface = SDL_LoadSurface(path);
    if IS_NULL(build.m.surface) {
        log::error(This::MSG_LOAD_FAIL_PATH, path);
    } else {
        build.m.path = path;
    }

    return build;
}


void This::Unload(RefMut<Image> image_ref) {
    if (image_ref->m.surface != nullptr) {
        SDL_DestroySurface(EXTERN_CAST(image_ref.get().m.surface));
    }

    image_ref->m = {};
}


bool This::operator== (const Image& other) const {
    return (
        m.surface == other.m.surface &&
        m.path == other.m.path
    );
}


void This::m_check() {
    if IS_NULL(m.surface) {
        FN_ERR("{}", MSG_NULL_RESOURCE);
    }
}


void* This::data() {
    return m.surface;
}


const char* This::path() const {
    return m.path;
}


Vec2i This::size() const {
    if IS_NULL(m.surface) {
        FN_ERR("{}", MSG_NULL_RESOURCE);
    }

    return {
        EXTERN_CAST(m.surface)->w,
        EXTERN_CAST(m.surface)->h
    };
}


int32 This::pitch() const {
    if IS_NULL(m.surface) {
        FN_ERR("{}", MSG_NULL_RESOURCE);
    }

    return EXTERN_CAST(m.surface)->pitch;
}


Image& This::resize(Vec2i new_size, Resize resize_mode) {
    if IS_NULL(m.surface) {
        FN_ERR("{}", MSG_NULL_RESOURCE);
    }

    SDL_Surface* new_surface = SDL_ScaleSurface(
        EXTERN_CAST(m.surface),
        new_size.x, new_size.y,
        enumerConv<SDL_ScaleMode>(resize_mode)
    );

    if IS_NULL(new_surface) {
        FN_ERR("Failed to resize the image [&={}]", this->data());
        return *this;
    }

    SDL_DestroySurface(EXTERN_CAST(m.surface));
    m.surface = new_surface;

    return *this;
}


Image& This::rotate(Angle angle) {
    if IS_NULL(m.surface) {
        FN_ERR("{}", MSG_NULL_RESOURCE);
    }

    SDL_Surface* new_surface = SDL_RotateSurface(
        EXTERN_CAST(m.surface),
        angle.radians()
    );

    if IS_NULL(new_surface) {
        FN_ERR("Failed to rotate the image [&={}]", this->data());
        return *this;
    }

    SDL_DestroySurface(EXTERN_CAST(m.surface));
    m.surface = new_surface;

    return *this;
}


Image& This::mirror() {
    if IS_NULL(m.surface) {
        FN_ERR("{}", MSG_NULL_RESOURCE);
    }

    (void)SDL_FlipSurface(EXTERN_CAST(m.surface), SDL_FLIP_HORIZONTAL);

    return *this;
}


Image& This::flip() {
    if IS_NULL(m.surface) {
        FN_ERR("{}", MSG_NULL_RESOURCE);
    }

    (void)SDL_FlipSurface(EXTERN_CAST(m.surface), SDL_FLIP_VERTICAL);

    return *this;
}


Image This::clone() {
    if IS_NULL(m.surface) {
        FN_ERR("{}", MSG_NULL_RESOURCE);
    }

    Image image;
    image.m.surface = SDL_DuplicateSurface(EXTERN_CAST(m.surface));
    image.m.path = m.path;

    return image;
}


#undef EXTERN_CAST

VX_NAMESPACE_END(vexa)
