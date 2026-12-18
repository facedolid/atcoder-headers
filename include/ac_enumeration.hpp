#pragma once
// Library: https://github.com/facedolid/atcoder-headers

#include "ac.hpp"

namespace ac_detail::algorithm {

inline void require_subset_transform_size(size_t size, const char* operation) {
    if (size == 0 || (size & (size - 1)) != 0) {
        throw invalid_argument(
            string(operation) + ": values.size() must be a positive power of two");
    }
}

template <class T, class F>
T inclusion_exclusion_sum(int n, F&& term) {
    if (n < 0 || n > 20) {
        throw invalid_argument(
            "inclusion_exclusion_sum: n must be between 0 and 20");
    }
    T result{};
    const int subset_count = 1 << n;
    for (int mask = 1; mask < subset_count; ++mask) {
        const T value = invoke(term, mask);
        if (bit_count(static_cast<unsigned>(mask)) & 1)
            result += value;
        else
            result -= value;
    }
    return result;
}

template <class F>
constexpr void each_pair(int n, F&& function) {
    for (int i = 0; i < n; ++i)
        for (int j = i + 1; j < n; ++j) std::invoke(function, i, j);
}

template <class F>
constexpr void each_pair_eq(int n, F&& function) {
    for (int i = 0; i < n; ++i)
        for (int j = i; j < n; ++j) std::invoke(function, i, j);
}

template <class F>
constexpr void each_ordered_pair(int n, F&& function) {
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            if (i != j) std::invoke(function, i, j);
}

template <class Predicate>
constexpr bool all_pairs(int n, Predicate&& predicate) {
    for (int i = 0; i < n; ++i)
        for (int j = i + 1; j < n; ++j)
            if (!std::invoke(predicate, i, j)) return false;
    return true;
}

template <class Predicate>
constexpr bool any_pair(int n, Predicate&& predicate) {
    for (int i = 0; i < n; ++i)
        for (int j = i + 1; j < n; ++j)
            if (std::invoke(predicate, i, j)) return true;
    return false;
}

template <class T>
bool subset_zeta_transform(vector<T>& values) {
    ac_detail::algorithm::require_subset_transform_size(
        values.size(), "subset_zeta_transform");
    for (size_t bit = 1; bit < values.size(); bit <<= 1) {
        for (size_t mask = 0; mask < values.size(); ++mask) {
            if (mask & bit) values[mask] += values[mask ^ bit];
        }
    }
    return true;
}

template <class T>
bool subset_mobius_transform(vector<T>& values) {
    ac_detail::algorithm::require_subset_transform_size(
        values.size(), "subset_mobius_transform");
    for (size_t bit = 1; bit < values.size(); bit <<= 1) {
        for (size_t mask = 0; mask < values.size(); ++mask) {
            if (mask & bit) values[mask] -= values[mask ^ bit];
        }
    }
    return true;
}

template <class T>
bool superset_zeta_transform(vector<T>& values) {
    ac_detail::algorithm::require_subset_transform_size(
        values.size(), "superset_zeta_transform");
    for (size_t bit = 1; bit < values.size(); bit <<= 1) {
        for (size_t mask = 0; mask < values.size(); ++mask) {
            if (!(mask & bit)) values[mask] += values[mask | bit];
        }
    }
    return true;
}

template <class T>
bool superset_mobius_transform(vector<T>& values) {
    ac_detail::algorithm::require_subset_transform_size(
        values.size(), "superset_mobius_transform");
    for (size_t bit = 1; bit < values.size(); bit <<= 1) {
        for (size_t mask = 0; mask < values.size(); ++mask) {
            if (!(mask & bit)) values[mask] -= values[mask | bit];
        }
    }
    return true;
}

template<class T>
T narrow_subset_result(i128 value, const char* operation) {
    if (value < numeric_limits<T>::min() || value > numeric_limits<T>::max())
        throw overflow_error(string(operation) + ": result does not fit the element type");
    return static_cast<T>(value);
}

template<class T, class Transform>
bool checked_integer_subset_transform(vector<T>& input, Transform transform, const char* operation) {
    require_subset_transform_size(input.size(), operation);
    // Each intermediate is a signed sum of distinct original entries.
    vector<i128> values(input.begin(), input.end());
    transform(values);
    for (const auto value : values) (void)narrow_subset_result<T>(value, operation);
    std::copy(values.begin(), values.end(), input.begin());
    return true;
}
}  // namespace ac_detail::algorithm
