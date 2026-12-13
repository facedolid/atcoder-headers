#pragma once
// Library: https://github.com/facedolid/atcoder-headers

#include <algorithm>
#include <array>
#include <cstddef>
#include <iterator>
#include <limits>
#include <optional>
#include <stdexcept>
#include <tuple>
#include <utility>
#include <vector>

namespace kuma_rt {
struct Range;

// Exact metadata checks for eager adapters before an allocation-free reduction.
// Wide arithmetic covers the entire signed-i64 range, including LL_MIN starts.
template<class C> __int128 sequence_length(const C& values) { return values.size(); }

// A caller with a capacity limit only needs exact lengths below that limit.
template<class C>
__int128 bounded_sequence_length(const C& values, __int128 limit) {
    return std::min(sequence_length(values), limit);
}

#ifndef kuma_gen_without_enumerate_view
template<class Item, class C>
struct EnumerateView {
    using value_type = std::tuple<long long, Item>;
    C values;
    long long start;
    struct Sentinel {};
    struct Iterator {
        using difference_type = std::ptrdiff_t;
        decltype(std::declval<const C&>().begin()) it;
        decltype(std::declval<const C&>().end()) end;
        long long index;
        bool index_overflow = false;
        auto operator*() const {
            // An enclosing zip may advance to a row it never reads.
            if (index_overflow) throw std::runtime_error("enumerate index overflows i64");
            return std::tuple<long long, decltype(*it)>{index, *it};
        }
        Iterator& operator++() {
            ++it;
            if (it != end) {
                if (index == std::numeric_limits<long long>::max()) index_overflow = true;
                else ++index;
            }
            return *this;
        }
        void operator++(int) { ++*this; }
        bool operator!=(Sentinel) const { return it != end; }
        bool operator==(Sentinel sentinel) const { return !operator!=(sentinel); }
        friend bool operator==(Sentinel sentinel, const Iterator& it) { return it.operator==(sentinel); }
        friend bool operator!=(Sentinel sentinel, const Iterator& it) { return it.operator!=(sentinel); }
    };
    Iterator begin() const { return {values.begin(), values.end(), start}; }
    Sentinel end() const { return {}; }
};

template<class Item, class C>
__int128 bounded_sequence_length(const EnumerateView<Item, C>& view, __int128 limit) {
    return bounded_sequence_length(view.values, limit);
}
#endif

#ifndef kuma_gen_without_zip_view
template<class Item, class... Cs>
struct ZipView {
    using value_type = Item;
    bool strict;
    std::tuple<Cs...> values;
    ZipView(bool check, Cs... inputs) : strict(check), values(std::move(inputs)...) {}
    struct Sentinel {};
    struct Iterator {
        using difference_type = std::ptrdiff_t;
        bool strict;
        std::tuple<decltype(std::declval<const Cs&>().begin())...> iterators;
        std::tuple<decltype(std::declval<const Cs&>().end())...> ends;
        auto operator*() const {
            return [&]<std::size_t... I>(std::index_sequence<I...>) {
                return std::tuple<decltype(*std::get<I>(iterators))...>{(*std::get<I>(iterators))...};
            }(std::index_sequence_for<Cs...>{});
        }
        Iterator& operator++() {
            std::apply([](auto&... it) { (++it, ...); }, iterators);
            return *this;
        }
        void operator++(int) { ++*this; }
        bool operator!=(Sentinel) const {
            return [&]<std::size_t... I>(std::index_sequence<I...>) {
                const bool all = ((std::get<I>(iterators) != std::get<I>(ends)) && ...);
                if (!all && strict && ((std::get<I>(iterators) != std::get<I>(ends)) || ...))
                    throw std::runtime_error("zip strict: input lengths differ");
                return all;
            }(std::index_sequence_for<Cs...>{});
        }
        bool operator==(Sentinel sentinel) const { return !operator!=(sentinel); }
        friend bool operator==(Sentinel sentinel, const Iterator& it) { return it.operator==(sentinel); }
        friend bool operator!=(Sentinel sentinel, const Iterator& it) { return it.operator!=(sentinel); }
    };
    Iterator begin() const {
        return std::apply([&](const auto&... inputs) {
            return Iterator{strict, std::tuple{inputs.begin()...}, std::tuple{inputs.end()...}};
        }, values);
    }
    Sentinel end() const { return {}; }
};

template<class Item, class... Cs>
__int128 bounded_sequence_length(const ZipView<Item, Cs...>& view, __int128 limit) {
    // Keep strict mismatch checks at traversal time, including when an outer view stops early.
    return std::apply([&](const auto&... values) {
        return std::min({bounded_sequence_length(values, limit)...});
    }, view.values);
}
#endif

#ifndef kuma_gen_without_product_view
template<class Item, class... Cs>
struct ProductView {
    using value_type = Item;
    std::tuple<Cs...> inputs;

    explicit ProductView(Cs... values) : inputs(std::move(values)...) {}

