#pragma once
// Library: https://github.com/facedolid/atcoder-headers

#include "ac.hpp"

namespace ac_detail::algorithm {

template <class Set>
inline constexpr bool is_unordered_set_v = requires(const Set& values) {
    values.hash_function();
    values.key_eq();
};

template <class T>
inline constexpr bool is_set_container_v =
    requires(T& values) {
        typename T::key_type;
        typename T::value_type;
        values.insert(declval<typename T::value_type>());
    } && (!requires { typename T::mapped_type; }) &&
    (requires(const T& values) { values.key_comp(); } || is_unordered_set_v<T>);

template <class A, class B>
inline constexpr bool is_same_set_container_pair_v =
    is_same_v<remove_cvref_t<A>, remove_cvref_t<B>> &&
    is_set_container_v<remove_cvref_t<A>>;

template <class Value, ranges::input_range R>
set<Value> ordered_set_from(const R& values) {
    set<Value> result;
    for (const auto& value : values) result.insert(static_cast<Value>(value));
    return result;
}

template <class Set>
using set_count_map_t = unordered_map<typename Set::key_type, size_t,
                                      typename Set::hasher, typename Set::key_equal>;

template <class Set>
set_count_map_t<Set> set_counts(const Set& values) {
    set_count_map_t<Set> counts(0, values.hash_function(), values.key_eq());
    for (const auto& value : values) ++counts[value];
    return counts;
}

template <class Set>
Set empty_set_like(const Set& values) {
    Set result(values);
    result.clear();
    return result;
}

template <class Set>
Set set_from_counts(const Set& source, const set_count_map_t<Set>& counts) {
    Set result = empty_set_like(source);
    for (const auto& [key, count] : counts) {
        for (size_t i = 0; i < count; ++i) result.insert(key);
    }
    return result;
}

}  // namespace ac_detail::algorithm

