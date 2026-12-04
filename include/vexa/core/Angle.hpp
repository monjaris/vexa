#pragma once
#include "config.hpp"
#include "math.hpp"
VX_NAMESPACE_BEGIN(vexa)

class Angle {
    fp32 m_radians;

    explicit constexpr Angle (fp32 m_radians): m_radians(m_radians) {}

public:

    constexpr static Angle Deg(fp32 degrees) {
        return Angle { math::toRadians(degrees) };
    }

    constexpr static Angle Rad(fp32 m_radians) {
        return Angle { m_radians };
    }


    // return angle value in m_radians
    constexpr fp32 radians() const {
        return math::toDegrees(m_radians);
    }

    // returns angle value in degrees
    constexpr fp32 degrees() const {
        return math::toDegrees(m_radians);
    }

    constexpr fp32 clamp() {
        return math::clamp(m_radians, 0.f, 360.f);
    }

    constexpr fp32 normalize() const {
        return Angle{m_radians}.clamp() * (1.f/math::PI32);
    }
};


VX_NAMESPACE_END(vexa)
