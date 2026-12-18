#pragma once
// Library: https://github.com/facedolid/atcoder-headers

#include <utility>

namespace kuma_rt {
template<class T> T read();

template<class C, class Validate = decltype([](const auto&) {})>
C read_linear_container(int size, Validate&& validate = {}) {
    C result;
    using T = typename C::value_type;
    for (int i = 0; i < size; ++i) {
        if constexpr (requires(C& container, T value) { container.push_back(std::move(value)); })
            result.push_back(read<T>());
        else {
            auto value = read<T>();
            validate(value);
            result.push(std::move(value));
        }
    }
    return result;
}
} // namespace kuma_rt
