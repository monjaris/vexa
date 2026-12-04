#include <SDL3/SDL.h>
#include "vexa/vexa.hpp"
VX_NAMESPACE_BEGIN(vexa)


namespace
{
    bool vx_init = false;
    Flags<Subsys> vx_subsystems;
    time::Date vx_init_date;
}


struct Importer {
    static constexpr auto fontInit = Font::M_InitSystem;
    static constexpr auto fontQuit = Font::M_QuitSystem;
};



VX_FINLINE constexpr uint32 toSDLSubsys(Subsys subsys) {
    using enum Subsys;

    switch (subsys)
    {
        VX_REVERSE_MAP(SDL_INIT_AUDIO, AUDIO);
        VX_REVERSE_MAP(SDL_INIT_VIDEO, VIDEO);
        VX_REVERSE_MAP(SDL_INIT_JOYSTICK, JOYSTICK);
        VX_REVERSE_MAP(SDL_INIT_HAPTIC, HAPTIC);
        VX_REVERSE_MAP(SDL_INIT_GAMEPAD, GAMEPAD);
        VX_REVERSE_MAP(SDL_INIT_EVENTS, EVENT);
        VX_REVERSE_MAP(SDL_INIT_SENSOR, SENSOR);
        VX_REVERSE_MAP(SDL_INIT_CAMERA, CAMERA);
        VX_REVERSE_MAP(0, NONE);

        default : return -1;
    }
}


void quitSubsystems() {
    using enum Subsys;

    if (vx_init) {
        vx_init = false;

        using subsys_int = EnumBaseT<Subsys>;
        subsys_int subsys = toSDLSubsys(vx_subsystems.value());

        if (subsys & VX_CAST<subsys_int>(FONT)) {
            subsys &= ~VX_CAST<subsys_int>(FONT);
            Importer::fontQuit();
        }

        vx_subsystems.reset();
        SDL_Quit();
    }
}


// Guards cleanup so user dont have to deal with fake-instance API
struct VexaLibGuard {
    ~VexaLibGuard() { quitSubsystems(); }
} guard;



bool initVX(Subsys initial_subsystems) {
    using enum Subsys;

    if (!vx_init) {
        vx_init = true;
        vx_subsystems = initial_subsystems;
        vx_init_date = time::now<time::Date>();
        log::info("Initializing vexa-{}", VX_VERSION);
        // log::info("initVX(): working-directory: {}", os::cwd().data());

        using subsys_int = EnumBaseT<Subsys>;
        subsys_int subsys = toSDLSubsys(vx_subsystems.value());

        if (subsys & VX_CAST<subsys_int>(FONT)) {
            subsys &= ~VX_CAST<subsys_int>(FONT);
            Importer::fontInit();
        }

        return SDL_Init(subsys);
    }
    return false;
}


bool setMouseCaptured(bool yes) {
    return SDL_CaptureMouse(yes);
}


time::Date InitDate() {
    return vx_init_date;
}

time::Nanos Uptime() {
    return vx_init_date.elapsed();
}

VX_NODISCARD bool IsMouseCaptured() {
    return (SDL_GetWindowFlags(nullptr) & SDL_WINDOW_MOUSE_CAPTURE);
}



/*  WILL REMOVE IT PROBABLY  */
// constexpr Subsys toVexaSubsys(uint32 sdl_flag) {
//     using enum Subsys;
// 
//     switch (sdl_flag)
//     {
//         VX_MAP(AUDIO, SDL_INIT_AUDIO);
//         VX_MAP(VIDEO, SDL_INIT_VIDEO);
//         VX_MAP(JOYSTICK, SDL_INIT_JOYSTICK);
//         VX_MAP(HAPTIC, SDL_INIT_HAPTIC);
//         VX_MAP(GAMEPAD, SDL_INIT_GAMEPAD);
//         VX_MAP(EVENT, SDL_INIT_EVENTS);
//         VX_MAP(SENSOR, SDL_INIT_SENSOR);
//         VX_MAP(CAMERA, SDL_INIT_CAMERA);
//         VX_MAP(NONE, 0);
//     }
//     return NON_COMPAT;
// }



namespace os
{
    StrBuf<FS_PATH_MAX> execPath() {
        const char* exec_path = SDL_GetBasePath();
        return exec_path;
    }
};



VX_NAMESPACE_END(vexa)
