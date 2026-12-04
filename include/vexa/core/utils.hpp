#pragma once
#include "config.hpp"
VX_NAMESPACE_BEGIN(vexa)

template<class EnumType>
inline constexpr usize enum_len = VX_CAST<usize>(EnumType::COUNT);

VX_NODISCARD constexpr usize cstrLen(const char8* cstr) {
    if IS_NULL(cstr) return 0;

    usize n = 0;
    while (*cstr++ != '\0') ++n;
    return n;
}

VX_NODISCARD constexpr usize cstrLen(const char16* cstr) {
    usize n = 0; while (*cstr++ != '\0') ++n;
    return n;
}

VX_NODISCARD constexpr usize cstrLen(const char32* cstr) {
    usize n = 0; while (*cstr++ != '\0') ++n;
    return n;
}


template<typename T, usize N>
inline consteval usize elemSize(const T (&array)[N]) {
    return sizeof(T);  (void)array;
}
// overload for containers with the underlying type that has ::value_type or ::ValueT
template<typename T> requires
( requires { typename T::ValueT; } ||
requires { typename T::value_type; } )
inline consteval usize elemSize(const T&) {
    if constexpr (requires { typename T::ValueT; }) return sizeof(typename T::ValueT);
    else return sizeof(typename T::value_type);
}




constexpr bool isCstrEqu(const char* str1, const char* str2) {
    if (IS_NULL(str1) || IS_NULL(str2)) return false;

    usize str1_len = cstrLen(str1);
    usize str2_len = cstrLen(str2);
    if (str1_len != str2_len) return false;

    for (usize i=0;  i < str1_len;  ++i) {
        if (str1[i] != str2[i]) return false;
    }

    return true;
}



VX_NAMESPACE_END(vexa)
