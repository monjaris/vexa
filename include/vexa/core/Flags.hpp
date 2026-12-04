#pragma once
#include "config.hpp"
VX_NAMESPACE_BEGIN(vexa)



template<typename T>
class VX_NODISCARD Flags {
public:
    using ValueT = T;
    using EnumT = EnumBaseT<ValueT>;

private:
    using This = Flags;
    ValueT m_value = {};

public:
    //  Ctors  //
    constexpr Flags (ValueT ini_value = ValueT{}): m_value(ini_value) {}
    Flags (const This&) = default;
    Flags (This&&) = default;


    //  Getters  //
    VX_NODISCARD constexpr ValueT value() const {
        return m_value;
    }
    VX_NODISCARD constexpr EnumT intValue() const {
        return VX_CAST<EnumBaseT<ValueT>>(m_value);
    }

    //  has/has-not  //
    constexpr bool has(const This& flags) const {
        return (m_value & flags.m_value) != ValueT{};
    }
    constexpr bool hasNot(const This& flags) const {
        return (m_value & flags.m_value) == ValueT{};
    }

    // copy operator
    void operator= (const This& other) {
        m_value = other.m_value;
    }

    // clears the flags
    constexpr This& reset() {
        m_value = ValueT{};
        return *this;
    }

    // add flag to value
    constexpr This& add(This flag) {
        m_value |= flag.m_value;
        return *this;
    }
    constexpr This& add(ValueT flag) {
        m_value |= flag;
        return *this;
    }

    // subtract flag from base
    constexpr This& sub(ValueT flag) {
        m_value &= ~flag;
        return *this;
    }
    constexpr This& sub(This flag) {
        m_value &= ~flag.m_value;
        return *this;
    }
};



VX_NAMESPACE_END(vexa)
