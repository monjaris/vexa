#include <thread>
#include <chrono>
#include <SDL3/SDL.h>
#include "vexa/time.hpp"
VX_NAMESPACE_BEGIN(vexa::time)

namespace chrono = std::chrono;


void internal::impl_sleep_nanos(uint64 n) {
    std::this_thread::sleep_for(chrono::nanoseconds{n});
}


Nanos internal::impl_now_nanos() {
    return Nanos{std::chrono::steady_clock::now().time_since_epoch().count()};
}


VX_NAMESPACE_END(vexa::time)
