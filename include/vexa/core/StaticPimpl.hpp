#pragma once
#include "config.hpp"
#include "memory.hpp"
VX_NAMESPACE_BEGIN(vexa)


namespace internal {
    enum class Byte : uint8 {};
};


template<
    // An incomplete type we statically implement
    class ImplT,
    // the size of the memory we statically allocate for ImplT object
    usize storage_size,
    // enables compilation error on `(storage_size != sizeof(ImplT))` (instead of `size1 < size2`)
    bool pedantic = false,
    // alignment of storage, rarely needs to be explicitly specified
    usize alignment = 32  // 16 or 32 is ok
>
class StaticPimpl
{
    static constexpr usize m_size = storage_size;

    alignas(alignment) internal::Byte m_data[m_size];
    bool m_constructed = false;

    ImplT* mGet() { return VX_LAUNDER(reinterpret_cast<ImplT*>(m_data)); }
    const ImplT* mGetConst() const { return VX_LAUNDER(reinterpret_cast<const ImplT*>(m_data)); }

public:
    StaticPimpl() = default;

    constexpr StaticPimpl(StaticPimpl&& other) {
        if (other.m_constructed) {
            this->construct(mem::move(*other.mGet()));
        }
    }

    constexpr StaticPimpl& operator= (StaticPimpl&& other) {
        if (this != &other) {
            this->destruct();
            if (other.m_constructed) {
                this->construct(mem::move(*other.mGet()));
            }
        }
        return *this;
    }


    consteval void ensure() {
        if constexpr (pedantic) {
            static_assert(storage_size == sizeof(ImplT),
                "Implementation type's size and specified size on declaration are not equal\n"
            );
        } else {
            static_assert(storage_size >= sizeof(ImplT),
                "Implementation type's size is less than specified size on declaration\n"
            );
        }
    }

    constexpr void construct() {
        if constexpr (pedantic) {
            static_assert(storage_size == sizeof(ImplT),
                "Implementation type's size and specified size on declaration are not equal\n"
            );
        } else {
            static_assert(storage_size >= sizeof(ImplT),
                "Implementation type's size is less than specified size on declaration\n"
            );
        }

        new (m_data) ImplT {};
        m_constructed = true;
    }

    constexpr void construct(ImplT&& other) {
        new (m_data) ImplT(VX_CAST<ImplT&&>(other));
        m_constructed = true;
    }

    constexpr void destruct() {
        if (m_constructed) {
            mGet()->~ImplT();
            m_constructed = false;
        }
    }

    const ImplT* data() const { return mGetConst(); }
    ImplT* data() { return mGet(); }

    const ImplT* operator-> () const { return mGetConst(); }
    ImplT* operator-> () { return mGet(); }

    constexpr auto size() { return m_size; }
};


VX_NAMESPACE_END(vexa)
