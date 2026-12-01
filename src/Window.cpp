#include <SDL3/SDL.h>
#include "vexa/Window.hpp"
VX_NAMESPACE_BEGIN(vexa)

#define FN "Window::{}(): "

#define DEF_MSG static constexpr inline const char* const
    DEF_MSG ERR_CREATE_WINDOW
        { "an error occured while creating the window" };

    DEF_MSG ERR_NEVER_EXIST
        { "invalid call on a window that has never been created" };

    DEF_MSG ERR_NOT_EXIST
        { "invalid call on an already destroyed window" };

    DEF_MSG ERR_ALREADY_EXISTS
        { "window already exists" };

    DEF_MSG ERR_RENDERER_NOT_EXIST
        { "window doesn't have a renderer" };

    DEF_MSG ERR_CREATE_INPUT_CTX
        { "an error occured while creating the input context" };

#undef DEF_MSG



using This = Window;


VX_NAMESPACE_BEGIN()
using enum Window::Trait;

struct TraitMap {
    This::Trait trait;
    uint64 flag;
};


static constexpr TraitMap flag_maps[] = {
    // { RESIZABLE,     SDL_WINDOW_RESIZABLE },
    // { MINIMIZED,     SDL_WINDOW_MINIMIZED },
    // { MAXIMIZED,     SDL_WINDOW_MAXIMIZED },
    // { FULLSCREEN,    SDL_WINDOW_FULLSCREEN },
    // { BORDERLESS,    SDL_WINDOW_BORDERLESS },
    // { HIDDEN,        SDL_WINDOW_HIDDEN },
    { TRANSPARENT,   SDL_WINDOW_TRANSPARENT },
    // { ALWAYS_ON_TOP, SDL_WINDOW_ALWAYS_ON_TOP },
    { UNFOCUSABLE,   SDL_WINDOW_NOT_FOCUSABLE },
    { DENSE_PIXELS,  SDL_WINDOW_HIGH_PIXEL_DENSITY },
    // { INPUT_FOCUS,      SDL_WINDOW_INPUT_FOCUS },
    // { MOUSE_GRABBED,    GRABBED },
    // { MOUSE_FOCUS,      SDL_WINDOW_MOUSE_FOCUS },
    // { MOUSE_CAPTURE,    SDL_WINDOW_MOUSE_CAPTURE },
    // { MOUSE_RELATIVE,   SDL_WINDOW_MOUSE_RELATIVE_MODE },
    // { KEYBOARD_GRABBED, SDL_WINDOW_KEYBOARD_GRABBED },
    // { OCCLUDED,     SDL_WINDOW_OCCLUDED },
    // { MODAL,        SDL_WINDOW_MODAL },
    { SKIP_TASKBAR, SDL_WINDOW_UTILITY },
    { TOOLTIP_MENU, SDL_WINDOW_TOOLTIP },
    { POPUP_MENU,   SDL_WINDOW_POPUP_MENU },
    // { FILL_DOC,     SDL_WINDOW_FILL_DOCUMENT },
    { OPENGL, SDL_WINDOW_OPENGL },
    { VULKAN, SDL_WINDOW_VULKAN },
    { METAL,  SDL_WINDOW_METAL },
    { EXTERN, SDL_WINDOW_EXTERNAL },
};

VX_NAMESPACE_END()




//  m  //


class This::Impl {
public:
    SDL_Window* m_window = nullptr;
    uint32 m_id = 0;
    bool window_ever_existed = false;
    bool window_exists = false;
    Renderer renderer = Renderer{};
    bool renderer_set = false;

    explicit Impl() = default;

    void destroyWindow() {
        if (renderer_set) {
            renderer = {};
            renderer_set = false;
        }

        if (!window_exists) {
            return;
        }

        log::info("Window::destroy(): destroyed window [ID={}]", m_id);
        SDL_DestroyWindow(m_window);
        m_window = nullptr;
        m_id = 0;
        window_exists = false;
    }

    ~Impl() {
        destroyWindow();
    }

    Impl(Impl&& other) noexcept
        : m_window(other.m_window),
          m_id(other.m_id),
          window_ever_existed(other.window_ever_existed),
          window_exists(other.window_exists),
          renderer(std::move(other.renderer)),
          renderer_set(other.renderer_set)
    {
        other.m_window = nullptr;
        other.m_id = 0;
        other.window_exists = false;
        other.renderer_set = false;
    }


