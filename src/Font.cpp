#include <SDL3_ttf/SDL_ttf.h>
#include "vexa/Font.hpp"
#include "vexa/core/log.hpp"
#include "vexa/core/utils.hpp"
#include "embed/opensans-regular.hpp"
VX_NAMESPACE_BEGIN(vexa)

#define EXTERN_CAST($OBJ) (static_cast<TTF_Font*>($OBJ))

#define FN "Font::{}(): "

using This = Font;


// helper
static void quitIfShould(uint32 id_counter) {
    if (id_counter == 0) {
        TTF_Quit();
    }
}

bool This::M_InitSystem() {
    struct Guard { ~Guard() { quitIfShould(This::M_id_counter); } };
    static Guard guard;

    m_context_init = true;
    return TTF_Init();
}

void This::M_QuitSystem() {
    m_context_init = false;
    quitIfShould(This::M_id_counter);
}



This::Font() = default;


This::~Font() {
    if (m.is_loaded) {
        M_Unload(RefMut{*this});
    }
}


This::Font(Font&& other)
{
    m = std::move(other.m);
    other.m = {};
}


Font& This::operator= (Font&& other) {
    if (this != address(other)) {
        TTF_CloseFont(EXTERN_CAST(m.font_handle));
        m = std::move(other.m);
        other.m.font_handle = {};
    }
    return *this;
}


Font This::Load(const char* path, usize load_size) {
    if (!This::m_context_init) {
        log::error(FN"{}", __func__, This::MSG_CONTEXT_UNINITED);
    }

    Font build;

    build.m.font_handle = TTF_OpenFont(path, load_size);
    if (build.m.font_handle == nullptr) {
        log::error(FN"{}", __func__, This::MSG_LOAD_FAIL);
    } else {
        build.m.is_loaded = true;
        build.m.id = M_id_counter;
        build.m.path = path;
        build.m.size = load_size;
    }

    return build;
}


Font This::Load(nullptr_t, usize load_size) {
    if (!This::m_context_init) {
        log::error(FN"{}", __func__, This::MSG_CONTEXT_UNINITED);
    }

    SDL_IOStream* font_stream = SDL_IOFromConstMem(
        vexa_open_sans_regular, sizeof(vexa_open_sans_regular)
    );

    if IS_NULL(font_stream) {
        log::error(FN"{}", __func__, "Failed to acquire default font");
    }


    Font build;

    if IS_NULL(build.m.font_handle = TTF_OpenFontIO(font_stream, false, load_size)) {
        log::error(FN"{}", __func__, "Failed to load default font to memory");
    }

    build.m.is_loaded = true;
    build.m.id = M_id_counter;
    build.m.path = "<vexa-default-font>";
    build.m.size = load_size;

    return build;
}


void This::M_Unload(RefMut<Font> font) {
    TTF_CloseFont(EXTERN_CAST(font.get().m.font_handle));
    font->m = {};
}


Image This::createImage(const char* text, Color bg, Color fg) {
    SDL_Surface* surface = TTF_RenderText_Shaded(
        EXTERN_CAST(m.font_handle), text, strLen(text),
        {fg.r, fg.g, fg.b, fg.a},
        {bg.r, bg.g, bg.b, bg.a}
    );

    Image build;
    if (surface == nullptr) {
        log::error(FN"{}", __func__, This::MSG_CREATE_IMAGE_FAIL);
    } else {
        build.m.surface = surface;
        build.m.path = m.path;
    }

    return build;
}


bool This::exists() const {
    return m.is_loaded;
}


void This::setSize(fp32 font_size) {
    m.size = font_size;
    TTF_SetFontSize(EXTERN_CAST(m.font_handle), font_size);
}



const char* This::path() const {
    return m.path;
}


fp32 This::size() const {
    return m.size;
}


Vec2i This::measure(const char* text) const {
    int32 x = 0, y = 0;

    if (!TTF_GetStringSize(
        EXTERN_CAST(m.font_handle), text, strLen(text), &x, &y
    )) {
        log::warning(FN"Failed to measure text length", __func__);
    }

    return {x, y};
}

VX_NAMESPACE_END(vexa)
