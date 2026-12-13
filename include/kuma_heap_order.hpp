#pragma once
// Library: https://github.com/facedolid/atcoder-headers

#include <functional>

namespace kuma_rt {
template<class T>
struct SetPriorityOrder {
    bool min_first = false;
    std::function<bool(const T&, const T&)> compare;
    bool operator()(const T& a, const T& b) const {
        return compare ? compare(a, b) : min_first ? b < a : a < b;
    }
};
} // namespace kuma_rt