    SDL_Window* createWindow(Cfg config) {
        if (!window_exists)
        {
            m_window = SDL_CreateWindow(
                config.title, config.size->x, config.size->y,
                This::M_ToSDL3WindowFlagRuntime(config.flags->value())
            );
            IF_THEN(!m_window,   log::fatal(FN"{}", __func__, ERR_CREATE_WINDOW);)

            m_id = SDL_GetWindowID(m_window);
            window_ever_existed = window_exists = true;
        }
        else { log::error(FN"{}", __func__, ERR_ALREADY_EXISTS); }

        return m_window;
    }

    bool createInputCtx() {
        return SDL_StartTextInputWithProperties(m_window, 0);
    }
};


This::Window(Cfg config): m_bconfig(config) {
    m.construct();
}

This::~Window() { m.destruct(); }


This::Window(Window&& other)
    : m(std::move(other.m)),
      m_bconfig(std::move(other.m_bconfig))
{}

Window& This::operator=(Window&& other) {
    if (this != &other) {
        m = std::move(other.m);
        m_bconfig = std::move(other.m_bconfig);
    }
    return *this;
}



//  PRIVATE  //

template<This::Trait traits>
consteval inline uint64 This::M_ToSDL3WindowFlag() {
    uint64 sdl_flags = 0;
    for (const auto& m : flag_maps) {
        if (traits & m.trait) sdl_flags |= m.flag;
    }
    return sdl_flags;
}


uint64 This::M_ToSDL3WindowFlagRuntime(uint64 traits) {
    uint64 sdl_flags = 0;
    for (const auto& m : flag_maps) {
        if (traits & VX_CAST<uint64>(m.trait)) sdl_flags |= m.flag;
    }
    return sdl_flags;
}


This::mWindowFlags This::m_getActiveFlags(mWindowPtr m_window) {
    return SDL_GetWindowFlags((SDL_Window*)m_window);
}


template<typename... Args>
void This::m_trySetWithArgs(
    const char* prop, auto& build_config_var, auto config_val,
    auto (*sdl_fn), Args... sdl_fn_args
)
{
    if (m->m_window && m->window_exists) {
        if (sdl_fn(m->m_window, sdl_fn_args...) == false) {
            log::error("Failed to set {} property", prop);
        }
    }
    build_config_var = config_val;
}


void This::m_trySetNoArgs(
    const char* prop, auto& build_config_var, auto config_val,
    auto (*sdl_fn)
)
{
    if (m->m_window && m->window_exists) {
        if (sdl_fn(m->m_window) == false) {
            log::error("Failed to set {} property", prop);
        }
    }
    build_config_var = config_val;
}





//  GENERAL METHODS  //

Window This::create() {
    Window build = {};
    build.m_bconfig = m_bconfig;
    auto& cfg = build.m_bconfig;

    auto* new_window = build.m->createWindow(build.m_bconfig);
    IF_THEN (!new_window,   log::fatal(FN"{}", __func__, ERR_NOT_EXIST);)
    auto new_window_id = SDL_GetWindowID(new_window);
    log::info(FN"created new window [ID={}]", __func__, new_window_id);

    IF_THEN(!build.m->createInputCtx(),
        log::error(FN"{} [ID={}]", __func__, ERR_CREATE_INPUT_CTX, new_window_id);
    );

    if (cfg.title.isSet())
        build.setTitle(cfg.title);
    if (cfg.size.isSet())
        build.setSize(cfg.size);
    if (cfg.pos.isSet())
        build.setPosition(cfg.pos);
    if (cfg.aspect_ratio.isSet())
        build.setAspectRatio(cfg.aspect_ratio->x, cfg.aspect_ratio->y);
    if (cfg.icon_image_path.isSet())
        build.setIcon(cfg.icon_image_path);
    if (cfg.is_resizable.isSet())
        build.setResizable(cfg.is_resizable);
    if (cfg.is_minimized.isSet())
        build.setMinimized(cfg.is_minimized);
    if (cfg.is_maximized.isSet())
        build.setMaximized(cfg.is_maximized);
    if (cfg.is_fullscreen.isSet())
        build.setFullScreen(cfg.is_fullscreen);
    if (cfg.is_borderless.isSet())
        build.setBorderless(cfg.is_borderless);
    if (cfg.is_hidden.isSet())
        build.setHidden(cfg.is_hidden);
    if (cfg.is_on_top.isSet())
        build.setAlwaysOnTop(cfg.is_on_top);
    if (cfg.is_mouse_grabbed.isSet())
        build.setMouseGrabbed(cfg.is_mouse_grabbed);
    if (cfg.is_mouse_relative.isSet())
        build.setMouseRelative(cfg.is_mouse_relative);
    if (cfg.is_keyboard_grabbed.isSet())
        build.setKeyboardGrabbed(cfg.is_keyboard_grabbed);

    if (m->renderer_set) {
        build.setRenderer(m->renderer.m_bconfig);
    }
    return build;
}



