#pragma once
//
#include "Renderer.hpp"
#include "Window.hpp"
#include "Event.hpp"
#include "Image.hpp"
#include "time.hpp"
#include "input.hpp"
#include "os.hpp"
#include "rng.hpp"

VX_NAMESPACE_BEGIN(vexa)


enum class Subsys : uint16 {
    NONE = 1 << 0,
    EVENT = 1 << 1,
    VIDEO = 1 << 2,
    AUDIO = 1 << 3,
    JOYSTICK = 1 << 4,
    HAPTIC = 1 << 5,
    GAMEPAD = 1 << 6,
    SENSOR = 1 << 7,
    CAMERA = 1 << 8,
    FONT = 1 << 15
};

static constexpr auto NON_COMPAT = Subsys(-1);  // intentional overflow


// initializes vexa
// this function does not have releaser method because an internal guard
// handles memory cleanup automatically
bool initVX(Subsys initial_subsystems);

// set global mouse capture
bool setMouseCaptured(bool yes);
// whether global mouse capture is enabled
bool IsMouseCaptured();

// program's vexa initialization time point
time::Date InitDate();

// duration in nanoseconds of how much vexa is running
time::Nanos Uptime();


// generate bit operators for Subsys enum
VX_GEN_BITOPS(Subsys, enum_t<Subsys>);


VX_NAMESPACE_END(vexa)


#undef IS_NULL
#undef IF_THEN
