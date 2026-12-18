#pragma once
// Library: https://github.com/facedolid/atcoder-headers

#include "ac.hpp"

namespace kuma_rt {
template<class T> T read();

template<class C, class Validate = decltype([](const auto& key) { ::ac_detail::validate_ordered_finite(key); })>
C read_counted_associative(int size, Validate&& validate = {}) {
    C result;
    for (int i = 0; i < size; ++i) {
        auto key = read<typename C::key_type>();
        validate(key);
        if constexpr (requires { typename C::mapped_type; }) {
            auto value = read<typename C::mapped_type>();
            if constexpr (requires { result.insert_or_assign(std::move(key), std::move(value)); })
                result.insert_or_assign(std::move(key), std::move(value));
            else
                result.emplace(std::move(key), std::move(value));
        } else {
            result.emplace(std::move(key));
        }
    }
    return result;
}
} // namespace kuma_rt