namespace ac_detail::set_algebra {

template <class Set>
requires ac_detail::algorithm::is_set_container_v<Set>
Set set_union_of(const Set& a, const Set& b) {
    if constexpr (ac_detail::algorithm::is_unordered_set_v<Set>) {
        auto counts = ac_detail::algorithm::set_counts(a);
        const auto b_counts = ac_detail::algorithm::set_counts(b);
        for (const auto& [key, count] : b_counts) {
            auto& result_count = counts[key];
            result_count = max(result_count, count);
        }
        return ac_detail::algorithm::set_from_counts(a, counts);
    } else {
        Set result = ac_detail::algorithm::empty_set_like(a);
        std::set_union(a.begin(), a.end(), b.begin(), b.end(),
                       std::inserter(result, result.end()), a.key_comp());
        return result;
    }
}

template <class Set>
requires ac_detail::algorithm::is_set_container_v<Set>
Set set_intersection_of(const Set& a, const Set& b) {
    if constexpr (ac_detail::algorithm::is_unordered_set_v<Set>) {
        auto counts = ac_detail::algorithm::set_counts(a);
        const auto b_counts = ac_detail::algorithm::set_counts(b);
        for (auto it = counts.begin(); it != counts.end();) {
            const auto found = b_counts.find(it->first);
            if (found == b_counts.end()) {
                it = counts.erase(it);
            } else {
                it->second = min(it->second, found->second);
                ++it;
            }
        }
        return ac_detail::algorithm::set_from_counts(a, counts);
    } else {
        Set result = ac_detail::algorithm::empty_set_like(a);
        std::set_intersection(a.begin(), a.end(), b.begin(), b.end(),
                              std::inserter(result, result.end()), a.key_comp());
        return result;
    }
}

template <class Set>
requires ac_detail::algorithm::is_set_container_v<Set>
Set set_difference_of(const Set& a, const Set& b) {
    if constexpr (ac_detail::algorithm::is_unordered_set_v<Set>) {
        auto counts = ac_detail::algorithm::set_counts(a);
        const auto b_counts = ac_detail::algorithm::set_counts(b);
        for (auto& [key, count] : counts) {
            const auto found = b_counts.find(key);
            if (found != b_counts.end()) {
                count = count > found->second ? count - found->second : 0;
            }
        }
        return ac_detail::algorithm::set_from_counts(a, counts);
    } else {
        Set result = ac_detail::algorithm::empty_set_like(a);
        std::set_difference(a.begin(), a.end(), b.begin(), b.end(),
                            std::inserter(result, result.end()), a.key_comp());
        return result;
    }
}

template <class Set>
requires ac_detail::algorithm::is_set_container_v<Set>
Set set_symmetric_difference_of(const Set& a, const Set& b) {
    if constexpr (ac_detail::algorithm::is_unordered_set_v<Set>) {
        auto counts = ac_detail::algorithm::set_counts(a);
        const auto b_counts = ac_detail::algorithm::set_counts(b);
        for (const auto& [key, count] : b_counts) {
            auto [it, inserted] = counts.emplace(key, count);
            if (!inserted) {
                it->second = it->second > count ? it->second - count : count - it->second;
            }
        }
        return ac_detail::algorithm::set_from_counts(a, counts);
    } else {
        Set result = ac_detail::algorithm::empty_set_like(a);
        std::set_symmetric_difference(a.begin(), a.end(), b.begin(), b.end(),
                                      std::inserter(result, result.end()), a.key_comp());
        return result;
    }
}

template <class Set>
requires ac_detail::algorithm::is_set_container_v<Set>
bool set_is_subset(const Set& subset, const Set& superset) {
    if constexpr (ac_detail::algorithm::is_unordered_set_v<Set>) {
        const auto subset_counts = ac_detail::algorithm::set_counts(subset);
        const auto superset_counts = ac_detail::algorithm::set_counts(superset);
        for (const auto& [key, count] : subset_counts) {
            const auto found = superset_counts.find(key);
            if (found == superset_counts.end() || found->second < count) return false;
        }
        return true;
    } else {
        return std::includes(superset.begin(), superset.end(), subset.begin(), subset.end(),
                             superset.key_comp());
    }
}

template <ranges::input_range A, ranges::input_range B>
requires ranges::input_range<const A> && ranges::input_range<const B> &&
         (!ac_detail::algorithm::is_same_set_container_pair_v<A, B>)
auto set_union_of(const A& a, const B& b) {
    using T = common_type_t<ranges::range_value_t<A>, ranges::range_value_t<B>>;
    auto result = ac_detail::algorithm::ordered_set_from<T>(a);
    for (const auto& value : b) result.insert(static_cast<T>(value));
    return result;
}

template <ranges::input_range A, ranges::input_range B>
requires ranges::input_range<const A> && ranges::input_range<const B> &&
         (!ac_detail::algorithm::is_same_set_container_pair_v<A, B>)
auto set_intersection_of(const A& a, const B& b) {
    using T = common_type_t<ranges::range_value_t<A>, ranges::range_value_t<B>>;
    const auto left = ac_detail::algorithm::ordered_set_from<T>(a);
    const auto right = ac_detail::algorithm::ordered_set_from<T>(b);
    set<T> result;
    for (const auto& value : left)
        if (right.contains(value)) result.insert(value);
    return result;
}

template <ranges::input_range A, ranges::input_range B>
requires ranges::input_range<const A> && ranges::input_range<const B> &&
         (!ac_detail::algorithm::is_same_set_container_pair_v<A, B>)
auto set_difference_of(const A& a, const B& b) {
    using T = common_type_t<ranges::range_value_t<A>, ranges::range_value_t<B>>;
    auto result = ac_detail::algorithm::ordered_set_from<T>(a);
    const auto right = ac_detail::algorithm::ordered_set_from<T>(b);
    for (const auto& value : right) result.erase(value);
    return result;
}

template <ranges::input_range A, ranges::input_range B>
requires ranges::input_range<const A> && ranges::input_range<const B> &&
         (!ac_detail::algorithm::is_same_set_container_pair_v<A, B>)
auto set_symmetric_difference_of(const A& a, const B& b) {
    using T = common_type_t<ranges::range_value_t<A>, ranges::range_value_t<B>>;
    auto result = ac_detail::algorithm::ordered_set_from<T>(a);
    const auto right = ac_detail::algorithm::ordered_set_from<T>(b);
    for (const auto& value : right) {
        const auto found = result.find(value);
        if (found == result.end()) result.insert(value);
        else result.erase(found);
    }
    return result;
}

template <ranges::input_range A, ranges::input_range B>
requires ranges::input_range<const A> && ranges::input_range<const B> &&
         (!ac_detail::algorithm::is_same_set_container_pair_v<A, B>)
bool set_is_subset(const A& subset, const B& superset) {
    using T = common_type_t<ranges::range_value_t<A>, ranges::range_value_t<B>>;
    const auto left = ac_detail::algorithm::ordered_set_from<T>(subset);
    const auto right = ac_detail::algorithm::ordered_set_from<T>(superset);
    for (const auto& value : left)
        if (!right.contains(value)) return false;
    return true;
}

template <ranges::input_range Universe, ranges::input_range Subset>
requires ranges::input_range<const Universe> && ranges::input_range<const Subset>
auto set_complement_of(const Universe& universe, const Subset& subset) {
    return set_difference_of(universe, subset);
}

template <ranges::input_range A, ranges::input_range B>
requires ranges::input_range<const A> && ranges::input_range<const B>
auto set_cartesian_product_of(const A& a, const B& b) {
    using X = ranges::range_value_t<A>;
    using Y = ranges::range_value_t<B>;
    set<pair<X, Y>> result;
    for (const auto& x : a)
        for (const auto& y : b) result.emplace(x, y);
    return result;
}

}  // namespace ac_detail::set_algebra
