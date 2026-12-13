#pragma once
// Library: https://github.com/facedolid/atcoder-headers

#include <cmath>
#include <concepts>
#include <cstdint>
#include <stdexcept>

namespace ac_detail::algorithm {
// The signed high word holds the carry and sign above the low 128 bits.
// Queue rebalancing and forest path arithmetic combine O(INT_MAX) terms.
template<class T>
class ExactInt128Sum {
    __uint128_t low_ = 0;
    std::int64_t high_ = 0;

    static int sign_extension(T value) {
        if constexpr (std::same_as<T, __int128_t>) return value < 0 ? -1 : 0;
        return 0;
    }

public:
    ExactInt128Sum() = default;
    explicit ExactInt128Sum(T value) : low_(static_cast<__uint128_t>(value)), high_(sign_extension(value)) {}

    static ExactInt128Sum repeated(T value, std::uint32_t count) {
        // Multiply the low words, then add the original sign extension per copy.
        const __uint128_t bits = static_cast<__uint128_t>(value);
        const __uint128_t low_product = static_cast<std::uint64_t>(bits) * __uint128_t{count};
        const __uint128_t high_product = (bits >> 64) * count + (low_product >> 64);
        ExactInt128Sum result;
        result.low_ = (high_product << 64) | static_cast<std::uint64_t>(low_product);
        result.high_ = static_cast<std::int64_t>(high_product >> 64) + std::int64_t{count} * sign_extension(value);
        return result;
    }

    void operator+=(const ExactInt128Sum& value) {
        const __uint128_t previous = low_;
        low_ += value.low_;
        high_ += value.high_ + (low_ < previous);
    }
    void operator-=(const ExactInt128Sum& value) {
        const __uint128_t previous = low_;
        low_ -= value.low_;
        high_ -= value.high_ + (low_ > previous);
    }
    void operator+=(T value) { *this += ExactInt128Sum{value}; }
    void operator-=(T value) { *this -= ExactInt128Sum{value}; }

    friend ExactInt128Sum operator-(ExactInt128Sum left, const ExactInt128Sum& right) {
        left -= right;
        return left;
    }
    bool operator==(const ExactInt128Sum&) const = default;
    bool is_negative() const { return high_ < 0; }

    long double to_long_double() const {
        const bool negative = is_negative();
        const auto high = static_cast<std::uint64_t>(high_);
        const auto magnitude_high = negative ? std::uint64_t{0} - high - (low_ != 0) : high;
        const auto magnitude_low = negative ? __uint128_t{0} - low_ : low_;
        const long double magnitude = std::ldexp(static_cast<long double>(magnitude_high), 128)
                                      + static_cast<long double>(magnitude_low);
        return negative ? -magnitude : magnitude;
    }

    T value(const char* overflow_message = std::same_as<T, __int128_t> ? "k_smallest_sum: sum does not fit in i128" :
                                                                  "k_smallest_sum: sum does not fit in u128") const {
        const T narrowed = static_cast<T>(low_);
        if (high_ != sign_extension(narrowed))
            throw std::overflow_error(overflow_message);
        return narrowed;
    }
};
}  // namespace ac_detail::algorithm
