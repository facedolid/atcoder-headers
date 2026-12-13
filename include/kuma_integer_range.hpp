#pragma once
// Library: https://github.com/facedolid/atcoder-headers

#include <cstddef>
#include <initializer_list>
#include <limits>
#include <stdexcept>

namespace kuma_rt {
struct Range {
    struct Iterator {
        using difference_type = std::ptrdiff_t;
        long long value = 0, stop = 0, step = 1;
        bool done = true;
        long long operator*() const { return value; }
        Iterator& operator++() {
            const __int128 next = static_cast<__int128>(value) + step;
            done = step > 0 ? next >= stop : next <= stop;
            if (!done) value = static_cast<long long>(next);
            return *this;
        }
        Iterator operator++(int) {
            auto previous = *this;
            ++*this;
            return previous;
        }
        bool operator==(const Iterator& other) const {
            if (done || other.done) return done && other.done;
            return value == other.value && stop == other.stop && step == other.step;
        }
        bool operator!=(const Iterator& other) const { return !(*this == other); }
    };
    long long first, last, step = 1;
    Iterator begin() const { return {first, last, step, step > 0 ? first >= last : first <= last}; }
    Iterator end() const { return {last, last, step, true}; }

    __int128 length() const {
        const __int128 start = first, stop = last, wide_step = step;
        if (wide_step == 0) throw std::runtime_error("range step must not be zero");
        const __int128 distance = wide_step > 0 ? stop - start : start - stop;
        if (distance <= 0) return 0;
        const __int128 stride = wide_step > 0 ? wide_step : -wide_step;
        return (distance - 1) / stride + 1;
    }

    template<class I> bool contains(I value) const {
        if (step == 0) throw std::invalid_argument("range step must not be zero");
        if constexpr (std::numeric_limits<I>::is_signed) {
            if (value < std::numeric_limits<long long>::min() ||
                value > std::numeric_limits<long long>::max()) return false;
        } else {
            if (value > static_cast<unsigned long long>(std::numeric_limits<long long>::max()))
                return false;
        }
        const auto item = static_cast<long long>(value);
        // After the bounds check, unsigned subtraction gives the exact distance.
        using U = unsigned long long;
        if (step > 0) return first <= item && item < last &&
            (U(item) - U(first)) % U(step) == 0;
        return last < item && item <= first &&
            (U(first) - U(item)) % (U(0) - U(step)) == 0;
    }
};

inline Range range(long long begin, long long end, long long step = 1) {
    if (step == 0) throw std::runtime_error("range step must not be zero");
    return {begin, end, step};
}
inline Range range(long long end) { return range(0, end); }

// Braced arguments are evaluated left-to-right, exactly once in mixed code.
inline Range range_args(std::initializer_list<long long> args) {
    auto p = args.begin();
    if (args.size() == 1) return range(p[0]);
    if (args.size() == 2) return range(p[0], p[1]);
    if (args.size() == 3) return range(p[0], p[1], p[2]);
    throw std::runtime_error("range needs one to three arguments");
}

inline __int128 sequence_length(const Range& values) { return values.length(); }
} // namespace kuma_rt
