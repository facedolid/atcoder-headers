#pragma once
// Library: https://github.com/facedolid/atcoder-headers

#include "ac.hpp"

namespace kuma_rt {
inline void check_input();

template<class T>
T read_checked_unsigned() {
    std::string token;
    std::cin >> token;
    check_input();
    const std::size_t start = !token.empty() && token.front() == '+' ? 1 : 0;
    ::u128 value = 0;
    if (!::ac_detail::int128_io::parse_u128(token, start, std::numeric_limits<T>::max(), value)) {
        std::cin.setstate(std::ios::failbit);
        check_input();
    }
    return static_cast<T>(value);
}
} // namespace kuma_rt
