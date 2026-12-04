#pragma once
#include "config.hpp"
#include "vec.hpp"
#include "math.hpp"
VX_NAMESPACE_BEGIN(vexa)
inline VX_NAMESPACE_BEGIN(shapes)


// returns sum of all sides
template<typename... Sides>
VX_NODISCARD constexpr fp32 Perimeter(Sides&&... sides) {
    return (sides + ...);
}

// consteval version of shapes::Perimeter() for guaranteed compile-time execution
template<typename... Sides>
VX_NODISCARD consteval inline fp32 PerimeterCT(Sides&&... sides) {
    return (sides + ...);
}




struct VX_NODISCARD Triangle {
    using VecT = Vec2;
    VecT first;
    VecT middle;
    VecT last;

    // create a triangle: (pos1, pos2, pos3)
    explicit constexpr Triangle(VecT pos1, VecT pos2, VecT pos3)
        : first(pos1), middle(pos2), last(pos3) {}


    VX_NODISCARD VX_FINLINE constexpr fp32 side1() const {
        return VecDist(first, middle);
    }
    VX_NODISCARD constexpr fp32 side2() const {
        return VecDist(middle, last);
    }
    VX_NODISCARD constexpr fp32 side3() const {
        return VecDist(last, first);
    }

    constexpr fp32 area() const {
        fp32 semi_p = Perimeter(this->side1(), this->side2(), this->side3()) / 2.0f;
        return math::sqrt(semi_p*(semi_p-side1())*(semi_p-side2())*(semi_p-side3()));
    }
};




struct VX_NODISCARD Rect {
    Vec2 pos;
    Vec2 size;

    // default ctor
    constexpr Rect(): pos({0, 0}), size({0, 0}) {}

    // initialized via: ({x, y}, {w, h})
    constexpr Rect(Vec2 position, Vec2 size)
        : pos(position), size(size) {}

    // initialized via: (x, y, w, h)
    explicit constexpr Rect(
        fp32 x, fp32 y, fp32 width, fp32 height
    ): pos({x, y}), size(width, height) {}

    // initialized as a square: ({x, y}, a)
    explicit constexpr Rect(Vec2 position, fp32 each_side)
        : pos(position), size({each_side, each_side}) {}


    static constexpr Rect FromInts(Vec2i pos, Vec2i size) {
        return Rect {
            VX_CAST<fp32>(pos.x), VX_CAST<fp32>(pos.y),
            VX_CAST<fp32>(size.x), VX_CAST<fp32>(size.y)
        };
    }


    // methods: empty(), isSane(), area(), perimeter(), center()
    VX_NODISCARD VX_FINLINE constexpr bool isEmpty()
        const { return (size.x == 0) && (size.y == 0); }
    VX_NODISCARD VX_FINLINE constexpr bool isSane()
        const { return size.x > 0 && size.y > 0; }
    VX_NODISCARD VX_FINLINE constexpr Vec2::ValueT area()
        const { return size.x * size.y; }
    VX_NODISCARD VX_FINLINE constexpr Vec2::ValueT perimeter()
        const { return 2*(size.x + size.y); }
    VX_NODISCARD VX_FINLINE constexpr Vec2 center()
        const { return {pos.x + size.x / 2, pos.y + size.y / 2}; }

    // methods: left(), right(), top(), bottom()
    constexpr Vec2 left()
        const { return {pos.x, pos.y + size.y / 2}; }
    constexpr Vec2 right()
        const { return {pos.x + size.x, pos.y + size.y / 2}; }
    constexpr Vec2 top() 
        const { return {pos.x + size.x / 2, pos.y}; }
    constexpr Vec2 bottom()
        const { return {pos.x + size.x / 2, pos.y + size.y}; }

    // methods: topLeft(), topRight(), bottomLeft(), bottomRight()
    constexpr Vec2 topLeft()
    const { return pos; }
    constexpr Vec2 topRight()
    const { return {pos.x + size.x, pos.y}; }
    constexpr Vec2 bottomLeft()
    const { return {pos.x,pos.y + size.y}; }
    constexpr Vec2 bottomRight()
    const { return {pos.x + size.x, pos.y + size.y}; }

    // method: collides()
    VX_NODISCARD VX_FINLINE constexpr
    bool collides(const Rect& other) const {
        return !(
            pos.x + size.x < other.pos.x
            || pos.x > other.pos.x + other.size.x
            || pos.y + size.y < other.pos.y
            || pos.y > other.pos.y + other.size.y
        );
    }
};



struct VX_NODISCARD Circle {
    Vec2 pos;
    Vec2::ValueT radius;

    //  quality of the circle (scales segments)  //
    static constexpr fp32 POOR = 0.030f;
    static constexpr fp32 FAIR = 0.060f;
    static constexpr fp32 NORMAL = 0.100f;
    static constexpr fp32 CRISP = 0.180f;
    static constexpr fp32 PERFECT = 0.270f;

    // create a circle: ({x, y}, r)
    explicit constexpr Circle(Vec2 position, fp32 radius)
        : pos(position), radius(radius) {}


    constexpr Vec2::ValueT area() const {
        return math::PI32 * math::pow(radius, 2);
    }

    constexpr Vec2::ValueT circumference() const {
        return 2.f * math::PI32 * radius;
    }

    Circle& enlarge(const fp64 percent) {
        radius += radius * percent * 0.01;
        return *this;
    }

    VX_FINLINE constexpr uint32 segments(fp32 quality) const {
        return VX_CAST<uint32>(
            quality * (2.0f * math::PI32 * VX_CAST<fp32>(radius))
        );
    }
};


VX_NAMESPACE_END(shapes)
VX_NAMESPACE_END(vexa)