void This::destroy() {
    m->destroyWindow();
    m_bconfig.reset();
}


bool This::exists() {
    return m->window_exists;
}


uint32 This::id() const {
    return m->m_id;
}


Renderer& This::renderer() {
    IF_THEN(!m.data(),
        log::fatal(FN"{}", __func__, ERR_NEVER_EXIST);
    );
    IF_THEN(!m->window_ever_existed,
        log::fatal(FN"{}", __func__, ERR_NEVER_EXIST);
    )
    IF_THEN(!m->window_exists,
        log::fatal(FN"{}", __func__, ERR_NOT_EXIST);
    )
    IF_THEN(!m->renderer.exists(),
        log::fatal(FN"{}", __func__, ERR_RENDERER_NOT_EXIST);
    )
    return m->renderer;
}

const char* This::title() {
    return SDL_GetWindowTitle(m->m_window);
}

Vec2i This::size() {
    int x, y;
    SDL_GetWindowSize(m->m_window, &x, &y);
    return {x, y};
}

Vec2i This::realSize() {
    int x, y;
    SDL_GetWindowSizeInPixels(m->m_window, &x, &y);
    return {x, y};
}

Vec2i This::position() {
    SDL_GetWindowPosition(m->m_window, &m_bconfig.pos->x, &m_bconfig.pos->y);
    return m_bconfig.pos;
}

Vec2 This::aspectRatio() {
    SDL_GetWindowAspectRatio(m->m_window, &m_bconfig.aspect_ratio->x, &m_bconfig.aspect_ratio->y);
    return m_bconfig.aspect_ratio;
}


bool This::isResizable() const {
    return (m_getActiveFlags(m->m_window) & SDL_WINDOW_RESIZABLE);
}

bool This::isMaximized() const {
    return (m_getActiveFlags(m->m_window) & SDL_WINDOW_MAXIMIZED);
}

bool This::isMinimized() const {
    return (m_getActiveFlags(m->m_window) & SDL_WINDOW_MINIMIZED);
}

bool This::isFullScreen() const {
    return (m_getActiveFlags(m->m_window) & SDL_WINDOW_FULLSCREEN);
}

bool This::isBorderless() const {
    return (m_getActiveFlags(m->m_window) & SDL_WINDOW_BORDERLESS);
}

bool This::isHidden() const {
    return (m_getActiveFlags(m->m_window) & SDL_WINDOW_HIDDEN);
}

bool This::isAlwaysOnTop() const {
    return (m_getActiveFlags(m->m_window) & SDL_WINDOW_ALWAYS_ON_TOP);
}

bool This::isKeyboardGrabbed() const {
    return (m_getActiveFlags(m->m_window) & SDL_WINDOW_KEYBOARD_GRABBED);
}

bool This::isMouseRelative() const {
    return (m_getActiveFlags(m->m_window) & SDL_WINDOW_MOUSE_RELATIVE_MODE);
}

bool This::isMouseGrabbed() const {
    return (m_getActiveFlags(m->m_window) & SDL_WINDOW_MOUSE_GRABBED);
}








//  SETTERS //


Window& This::setRenderer(const Renderer::Cfg& renderer_cfg) {
    m->renderer_set = true;
    m->renderer.m_bconfig = renderer_cfg;
    if (m.data() && m->window_exists) {
        m->renderer = m->renderer.create(m->m_window);
    }
    return *this;
}

