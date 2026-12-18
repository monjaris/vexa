#pragma once
#include "config.hpp"
#include "math.hpp"
VX_NAMESPACE_BEGIN(vexa)
inline VX_NAMESPACE_BEGIN(vec)


template<class T>
concept VectorConcept = requires(T t) {
    { t.x } -> NumericConcept;
    { t.y } -> NumericConcept;

    // NOTE: some functions may depend on T::ValueT typename
};


template<VectorConcept VectorT>
static constexpr inline bool VecEqu(const VectorT left, const VectorT right) {
    return (left.x == right.x) && (left.y == right.y);
}

template<VectorConcept VectorT>
static constexpr inline VectorT VecAdd(const VectorT left, const VectorT right) {
    return {left.x + right.x, left.y + right.y};
}

template<VectorConcept VectorT>
static constexpr inline VectorT VecSub(const VectorT left, const VectorT right) {
    return {left.x - right.x, left.y - right.y};
}


// return distance between two points
template<VectorConcept VectorT>
constexpr fp32 VecDist(const VectorT& first, const VectorT& second) {
    return math::sqrt(
        math::pow(VX_CAST<fp32>(first.x) - VX_CAST<fp32>(second.x), 2) +
        math::pow(VX_CAST<fp32>(first.y) - VX_CAST<fp32>(second.y), 2)
    );
}


template<VectorConcept VectorT>
VX_FINLINE static constexpr VectorT VecScale(const VectorT vec, fp32 scale) {
    return VectorT {
        VX_CAST<VectorT::ValueT>(vec.x * scale), VX_CAST<VectorT::ValueT>(vec.y * scale)
    };
}



struct VX_NODISCARD Vec2
{
    using ValueT = fp32;

    ValueT x = {};
    ValueT y = {};

    constexpr bool operator== (Vec2 other) const { return VecEqu(*this, other); }

    constexpr Vec2& operator+= (const Vec2& other) {
        *this = VecAdd(*this, other);  return *this;
    }

    constexpr Vec2& operator-= (const Vec2& other) {
        *this = VecSub(*this, other);  return *this;
    }

    constexpr Vec2 operator+ (const Vec2& other) const { return VecAdd(*this,other); }
    constexpr Vec2 operator- (const Vec2& other) const { return VecSub(*this,other); }

    constexpr ValueT dist(const Vec2& other) const { return VecDist(*this, other); }
    constexpr Vec2& scale(fp32  ratio) { return *this = VecScale(*this, ratio); }
    constexpr Vec2& scaleX(fp32 ratio) { x *= ratio;  return *this; }
    constexpr Vec2& scaleY(fp32 ratio) { y *= ratio;  return *this; }
};



struct VX_NODISCARD Vec2i
{
    using ValueT = int32;

    ValueT x = {};
    ValueT y = {};


    constexpr Vec2i()
        : x(ValueT{}), y(ValueT{})
    {}

    constexpr Vec2i(ValueT x, ValueT y)
        : x(x), y(y)
    {}

    constexpr bool operator== (Vec2i other) const { return VecEqu(*this, other); }

    constexpr Vec2i& operator+= (const Vec2i& other) {
        *this = VecAdd(*this, other);  return *this;
    }

    constexpr Vec2i& operator-= (const Vec2i& other) {
        *this = VecSub(*this, other);  return *this;
    }

    constexpr Vec2i operator+ (const Vec2i& other) const { return VecAdd(*this,other); }
    constexpr Vec2i operator- (const Vec2i& other) const { return VecSub(*this,other); }

    constexpr fp32 dist(const Vec2i& other) const { return VecDist(*this, other); }
    constexpr Vec2i& scale(fp32  ratio) { return *this = VecScale(*this, ratio); }
    constexpr Vec2i& scaleX(fp32 ratio) { x *= ratio;  return *this; }
    constexpr Vec2i& scaleY(fp32 ratio) { y *= ratio;  return *this; }

    constexpr Vec2 toVec2() {
        return {VX_CAST<fp32>(x), VX_CAST<fp32>(y)};
    }
};



struct VX_NODISCARD Vec2u
{
    using ValueT = uint32;

    ValueT x = {};
    ValueT y = {};

    constexpr Vec2u(ValueT x, ValueT y)
        : x(x), y(y)
    {}

    constexpr bool operator== (Vec2u other) const { return VecEqu(*this, other); }

    constexpr Vec2u& operator+= (const Vec2u& other) {
        *this = VecAdd(*this, other);  return *this;
    }

    constexpr Vec2u& operator-= (const Vec2u& other) {
        *this = VecSub(*this, other);  return *this;
    }

    constexpr Vec2u operator+ (const Vec2u& other) const { return VecAdd(*this, other); }
    constexpr Vec2u operator- (const Vec2u& other) const { return VecSub(*this, other); }

    constexpr fp32 dist(const Vec2u& other) const { return VecDist(*this, other); }
    constexpr Vec2u& scale(fp32  ratio) { return *this = VecScale(*this, ratio); }
    constexpr Vec2u& scaleX(fp32 ratio) { x *= ratio;  return *this; }
    constexpr Vec2u& scaleY(fp32 ratio) { y *= ratio;  return *this; }

    constexpr Vec2 toVec2() {
        return {VX_CAST<fp32>(x), VX_CAST<fp32>(y)};
    }
};


VX_NAMESPACE_END(vec)
VX_NAMESPACE_END(vexa)
