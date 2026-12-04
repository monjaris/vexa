#pragma once
#include "preluder/types.hpp"
#include "preluder/typeutils.hpp"
#include "preluder/concepts.hpp"


namespace vexa
{
    using namespace prelude::typeutils;
    using namespace prelude::concepts;

    using prelude::types::char16;
    using prelude::types::char32;

    using prelude::types::int8;
    using prelude::types::int16;
    using prelude::types::int32;
    using prelude::types::int64;

    using prelude::types::uint8;
    using prelude::types::uint16;
    using prelude::types::uint32;
    using prelude::types::uint64;
    using prelude::types::usize;

    using prelude::types::nullptr_t;

    using fp32 = prelude::types::real32;
    using fp64 = prelude::types::real64;
}



#if !defined IS_NULL
    #define IS_NULL($PTR) (($PTR) == nullptr)
#endif


#define VX_NAMESPACE_BEGIN($NAME) namespace $NAME {
#define VX_NAMESPACE_END($NS_NAME_OPTIN) }
#define VX_CAST static_cast
#define VX_PANIC() __builtin_trap()

#define VX_CASE_OR($CASE_1, $CASE_2)  case $CASE_1: case $CASE_2


#if defined _WIN32
#   define VX_WINDOWS
#elif defined __APPLE__
#   define VX_MACOS
#elif defined __unix__
#   define VX_GENERIC_UNIX
#else
#   define VX_UNKNOWN_OS
#   warning Unknown operating system detected
#endif

#if defined VX_GENERIC_UNIX
#   if defined __linux__
#       define VX_LINUX
#   elif defined __FreeBSD__
#       define VX_FREEBSD
#   elif defined __OpenBSD__
#       define VX_OPENBSD
#   elif defined __NetBSD__
#       define VX_NETBSD
#   endif
#endif


#if defined(_WIN32)
extern "C" int _write(int, const void*, unsigned int);
#define VX_WRITE ::_write
#else
extern "C" long write(int, const void*, unsigned long);
#define VX_WRITE ::write
#endif


#define TODO_IMPL "Unimplemented: "

#define TODO($WHAT) do { \
        static constexpr char _todo_msg[] = $WHAT; \
        static constexpr char _todo_prefix[] = "\033[34m[TODO]\033[0m "; \
        static constexpr char _file_name[] = "\033[4m" __FILE__ "\033[0m"; \
        static constexpr char _line[] = ":\033[1m" VX_LINE_STR "\033[0m"; \
        static constexpr char _nl = '\n'; \
        VX_WRITE(2, _todo_prefix, sizeof(_todo_prefix) - 1); \
        VX_WRITE(2, _todo_msg, sizeof(_todo_msg) - 1); \
        VX_WRITE(2, _file_name, sizeof(_file_name) - 1); \
        VX_WRITE(2, _line, sizeof(_line) - 1); \
        VX_WRITE(2, &_nl, 1); \
        VX_PANIC(); \
    } while (0);


#define VX_PRAGMA($PRAGMA) _Pragma(#$PRAGMA)
#define VX_PP_STMT($STATEMENT) do {$STATEMENT} while(false);

#define VX_IGNORE_WARNING_BEGIN($DIAGNOSTIC) \
    VX_PRAGMA(GCC diagnostic push) \
    VX_PRAGMA(GCC diagnostic ignored $DIAGNOSTIC)

#define VX_IGNORE_WARNING_END($DIAGNOSTIC_OPTIN) \
    VX_PRAGMA(GCC diagnostic pop)


#define VX_STRINGIFY_IMPL(x) #x
#define VX_STRINGIFY(x) VX_STRINGIFY_IMPL(x)
#define VX_LINE_STR VX_STRINGIFY(__LINE__)


#define VX_GEN_BITOPS($TYPE, $UNDERLYING) \
    constexpr $TYPE operator~ ($TYPE right) { \
        return VX_CAST<$TYPE>(~VX_CAST<$UNDERLYING>(right)); \
    } \
    constexpr $TYPE operator& ($TYPE left, $TYPE right) { \
        return static_cast<$TYPE>(VX_CAST<$UNDERLYING>(left) & VX_CAST<$UNDERLYING>(right)); \
    } \
    \
    constexpr $TYPE operator| ($TYPE left, $TYPE right) { \
        return static_cast<$TYPE>(VX_CAST<$UNDERLYING>(left) | VX_CAST<$UNDERLYING>(right)); \
    } \
    \
    constexpr $TYPE& operator&= ($TYPE& left, const $TYPE& right) { \
        return (left = left & right); \
    } \
    \
    constexpr $TYPE& operator|= ($TYPE& left, const $TYPE& right) { \
        return (left = left | right); \
    } \


#define VX_MAP($VEXA, $SDL) case $SDL: return $VEXA; break
#define VX_REVERSE_MAP($SDL, $VEXA) case $VEXA: return $SDL; break

#define VX_NODISCARD  [[nodiscard]]

#define VX_UNREACHABLE() __builtin_unreachable()

#define VX_FINLINE  [[gnu::always_inline]] inline

#define VX_LAUNDER($PTR) __builtin_launder($PTR);

#define VX_UNUSE(...)  (unuse_symbol(__VA_ARGS__));

#define VX_STATIC_CLASS : private ::vexa::macro_detail::CtorDtorCopyMoveDisabler

#define VX_FMT_FN_LOG_ERR(LOGGER, TYPE, MSG, ...) \
    LOGGER(#TYPE "::{}(): " MSG, __func__ __VA_OPT__(,) __VA_ARGS__)



namespace vexa::macro_detail
{
    template<typename... Args> constexpr void unuse_symbol(Args&&...) {}

    class CtorDtorCopyMoveDisabler {
        // delete ctor/dtor
        CtorDtorCopyMoveDisabler() = delete;
        ~CtorDtorCopyMoveDisabler() = delete;
        // delete copy ops
        CtorDtorCopyMoveDisabler(const CtorDtorCopyMoveDisabler&) = delete;
        CtorDtorCopyMoveDisabler& operator=(const CtorDtorCopyMoveDisabler&) = delete;
        // delete move ops
        CtorDtorCopyMoveDisabler(CtorDtorCopyMoveDisabler&&) = delete;
        CtorDtorCopyMoveDisabler& operator=(CtorDtorCopyMoveDisabler&&) = delete;
    };

}

