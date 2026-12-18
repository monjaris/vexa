#pragma once
#include "core/config.hpp"
#include "core/memory.hpp"
#include "core/colors.hpp"
#include "vexa/Image.hpp"
#include "vexa/Texture.hpp"
VX_NAMESPACE_BEGIN(vexa)


class VX_NODISCARD Font
{
    friend struct Importer;

    struct {
        uint32 id = 0;
        bool is_loaded = false;
        void* font_handle = nullptr;
        const char* path = nullptr;
        fp32 size = 0;
    } m;

    static inline uint32 M_id_counter = 0;
    static inline bool m_context_init = false;


    static constexpr const char* MSG_LOAD_FAIL = {
        "Failed to load font from path: "
    };

    static constexpr const char* MSG_CREATE_IMAGE_FAIL = {
        "Failed to create image from font: "
    };

    static constexpr const char* MSG_CONTEXT_UNINITED = {
        "FONT subsystem(Subsys::FONT) is not initialized"
    };

    static bool M_InitSystem();
    static void M_QuitSystem();

    static void M_Unload(RefMut<Font> font);

public:
    // ctor
    Font();
    // rule of 5
    ~Font();
    Font(Font&& other);
    Font& operator= (Font&& other);
    Font(const Font&) = delete;
    Font& operator= (const Font&) = delete;

    static Font Load(const char* path, usize load_size);
    static Font Load(nullptr_t, usize load_size);

    Image createImage(const char* text, Color bg, Color fg);
    bool exists() const;

    void setSize(fp32 font_size);

    const char* path() const;
    fp32 size() const;
    Vec2i measure(const char* text) const;
};


VX_NAMESPACE_END(vexa)
