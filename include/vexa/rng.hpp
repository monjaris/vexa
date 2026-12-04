#pragma once
#include "core/config.hpp"

VX_NAMESPACE_BEGIN(vexa)
VX_NAMESPACE_BEGIN(rng)

// Fast Xorshift prng implementation
template<typename T>
requires IntConcept<T> || UintConcept<T>
class VX_NODISCARD FastRand {
public:
    using ValueT = uint64;

private:
    ValueT state;

    static constexpr uint64 magic_1 = 13;
    static constexpr uint64 magic_2 = 7;
    static constexpr uint64 magic_3 = 17;
    static constexpr uint64 magic_4 = 24;
    static constexpr uint64 magic_5 = 8;

public:
    explicit constexpr FastRand(ValueT seed)
        : state(seed)
    {}

    constexpr ValueT generate() {
        ValueT x = state;

        x ^= x << magic_1;
        x ^= x >> magic_2;
        x ^= x << magic_3;
        x ^= x >> magic_4;
        x ^= x << magic_5;

        state = x;
        return x;
    }
};

template<IntConcept T>
extern T random(WrapType<T> min, WrapType<T> max);

template<UintConcept T>
extern T random(WrapType<T> min, WrapType<T> max);

template<FloatConcept T>
extern T random(WrapType<T> min, WrapType<T> max);


VX_NAMESPACE_END(rng)
VX_NAMESPACE_END(vexa)
