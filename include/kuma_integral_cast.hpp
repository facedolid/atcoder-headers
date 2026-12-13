#pragma once
// Library: https://github.com/facedolid/atcoder-headers

#include <limits>
#include <stdexcept>
#include <type_traits>
#include <utility>

namespace kuma_rt {
template<class T, class U>
T checked_integral_cast(U value) {
    if constexpr (std::is_same_v<U, unsigned __int128>) {
        if (value > static_cast<unsigned __int128>(std::numeric_limits<T>::max()))
            throw std::overflow_error("u128: value does not fit in destination integer type");
    } else {
        if (!std::in_range<T>(value))
            throw std::runtime_error("numeric conversion is outside the integer range");
    }
    return static_cast<T>(value);
}
} // namespace kuma_rt
