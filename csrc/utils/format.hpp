#pragma once

#include <format>
#include <string_view>
#include <type_traits>

#include <magic_enum/magic_enum.hpp>

// COMPAT93_FMT_NS: When <format> is emulated with torch's bundled fmt (e.g., GCC 12),
// formatter specializations must live in namespace fmt rather than namespace std.
#if defined(FMT_VERSION) && !defined(__cpp_lib_format)
namespace fmt {
#else
namespace std {
#endif

template <typename E>
    requires std::is_enum_v<std::decay_t<E>>
struct formatter<E, char> : formatter<std::string_view, char> {
    template <typename FormatContext>
    auto format(E value, FormatContext& context) const {
        using D = std::decay_t<E>;
        return std::format_to(
            context.out(), "{}::{}", magic_enum::enum_type_name<D>(), magic_enum::enum_name<D>(value));
    }
};

#if defined(FMT_VERSION) && !defined(__cpp_lib_format)
} // namespace fmt
#else
} // namespace std
#endif
