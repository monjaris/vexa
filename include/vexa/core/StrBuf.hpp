#pragma once
#include <cstring>
#include "vexa/core/defs.hpp"
#include "vexa/core/utils.hpp"
VX_NAMESPACE_BEGIN(vexa)

template<usize size, typename CharType = char8>
requires CharConcept<CharType> && (size > 0)
class VX_NODISCARD StrBuf
{
    using CharT = CharType;

    CharT m_buf[size] = {};
    usize m_len = 0;

public:
    constexpr StrBuf() = default;
    constexpr ~StrBuf() = default;

    constexpr StrBuf(const CharT* cstr) {
        m_len = cstrLen(cstr);

        if (m_len >= size) m_len = size - 1;

        ::memcpy(m_buf, cstr, m_len);
        m_buf[m_len] = '\0';
    }

    constexpr CharT* data() {
        return m_buf;
    }

    constexpr const CharT* cstr() const {
        return m_buf;
    }

    constexpr usize length() const {
        return m_len;
    }

    constexpr usize lengthMax() const {
        return size - 1;
    }

    bool operator== (const CharT* cstr) const{
        return isCstrEqu(m_buf, cstr);
    }

    bool operator== (const StrBuf& other) const{
        return this->operator== (other.cstr());
    }
};

VX_NAMESPACE_END(vexa)
