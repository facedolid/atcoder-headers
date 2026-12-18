#pragma once
// Library: https://github.com/facedolid/atcoder-headers

#include "ac.hpp"
#include "kuma_heap_order.hpp"

namespace kuma_rt {

template<class T>
using SetPriorityQueue = ::setpq<T, SetPriorityOrder<T>>;

template<class T, class Validate = decltype([](const T& key) { ::ac_detail::validate_ordered_finite(key); }),
         class R = std::vector<T>>
SetPriorityQueue<T> make_setpq(const R& values, const SetPriorityOrder<T>& order, Validate validate = {}) {
    SetPriorityQueue<T> result(order);
    for (const auto& value : values) {
        validate(value);
        result.push(value);
    }
    return result;
}

template<class T, class Read,
         class Validate = decltype([](const T& key) { ::ac_detail::validate_ordered_finite(key); })>
SetPriorityQueue<T> read_setpq_with(int size, const SetPriorityOrder<T>& order, Read read_value, Validate validate = {}) {
    SetPriorityQueue<T> result(order);
    for (int i = 0; i < size; ++i) {
        auto value = read_value();
        validate(value);
        result.push(std::move(value));
    }
    return result;
}

} // namespace kuma_rt
