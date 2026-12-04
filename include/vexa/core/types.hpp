#pragma once


using nullptr_t = decltype(nullptr);
using usize = decltype(sizeof(char{}));
using isize = decltype((char*){} - (char*){});

using char8 = char;
using char16 = char16_t;
using char32 = char32_t;

using fp32 = float;
using fp64 = double;

using int8  = __INT8_TYPE__;
using int16 = __INT16_TYPE__;
using int32 = __INT32_TYPE__;
using int64 = __INT64_TYPE__;

using uint8  = __UINT8_TYPE__;
using uint16 = __UINT16_TYPE__;
using uint32 = __UINT32_TYPE__;
using uint64 = __UINT64_TYPE__;



// check if T and U are same type
template<typename T, typename U> inline constexpr bool is_same_t = false;
template<typename T> inline constexpr bool is_same_t<T, T> = true;
template<class T, class U> concept same_as = is_same_t<T, U>;

// check if T and U are same type (variadic)
template<typename T, typename... U> inline constexpr bool is_any_same_t = (is_same_t<T, U> || ...);
template<typename T, typename... U>
concept any_same_as = is_any_same_t<T, U...>;


namespace typeimpl {
    template<class T> struct IsLvalReferenceImpl { constexpr static bool VALUE = false; };
    template<class T> struct IsLvalReferenceImpl<T&> { constexpr static bool VALUE = true; };
    template<class T> struct IsLvalReferenceImpl<T&&> { constexpr static bool VALUE = false; };

    template<class T> struct IsRvalReferenceImpl { constexpr static bool VALUE = false; };
    template<class T> struct IsRvalReferenceImpl<T&> { constexpr static bool VALUE = false; };
    template<class T> struct IsRvalReferenceImpl<T&&> { constexpr static bool VALUE = true; };

    template<class T> struct RemoveLvalueReferenceImpl { using Type = T; };
    template<class T> struct RemoveLvalueReferenceImpl<T&> { using Type = T; };

    template<class T> struct RemoveRvalueReferenceImpl { using Type = T; };
    template<class T> struct RemoveRvalueReferenceImpl<T&&> { using Type = T; };

    template<class T> struct RemoveAllReferenceImpl { using Type = T; };
    template<class T> struct RemoveAllReferenceImpl<T&> { using Type = T; };
    template<class T> struct RemoveAllReferenceImpl<T&&> { using Type = T; };

    template<class T> struct RemoveConstImpl { using Type = T; };
    template<class T> struct RemoveConstImpl<const T> { using Type = T; };

    template<class T> struct RemoveVolatileImpl { using Type = T; };
    template<class T> struct RemoveVolatileImpl<volatile T> { using Type = T; };

    template<class T> struct NoDeduceImpl { using Type = T; };

    template<class T> struct UnderlyingTypeImpl { using Type = __underlying_type(T); };
}


template<class T>
using RmRef = typeimpl::RemoveLvalueReferenceImpl<T>::Type;

template<class T>
using RmRvRef = typeimpl::RemoveRvalueReferenceImpl<T>::Type;

template<class T>
using RmAllRef = typeimpl::RemoveAllReferenceImpl<T>::Type;

template<class T>
using RmConst = typeimpl::RemoveConstImpl<T>::Type;

template<class T>
using RmVolatile = typeimpl::RemoveVolatileImpl<T>::Type;

template<class T>
using RmQuals = RmVolatile<RmConst<RmAllRef<T>>>;


template<class T>
constexpr bool is_lvref = typeimpl::IsLvalReferenceImpl<T>::VALUE;

template<class T>
constexpr bool is_rvref = typeimpl::IsRvalReferenceImpl<T>::VALUE;

template<class T>
using NoDeduce = typeimpl::NoDeduceImpl<T>::Type;


template<class T> using enum_t = typeimpl::UnderlyingTypeImpl<T>::Type;

template<class EnumType>
enum_t<EnumType> enum_v(EnumType enumerator) {
    return static_cast<enum_t<EnumType>>(enumerator);
}

template<class TargetEnumType, class EnumType>
TargetEnumType enum_conv(EnumType enumerator) {
    return static_cast<TargetEnumType>(enum_v(enumerator));
}



template<typename CharT>
concept CharConcept = (
    is_any_same_t<RmQuals<CharT>, char8, char16, char32, unsigned char, wchar_t>
);

template<typename IntT>
concept IntConcept = (
    is_any_same_t<RmQuals<IntT>, int8, int16, int32, int64>
);

template<typename UintT>
concept UintConcept = (
    is_any_same_t<RmQuals<UintT>, uint8, uint16, uint32, uint64>
);

template<typename FloatT>
concept FloatConcept = (
    is_any_same_t<RmQuals<FloatT>, fp32, fp64>
);


template<typename NumericT>
concept NumericConcept = (
    IntConcept<NumericT> || UintConcept<NumericT> || FloatConcept<NumericT>
);

