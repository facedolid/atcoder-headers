#pragma once
// Library: https://github.com/facedolid/atcoder-headers

#include <algorithm>
#include <array>
#include <concepts>
#include <cstddef>
#include <deque>
#include <iterator>
#include <limits>
#include <list>
#include <optional>
#include <stdexcept>
#include <type_traits>
#include <vector>

#ifndef kuma_gen_without_range_slice
#include "kuma_integer_range.hpp"
#endif
#ifndef kuma_gen_without_view_slice
#include "kuma_sequence_views.hpp"
#endif
#ifndef kuma_gen_without_sorted_list_slice
#include "kuma_sorted_list.hpp"
#endif

namespace kuma_rt {

template<class Integer>
__int128 slice_argument(Integer value) {
    if constexpr (std::same_as<Integer, unsigned __int128>) {
        constexpr auto maximum = std::numeric_limits<__int128>::max();
        if (value > static_cast<unsigned __int128>(maximum)) return maximum;
    }
    return static_cast<__int128>(value);
}

template<class Integer>
std::optional<__int128> slice_argument(std::optional<Integer> value) {
    if (!value) return std::nullopt;
    return slice_argument(*value);
}

// Slices always own their result.
struct SliceBounds { __int128 start, stop, step, count; };
inline SliceBounds slice_bounds(__int128 n, std::optional<__int128> first,
                                std::optional<__int128> last, std::optional<__int128> stride) {
    using Wide = __int128;
    // A stride larger than the sequence visits at most one position.
    // Keep strides other than one in the extended-assignment path.
    const Wide limit = std::max<Wide>(2, n + 1);
    const Wide step = std::clamp(stride.value_or(1), -limit, limit);
    if (step == 0) throw std::runtime_error("slice step must not be zero");
    auto normalize = [=](std::optional<__int128> bound, bool is_start) -> Wide {
        if (!bound) return step > 0 ? (is_start ? 0 : n) : (is_start ? n - 1 : -1);
        Wide index = *bound;
        if (index < 0) index += n;
        const Wide low = step > 0 ? 0 : -1;
        const Wide high = step > 0 ? n : n - 1;
        return std::min(std::max(index, low), high);
    };
    const Wide start = normalize(first, true), stop = normalize(last, false);
    const Wide count = step > 0 ? (start < stop ? 1 + (stop - start - 1) / step : 0)
                               : (start > stop ? 1 + (start - stop - 1) / (-step) : 0);
    return {start, stop, step, count};
}

#ifndef kuma_gen_without_range_slice
inline std::vector<long long> range_slice(const Range& values, std::optional<__int128> first,
                                    std::optional<__int128> last, std::optional<__int128> stride) {
    const auto bounds = slice_bounds(sequence_length(values), first, last, stride);
    std::vector<long long> result;
    if (bounds.count > static_cast<__int128>(result.max_size()))
        throw std::length_error("range slice exceeds max_size");
    result.reserve(static_cast<std::size_t>(bounds.count));
    __int128 index = bounds.start;
    for (__int128 remaining = bounds.count; remaining > 0; --remaining, index += bounds.step)
        result.push_back(static_cast<long long>(static_cast<__int128>(values.first) + index * values.step));
    return result;
}
#endif

#ifndef kuma_gen_without_view_slice
template<class Item, class View>
std::vector<Item> slice_view(const View& values, std::optional<__int128> first,
                            std::optional<__int128> last, std::optional<__int128> stride) {
    constexpr __int128 maximum = std::numeric_limits<__int128>::max();
    const bool forward_prefix = last && *last >= 0 && *last < maximum
        && (!first || *first >= 0) && stride.value_or(1) > 0;
    const __int128 limit = forward_prefix ? *last + 1 : maximum;
    const __int128 length = bounded_sequence_length(values, limit);
    if (length == maximum) throw std::length_error("slice: view size out of range");
    const auto bounds = slice_bounds(length, first, last, stride);
    std::vector<Item> result;
    if (bounds.count > static_cast<__int128>(result.max_size()))
        throw std::length_error("slice: result exceeds max_size");
    result.reserve(static_cast<std::size_t>(bounds.count));
    if constexpr (requires { values[std::size_t{}]; }) {
        __int128 index = bounds.start;
        for (__int128 remaining = bounds.count; remaining > 0; --remaining) {
            result.emplace_back(values[static_cast<std::size_t>(index)]);
            if (remaining > 1) index += bounds.step;
        }
    } else {
        // A forward view builds a reverse slice in input order and then reverses the copy.
        const bool reverse = bounds.step < 0;
        if (bounds.count == 0 && length != 0) return result;
        const bool through_end = reverse ? (!first || *first >= length) : (!last || *last > length);
        if (bounds.count == 0 && !through_end) return result;
        const __int128 endpoint = bounds.count == 0 ? 0 : bounds.start + (bounds.count - 1) * bounds.step;
        __int128 next = reverse ? endpoint : bounds.start;
        const __int128 end = through_end ? length : std::max(bounds.start, endpoint) + 1;
        auto position = values.begin();
        const auto sentinel = values.end();
        const auto count = static_cast<std::size_t>(bounds.count);
        for (__int128 i = 0; i < end && position != sentinel; ++i) {
            if (i == next && result.size() < count) {
                result.emplace_back(*position);
                if (result.size() < count) next += reverse ? -bounds.step : bounds.step;
            }
            if (i + 1 < end || through_end) ++position;
        }
        // Strict zip diagnoses a mismatch when traversal reaches its end.
        if (through_end) (void)(position != sentinel);
        if (reverse) std::reverse(result.begin(), result.end());
    }
    return result;
}
#endif

#ifndef kuma_gen_without_slice_copy
template<class C>
C slice(const C& values, std::optional<__int128> first,
        std::optional<__int128> last, std::optional<__int128> stride) {
    using Wide = __int128;
    const auto [start, stop, step, count] = slice_bounds(values.size(), first, last, stride);
    C result;
    result.reserve(static_cast<std::size_t>(count));
    for (Wide index = start; step > 0 ? index < stop : index > stop; index += step)
        result.push_back(values[static_cast<std::size_t>(index)]);
    return result;
}

template<class T, class A>
std::deque<T, A> slice(const std::deque<T, A>& values, std::optional<__int128> first,
                       std::optional<__int128> last, std::optional<__int128> stride) {
    const auto [start, stop, step, count] = slice_bounds(values.size(), first, last, stride);
    std::deque<T, A> result(values.get_allocator());
    for (__int128 index = start; step > 0 ? index < stop : index > stop; index += step)
        result.push_back(values[static_cast<std::size_t>(index)]);
    return result;
}

template<class T, class A>
std::list<T, A> slice(const std::list<T, A>& values, std::optional<__int128> first,
                      std::optional<__int128> last, std::optional<__int128> stride) {
    using Difference = typename std::list<T, A>::difference_type;
    const auto bounds = slice_bounds(values.size(), first, last, stride);
    std::list<T, A> result(values.get_allocator());
    if (bounds.count == 0) return result;
    auto position = std::next(values.begin(), static_cast<Difference>(bounds.start));
    for (__int128 remaining = bounds.count; remaining > 0; --remaining) {
        result.push_back(*position);
        if (remaining > 1) std::advance(position, static_cast<Difference>(bounds.step));
    }
    return result;
}

template<class T, std::size_t N>
std::vector<T> slice(const std::array<T, N>& values, std::optional<__int128> first,
                     std::optional<__int128> last, std::optional<__int128> stride) {
    const auto [start, stop, step, count] = slice_bounds(values.size(), first, last, stride);
    std::vector<T> result;
    result.reserve(static_cast<std::size_t>(count));
    for (__int128 index = start; step > 0 ? index < stop : index > stop; index += step)
        result.push_back(values[static_cast<std::size_t>(index)]);
    return result;
}
#endif

#ifndef kuma_gen_without_sorted_list_slice
template<class T, class K>
std::vector<T> sorted_list_slice(const SortedList<T, K>& values, std::optional<__int128> first,
                                 std::optional<__int128> last, std::optional<__int128> stride) {
    return slice(values.snapshot(), first, last, stride);
}
#endif

#ifndef kuma_gen_without_slice_assignment
// Build a replacement before swapping: overlap and failed copies do not leave
// the target partially modified. Only resizable containers can change length.
template<class C, class R>
void assign_slice(C& values, std::optional<__int128> first, std::optional<__int128> last,
                  std::optional<__int128> stride, R replacement) {
    using Difference = typename C::difference_type;
    const auto [start, stop, step, count] = slice_bounds(values.size(), first, last, stride);
    constexpr bool resizable = requires { values.insert(values.end(), replacement.begin(), replacement.end()); };
    if constexpr (resizable) {
        if (step == 1) {
            const auto final_size = static_cast<__int128>(values.size()) - count + replacement.size();
            if (final_size > values.max_size()) throw std::runtime_error("slice assignment exceeds max_size");
            C result;
            if constexpr (requires { result.reserve(std::size_t{}); })
                result.reserve(static_cast<std::size_t>(final_size));
            const auto begin = std::next(values.begin(), static_cast<Difference>(start));
            const auto end = std::next(begin, static_cast<Difference>(count));
            result.insert(result.end(), values.begin(), begin);
            result.insert(result.end(), replacement.begin(), replacement.end());
            result.insert(result.end(), end, values.end());
            values.swap(result);
            return;
        }
    }
    if (count != static_cast<__int128>(replacement.size()))
        throw std::runtime_error(resizable ? "extended slice assignment length mismatch" : "fixed array slice assignment length mismatch");
    if (count == 0) return;
    C result = values;
    auto position = std::next(result.begin(), static_cast<Difference>(start));
    for (auto item = replacement.begin(); item != replacement.end();) {
        *position = *item;
        if (++item != replacement.end()) std::advance(position, static_cast<Difference>(step));
    }
    values.swap(result);
}
#endif

#ifndef kuma_gen_without_mixed_sequence_adapters
#ifndef kuma_gen_without_mixed_slice
// Braced initialization sequences source and bounds left-to-right. The source
// reference is used only during this full expression, including temporary input.
template<class C>
struct CppSliceRequest {
    const C& values;
    std::optional<long long> first, last, stride;
};
template<class C>
CppSliceRequest(const C&, std::optional<long long>, std::optional<long long>,
                std::optional<long long>) -> CppSliceRequest<C>;

template<class T>
std::optional<long long> cpp_slice_bound(T value) {
    static_assert((std::is_integral_v<T> || std::is_same_v<T, __int128> ||
                   std::is_same_v<T, unsigned __int128>) && !std::is_same_v<T, bool>,
                  "Kuma slice bounds must be integers (not bool)");
    using Limits = std::numeric_limits<long long>;
    // Compare in the original type: even signed __int128 cannot represent
    // every unsigned __int128 bound.
    if constexpr (std::numeric_limits<T>::digits > Limits::digits) {
        if (value > static_cast<T>(Limits::max()))
            throw std::runtime_error("slice bound exceeds signed 64-bit range");
        if constexpr (std::numeric_limits<T>::is_signed) {
            if (value < static_cast<T>(Limits::min()))
                throw std::runtime_error("slice bound exceeds signed 64-bit range");
        }
    }
    return static_cast<long long>(value);
}
template<class C>
auto cpp_sequence_slice(CppSliceRequest<C> request) {
    return slice(request.values, request.first, request.last, request.stride);
}
#ifndef kuma_gen_without_sorted_list_slice
template<class T, class K>
auto cpp_sequence_slice(CppSliceRequest<SortedList<T, K>> request) {
    return sorted_list_slice(request.values, request.first, request.last, request.stride);
}
#endif
#endif
#endif

} // namespace kuma_rt