    struct Sentinel {};
    struct Iterator {
        using difference_type = std::ptrdiff_t;
        using Positions = std::tuple<decltype(std::begin(std::declval<const Cs&>()))...>;
        using Ends = std::tuple<decltype(std::end(std::declval<const Cs&>()))...>;
        Positions begins, current;
        Ends ends;
        bool done;

        Item operator*() const {
            return std::apply([](const auto&... position) { return Item{*position...}; }, current);
        }

        template<std::size_t N>
        void advance() {
            auto& position = std::get<N - 1>(current);
            if (++position != std::get<N - 1>(ends)) return;
            if constexpr (N > 1) {
                position = std::get<N - 1>(begins);
                advance<N - 1>();
            } else {
                done = true;
            }
        }

        Iterator& operator++() {
            if constexpr (sizeof...(Cs) == 0) done = true;
            else advance<sizeof...(Cs)>();
            return *this;
        }
        void operator++(int) { ++*this; }
        bool operator==(Sentinel) const { return done; }
    };

    Iterator begin() const {
        return std::apply([](const auto&... values) {
            auto begins = std::tuple{std::begin(values)...};
            auto ends = std::tuple{std::end(values)...};
            const bool empty = [&]<std::size_t... I>(std::index_sequence<I...>) {
                return ((std::get<I>(begins) == std::get<I>(ends)) || ...);
            }(std::index_sequence_for<Cs...>{});
            return Iterator{begins, begins, std::move(ends), empty};
        }, inputs);
    }
    Sentinel end() const { return {}; }
};

template<class Item, class... Cs>
__int128 bounded_sequence_length(const ProductView<Item, Cs...>& view, __int128 limit) {
    return std::apply([&](const auto&... values) {
        __int128 size = 1;
        for (auto length : std::array<__int128, sizeof...(Cs)>{bounded_sequence_length(values, limit)...}) {
            if (length == 0) return static_cast<__int128>(0);
            size = length > limit / size ? limit : size * length;
        }
        return size;
    }, view.inputs);
}
#endif

#ifndef kuma_gen_without_enumerate_start
template<class I>
long long checked_enumerate_start(I start) {
    using Limits = std::numeric_limits<long long>;
    if constexpr (std::numeric_limits<I>::is_signed) {
        const auto wide = static_cast<__int128>(start);
        if (wide < Limits::min() || wide > Limits::max())
            throw std::runtime_error("enumerate start exceeds signed 64-bit range");
    } else if (static_cast<unsigned __int128>(start) > static_cast<unsigned __int128>(Limits::max())) {
        throw std::runtime_error("enumerate start exceeds signed 64-bit range");
    }
    return static_cast<long long>(start);
}
#endif

#ifndef kuma_gen_without_eager_enumerate
template<class Item, class C>
auto enumerate(const C& values, long long start) {
    std::vector<std::tuple<long long, Item>> result;
    auto it = std::begin(values);
    const auto end = std::end(values);
    long long index = start;
    while (it != end) {
        result.emplace_back(index, *it);
        ++it;
        if (it != end) {
            if (index == std::numeric_limits<long long>::max()) throw std::runtime_error("enumerate index overflows i64");
            ++index;
        }
    }
    return result;
}
#endif

#ifndef kuma_gen_without_eager_zip
template<class Item, class... Cs>
auto zip(bool strict, const Cs&... values) {
    std::vector<Item> result;
    auto iterators = std::tuple{std::begin(values)...};
    auto ends = std::tuple{std::end(values)...};
    [&]<std::size_t... I>(std::index_sequence<I...>) {
        while (((std::get<I>(iterators) != std::get<I>(ends)) && ...)) {
            result.emplace_back((*std::get<I>(iterators))...);
            (++std::get<I>(iterators), ...);
        }
        if (strict && ((std::get<I>(iterators) != std::get<I>(ends)) || ...))
            throw std::runtime_error("zip strict: input lengths differ");
    }(std::index_sequence_for<Cs...>{});
    return result;
}
#endif

#ifndef kuma_gen_without_zip_longest
template<class T, class U, class L, class R>
auto zip_longest(const L& left, const R& right) {
    std::vector<std::pair<std::optional<T>, std::optional<U>>> result;
    const auto check_length = [&result]<class C>(const C& input) {
        if constexpr (std::is_same_v<C, Range> || requires { input.size(); }) {
            if (sequence_length(input) > static_cast<__int128>(result.max_size()))
                throw std::length_error("zip_longest: result is too large");
        }
    };
    check_length(left);
    check_length(right);

    auto i = std::begin(left);
    auto j = std::begin(right);
    const auto left_end = std::end(left);
    const auto right_end = std::end(right);
    while (i != left_end || j != right_end) {
        auto& row = result.emplace_back();
        if (i != left_end) {
            row.first.emplace(*i);
            ++i;
        }
        if (j != right_end) {
            row.second.emplace(*j);
            ++j;
        }
    }
    return result;
}
#endif

} // namespace kuma_rt
