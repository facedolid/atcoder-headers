#pragma once
// Library: https://github.com/facedolid/atcoder-headers

#include "ac.hpp"
#include <bit>

namespace ac_detail::algorithm {
struct KumaKSmallestReal {
    double value = 0;
    bool operator<(const KumaKSmallestReal& other) const noexcept { return value < other.value; }
};

// Signed integer in units of 2^-1074. Binary64 uses at most 2098 bits
// at that scale. The queue uses at most 2^31 terms during rebalancing;
// the weighted forest may temporarily combine two paths and one constraint.
class ExactBinary64Sum {
    static_assert(numeric_limits<double>::is_iec559 && sizeof(double) == sizeof(uint64_t)
                  && numeric_limits<double>::digits == 53 && numeric_limits<double>::max_exponent == 1024);
    static constexpr uint64_t implicit_bit = uint64_t{1} << 52;
    using Words = array<uint64_t, 34>;
    Words words_{};

    static bool bit(const Words& words, int index) {
        return (words[index / 64] >> (index % 64)) & 1;
    }

    static bool any_below(const Words& words, int index) {
        const int word = index / 64, offset = index % 64;
        for (int i = 0; i < word; ++i)
            if (words[i] != 0) return true;
        return (words[word] & ((uint64_t{1} << offset) - 1)) != 0;
    }

    void accumulate(double value, bool subtract) {
        const uint64_t bits = bit_cast<uint64_t>(value);
        const int exponent = (bits >> 52) & 0x7ff;
        const int shift = exponent == 0 ? 0 : exponent - 1;
        const uint64_t mantissa = (bits & (implicit_bit - 1)) + (exponent == 0 ? 0 : implicit_bit);
        u128 pending = u128(mantissa) << (shift % 64);
        const bool negative = subtract != (bits >> 63);
        for (size_t i = shift / 64; pending != 0 && i < words_.size(); ++i) {
            const uint64_t low = static_cast<uint64_t>(pending);
            const uint64_t previous = words_[i];
            words_[i] = negative ? previous - low : previous + low;
            const bool carry = negative ? previous < low : words_[i] < previous;
            pending = (pending >> 64) + carry;
        }
    }

    void combine(const ExactBinary64Sum& other, bool subtract) {
        u128 carry = subtract;
        for (size_t i = 0; i < words_.size(); ++i) {
            const auto word = subtract ? ~other.words_[i] : other.words_[i];
            carry += u128(words_[i]) + word;
            words_[i] = static_cast<uint64_t>(carry);
            carry >>= 64;
        }
    }

public:
    ExactBinary64Sum() = default;
    explicit ExactBinary64Sum(double value) {
        assert(std::isfinite(value));
        accumulate(value, false);
    }

    void operator+=(KumaKSmallestReal value) { accumulate(value.value, false); }
    void operator-=(KumaKSmallestReal value) { accumulate(value.value, true); }
    void operator+=(double value) { accumulate(value, false); }

    void operator+=(const ExactBinary64Sum& other) { combine(other, false); }
    void operator-=(const ExactBinary64Sum& other) { combine(other, true); }
    friend ExactBinary64Sum operator-(ExactBinary64Sum left, const ExactBinary64Sum& right) {
        left -= right;
        return left;
    }
    bool operator==(const ExactBinary64Sum&) const = default;
    bool is_negative() const { return words_.back() >> 63; }

    bool operator<(const ExactBinary64Sum& other) const noexcept {
        const bool negative = words_.back() >> 63, other_negative = other.words_.back() >> 63;
        if (negative != other_negative) return negative;
        return std::lexicographical_compare(words_.rbegin(), words_.rend(), other.words_.rbegin(), other.words_.rend());
    }

    double value(const char* overflow_message = "k_smallest_sum: sum does not fit in f64") const {
        auto magnitude = words_;
        const bool negative = (magnitude.back() >> 63) != 0;
        if (negative) {
            bool carry = true;
            for (auto& word : magnitude) {
                word = ~word + carry;
                carry = carry && word == 0;
            }
        }
        int word = static_cast<int>(magnitude.size()) - 1;
        while (word >= 0 && magnitude[word] == 0) --word;
        if (word < 0) return 0;
        const int highest = 64 * word + std::bit_width(magnitude[word]) - 1;
        auto overflow = [overflow_message] {
            throw overflow_error(overflow_message);
        };
        if (highest > 2097) overflow();
        const int shift = max(0, highest - 52);
        uint64_t rounded = 0;
        for (int i = highest; i >= shift; --i)
            rounded = (rounded << 1) | bit(magnitude, i);
        if (highest == 2097 && rounded == 2 * implicit_bit - 1 && any_below(magnitude, shift))
            overflow();
        if (shift > 0 && bit(magnitude, shift - 1)
                && ((rounded & 1) || any_below(magnitude, shift - 1)))
            ++rounded;
        const double result = ldexp(static_cast<double>(rounded), shift - 1074);
        return negative ? -result : result;
    }
};
}  // namespace ac_detail::algorithm
