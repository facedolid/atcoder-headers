#pragma once
// Library: https://github.com/facedolid/atcoder-headers

#include <cmath>
#include <iostream>
#include <sstream>

namespace kuma_rt {
inline void check_input();

inline long double read_checked_ld() {
    std::string token;
    std::cin >> token;
    check_input();
    std::istringstream parser(token);
    parser.imbue(std::cin.getloc());
    long double value{};
    if (!(parser >> value) || parser.rdbuf()->sgetc() != std::char_traits<char>::eof() || !std::isfinite(value)) {
        std::cin.setstate(std::ios::failbit);
        check_input();
    }
    return value;
}
} // namespace kuma_rt