Window& This::setTitle(const char* title) {
    m_trySetWithArgs("title", m_bconfig.title, title,
        SDL_SetWindowTitle, title
    );
    return *this;
}

Window& This::setSize(Vec2i size) {
    m_trySetWithArgs("size", m_bconfig.size, size,
        SDL_SetWindowSize, size.x, size.y
    );
    return *this;
}

Window& This::setPosition(Vec2i position) {
    m_trySetWithArgs("position", m_bconfig.pos, position,
        SDL_SetWindowPosition, position.x, position.y
    );
    return *this;
}

Window& This::setAspectRatio(fp32 min, fp32 max) {
    m_trySetWithArgs("aspect-ratio", m_bconfig.aspect_ratio, Vec2{min, max},
        SDL_SetWindowAspectRatio, min, max
    );
    return *this;
}
// overload
Window& This::setAspectRatio(fp32 ratio) {
    return this->setAspectRatio(ratio, ratio);
}

Window& This::setIcon(const char* image_path) {
    if (image_path == nullptr) {
        log::warning("Window::setIcon(): Can not set window icon image path to a nullptr");
        return *this;
    }

    // Keep the path so the icon is applied later if this is still a builder.
    m_bconfig.icon_image_path = image_path;

    if (m->m_window && m->window_exists) {
        auto image = Image::Load(image_path);
        IF_THEN(image.data() == nullptr,
            log::error("Window::setIcon(): failed to load icon from '{}'", image_path);
            return *this;
        )

        IF_THEN(SDL_SetWindowIcon(m->m_window, VX_CAST<SDL_Surface*>(image.data())) == false,
            log::error("Window::setIcon(): failed to set icon from '{}': {}", image_path, SDL_GetError());
        )
    }

    return *this;
}

Window& This::setResizable(bool yes) {
    m_trySetWithArgs("is-resizable", m_bconfig.is_resizable, yes,
        SDL_SetWindowResizable, yes
    );
    return *this;
}

Window& This::setMaximized(bool yes) {
    m_trySetNoArgs("is-maximized", m_bconfig.is_maximized, yes,
        yes ? SDL_MaximizeWindow : SDL_RestoreWindow
    );
    return *this;
}

Window& This::toggleMaximized() {
    setMaximized(!(m_getActiveFlags(m->m_window) & SDL_WINDOW_MAXIMIZED));
    return *this;
}

Window& This::setMinimized(bool yes) {
    m_trySetNoArgs("is-minimized", m_bconfig.is_minimized, yes,
        yes ? SDL_MinimizeWindow : SDL_RestoreWindow
    );
    return *this;
}

Window& This::setFullScreen(bool yes) {
    m_trySetWithArgs("is-fullscreen", m_bconfig.is_fullscreen, yes,
        SDL_SetWindowFullscreen, yes
    );
    return *this;
}

Window& This::setBorderless(bool yes) {
    m_trySetWithArgs("is-borderless", m_bconfig.is_borderless, yes,
        SDL_SetWindowBordered, !yes
    );
    return *this;
}

Window& This::setHidden(bool yes) {
    m_trySetNoArgs("is-hidden", m_bconfig.is_hidden, yes,
        yes ? SDL_HideWindow : SDL_ShowWindow
    );
    return *this;
}

Window& This::setAlwaysOnTop(bool yes) {
    m_trySetWithArgs("is-always-on-top", m_bconfig.is_on_top, yes,
        SDL_SetWindowAlwaysOnTop, yes
    );
    return *this;
}

Window& This::setKeyboardGrabbed(bool yes) {
    m_trySetWithArgs("is-keyboard-grabbed", m_bconfig.is_keyboard_grabbed, yes,
        SDL_SetWindowKeyboardGrab, yes
    );
    return *this;
}

Window& This::setMouseGrabbed(bool yes) {
    m_trySetWithArgs("is-mouse-grabbed", m_bconfig.is_mouse_grabbed, yes,
        SDL_SetWindowMouseGrab, yes
    );
    return *this;
}

Window& This::setMouseRelative(bool yes) {
    m_trySetWithArgs("is-mouse-relative", m_bconfig.is_mouse_relative, yes,
        SDL_SetWindowRelativeMouseMode, yes
    );
    return *this;
}



VX_NAMESPACE_END(vexa)
