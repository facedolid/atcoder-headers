#pragma once
// Library: https://github.com/facedolid/atcoder-headers
// Kuma generated-code support for GNU C++23.
// Keep this header in sync with the code emitted by tools/kuma/compiler.py.
#ifndef AC_NO_PRINT_MACROS
#define AC_NO_PRINT_MACROS
#endif
#include "ac.hpp"
#include "kuma_associative_input.hpp"
#include "kuma_heap_batch.hpp"
#include "kuma_heap_order.hpp"
#include "kuma_integral_cast.hpp"
#include "kuma_integer_range.hpp"
#include "kuma_linear_container_input.hpp"
#include "kuma_sequence_views.hpp"
#include "kuma_setpq.hpp"
#include "kuma_sorted_list.hpp"
#include "kuma_slice.hpp"
#include "kuma_windows.hpp"
#ifdef kuma_gen_check_unsigned_input
#include "kuma_unsigned_input.hpp"
#endif
#ifdef kuma_gen_check_ld_input
#include "kuma_ld_input.hpp"
#endif
#include <bit>
#include <cmath>
#include <concepts>
#include <cstdint>
#include <exception>
#include <functional>
#include <iterator>
#include <memory>
#include <optional>
#include <random>
#include <ranges>
#include <span>
#include <string_view>
#include <utility>
// The mixed reference-binding checks also work when Point is not included.
template<class T, std::size_t N> struct Point;

#ifdef kuma_gen_struct_format
#include "kuma_struct_format.hpp"
#endif

namespace kuma_rt {
// The adaptor operators compare the underlying container. Inspect that same
// sequence without popping or copying the adaptor.
template<class Adaptor>
const auto& adaptor_contents(const Adaptor& value) {
    struct Access : Adaptor {
        static constexpr auto member() { return &Access::c; }
    };
    return value.*(Access::member());
}

// These helpers deliberately do not change the raw ACL overloads.
template<class Acl = void>
inline std::vector<int> (suffix_array_bytes)(const std::string& text) {
#ifdef AC_HAS_ACL
    // ACL's SA-IS allocates an index map of size n + 1 using int arithmetic.
    if (text.size() >= static_cast<std::size_t>(std::numeric_limits<int>::max()))
        throw std::length_error("suffix_array_bytes: input too large");
    std::vector<int> bytes;
    bytes.reserve(text.size());
    for (unsigned char byte : text) bytes.push_back(byte);
    return atcoder::suffix_array(bytes, 255);
#else
    static_assert(!std::is_same_v<Acl, Acl>, "Kuma suffix_array_bytes requires AtCoder Library (ACL)");
    return {};
#endif
}

template<class Acl = void>
inline std::vector<int> (z_algorithm_bytes)(const std::string& text) {
#ifdef AC_HAS_ACL
    if (text.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()))
        throw std::length_error("z_algorithm_bytes: input too large");
    // Z only checks equality, so signed and unsigned bytes give the same matches.
    return atcoder::z_algorithm(text);
#else
    static_assert(!std::is_same_v<Acl, Acl>, "Kuma z_algorithm_bytes requires AtCoder Library (ACL)");
    return {};
#endif
}

template<class Acl = void>
inline std::vector<int> (lcp_array_bytes)(const std::string& text, const std::vector<int>& suffixes) {
#ifdef AC_HAS_ACL
    if (text.size() >= static_cast<std::size_t>(std::numeric_limits<int>::max()))
        throw std::length_error("lcp_array_bytes: input too large");
    if (suffixes.size() != text.size())
        throw std::invalid_argument("lcp_array_bytes: suffix array size differs from string length");
    if (text.empty()) return {};
    const int n = static_cast<int>(text.size());
    {
        std::vector<int> rank(n, -1);
        for (int i = 0; i < n; ++i) {
            const int offset = suffixes[i];
            if (offset < 0 || offset >= n || rank[offset] != -1)
                throw std::invalid_argument("lcp_array_bytes: suffix array must be a permutation of byte offsets");
            rank[offset] = i;
        }
        // After the first byte ties, lexicographic order is the order of the
        // shorter suffixes. Their ranks must agree with every adjacent pair.
        const auto key = [&](int i) {
            return std::pair{static_cast<unsigned char>(text[i]), i + 1 < n ? rank[i + 1] : -1};
        };
        for (int i = 1; i < n; ++i)
            if (!(key(suffixes[i - 1]) < key(suffixes[i])))
                throw std::invalid_argument("lcp_array_bytes: suffix array is not sorted for this string");
    }
    // ACL compares bytes only for equality and does not need unsigned rank values.
    return atcoder::lcp_array(text, suffixes);
#else
    static_assert(!std::is_same_v<Acl, Acl>, "Kuma lcp_array_bytes requires AtCoder Library (ACL)");
    return {};
#endif
}

template<class I>
int checked_suffix_upper(I upper) {
    if (upper < 0 || upper >= std::numeric_limits<int>::max())
        throw std::out_of_range("suffix_array: upper must be in [0, INT_MAX)");
    return static_cast<int>(upper);
}

// Keep the entry points used by existing generated Kuma code.
template<class T>
std::vector<int> suffix_array_ints(const std::vector<T>& values, std::optional<long long> upper = std::nullopt) {
#ifdef AC_HAS_ACL
    if (values.size() >= static_cast<std::size_t>(std::numeric_limits<int>::max()))
        throw std::length_error("suffix_array: input too large");
    if (upper) {
        if constexpr ((std::integral<T> && !std::same_as<T, bool> && !std::same_as<T, char>)
                      || std::same_as<T, ::i128> || std::same_as<T, ::u128>) {
            const auto bound = checked_suffix_upper(*upper);
            for (const auto value : values) {
                if (value < 0 || value > bound)
                    throw std::out_of_range("suffix_array: element must be in [0, upper]");
            }
            if constexpr (std::same_as<T, int>) return ::atcoder::suffix_array(values, bound);
            else return ::atcoder::suffix_array(std::vector<int>(values.begin(), values.end()), bound);
        } else {
            throw std::invalid_argument("suffix_array: upper requires an integer array");
        }
    }
    if constexpr (std::same_as<T, char>) {
        const std::vector<unsigned char> bytes(values.begin(), values.end());
        return ::atcoder::suffix_array(bytes);
    } else {
        return ::atcoder::suffix_array(values);
    }
#else
    static_assert(!std::is_same_v<T, T>, "Kuma suffix_array requires AtCoder Library (ACL)");
    return {};
#endif
}

template<class T>
std::vector<int> z_algorithm_ints(const std::vector<T>& values) {
#ifdef AC_HAS_ACL
    if (values.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()))
        throw std::length_error("z_algorithm: input too large");
    return ::atcoder::z_algorithm(values);
#else
    static_assert(!std::is_same_v<T, T>, "Kuma z_algorithm requires AtCoder Library (ACL)");
    return {};
#endif
}

template<class T>
std::vector<int> lcp_array_ints(const std::vector<T>& values, const std::vector<int>& suffixes) {
#ifdef AC_HAS_ACL
    if (values.size() >= static_cast<std::size_t>(std::numeric_limits<int>::max()))
        throw std::length_error("lcp_array: input too large");
    if (suffixes.size() != values.size())
        throw std::invalid_argument("lcp_array: suffix array size differs from input length");
    if (values.empty()) return {};
    const int size = static_cast<int>(values.size());
    {
        std::vector<int> ranks(size, -1);
        for (int index = 0; index < size; ++index) {
            const int offset = suffixes[index];
            if (offset < 0 || offset >= size || ranks[offset] != -1)
                throw std::invalid_argument("lcp_array: suffix array must be a permutation of input offsets");
            ranks[offset] = index;
        }
        const auto tail_rank = [&](int offset) {
            return offset + 1 < size ? ranks[offset + 1] : -1;
        };
        const auto ordered = [&](int left, int right) {
            if (values[left] == values[right]) return tail_rank(left) < tail_rank(right);
            if constexpr (std::same_as<T, char>)
                return static_cast<unsigned char>(values[left]) < static_cast<unsigned char>(values[right]);
            else
                return values[left] < values[right];
        };
        for (int index = 1; index < size; ++index)
            if (!ordered(suffixes[index - 1], suffixes[index]))
                throw std::invalid_argument("lcp_array: suffix array is not sorted for this input");
    }
    return ::atcoder::lcp_array(values, suffixes);
#else
    static_assert(!std::is_same_v<T, T>, "Kuma lcp_array requires AtCoder Library (ACL)");
    return {};
#endif
}

template<class A, class B>
    requires (std::numeric_limits<A>::is_integer && std::numeric_limits<B>::is_integer
              && !std::same_as<A, bool> && !std::same_as<B, bool>)
inline std::vector<long long> checked_convolution_ll(const std::vector<A>& a, const std::vector<B>& b) {
#ifdef AC_HAS_ACL
    if (a.empty() || b.empty()) return {};
    constexpr std::size_t max_length = std::size_t{1} << 24;
    if (a.size() > max_length || b.size() > max_length + 1 - a.size())
        throw std::length_error("convolution_ll: output length must be at most 2^24");

    using Wide = unsigned __int128;
    using U64 = unsigned long long;
    constexpr U64 limit = std::numeric_limits<long long>::max();
    const auto is_negative = [](auto value) {
        if constexpr (std::numeric_limits<decltype(value)>::is_signed) return value < 0;
        else return false;
    };
    const auto magnitude = [&](auto value) {
        const Wide bits = static_cast<Wide>(value);
        return is_negative(value) ? Wide{0} - bits : bits;
    };
    const auto magnitudes = [&](const auto& values) {
        constexpr Wide cap = static_cast<Wide>(limit) + 1;
        Wide sum = 0, maximum = 0;
        for (auto x : values) {
            const Wide absolute = magnitude(x);
            sum = std::min(cap, sum + std::min(cap, absolute));
            maximum = std::max(maximum, absolute);
        }
        return std::pair{sum, maximum};
    };
    const auto [sum_a, max_a] = magnitudes(a);
    const auto [sum_b, max_b] = magnitudes(b);
    if (max_a == 0 || max_b == 0) return std::vector<long long>(a.size() + b.size() - 1, 0);
    // Both sum(A)*max(B) and sum(B)*max(A) bound each coefficient's magnitude.
    // Divide before comparing so the bound itself cannot overflow.
    if (sum_a > limit / max_b && sum_b > limit / max_a) {
        // Each digit product contributes less than 2^32. At most 2^23
        // inputs overlap per coefficient and at most eight products share
        // one digit position, so each digit sum and its carry fit in i64.
        constexpr int digit_bits = 16, result_digits = 4;
        constexpr long long base = 1LL << digit_bits;
        constexpr U64 mask = base - 1;
        const auto digit_count = [](Wide maximum) {
            int count = 0;
            for (; maximum != 0; maximum >>= digit_bits) ++count;
            return count;
        };
        const auto digit_values = [&](const auto& values, int shift) {
            std::vector<long long> part;
            part.reserve(values.size());
            for (auto value : values) {
                const auto digit = static_cast<long long>((magnitude(value) >> shift) & mask);
                part.push_back(is_negative(value) ? -digit : digit);
            }
            return part;
        };
        const auto length = a.size() + b.size() - 1;
        std::vector<long long> coefficients(length), carry(length);
        const auto overflow = [] {
            throw std::overflow_error("convolution_ll: coefficient does not fit in i64");
        };
        const int digits_a = digit_count(max_a), digits_b = digit_count(max_b);
        const int places = std::max(result_digits, digits_a + digits_b - 1);
        for (int place = 0; place < places; ++place) {
            for (int i = std::max(0, place - digits_b + 1); i <= std::min(place, digits_a - 1); ++i) {
                const int a_shift = i * digit_bits, b_shift = (place - i) * digit_bits;
                const auto part = ::atcoder::convolution_ll(digit_values(a, a_shift), digit_values(b, b_shift));
                for (std::size_t j = 0; j < length; ++j) carry[j] += part[j];
            }
            for (std::size_t j = 0; j < length; ++j) {
                const U64 digit = static_cast<U64>(carry[j]) & mask;
                carry[j] = (carry[j] - static_cast<long long>(digit)) / base;
                if (place < result_digits) {
                    const U64 low = std::bit_cast<U64>(coefficients[j]) | (digit << (digit_bits * place));
                    coefficients[j] = std::bit_cast<long long>(low);
                } else if (digit != (coefficients[j] < 0 ? mask : 0)) {
                    overflow();
                }
            }
        }
        for (std::size_t j = 0; j < length; ++j)
            if (carry[j] != (coefficients[j] < 0 ? -1 : 0)) overflow();
        return coefficients;
    }

    const auto coefficients = []<class T>(const std::vector<T>& values) -> decltype(auto) {
        if constexpr (std::same_as<T, long long>) return (values);
        else return std::vector<long long>(values.begin(), values.end());
    };
    return ::atcoder::convolution_ll(coefficients(a), coefficients(b));
#else
    static_assert(!std::is_same_v<A, A>, "Kuma convolution_ll requires AtCoder Library (ACL)");
    return {};
#endif
}

template<class Integer>
long long check_convolution_modulus(Integer modulus) {
    if (modulus <= 0 || modulus > std::numeric_limits<int>::max())
        throw std::out_of_range("convolution_mod: modulus must be a positive i32");
    return static_cast<long long>(modulus);
}

template<unsigned Mod>
constexpr std::size_t convolution_mod_ntt_limit() {
#ifdef AC_HAS_ACL
    if constexpr (Mod >= 2 && Mod <= 2'000'000'000 && atcoder::internal::is_prime<Mod>)
        return std::size_t{1} << std::countr_zero(Mod - 1);
#endif
    return 0;
}

template<unsigned Mod>
constexpr std::size_t convolution_mod_sequence_limit =
    std::max(std::size_t{1} << 24, convolution_mod_ntt_limit<Mod>());

#ifdef AC_HAS_ACL
inline bool convolution_length_fits(std::size_t left, std::size_t right, std::size_t limit) {
    return left <= limit && right <= limit + 1 - left;
}

template<class A, class B>
std::vector<long long> convolution_mod_crt(const std::vector<A>& left, const std::vector<B>& right,
                                           long long modulus) {
    check_convolution_modulus(modulus);
    if (left.empty() || right.empty()) return {};
    constexpr std::size_t limit = std::size_t{1} << 24;
    if (!convolution_length_fits(left.size(), right.size(), limit))
        throw std::length_error("convolution_mod: output length exceeds 2^24 for this modulus");
    const auto length = left.size() + right.size() - 1;
    if (modulus == 1) return std::vector<long long>(length);
    const auto residues = [modulus]<class T>(const std::vector<T>& values) {
        std::vector<int> result;
        result.reserve(values.size());
        for (const auto& value : values) {
            if constexpr (std::integral<T>) {
                const auto remainder = static_cast<long long>(value) % modulus;
                result.push_back(static_cast<int>(remainder < 0 ? remainder + modulus : remainder));
            } else result.push_back(value.val());
        }
        return result;
    };
    const auto a = residues(left), b = residues(right);
    std::vector<long long> result(length);
    if (std::min(a.size(), b.size()) <= 60) {
        for (std::size_t i = 0; i < a.size(); ++i)
            for (std::size_t j = 0; j < b.size(); ++j)
                result[i + j] = (result[i + j] + 1LL * a[i] * b[j]) % modulus;
        return result;
    }

    constexpr long long p = 754974721, q = 167772161, r = 469762049;
    constexpr long long pq = p * q;
    // At most 2^23 summands, each the product of two residues below 2^31.
    static_assert(static_cast<__int128>(pq) * r > (static_cast<__int128>(1) << 85));
    constexpr auto inv_p = atcoder::internal::inv_gcd(p, q).second;
    constexpr auto inv_pq = atcoder::internal::inv_gcd(pq, r).second;
    const auto x = atcoder::convolution<p>(a, b);
    const auto y = atcoder::convolution<q>(a, b);
    const auto z = atcoder::convolution<r>(a, b);
    for (std::size_t i = 0; i < length; ++i) {
        const auto low = x[i] + p * (((y[i] + q - x[i] % q) * inv_p) % q);
        const auto high = ((z[i] + r - low % r) * inv_pq) % r;
        result[i] = static_cast<long long>((low + static_cast<__int128>(pq) * high) % modulus);
    }
    return result;
}
#endif

template<class A, class B>
std::vector<long long> checked_convolution_mod_runtime(const std::vector<A>& left,
                                                       const std::vector<B>& right, long long modulus) {
#ifdef AC_HAS_ACL
    return convolution_mod_crt(left, right, modulus);
#else
    static_assert(!std::is_same_v<A, A>, "Kuma convolution_mod requires AtCoder Library (ACL)");
    return {};
#endif
}

template<unsigned Mod, class A, class B>
std::vector<long long> checked_convolution_mod(const std::vector<A>& left, const std::vector<B>& right) {
#ifdef AC_HAS_ACL
    if (left.empty() || right.empty()) return {};
    if constexpr (constexpr auto limit = convolution_mod_ntt_limit<Mod>(); limit != 0) {
        if (convolution_length_fits(left.size(), right.size(), limit)) {
            const auto as_i64 = []<class T>(const std::vector<T>& values) -> decltype(auto) {
                if constexpr (std::same_as<T, long long>) return (values);
                else return std::vector<long long>(values.begin(), values.end());
            };
            return ::atcoder::convolution<Mod>(as_i64(left), as_i64(right));
        }
    }
    return convolution_mod_crt(left, right, Mod);
#else
    static_assert(Mod == 0, "Kuma convolution_mod requires AtCoder Library (ACL)");
    return {};
#endif
}

template<class Mint>
std::vector<Mint> checked_convolution_mod_mint(const std::vector<Mint>& left,
                                               const std::vector<Mint>& right) {
#ifdef AC_HAS_ACL
    if (left.empty() || right.empty()) return {};
    if constexpr (atcoder::internal::is_static_modint<Mint>::value) {
        constexpr unsigned modulus = Mint::mod();
        if constexpr (constexpr auto limit = convolution_mod_ntt_limit<modulus>(); limit != 0) {
            if (convolution_length_fits(left.size(), right.size(), limit))
                return ::atcoder::convolution(left, right);
        }
    }
    const auto residues = convolution_mod_crt(left, right, Mint{}.mod());
    std::vector<Mint> result;
    result.reserve(residues.size());
    for (auto value : residues) result.emplace_back(value);
    return result;
#else
    static_assert(!std::is_same_v<Mint, Mint>, "Kuma convolution_mod requires AtCoder Library (ACL)");
    return {};
#endif
}

template<class Mint>
std::vector<Mint> checked_convolution998_mint(const std::vector<Mint>& left,
                                              const std::vector<Mint>& right) {
#ifdef AC_HAS_ACL
    if (left.empty() || right.empty()) return {};
    constexpr std::size_t limit = std::size_t{1} << 23;
    if (left.size() > limit || right.size() > limit + 1 - left.size())
        throw std::length_error("convolution998: output length must be at most 2^23");
    return ::atcoder::convolution(left, right);
#else
    static_assert(!std::is_same_v<Mint, Mint>, "Kuma convolution998 requires AtCoder Library (ACL)");
    return {};
#endif
}

template<class R, class M>
std::size_t checked_crt_size(const R& residues, const M& moduli);

template<class R, class M>
inline std::pair<long long, long long> checked_crt(const R& residues, const M& moduli) {
#ifdef AC_HAS_ACL
    const auto size = checked_crt_size(residues, moduli);
    long long period = 1;
    for (long long modulus : moduli) {
        if (modulus <= 0) throw std::invalid_argument("crt: moduli must be positive");
        const long long factor = modulus / std::gcd(period, modulus);
        if (period > std::numeric_limits<long long>::max() / factor)
            throw std::overflow_error("crt: least common multiple does not fit in i64");
        period *= factor;
    }
    const auto as_i64 = [size](const auto& values) -> decltype(auto) {
        if constexpr (std::same_as<std::remove_cvref_t<decltype(values)>, std::vector<long long>>) {
            return (values);
        } else {
            std::vector<long long> converted;
            converted.reserve(size);
            for (const auto value : values) converted.push_back(value);
            return converted;
        }
    };
    return ::atcoder::crt(as_i64(residues), as_i64(moduli));
#else
    static_assert(!std::is_same_v<R, R>, "Kuma crt requires AtCoder Library (ACL)");
    return {};
#endif
}

#ifdef AC_HAS_ACL
class CheckedSccGraph {
    int vertices_;
    int edges_ = 0;
    mutable atcoder::scc_graph graph_;

    static int checked_vertices(long long count) {
        if (count < 0 || count >= std::numeric_limits<int>::max())
            throw std::length_error("scc_graph: invalid vertex count");
        return static_cast<int>(count);
    }

public:
    explicit CheckedSccGraph(long long count) : vertices_(checked_vertices(count)), graph_(vertices_) {}

    int size() const { return vertices_; }

    void add_edge(long long from, long long to) {
        if (from < 0 || from >= vertices_ || to < 0 || to >= vertices_)
            throw std::out_of_range("scc_graph: invalid vertex");
        if (edges_ == std::numeric_limits<int>::max())
            throw std::length_error("scc_graph: too many edges");
        graph_.add_edge(static_cast<int>(from), static_cast<int>(to));
        ++edges_;
    }

    std::vector<std::vector<int>> scc() const { return graph_.scc(); }
};

class CheckedTwoSat {
    int variables_;
    mutable atcoder::two_sat solver_;  // The read-only ACL answer() is not const-qualified.
    int clauses_ = 0;
    bool answer_ready_ = false;
    bool intact_ = true;

    static int checked_size(long long n) {
        // The ACL implication graph has 2*n vertices and a CSR start array of size 2*n+1.
        if (n < 0 || n > (std::numeric_limits<int>::max() - 1) / 2)
            throw std::out_of_range("two_sat: invalid variable count");
        return static_cast<int>(n);
    }
    void require_intact() const {
        if (!intact_) throw std::logic_error("two_sat: previous clause insertion failed");
    }

public:
    explicit CheckedTwoSat(long long n) : variables_(checked_size(n)), solver_(variables_) {}
    void add_clause(long long i, bool f, long long j, bool g) {
        require_intact();
        if (i < 0 || i >= variables_ || j < 0 || j >= variables_)
            throw std::out_of_range("two_sat: variable index out of range");
        // Each clause creates two edges, counted by int CSR offsets.
        if (clauses_ == std::numeric_limits<int>::max() / 2)
            throw std::length_error("two_sat: too many clauses");
        answer_ready_ = false;
        intact_ = false;  // An allocation error can interrupt ACL after only one of two edge insertions.
        solver_.add_clause(static_cast<int>(i), f, static_cast<int>(j), g);
        ++clauses_;
        intact_ = true;
    }
    bool satisfiable() {
        require_intact();
        answer_ready_ = false;
        return answer_ready_ = solver_.satisfiable();
    }
    std::vector<bool> answer() const {
        if (!answer_ready_) throw std::logic_error("two_sat: answer requires a current satisfiable result");
        return solver_.answer();
    }
};
#endif

template<bool Difference, class T>
T checked_prefix_value(const T& lhs, const T& rhs) {
    if constexpr (::ac_detail::prefix_sum::tuple_like_v<T>) {
        return [&]<std::size_t... I>(std::index_sequence<I...>) {
            return T{checked_prefix_value<Difference>(std::get<I>(lhs), std::get<I>(rhs))...};
        }(std::make_index_sequence<std::tuple_size_v<T>>{});
    } else if constexpr (std::integral<T> || std::same_as<T, i128> || std::same_as<T, u128>) {
        T result;
        const bool overflow = Difference ? __builtin_sub_overflow(lhs, rhs, &result)
                                         : __builtin_add_overflow(lhs, rhs, &result);
        if (overflow) throw std::overflow_error(Difference ? "range_sum: result does not fit the element type"
                                                          : "prefix_sum: result does not fit the element type");
        return result;
    } else if constexpr (Difference) {
        return lhs - rhs;
    } else {
        return lhs + rhs;
    }
}

template<class T>
T checked_prefix_tuple_difference(const T& hi, const T& lo) {
    return checked_prefix_value<true>(hi, lo);
}

template<class T>
constexpr bool wide_prefix_integer = std::same_as<T, i128> || std::same_as<T, u128>;

template<class T>
using PrefixTotal = std::conditional_t<wide_prefix_integer<T>, ::ac_detail::algorithm::ExactInt128Sum<T>, i128>;

template<class T>
T prefix_result(const PrefixTotal<T>& value, const char* error) {
    if constexpr (wide_prefix_integer<T>) {
        return value.value(error);
    } else {
        if (value < std::numeric_limits<T>::min() || value > std::numeric_limits<T>::max())
            throw std::overflow_error(error);
        return static_cast<T>(value);
    }
}

template<class T>
std::vector<std::vector<T>> checked_prefix_sum2d(const std::vector<std::vector<T>>& grid) {
    const auto height = grid.size(), width = grid.empty() ? std::size_t{0} : grid.front().size();
    for (const auto& row : grid)
        if (row.size() != width) throw std::invalid_argument("prefix_sum2d: rows must have equal length");
    if constexpr (!::ac_detail::nested_sum::kuma_integer<T>) {
        return ::prefix_sum2d(grid);
    } else {
        std::vector<std::vector<T>> result(height + 1, std::vector<T>(width + 1));
        for (std::size_t r = 0; r < height; ++r) {
            PrefixTotal<T> row{};
            for (std::size_t c = 0; c < width; ++c) {
                row += grid[r][c];
                auto total = PrefixTotal<T>(result[r][c + 1]);
                total += row;
                result[r + 1][c + 1] = prefix_result<T>(total, "prefix_sum2d: result does not fit the element type");
            }
        }
        return result;
    }
}

template<class I>
ll checked_prefix_endpoint(I value, bool advance = false) {
    constexpr auto message = "range_sum: endpoint does not fit in long long";
    if (value > std::numeric_limits<ll>::max() - advance)
        throw std::overflow_error(message);
    if constexpr (std::numeric_limits<I>::is_signed) {
        if (static_cast<i128>(value) < static_cast<i128>(std::numeric_limits<ll>::min()) - advance)
            throw std::overflow_error(message);
    }
    return static_cast<ll>(static_cast<i128>(value) + advance);
}

template<class T>
T prefix_rectangle(const std::vector<std::vector<T>>& table, ll r1, ll c1, ll r2, ll c2) {
    if constexpr (!::ac_detail::nested_sum::kuma_integer<T>) {
        return ::range_sum(table, r1, c1, r2, c2);
    } else {
        if (r1 == r2 || c1 == c2) return T{};
        auto sum = PrefixTotal<T>(table[r2][c2]);
        sum -= table[r1][c2];
        sum -= table[r2][c1];
        sum += table[r1][c1];
        return prefix_result<T>(sum, "range_sum: result does not fit the element type");
    }
}

template<class T>
std::vector<std::vector<std::vector<T>>> checked_prefix_sum3d(
        const std::vector<std::vector<std::vector<T>>>& volume) {
    if (!ac_detail::grid::rectangular3d(volume))
        throw std::invalid_argument("prefix_sum3d: planes and rows must have equal dimensions");
    if constexpr (!::ac_detail::nested_sum::kuma_integer<T>) {
        return ::prefix_sum3d(volume);
    } else {
        const auto depth = volume.size();
        const auto height = depth == 0 ? 0 : volume.front().size();
        const auto width = height == 0 ? 0 : volume.front().front().size();
        std::vector<std::vector<std::vector<T>>> result(
            depth + 1, std::vector<std::vector<T>>(height + 1, std::vector<T>(width + 1)));
        using Total = PrefixTotal<T>;
        std::vector<std::vector<Total>> depth_totals(height, std::vector<Total>(width));
        for (std::size_t plane = 0; plane < depth; ++plane) {
            std::vector<Total> row_totals(width);
            for (std::size_t row = 0; row < height; ++row) {
                Total total{};
                for (std::size_t column = 0; column < width; ++column) {
                    depth_totals[row][column] += volume[plane][row][column];
                    row_totals[column] += depth_totals[row][column];
                    total += row_totals[column];
                    result[plane + 1][row + 1][column + 1] =
                        prefix_result<T>(total, "prefix3d: result does not fit the element type");
                }
            }
        }
        return result;
    }
}

template<class T>
T checked_range_sum3d(const std::vector<std::vector<std::vector<T>>>& prefix,
                      ll front, ll top, ll left, ll back, ll bottom, ll right) {
    if (prefix.empty() || prefix.front().empty() || prefix.front().front().empty()
            || !ac_detail::grid::rectangular3d(prefix))
        throw std::invalid_argument("range_sum: invalid 3D prefix shape");
    const auto check_border = [](T value) {
        if (value != T{}) throw std::invalid_argument("range_sum: prefix border must be zero");
    };
    for (std::size_t plane = 0; plane < prefix.size(); ++plane)
        for (std::size_t row = 0; row < prefix[plane].size(); ++row) {
            const auto& values = prefix[plane][row];
            if (plane == 0 || row == 0) {
                for (auto value : values) check_border(value);
            } else {
                check_border(values.front());
            }
        }
    if (front < 0 || top < 0 || left < 0 || front > back || top > bottom || left > right
            || static_cast<unsigned long long>(back) >= prefix.size()
            || static_cast<unsigned long long>(bottom) >= prefix.front().size()
            || static_cast<unsigned long long>(right) >= prefix.front().front().size())
        throw std::out_of_range("range_sum: invalid cuboid bounds");
    if (front == back || top == bottom || left == right) {
        if constexpr (requires(const T& value) { value.val(); }) {
            (void)prefix[front][top][left].val();
            (void)prefix[back][bottom][right].val();
        }
        return T{};
    }
    if constexpr (!::ac_detail::nested_sum::kuma_integer<T>) {
        return ::range_sum(prefix, front, top, left, back, bottom, right);
    } else {
        const auto at = [&](ll plane, ll row, ll column) { return prefix[plane][row][column]; };
        auto sum = PrefixTotal<T>(at(back, bottom, right));
        sum -= at(front, bottom, right);
        sum -= at(back, top, right);
        sum -= at(back, bottom, left);
        sum += at(front, top, right);
        sum += at(front, bottom, left);
        sum += at(back, top, left);
        sum -= at(front, top, left);
        return prefix_result<T>(sum, "range_sum: result does not fit the element type");
    }
}

template<class T> struct is_checked_dynamic_modint : std::false_type {};
#ifdef AC_HAS_ACL
template<int Id> class DynamicModint;
template<int Id> struct is_checked_dynamic_modint<DynamicModint<Id>> : std::true_type {};
#endif

template<class T>
class Prefix2D {
    static_assert((::ac_detail::nested_sum::kuma_integer<T> && !std::same_as<T, bool>)
                  || std::same_as<T, double> || std::same_as<T, long double>
                  || ac_detail::io::is_modint_v<T> || is_checked_dynamic_modint<T>::value,
                  "Prefix2D requires a supported numeric or modint type");
    std::vector<std::vector<T>> table_{{T{}}};

    void check_generation() const {
        if constexpr (is_checked_dynamic_modint<T>::value) {
            if (!table_.empty() && !table_.front().empty())
                (void)table_.front().front().val();
        }
    }

public:
    Prefix2D() = default;
    explicit Prefix2D(const std::vector<std::vector<T>>& grid) : table_(checked_prefix_sum2d(grid)) {}
    // Report the input shape, not the padded prefix table.
    friend std::ostream& operator<<(std::ostream& output, const Prefix2D& prefix) {
        prefix.check_generation();
        const auto& table = prefix.table_;
        const auto rows = table.empty() ? 0 : table.size() - 1;
        const auto cols = table.empty() || table.front().empty() ? 0 : table.front().size() - 1;
        return output << "Prefix2D(rows=" << rows << ", cols=" << cols << ')';
    }
    T sum(long long r1, long long c1, long long r2, long long c2) const {
        if (table_.empty() || table_.front().empty() || r1 < 0 || c1 < 0 || r1 > r2 || c1 > c2 ||
            static_cast<unsigned long long>(r2) >= table_.size() ||
            static_cast<unsigned long long>(c2) >= table_.front().size())
            throw std::out_of_range("prefix2d: invalid rectangle bounds");
        check_generation();
        if (r1 == r2 || c1 == c2) return T{};
        return prefix_rectangle(table_, r1, c1, r2, c2);
    }
};
template<class T>
Prefix2D<T> prefix2d(const std::vector<std::vector<T>>& grid) { return Prefix2D<T>(grid); }
template<class T>
T range_sum(const Prefix2D<T>& prefix, long long r1, long long c1, long long r2, long long c2) {
    return prefix.sum(r1, c1, r2, c2);
}

class DynamicBitset {
    std::vector<std::uint64_t> words_;
    long long width_ = 0;

    static std::size_t word_count(long long width) {
        if (width < 0) throw std::invalid_argument("dynamic bitset: width must not be negative");
        const auto need = static_cast<unsigned long long>(width / 64 + (width % 64 != 0));
        if (need > std::numeric_limits<std::size_t>::max())
            throw std::length_error("dynamic bitset width exceeds representable storage");
        return static_cast<std::size_t>(need);
    }

    static void check_index(long long i, long long width) {
        if (i < 0 || i >= width) throw std::out_of_range("dynamic bitset: index out of range");
    }

    void mask_tail() {
        if (width_ == 0 || words_.empty()) return;
        const unsigned rem = static_cast<unsigned>(width_ % 64);
        if (rem == 0) return;
        words_.back() &= (std::uint64_t{1} << rem) - 1;
    }

public:
    explicit DynamicBitset(long long width) : words_(word_count(width), 0), width_(width) {}
    DynamicBitset(const DynamicBitset&) = default;
    DynamicBitset& operator=(const DynamicBitset&) = default;
    DynamicBitset(DynamicBitset&& other) noexcept
        : words_(std::move(other.words_)), width_(std::exchange(other.width_, 0)) {
        other.words_.clear();
    }
    DynamicBitset& operator=(DynamicBitset&& other) noexcept {
        if (this != &other) {
            words_ = std::move(other.words_);
            width_ = std::exchange(other.width_, 0);
            other.words_.clear();
        }
        return *this;
    }

    long long size() const { return width_; }

    long long count() const {
        long long total = 0;
        for (std::uint64_t word : words_) total += std::popcount(word);
        return total;
    }

    void set(long long i, bool value = true) {
        check_index(i, width_);
        const std::size_t word = static_cast<std::size_t>(i / 64);
        const unsigned bit = static_cast<unsigned>(i % 64);
        const std::uint64_t mask = std::uint64_t{1} << bit;
        if (value)
            words_[word] |= mask;
        else
            words_[word] &= ~mask;
    }

    bool test(long long i) const {
        check_index(i, width_);
        const std::size_t word = static_cast<std::size_t>(i / 64);
        const unsigned bit = static_cast<unsigned>(i % 64);
        return (words_[word] >> bit) & 1;
    }

    // Display the logical width and the low 64 bits, most significant first.
    friend std::ostream& operator<<(std::ostream& output, const DynamicBitset& bits) {
        const auto shown = std::min(bits.width_, 64LL);
        output << "DynamicBitset(" << bits.width_ << ", 0b";
        if (shown < bits.width_) output << "...";
        for (auto i = shown; i > 0; --i)
            output.put(bits.test(i - 1) ? '1' : '0');
        return output << ')';
    }

    // OR with a left shift of this bitset into itself (bits shifted past the width are dropped).
    void or_shift_left(long long shift) {
        if (shift < 0) throw std::invalid_argument("dynamic bitset: shift must not be negative");
        if (shift == 0 || shift >= width_ || words_.empty()) return;

        const std::size_t n = words_.size();
        const std::size_t word_shift = static_cast<std::size_t>(shift / 64);
        const unsigned bit_shift = static_cast<unsigned>(shift % 64);
        const unsigned bit_carry = 64u - bit_shift;

        for (std::size_t i = n; i-- > word_shift; ) {
            std::uint64_t part = words_[i - word_shift] << bit_shift;
            if (bit_shift != 0 && i > word_shift) part |= words_[i - word_shift - 1] >> bit_carry;
            words_[i] |= part;
        }
        mask_tail();
    }
};

static_assert(std::numeric_limits<int>::digits == 31, "Kuma needs 32-bit int");
static_assert(std::numeric_limits<long long>::digits == 63, "Kuma needs 64-bit long long");

[[noreturn]] inline void error(const std::string& message) {
    throw std::runtime_error(message);
}

// Mixed Kuma for-loops snapshot SortedList; other ranges retain C++ semantics.
template<class T, class K> std::vector<T> mixed_iteration_range(const SortedList<T,K>& values) { return values.snapshot(); }
template<class T, class K> std::vector<T> mixed_iteration_range(SortedList<T,K>& values) { return values.snapshot(); }
template<class T, class K> std::vector<T> mixed_iteration_range(SortedList<T,K>&& values) { return values.snapshot(); }
template<class C> decltype(auto) mixed_iteration_range(C&& values) {
    if constexpr (std::is_lvalue_reference_v<C>) return (values);
    else return std::remove_cvref_t<C>(std::forward<C>(values));
}

inline void init() {
    ::fast_io();
    std::cin >> std::noboolalpha;
}

inline void check_input() {
    if (std::cin.fail() || std::cin.bad()) {
        error("input failed: invalid value, out-of-range value, or unexpected EOF");
    }
}

template<class T>
void read_index1_into(T& target) {
    constexpr bool supported = std::same_as<T, int> || std::same_as<T, long long>;
    static_assert(supported, "read : index1 requires a writable int or long long");
    if constexpr (supported) {
        long long raw = 0;
        std::cin >> raw;
        check_input();
        if (raw <= 0) error("read : index1 requires a positive integer");
        const long long value = raw - 1;
        if (value > std::numeric_limits<T>::max()) {
            error("read : index1 result is out of range for the target");
        }
        target = static_cast<T>(value);
    }
}

inline int dimension(long long n) {
    if (n < 0 || n > std::numeric_limits<int>::max()) {
        error("input dimension must be between 0 and INT_MAX");
    }
    return static_cast<int>(n);
}

// Shaped input validates the original type and width before narrowing.
template<class I>
int checked_input_dimension(const I& n) {
    if constexpr ((!std::integral<I> && !std::same_as<I, __int128>
                   && !std::same_as<I, unsigned __int128>) || std::same_as<I, bool>) {
        error("input dimension must have an integer type other than bool");
    } else {
        if constexpr (std::numeric_limits<I>::is_signed) {
            if (n < 0) error("input dimension must be between 0 and INT_MAX");
        }
        if constexpr (std::numeric_limits<I>::digits > std::numeric_limits<int>::digits) {
            if (n > static_cast<I>(std::numeric_limits<int>::max()))
                error("input dimension must be between 0 and INT_MAX");
        }
        return static_cast<int>(n);
    }
}

template<class I>
int checked_input_padding(I base) {
    return base <= 0 ? 0 : checked_input_dimension(base);
}

template<class H, class W>
std::pair<int, int> checked_input_shape(const std::pair<H, W>& shape) {
    return {checked_input_dimension(shape.first), checked_input_dimension(shape.second)};
}

template<class T, class U>
T numeric_cast(U value) {
    static_assert(std::is_arithmetic_v<T> && std::is_arithmetic_v<U>,
                  "numeric_cast requires numeric scalar types");
    if constexpr (std::is_floating_point_v<U>) {
        if (!std::isfinite(value)) error("numeric conversion requires a finite value");
        if constexpr (std::is_integral_v<T>) {
            const U truncated = std::trunc(value);
            // The exclusive power-of-two bound avoids rounding LL_MAX up to 2^63.
            const U upper = std::ldexp(U{1}, std::numeric_limits<T>::digits);
            const U lower = std::is_signed_v<T> ? -upper : U{0};
            if (truncated < lower || truncated >= upper) {
                error("numeric conversion is outside the integer range");
            }
            return static_cast<T>(truncated);
        } else {
            const long double wide = static_cast<long double>(value);
            if (wide < std::numeric_limits<T>::lowest() || wide > std::numeric_limits<T>::max()) {
                error("numeric conversion is outside the floating-point range");
            }
        }
    } else if constexpr (std::is_integral_v<T>) {
        return checked_integral_cast<T>(value);
    }
    return static_cast<T>(value);
}

template<class I>
requires (std::integral<I> || std::same_as<I, i128> || std::same_as<I, u128>)
int checked_radix(I base) {
    if (base != 0 && (base < 2 || base > 36))
        throw std::invalid_argument("stoi/stoll: base must be 0 or 2..36");
    return static_cast<int>(base);
}

enum class StringStripSide { Left, Right, Both };

inline std::string string_strip(std::string_view value, StringStripSide side) {
    constexpr std::string_view spaces = " \t\r\n\v\f";
    if (side != StringStripSide::Right) {
        const auto first = value.find_first_not_of(spaces);
        if (first == std::string_view::npos) return {};
        value.remove_prefix(first);
    }
    if (side != StringStripSide::Left) {
        const auto last = value.find_last_not_of(spaces);
        if (last == std::string_view::npos) return {};
        value.remove_suffix(value.size() - 1 - last);
    }
    return std::string(value);
}

enum class StringPadSide { Start, End, ZFill };

template<class I, class Fill>
requires ((std::integral<I> || std::same_as<I, i128> || std::same_as<I, u128>) &&
          std::same_as<Fill, char> && !std::same_as<I, bool> && !std::same_as<I, char> &&
          !std::same_as<I, wchar_t> && !std::same_as<I, char8_t> &&
          !std::same_as<I, char16_t> && !std::same_as<I, char32_t>)
std::string string_pad(std::string value, I width, Fill fill, StringPadSide side) {
    if constexpr (std::numeric_limits<I>::is_signed) {
        if (width < 0) return value;
    }
    if (static_cast<u128>(width) > std::numeric_limits<std::size_t>::max())
        throw std::length_error("string pad width overflows size_t");
    const std::size_t target = static_cast<std::size_t>(width);
    const std::size_t current = value.size();
    if (target <= current) return value;
    if (target > value.max_size())
        throw std::length_error("string pad width exceeds string max_size");
    const std::size_t pad = target - current;
    if (side == StringPadSide::ZFill) {
        if (!value.empty() && (value.front() == '+' || value.front() == '-'))
            value.insert(static_cast<std::size_t>(1), pad, '0');
        else
            value.insert(0, pad, '0');
        return value;
    }
    if (side == StringPadSide::Start) {
        value.insert(0, pad, fill);
        return value;
    }
    value.append(pad, fill);
    return value;
}

template<class I>
requires ((std::integral<I> || std::same_as<I, i128> || std::same_as<I, u128>) &&
          !std::same_as<I, bool> && !std::same_as<I, char> && !std::same_as<I, signed char> &&
          !std::same_as<I, unsigned char> && !std::same_as<I, wchar_t> && !std::same_as<I, char8_t> &&
          !std::same_as<I, char16_t> && !std::same_as<I, char32_t>)
std::string string_repeat(const std::string& value, I count) {
    if constexpr (std::numeric_limits<I>::is_signed) {
        if (count <= 0) return {};
    } else if (count == 0) {
        return {};
    }
    if (value.empty()) return {};
    if (static_cast<u128>(count) > std::numeric_limits<std::size_t>::max())
        throw std::length_error("string repeat count overflows size_t");
    const std::size_t times = static_cast<std::size_t>(count);
    const std::size_t piece = value.size();
    if (times > value.max_size() / piece)
        throw std::length_error("string repeat exceeds string max_size");
    std::string result;
    result.reserve(piece * times);
    for (std::size_t i = 0; i < times; ++i)
        result += value;
    return result;
}

template<class T>
inline constexpr bool kuma_arithmetic_scalar = std::is_arithmetic_v<T> &&
    !std::same_as<T, bool> && !std::same_as<T, char> && !std::same_as<T, signed char> &&
    !std::same_as<T, unsigned char> && !std::same_as<T, wchar_t> && !std::same_as<T, char8_t> &&
    !std::same_as<T, char16_t> && !std::same_as<T, char32_t>;

template<class R> struct kuma_numeric_vector : std::false_type {};
template<class T>
struct kuma_numeric_vector<std::vector<T>> : std::bool_constant<kuma_arithmetic_scalar<T>> {};

template<class L, class R>
void kuma_vector_same_size(const L& left, const R& right) {
    if (left.size() != right.size())
        throw std::invalid_argument("vector operands must have the same length");
}

template<class A, class S>
void kuma_vector_divisor_ok(const std::vector<A>& values, S scalar) {
    using R = std::common_type_t<A, S>;
    const auto divisor = static_cast<R>(scalar);
    if (divisor == R{0}) throw std::domain_error("division by zero");
    if constexpr (std::signed_integral<R>) {
        if (divisor == R{-1}) {
            for (const A& value : values) {
                if (static_cast<R>(value) == (std::numeric_limits<R>::min)())
                    throw std::overflow_error("vector division overflows");
            }
        }
    }
}

template<char Op, class A, class B>
auto kuma_vector_pair(const std::vector<A>& left, const std::vector<B>& right) {
    kuma_vector_same_size(left, right);
    using R = std::common_type_t<A, B>;
    std::vector<R> out(left.size());
    for (std::size_t i = 0; i < left.size(); ++i) {
        if constexpr (Op == '+') out[i] = static_cast<R>(left[i]) + static_cast<R>(right[i]);
        else out[i] = static_cast<R>(left[i]) - static_cast<R>(right[i]);
    }
    return out;
}
template<class L, class R>
auto kuma_vector_add(const L& left, const R& right) { return kuma_vector_pair<'+'>(left, right); }
template<class L, class R>
auto kuma_vector_sub(const L& left, const R& right) { return kuma_vector_pair<'-'>(left, right); }

template<char Op, class A, class S>
auto kuma_vector_scale(const std::vector<A>& values, S scalar) {
    if constexpr (Op == '/') kuma_vector_divisor_ok(values, scalar);
    using R = std::common_type_t<A, S>;
    std::vector<R> out(values.size());
    for (std::size_t i = 0; i < values.size(); ++i) {
        if constexpr (Op == '*') out[i] = static_cast<R>(values[i]) * static_cast<R>(scalar);
        else out[i] = static_cast<R>(values[i]) / static_cast<R>(scalar);
    }
    return out;
}
template<class V, class S>
auto kuma_vector_mul(const V& values, S scalar) { return kuma_vector_scale<'*'>(values, scalar); }
template<class S, class V>
auto kuma_vector_rmul(S scalar, const V& values) { return kuma_vector_mul(values, scalar); }
template<class V, class S>
auto kuma_vector_div(const V& values, S scalar) { return kuma_vector_scale<'/'>(values, scalar); }

template<class L, class R>
void kuma_vector_iadd(L& left, const R& right) {
    kuma_vector_same_size(left, right);
    for (std::size_t i = 0; i < left.size(); ++i) left[i] += right[i];
}
template<class L, class R>
void kuma_vector_isub(L& left, const R& right) {
    kuma_vector_same_size(left, right);
    for (std::size_t i = 0; i < left.size(); ++i) left[i] -= right[i];
}
template<class L, class S>
void kuma_vector_imul(L& left, S scalar) {
    for (auto& value : left) value *= scalar;
}
template<class L, class S>
void kuma_vector_idiv(L& left, S scalar) {
    kuma_vector_divisor_ok(left, scalar);
    for (auto& value : left) value /= scalar;
}

template<class A, class B>
auto vector_dot(const std::vector<A>& left, const std::vector<B>& right) {
    kuma_vector_same_size(left, right);
    using R = std::common_type_t<A, B>;
    R out{};
    for (std::size_t i = 0; i < left.size(); ++i)
        out += static_cast<R>(left[i]) * static_cast<R>(right[i]);
    return out;
}

template<class A, class B>
auto vector_mul_each(const std::vector<A>& left, const std::vector<B>& right) {
    kuma_vector_same_size(left, right);
    using R = std::common_type_t<A, B>;
    std::vector<R> out(left.size());
    for (std::size_t i = 0; i < left.size(); ++i)
        out[i] = static_cast<R>(left[i]) * static_cast<R>(right[i]);
    return out;
}

template<class T>
auto vector_concat(const std::vector<T>& left, const std::vector<T>& right) {
    std::vector<T> out;
    if (right.size() > out.max_size() - left.size())
        throw std::length_error("vector concat exceeds max_size");
    out.reserve(left.size() + right.size());
    out.insert(out.end(), left.begin(), left.end());
    out.insert(out.end(), right.begin(), right.end());
    return out;
}

template<class T, class I>
requires ((std::integral<I> || std::same_as<I, i128> || std::same_as<I, u128>) && !std::same_as<I, bool>)
auto vector_repeat(const std::vector<T>& values, I count) {
    std::vector<T> out;
    if (count <= 0 || values.empty()) return out;
    if (static_cast<u128>(count) > out.max_size() / values.size())
        throw std::length_error("vector repeat exceeds max_size");
    const auto times = static_cast<std::size_t>(count);
    out.reserve(values.size() * times);
    for (std::size_t i = 0; i < times; ++i)
        out.insert(out.end(), values.begin(), values.end());
    return out;
}

template<class> inline constexpr bool is_plain_vector = false;
template<class T> inline constexpr bool is_plain_vector<std::vector<T>> = true;

// Compare cells directly: no substring copies and no hash collisions.
template<class Row>
    requires (std::is_same_v<Row, std::string> || is_plain_vector<Row>) &&
             requires(const Row& a, const Row& b) {
        { a[0] == b[0] } -> std::convertible_to<bool>;
    }
std::pair<int, int> find_subgrid(const std::vector<Row>& grid, const std::vector<Row>& pattern) {
    if (!::ac_detail::grid::rectangular(grid) || !::ac_detail::grid::rectangular(pattern))
        throw std::invalid_argument("find_subgrid: rows must have equal length");
    const auto height = grid.size(), h = pattern.size();
    if (h == 0 || h > height) return {-1, -1};
    const auto width = grid.front().size(), w = pattern.front().size();
    if (w == 0 || w > width) return {-1, -1};
    const auto limit = static_cast<std::size_t>(std::numeric_limits<int>::max());
    if (height > limit || width > limit)
        throw std::length_error("find_subgrid: coordinates must fit i32");
    for (std::size_t i = 0; i <= height - h; ++i) {
        for (std::size_t j = 0; j <= width - w; ++j) {
            bool matches = true;
            for (std::size_t r = 0; r < h && matches; ++r) {
                for (std::size_t c = 0; c < w; ++c) {
                    if (!(grid[i + r][j + c] == pattern[r][c])) {
                        matches = false;
                        break;
                    }
                }
            }
            if (matches) return {static_cast<int>(i), static_cast<int>(j)};
        }
    }
    return {-1, -1};
}


template<class T>
concept WideSumByElement = std::same_as<T, unsigned int>
    || std::same_as<T, unsigned long long> || std::same_as<T, __int128>
    || std::same_as<T, unsigned __int128> || std::same_as<T, long double>;

template<WideSumByElement T, class F>
auto wide_vector_sum_by(const std::vector<T>& values, F&& project) {
    using Result = std::remove_cvref_t<std::invoke_result_t<F&, const T&>>;
    constexpr bool integer = std::same_as<Result, int> || std::same_as<Result, long long>
        || std::same_as<Result, unsigned int> || std::same_as<Result, unsigned long long>
        || std::same_as<Result, __int128> || std::same_as<Result, unsigned __int128>;
    static_assert(integer || std::same_as<Result, double> || std::same_as<Result, long double>,
                  "sum_by requires a numeric projection");
    Result total{};
    for (const T& value : values) {
        const Result next = std::invoke(project, value);
        if constexpr (integer) {
            Result sum;
            if (__builtin_add_overflow(total, next, &sum))
                throw std::overflow_error("sum_by: result does not fit the element type");
            total = sum;
        } else {
            total += next;
        }
    }
    return total;
}

// Numeric key projections keep a single owned key; never sort or copy the range.
template<class T, bool Wide = false>
concept ExtremaNumber = std::same_as<std::remove_cvref_t<T>, int>
    || std::same_as<std::remove_cvref_t<T>, long long>
    || std::same_as<std::remove_cvref_t<T>, double>
    || (Wide && (std::same_as<std::remove_cvref_t<T>, unsigned int>
                 || std::same_as<std::remove_cvref_t<T>, unsigned long long>
                 || std::same_as<std::remove_cvref_t<T>, ::i128>
                 || std::same_as<std::remove_cvref_t<T>, ::u128>
                 || std::same_as<std::remove_cvref_t<T>, long double>));

template<class T, bool Wide = false>
concept ExtremaScalar = std::same_as<T, std::remove_cvref_t<T>>
    && (ExtremaNumber<T, Wide> || std::same_as<T, bool>
        || std::same_as<T, char> || std::same_as<T, std::string>);

template<class T, bool Wide = false> inline constexpr bool is_extrema_pair = false;
template<class T, class U, bool Wide>
requires (ExtremaScalar<T, Wide> && ExtremaScalar<U, Wide>)
inline constexpr bool is_extrema_pair<std::pair<T, U>, Wide> = true;

template<class Key, class T, bool Wide = false>
concept ExtremaProjection = requires(Key& key, const T& item) {
    requires ExtremaNumber<decltype(std::invoke(key, item)), Wide>;
};

// Precondition: nonempty. The public-facing wrappers define their own empty behavior.
template<class Key, class T, class Validate>
concept CheckedExtremaProjection = ExtremaProjection<Key, T, true>
    || (!std::same_as<Validate, std::nullptr_t> && std::invocable<Key&, const T&>);

template<bool Max, class T, class Iterator, class Sentinel, class Key, class Validate>
auto projected_extreme_position(Iterator first, Sentinel last, Key& key, const char* nan_error, Validate& validate) {
    auto project = [&](const T& item) {
        auto value = std::invoke(key, item);
        if constexpr (!std::same_as<Validate, std::nullptr_t>) {
            validate(value, nan_error);
        } else if constexpr (std::floating_point<decltype(value)>) {
            if (std::isnan(value)) throw std::domain_error(nan_error);
        }
        return value;
    };
    auto best_key = project(*first);
    auto best = first;
    std::size_t best_index = 0;
    for (std::size_t i = 1; ++first != last; ++i) {
        auto candidate = project(*first);
        if (Max ? best_key < candidate : candidate < best_key) {
            best_key = std::move(candidate);
            best = first;
            best_index = i;
        }
    }
    return std::pair(best, best_index);
}

template<bool Max, class T, class R, class Key, class Validate = std::nullptr_t>
requires CheckedExtremaProjection<Key, T, Validate>
int projected_extreme_index(R&& values, std::size_t size, Key&& key, Validate validate = nullptr) {
    if (size != 0 && !std::in_range<int>(size - 1))
        throw std::length_error("argmin/argmax: index does not fit i32");
    auto first = values.begin();
    auto last = values.end();
    if (first == last) return 0;
    const auto result = projected_extreme_position<Max, T>(first, last, key, "argmin/argmax: key must not be NaN", validate);
    return static_cast<int>(result.second);
}

template<bool Max, class T, class R, class Key, class Validate = std::nullptr_t>
requires CheckedExtremaProjection<Key, T, Validate> && std::is_copy_constructible_v<T>
T projected_extreme_range_value(R&& values, Key&& key, Validate validate = nullptr) {
    auto first = values.begin();
    auto last = values.end();
    if (first == last) throw std::out_of_range("min_by/max_by: empty array");
    const auto result = projected_extreme_position<Max, T>(first, last, key, "min_by/max_by: key must not be NaN", validate);
    return T(*result.first);
}

template<bool Max, class T, class Key, class Validate = std::nullptr_t>
requires CheckedExtremaProjection<Key, T, Validate>
int projected_extreme_index(const std::vector<T>& values, Key&& key, Validate validate = nullptr) {
    return projected_extreme_index<Max, T>(values, values.size(), std::forward<Key>(key), validate);
}

template<bool Max, class T, class Key, class Validate = std::nullptr_t>
requires CheckedExtremaProjection<Key, T, Validate> && std::is_copy_constructible_v<T>
T projected_extreme_value(const std::vector<T>& values, Key&& key, Validate validate = nullptr) {
    return projected_extreme_range_value<Max, T>(values, std::forward<Key>(key), validate);
}

template<class Item, class C> struct EnumerateView;
template<class Item, class... Cs> struct ZipView;
template<class T> struct is_kuma_view : std::false_type {};
template<class I, class C> struct is_kuma_view<EnumerateView<I, C>> : std::true_type {};
template<class I, class... Cs> struct is_kuma_view<ZipView<I, Cs...>> : std::true_type {};
template<class T> struct SetBitsView;
template<class T> struct SubmasksView;
template<class T> struct is_kuma_view<SetBitsView<T>> : std::true_type {};
template<class T> struct is_kuma_view<SubmasksView<T>> : std::true_type {};
template<class T> struct is_vector : std::false_type {};
template<class T, class A> struct is_vector<std::vector<T, A>> : std::true_type {};
template<class T> struct is_deque : std::false_type {};
template<class T, class A> struct is_deque<std::deque<T, A>> : std::true_type {};
template<class T> struct is_list : std::false_type {};
template<class T, class A> struct is_list<std::list<T, A>> : std::true_type {};
template<class T> struct is_fixed_array : std::false_type {};
template<class T, std::size_t N> struct is_fixed_array<std::array<T, N>> : std::true_type {};
template<class T> struct is_cpp_sequence : std::false_type {};
template<class T, std::size_t N> struct is_cpp_sequence<std::array<T, N>> : std::true_type {};
template<class T, std::size_t N> struct is_cpp_sequence<std::span<T, N>> : std::true_type {};
template<class T, class A> struct is_cpp_sequence<std::list<T, A>> : std::true_type {};
template<class T, class A> struct is_cpp_sequence<std::forward_list<T, A>> : std::true_type {};
// No primary definition: mixed C++ input inference is available only for an
// actual std::vector, never an arbitrary type with a value_type member.
template<class T> struct vector_input_element;
template<class T, class A> struct vector_input_element<std::vector<T, A>> { using type = T; };
template<class T> struct is_tuple : std::false_type {};
template<class... Ts> struct is_tuple<std::tuple<Ts...>> : std::true_type {};
template<class A, class B> struct is_tuple<std::pair<A, B>> : std::true_type {};
template<class T> struct is_optional : std::false_type {};
template<class T> struct is_optional<std::optional<T>> : std::true_type {};
template<class T> struct is_associative : std::false_type {};
template<class... Ts> struct is_associative<std::set<Ts...>> : std::true_type {};
template<class... Ts> struct is_associative<std::multiset<Ts...>> : std::true_type {};
template<class... Ts> struct is_associative<std::map<Ts...>> : std::true_type {};
template<class... Ts> struct is_associative<std::multimap<Ts...>> : std::true_type {};
template<class... Ts> struct is_associative<std::unordered_set<Ts...>> : std::true_type {};
template<class... Ts> struct is_associative<std::unordered_multiset<Ts...>> : std::true_type {};
template<class... Ts> struct is_associative<std::unordered_map<Ts...>> : std::true_type {};
template<class... Ts> struct is_associative<std::unordered_multimap<Ts...>> : std::true_type {};

template<class T> struct is_reference_point : std::false_type {};
template<class T, std::size_t N> struct is_reference_point<::Point<T, N>> : std::true_type {};

template<class T> T& reference_binding_lvalue(T&& value) {
    static_assert(std::is_lvalue_reference_v<T>, "ref binding requires an lvalue");
    return value;
}

template<class T> T& reference_binding_product(T&& value) {
    using U = std::remove_cvref_t<T>;
    constexpr bool custom_tuple = requires { std::tuple_size<U>::value; };
    static_assert(is_tuple<U>::value || is_fixed_array<U>::value || is_reference_point<U>::value
                  || (std::is_aggregate_v<U> && !custom_tuple),
                  "ref binding requires a standard pair, tuple, fixed array, Point or aggregate");
    return reference_binding_lvalue(std::forward<T>(value));
}

template<class Declared, class Parent, class T>
decltype(auto) reference_binding_field(Parent&, T& field) {
    static_assert(!std::is_reference_v<Declared>,
                  "ref binding cannot prove the lifetime of a stored C++ reference");
    if constexpr (std::is_const_v<Parent>) return std::as_const(field);
    else return (field);
}

template<class T> T& reference_binding_index_source(T&& value) {
    using U = std::remove_cvref_t<T>;
    static_assert(std::is_array_v<U> || is_fixed_array<U>::value || is_reference_point<U>::value,
                  "ref binding subscripts require a fixed array or Point in mixed Kuma");
    return reference_binding_lvalue(std::forward<T>(value));
}

template<class T> T& reference_binding_range(T&& value) {
    using U = std::remove_cvref_t<T>;
    constexpr bool owning_range = std::is_array_v<U> || is_fixed_array<U>::value || is_vector<U>::value
                                  || is_deque<U>::value || is_list<U>::value || is_associative<U>::value;
    static_assert(owning_range, "ref loop requires a named owning array or standard container");
    if constexpr (owning_range)
        static_assert(std::is_lvalue_reference_v<std::ranges::range_reference_t<T>>,
                      "ref loop cannot bind to a copied element or proxy");
    return reference_binding_lvalue(std::forward<T>(value));
}

template<class Storage>
class CheckedRangeStorage {
    std::function<void()> validate_;
    Storage storage_;

    template<class... Args>
    static Storage initialize(const std::function<void()>& validate, Args&&... args) {
        if (validate) validate();
        return Storage(std::forward<Args>(args)...);
    }

public:
    template<class... Args>
    requires std::is_constructible_v<Storage, Args&&...>
    explicit CheckedRangeStorage(Args&&... args) : storage_(std::forward<Args>(args)...) {}

    template<class... Args>
    CheckedRangeStorage(std::in_place_t, std::function<void()> validate, Args&&... args)
        : validate_(std::move(validate)), storage_(initialize(validate_, std::forward<Args>(args)...)) {}

    template<class Values>
    static CheckedRangeStorage minimum(const Values& values) {
        return CheckedRangeStorage(Storage::minimum(values));
    }

    template<class Values, class Validate>
    static CheckedRangeStorage minimum_with_validator(const Values& values, Validate validate) {
        return CheckedRangeStorage(Storage::minimum_with_validator(values, validate));
    }

    Storage& checked_range() {
        if (validate_) validate_();
        return storage_;
    }
    const Storage& checked_range() const {
        if (validate_) validate_();
        return storage_;
    }

    template<class Values>
    void build(const Values& values) { checked_range().build(values); }
};

#ifdef AC_HAS_ACL
// Keep checked IDs separate from ACL's native dynamic_modint<ID> state.
template<int Id>
class DynamicModint {
    inline static atcoder::internal::barrett reduction_{998244353};
    inline static std::uint64_t generation_ = 0;
    inline static const char* modulus_lock_operation_ = nullptr;
    unsigned int value_ = 0;
    std::uint64_t created_ = generation_;

    void require_current() const {
        if (created_ != generation_)
            throw std::domain_error("dynamic_modint: value belongs to a previous modulus");
    }

    static DynamicModint from_residue(unsigned int value) {
        DynamicModint result;
        result.value_ = value;
        return result;
    }

    template<class Mint, class Int>
    friend Mint checked_mint_raw(Int value);

public:
    class ModulusLock {
        const char* previous_ = modulus_lock_operation_;

    public:
        explicit ModulusLock(const char* operation = "a lazy segment tree operation") {
            modulus_lock_operation_ = operation;
        }
        ModulusLock(const ModulusLock&) = delete;
        ModulusLock& operator=(const ModulusLock&) = delete;
        ~ModulusLock() { modulus_lock_operation_ = previous_; }
    };

    DynamicModint() = default;
    explicit DynamicModint(long long value) {
        const auto modulus = static_cast<long long>(reduction_.umod());
        const auto residue = value % modulus;
        value_ = static_cast<unsigned int>(residue < 0 ? residue + modulus : residue);
    }

    template<class T> requires (std::unsigned_integral<T> || std::same_as<T, ::u128>)
    explicit DynamicModint(T value) : value_(static_cast<unsigned int>(value % reduction_.umod())) {}

    template<class T> requires std::same_as<T, ::i128>
    explicit DynamicModint(T value) {
        const auto modulus = static_cast<long long>(reduction_.umod());
        const auto residue = value % modulus;
        value_ = static_cast<unsigned int>(residue < 0 ? residue + modulus : residue);
    }

    static void set_mod(::i128 modulus) {
        if (modulus < 1 || modulus > std::numeric_limits<int>::max())
            throw std::out_of_range("dynamic_modint: modulus must be a positive i32");
        if (modulus == reduction_.umod()) return;
        if (modulus_lock_operation_)
            throw std::logic_error(std::string("dynamic_modint: cannot change a modulus during ") + modulus_lock_operation_);
        if (generation_ == std::numeric_limits<std::uint64_t>::max())
            throw std::overflow_error("dynamic_modint: too many modulus changes");
        reduction_ = atcoder::internal::barrett(static_cast<unsigned int>(modulus));
        ++generation_;
    }

    template<class T> requires std::same_as<T, ::u128>
    static void set_mod(T modulus) {
        if (modulus == 0 || modulus > std::numeric_limits<int>::max())
            throw std::out_of_range("dynamic_modint: modulus must be a positive i32");
        set_mod(static_cast<::i128>(modulus));
    }

    static int current_modulus() { return static_cast<int>(reduction_.umod()); }
    int val() const { require_current(); return static_cast<int>(value_); }
    int mod() const { require_current(); return current_modulus(); }

    DynamicModint operator+() const { require_current(); return *this; }
    DynamicModint operator-() const {
        require_current();
        return from_residue(value_ == 0 ? 0 : reduction_.umod() - value_);
    }

    DynamicModint& operator++() {
        require_current();
        if (++value_ == reduction_.umod()) value_ = 0;
        return *this;
    }

    DynamicModint& operator--() {
        require_current();
        if (value_ == 0) value_ = reduction_.umod();
        --value_;
        return *this;
    }

    DynamicModint operator++(int) {
        auto previous = *this;
        ++*this;
        return previous;
    }

    DynamicModint operator--(int) {
        auto previous = *this;
        --*this;
        return previous;
    }

    DynamicModint inv() const {
        require_current();
        const auto [gcd, inverse] = atcoder::internal::inv_gcd(value_, reduction_.umod());
        if (gcd != 1) throw std::domain_error("dynamic_modint: value has no multiplicative inverse");
        return from_residue(static_cast<unsigned int>(inverse));
    }

    DynamicModint pow(long long exponent) const {
        require_current();
        if (exponent < 0) throw std::invalid_argument("dynamic_modint.pow: negative exponent");
        auto base = value_;
        unsigned int result = 1 % reduction_.umod();
        while (exponent > 0) {
            if (exponent & 1) result = reduction_.mul(result, base);
            base = reduction_.mul(base, base);
            exponent >>= 1;
        }
        return from_residue(result);
    }

    DynamicModint& operator+=(const DynamicModint& rhs) {
        require_current();
        rhs.require_current();
        value_ += rhs.value_;
        if (value_ >= reduction_.umod()) value_ -= reduction_.umod();
        return *this;
    }
    DynamicModint& operator-=(const DynamicModint& rhs) {
        require_current();
        rhs.require_current();
        value_ += reduction_.umod() - rhs.value_;
        if (value_ >= reduction_.umod()) value_ -= reduction_.umod();
        return *this;
    }
    DynamicModint& operator*=(const DynamicModint& rhs) {
        require_current();
        rhs.require_current();
        value_ = reduction_.mul(value_, rhs.value_);
        return *this;
    }
    DynamicModint& operator/=(const DynamicModint& rhs) { return *this *= rhs.inv(); }
    friend DynamicModint operator+(DynamicModint a, const DynamicModint& b) { return a += b; }
    friend DynamicModint operator-(DynamicModint a, const DynamicModint& b) { return a -= b; }
    friend DynamicModint operator*(DynamicModint a, const DynamicModint& b) { return a *= b; }
    friend DynamicModint operator/(DynamicModint a, const DynamicModint& b) { return a /= b; }
    friend bool operator==(const DynamicModint& a, const DynamicModint& b) { return a.val() == b.val(); }
};

template<class Mint, class Int>
Mint checked_mint_raw(Int value) {
    if (value < 0 || static_cast<::u128>(value) >= static_cast<::u128>(Mint{}.mod()))
        throw std::out_of_range("mint_raw: value must be in [0, mod)");
    if constexpr (is_checked_dynamic_modint<Mint>::value)
        return Mint::from_residue(static_cast<unsigned int>(value));
    else
        return Mint::raw(static_cast<int>(value));
}

template<class T>
void validate_current_modints(const T& value) {
    if constexpr (is_checked_dynamic_modint<T>::value) {
        (void)value.val();
    } else if constexpr (is_optional<T>::value) {
        if (value.has_value()) validate_current_modints(*value);
    } else if constexpr (is_tuple<T>::value) {
        std::apply([](const auto&... items) { (validate_current_modints(items), ...); }, value);
    } else if constexpr (requires { value.kuma_gen_value_fields(); }) {
        validate_current_modints(value.kuma_gen_value_fields());
    } else if constexpr (ac_detail::io::is_range_v<T>) {
        for (const auto& item : value) validate_current_modints(item);
    }
}

template<class T, bool CheckValues, bool CheckInitial, class R, class A, class F>
std::vector<A> checked_prefix_scan_range(const R& values, std::size_t size, A initial, F&& op) {
    if constexpr (CheckValues || CheckInitial) {
        if constexpr (CheckValues) validate_current_modints(values);
        if constexpr (CheckInitial) validate_current_modints(initial);
        return ::ac_detail::prefix_scan_range<T>(values, size, initial, [&](A accumulator, T value) {
            A next = std::invoke(op, A(accumulator), T(value));
            validate_current_modints(accumulator);
            validate_current_modints(value);
            validate_current_modints(next);
            return next;
        });
    } else {
        return ::ac_detail::prefix_scan_range<T>(values, size, initial, std::forward<F>(op));
    }
}

template<class T, class A, class F>
std::vector<A> prefix_scan_modints(const std::vector<T>& values, A initial, F&& op) {
    return checked_prefix_scan_range<T, is_checked_dynamic_modint<T>::value, is_checked_dynamic_modint<A>::value>(
        values, values.size(), initial, std::forward<F>(op));
}

template<class Mint, class Storage>
class ModulusBound {
    Mint generation_{};
    Storage storage_;

    template<class... Args>
    static Storage initialize(Args&&... args) {
        (validate_current_modints(args), ...);
        return Storage(std::forward<Args>(args)...);
    }

public:
    ModulusBound() = default;

    template<class... Args>
    requires (sizeof...(Args) > 0 && std::is_constructible_v<Storage, Args&&...>)
    explicit ModulusBound(Args&&... args) : storage_(initialize(std::forward<Args>(args)...)) {}

    Storage& current() { (void)generation_.val(); return storage_; }
    const Storage& current() const { (void)generation_.val(); return storage_; }

    // Used for SparseTable, whose build keeps an operation but no stored identity.
    void rebuild_without_identity(const std::vector<Mint>& values) {
        validate_current_modints(values);
        storage_.build(values);
        generation_ = Mint{};
    }
};

template<class Storage, class... Mints>
class LockedModulusStorage {
    using Locks = std::tuple<typename Mints::ModulusLock...>;
    std::tuple<Mints...> generations_{};
    Storage storage_;

    template<class Arg>
    static Storage initialize(Arg&& arg) {
        const Locks locks;
        validate_current_modints(arg);
        return Storage(std::forward<Arg>(arg));
    }

    template<class Self, class Function>
    static auto evaluate(Self& self, Function&& operation) {
        validate_current_modints(self.generations_);
        const Locks locks;
        return std::forward<Function>(operation)(self.storage_);
    }

public:
    template<class Arg>
    requires std::is_constructible_v<Storage, Arg&&>
    explicit LockedModulusStorage(Arg&& arg) : storage_(initialize(std::forward<Arg>(arg))) {}

    template<class Function>
    auto with_current(Function&& operation) {
        return evaluate(*this, std::forward<Function>(operation));
    }
    template<class Function>
    auto with_current(Function&& operation) const {
        return evaluate(*this, std::forward<Function>(operation));
    }
};
#endif

template<class T>
T read() {
    if constexpr (requires(T& v) { kuma_fields(v); }) {
        T value{};
        std::apply([&](auto&... fields) {
            ((fields = read<std::remove_cvref_t<decltype(fields)>>()), ...);
        }, kuma_fields(value));
        return value;
    } else if constexpr (is_fixed_array<T>::value) {
        T result{};
        for (auto& value : result) value = read<typename T::value_type>();
        return result;
    } else if constexpr (is_optional<T>::value) {
        return T(std::in_place, read<typename T::value_type>());
    } else if constexpr (is_tuple<T>::value) {
        T value{};
        std::apply([&](auto&... fields) {
            ((fields = read<std::remove_cvref_t<decltype(fields)>>()), ...);
        }, value);
        return value;
#ifdef kuma_gen_check_unsigned_input
    } else if constexpr (std::same_as<T, unsigned int> || std::same_as<T, unsigned long long>
                         || std::same_as<T, ::u128>) {
        return read_checked_unsigned<T>();
#endif
#ifdef kuma_gen_check_ld_input
    } else if constexpr (std::same_as<T, long double>) {
        return read_checked_ld();
#endif
#ifdef AC_HAS_ACL
    } else if constexpr (atcoder::internal::is_static_modint<T>::value) {
        const long long value = read<long long>();
        // Formatted extraction accepts a numeric prefix. A typed modint
        // input must consume the whole whitespace-delimited integer.
        const auto next = std::cin.rdbuf()->sgetc();
        using Traits = std::char_traits<char>;
        if (!Traits::eq_int_type(next, Traits::eof()) &&
            !std::use_facet<std::ctype<char>>(std::cin.getloc()).is(
                std::ctype_base::space, Traits::to_char_type(next))) {
            std::cin.setstate(std::ios::failbit);
            check_input();
        }
        return T(value);
    } else if constexpr (is_checked_dynamic_modint<T>::value) {
        return T(read<long long>());
#endif
    } else {
        T value = ::rd<T>();
        check_input();
        return value;
    }
}

template<class T, class V>
T checked_unsigned_cast(V value) {
    if constexpr (std::same_as<V, ::i128>) {
        if (value < 0) throw std::overflow_error("unsigned integer: result out of range");
    }
    if (static_cast<::u128>(value) > std::numeric_limits<T>::max())
        throw std::overflow_error("unsigned integer: result out of range");
    return static_cast<T>(value);
}

template<class T>
T checked_u128_to_signed(::u128 value) {
    return checked_integral_cast<T>(value);
}

template<char Op>
::u128 checked_u128_arithmetic(::u128 a, ::u128 b) {
    if constexpr (Op == '/' || Op == '%') {
        if (b == 0) throw std::domain_error("u128 division by zero");
        if constexpr (Op == '/') return a / b;
        else return a % b;
    } else {
        ::u128 result{};
        bool overflow;
        if constexpr (Op == '+') overflow = __builtin_add_overflow(a, b, &result);
        else if constexpr (Op == '-') overflow = __builtin_sub_overflow(a, b, &result);
        else overflow = __builtin_mul_overflow(a, b, &result);
        if (overflow) throw std::overflow_error("u128: result out of range");
        return result;
    }
}

// At least one operand is u128. Inspect a signed operand before casting it.
template<class A, class B>
int compare_u128_integers(A a, B b) {
    if constexpr (std::signed_integral<A> || std::same_as<A, ::i128>)
        if (a < 0) return -1;
    if constexpr (std::signed_integral<B> || std::same_as<B, ::i128>)
        if (b < 0) return 1;
    const auto left = static_cast<::u128>(a), right = static_cast<::u128>(b);
    return (left > right) - (left < right);
}

template<bool Maximum, class T, class U>
bool checked_integer_extreme_update(T& target, U candidate) {
    bool better;
    if constexpr (std::same_as<T, ::u128> || std::same_as<U, ::u128>) {
        const auto order = compare_u128_integers(target, candidate);
        better = Maximum ? order < 0 : order > 0;
    } else {
        const auto current = static_cast<::i128>(target);
        const auto proposed = static_cast<::i128>(candidate);
        better = Maximum ? current < proposed : proposed < current;
    }
    if (!better) return false;

    T converted;
    if (__builtin_add_overflow(candidate, 0, &converted))
        throw std::overflow_error(std::string(Maximum ? "chmax" : "chmin") +
                                  ": candidate does not fit the destination type");
    target = converted;
    return true;
}

template<class T>
struct Integer128FallbackHash {
    std::size_t operator()(T value) const noexcept {
        const auto bits = static_cast<::u128>(value);
        const auto low = static_cast<unsigned long long>(bits);
        const auto high = static_cast<unsigned long long>(bits >> 64);
        const auto mixed = low ^ (high + 0x9e3779b97f4a7c15ULL + (low << 6) + (low >> 2));
        return std::hash<unsigned long long>{}(mixed);
    }
};

template<class T>
using Integer128Hash = std::conditional_t<
    requires(T value) { std::hash<T>{}(value); }, std::hash<T>, Integer128FallbackHash<T>>;

template<class T, class Validate>
void validate_axis_keys(const T& values, const Validate& validate) {
    if constexpr (ac_detail::io::is_range_v<T>) {
        for (const auto& value : values) validate_axis_keys(value, validate);
    } else {
        validate(values);
    }
}

template<class T>
decltype(auto) scan_kuma_fields(T& target) {
    if constexpr (is_tuple<T>::value) return (target);
    else return kuma_fields(target);
}

template<class T>
consteval bool scan_uses_existing_shape() {
    if constexpr (is_vector<T>::value || is_deque<T>::value || is_list<T>::value) {
        return true;
    } else if constexpr (is_fixed_array<T>::value) {
        return scan_uses_existing_shape<typename T::value_type>();
    } else if constexpr (is_tuple<T>::value || requires(T& value) { kuma_fields(value); }) {
        using Fields = std::remove_cvref_t<decltype(scan_kuma_fields(std::declval<T&>()))>;
        return []<std::size_t... I>(std::index_sequence<I...>) {
            return (scan_uses_existing_shape<std::remove_cvref_t<std::tuple_element_t<I, Fields>>>() || ...);
        }(std::make_index_sequence<std::tuple_size_v<Fields>>{});
    } else {
        return false;
    }
}

template<class T>
void scan_kuma_sequence(T& target) {
    if constexpr (!scan_uses_existing_shape<T>()) {
        target = read<T>();
    } else if constexpr (is_tuple<T>::value || requires(T& value) { kuma_fields(value); }) {
        std::apply([](auto&... fields) { (scan_kuma_sequence(fields), ...); }, scan_kuma_fields(target));
    } else {
        for (auto&& element : target) {
            if constexpr (std::same_as<typename T::value_type, bool>)
                element = read<bool>();
            else
                scan_kuma_sequence(element);
        }
    }
}

template<std::size_t Axis, class R>
auto checked_axis_sum(const R& values) {
    if (!::ac_detail::nested_sum::rectangular(values))
        throw std::invalid_argument("axis_sum: expected a rectangular array");
    return ::ac_detail::nested_sum::axis_sum_impl<Axis, true>(values);
}

template<std::size_t Axis, bool Maximum, class R,
         class Validate = decltype([](const auto& value) { ::ac_detail::validate_ordered_finite(value); })>
auto checked_axis_extreme(const R& values, Validate validate = {}) {
    if (!::ac_detail::nested_sum::rectangular(values))
        throw std::invalid_argument("axis_min/axis_max: expected a rectangular array");
    validate_axis_keys(values, validate);
    if constexpr (Maximum) return ::axis_max<Axis>(values);
    else return ::axis_min<Axis>(values);
}

// Give the owned Kuma views a forward iterator for standard range algorithms.
// A copied cursor keeps its position; a dereference always yields an owning value.
template<class T, class R>
class ForwardValues {
    const R* values_;
    using Cursor = decltype(std::begin(std::declval<const R&>()));
    using End = decltype(std::end(std::declval<const R&>()));

public:
    explicit ForwardValues(const R& values) : values_(&values) {}

    struct Iterator {
        using iterator_concept = std::forward_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        const R* source = nullptr;
        Cursor cursor{};
        std::uint64_t position = 0;

        T operator*() const { return T(*cursor); }
        Iterator& operator++() {
            ++cursor;
            ++position;
            return *this;
        }
        Iterator operator++(int) {
            auto previous = *this;
            ++*this;
            return previous;
        }
        bool operator==(const Iterator& other) const {
            return source == other.source && position == other.position;
        }
        friend difference_type operator-(const Iterator& left, const Iterator& right) {
            const auto delta = static_cast<__int128>(left.position) - right.position;
            if (delta < std::numeric_limits<difference_type>::min()
                    || delta > std::numeric_limits<difference_type>::max())
                throw std::overflow_error("range index exceeds iterator difference range");
            return static_cast<difference_type>(delta);
        }
    };

    struct Sentinel {
        End end{};
        friend bool operator==(const Iterator& iterator, const Sentinel& sentinel) {
            return iterator.cursor == sentinel.end;
        }
    };

    Iterator begin() const { return {values_, std::begin(*values_), 0}; }
    Sentinel end() const { return {std::end(*values_)}; }
};

template<class T, class R>
auto forward_values(const R& values) { return ForwardValues<T, R>(values); }

template<class T, class V, class... Rest>
T call_spread_value(std::size_t index, V& values, Rest&... rest) {
    if (index < values.size()) {
        using Item = typename V::value_type;
        using Value = std::remove_cvref_t<T>;
        if constexpr (std::same_as<T, Item>) return std::move(values[index]);
        else if constexpr (std::same_as<T, const Value&> && std::same_as<Item, Value>
                           && std::is_lvalue_reference_v<decltype(values[index])>) return values[index];
        else if constexpr (std::is_lvalue_reference_v<T>
                           && std::same_as<Item, std::reference_wrapper<std::remove_reference_t<T>>>)
            return values[index].get();
        else throw std::invalid_argument("call spread: array element type does not match parameter type");
    }
    if constexpr (sizeof...(Rest) != 0) return call_spread_value<T>(index - values.size(), rest...);
    else throw std::length_error("call spread: array length does not match parameter count");
}

template<bool Last, class Range, class Predicate, class Projection = std::identity>
int checked_view_index(const Range& values, Predicate predicate, Projection projection = {}) {
    std::size_t index = 0;
    std::optional<std::size_t> match;
    for (const auto& item : values) {
        if (std::invoke(predicate, std::invoke(projection, item))) {
            if constexpr (!Last) return ::ac_detail::checked_range_index(index);
            match = index;
        }
        ++index;
    }
    return ::ac_detail::checked_range_index(match.value_or(index));
}

template<class Range, class Predicate = std::equal_to<>, class Projection = std::identity>
int checked_view_adjacent_index(const Range& values, Predicate predicate = {}, Projection projection = {}) {
    auto left = std::begin(values);
    const auto end = std::end(values);
    if (left == end) return 0;
    auto right = left;
    ++right;
    std::size_t index = 0;
    for (; right != end; ++left, ++right, ++index) {
        const auto a = std::invoke(projection, *left);
        const auto b = std::invoke(projection, *right);
        if (std::invoke(predicate, a, b)) return ::ac_detail::checked_range_index(index);
    }
    return ::ac_detail::checked_range_index(index + 1);
}

enum class AdjacentKind { All, Any, Filter };

template<class T, std::size_t Width, AdjacentKind Kind, class R, class Pred>
auto checked_view_adjacent(const R& values, Pred predicate) {
    auto first = std::begin(values);
    const auto last = std::end(values);
    if constexpr (Kind == AdjacentKind::Filter) {
        std::vector<T> result;
        auto it = first;
        for (std::size_t i = 1; i < Width && it != last; ++i, ++it)
            result.emplace_back(*it);
        ::ac_detail::adjacent::for_each_window<Width>(first, last, [&](const auto& window) {
            if (::ac_detail::adjacent::matches(window, predicate)) result.emplace_back(*window.back());
            return true;
        });
        return result;
    } else {
        constexpr bool all = Kind == AdjacentKind::All;
        bool result = all;
        ::ac_detail::adjacent::for_each_window<Width>(first, last, [&](const auto& window) {
            if (::ac_detail::adjacent::matches(window, predicate) == all) return true;
            result = !all;
            return false;
        });
        return result;
    }
}

template<class T, bool Minimum, bool Maximum, class R,
         class Validate = decltype([](const T& value) { ::ac_detail::validate_ordered_finite(value); })>
auto checked_view_extrema(const R& values, Validate validate = {}) {
    std::optional<T> low, high;
    for (const auto& element : values) {
        T value(element);
        validate(value);
        if constexpr (Minimum) {
            if (!low || value < *low) low.emplace(value);
        }
        if constexpr (Maximum) {
            if (!high || *high < value) high.emplace(std::move(value));
        }
    }
    if constexpr (Minimum && Maximum) {
        if (!low) return std::optional<std::pair<T, T>>{};
        return std::optional<std::pair<T, T>>(std::in_place, std::move(*low), std::move(*high));
    } else if constexpr (Minimum) return low;
    else return high;
}

template<bool Flip, class R,
         class Validate = decltype([](const auto& key) { ::ac_detail::validate_ordered_finite(key); })>
auto checked_swap_key_value(const R& values, Validate validate = {}) {
    using Item = std::ranges::range_value_t<R>;
    if constexpr (Flip) {
        using Key = std::remove_cvref_t<decltype(std::get<1>(std::declval<Item>()))>;
        using Mapped = std::remove_cvref_t<decltype(std::get<0>(std::declval<Item>()))>;
        std::map<Key, Mapped> result;
        for (const auto& item : values) {
            const auto& key = std::get<1>(item);
            validate(key);
            if (!result.try_emplace(key, std::get<0>(item)).second)
                throw std::invalid_argument("swap_key_value: duplicated values are not invertible");
        }
        return result;
    } else {
        if constexpr (requires { values.size(); }) {
            if (values.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()))
                throw std::length_error("swap_key_value: input too large for i32 indices");
        }
        std::map<Item, int> result;
        int index = 0;
        for (const auto& key : values) {
            if (index == std::numeric_limits<int>::max())
                throw std::length_error("swap_key_value: input too large for i32 indices");
            validate(key);
            if (!result.try_emplace(key, index++).second)
                throw std::invalid_argument("swap_key_value: duplicated values are not invertible");
        }
        return result;
    }
}

template<class Map, class Compare>
auto stable_sort_by_mapped_value(const Map& source, Compare compare) {
    using Item = std::pair<typename Map::key_type, typename Map::mapped_type>;
    std::vector<Item> result(source.begin(), source.end());
    std::stable_sort(result.begin(), result.end(), [&](const Item& left, const Item& right) {
        return std::invoke(compare, left.second, right.second);
    });
    return result;
}

template<class I>
std::size_t checked_vector_index(I index, std::size_t size, bool allow_end,
                                 const char* bounds_error = "vector index out of range") {
    if constexpr ((!std::integral<I> && !std::same_as<I, __int128>
                   && !std::same_as<I, unsigned __int128>) || std::same_as<I, bool>) {
        throw std::invalid_argument("vector index must have an integer type other than bool");
    } else {
        if constexpr (std::numeric_limits<I>::is_signed) {
            if (index < 0) throw std::out_of_range(bounds_error);
        }
        if constexpr (std::numeric_limits<I>::digits > std::numeric_limits<std::size_t>::digits) {
            if (index > static_cast<I>(std::numeric_limits<std::size_t>::max()))
                throw std::out_of_range(bounds_error);
        }
        const auto offset = static_cast<std::size_t>(index);
        if (offset > size || (!allow_end && offset == size))
            throw std::out_of_range(bounds_error);
        return offset;
    }
}

template<class T, class I>
void vector_insert_at(std::vector<T>& values, I index, T&& item) {
    const auto offset = checked_vector_index(index, values.size(), true);
    values.insert(values.begin() + static_cast<typename std::vector<T>::difference_type>(offset),
                  std::move(item));
}

template<class T, class I>
void vector_erase_at(std::vector<T>& values, I index) {
    const auto offset = checked_vector_index(index, values.size(), false);
    values.erase(values.begin() + static_cast<typename std::vector<T>::difference_type>(offset));
}

template<class T, class L, class R>
void vector_erase_range(std::vector<T>& values, L left, R right) {
    const auto size = values.size();
    const auto first = checked_vector_index(left, size, true);
    const auto last = checked_vector_index(right, size, true);
    if (first > last) throw std::out_of_range("vector erase_range endpoints are reversed");
    if (first == last) return;
    using Difference = typename std::vector<T>::difference_type;
    values.erase(values.begin() + static_cast<Difference>(first),
                 values.begin() + static_cast<Difference>(last));
}

template<class T, class I>
T vector_pop_at(std::vector<T>& values, I index) {
    const auto offset = checked_vector_index(index, values.size(), false);
    T item = values[offset];
    values.erase(values.begin() + static_cast<typename std::vector<T>::difference_type>(offset));
    return item;
}

template<class R, class I>
auto sequence_index_iterator(R& values, I index, bool allow_end) {
    const auto offset = checked_vector_index(index, values.size(), allow_end, "sequence index out of range");
    using Difference = typename R::difference_type;
    if (offset > static_cast<std::size_t>(std::numeric_limits<Difference>::max()))
        throw std::out_of_range("sequence index out of range");
    return std::next(values.begin(), static_cast<Difference>(offset));
}

template<class Target, class Expected, class Value>
constexpr decltype(auto) sequence_literal_numeric(Value&& value) {
    if constexpr (std::same_as<Target, Expected>) return static_cast<Expected>(value);
    else return std::forward<Value>(value);
}

template<class T> inline constexpr bool is_index_edit_sequence = false;
template<class T, class A> inline constexpr bool is_index_edit_sequence<std::vector<T, A>> = true;
template<class T, class A> inline constexpr bool is_index_edit_sequence<std::deque<T, A>> = true;
template<class T, class A> inline constexpr bool is_index_edit_sequence<std::list<T, A>> = true;
template<class T, class A> inline constexpr bool is_index_edit_sequence<std::basic_string<char, T, A>> = true;

template<class R>
inline constexpr bool is_index_emplace_sequence = is_index_edit_sequence<R>
    && !requires { typename R::traits_type; };

template<class R, class I>
void sequence_insert_at(R& values, I index, typename R::value_type&& item) {
    values.insert(sequence_index_iterator(values, index, true), std::move(item));
}

template<class R, class I, class... Args>
void sequence_emplace_at(R& values, I index, Args&&... args) {
    using Item = typename R::value_type;
    auto item = Item(std::forward<Args>(args)...);
    sequence_insert_at(values, index, std::move(item));
}

template<class T>
auto sequence_emplace_arg(T value) {
    if constexpr (std::same_as<T, std::vector<bool>::reference>) return static_cast<bool>(value);
    else return value;
}

template<class R, class I>
void sequence_erase_at(R& values, I index) {
    values.erase(sequence_index_iterator(values, index, false));
}

template<class R, class L, class U>
void sequence_erase_range(R& values, L left, U right) {
    const auto first_index = checked_vector_index(left, values.size(), true, "sequence index out of range");
    const auto last_index = checked_vector_index(right, values.size(), true, "sequence index out of range");
    if (first_index > last_index) throw std::out_of_range("sequence erase_range endpoints are reversed");
    if (first_index == last_index) return;
    auto first = sequence_index_iterator(values, first_index, true);
    auto last = sequence_index_iterator(values, last_index, true);
    values.erase(first, last);
}

template<class R, class I>
typename R::value_type sequence_pop_at(R& values, I index) {
    auto at = sequence_index_iterator(values, index, false);
    typename R::value_type item = *at;
    values.erase(at);
    return item;
}

template<class T, class Less = std::less<>,
         class Validate = decltype([](const T& item) { ::ac_detail::validate_ordered_finite(item); })>
void list_merge(std::list<T>& target, std::list<T>& source, Less less = {}, Validate validate = {}) {
    if (&target == &source) return;
    if (source.size() > target.max_size() - target.size())
        throw std::length_error("merge: combined size exceeds list max_size");
    if constexpr (std::is_same_v<Less, std::less<>>) {
        for (const auto& value : target) validate(value);
        for (const auto& value : source) validate(value);
    }
    const auto compare = std::ref(less);
    if (!std::is_sorted(target.cbegin(), target.cend(), compare)
            || !std::is_sorted(source.cbegin(), source.cend(), compare))
        throw std::invalid_argument("merge: both lists must be sorted");
    target.merge(source, compare);
}

template<class T, class Position, class Left = long long, class Right = long long>
void checked_list_splice(std::list<T>& target, Position position, std::list<T>& source,
                         std::optional<Left> left = {}, std::optional<Right> right = {}) {
    const auto pos = checked_vector_index(position, target.size(), true, "splice: destination out of range");
    const bool same = &target == &source;
    const auto first = left ? checked_vector_index(*left, source.size(), right.has_value(),
                                                   "splice: source index out of range") : 0;
    const auto last = right ? checked_vector_index(*right, source.size(), true, "splice: source index out of range")
                            : left ? first + 1 : source.size();
    if (first > last) throw std::out_of_range("splice: source endpoints are reversed");
    if (same && !left) throw std::invalid_argument("splice: moving all nodes requires distinct lists");
    if (same && right && first <= pos && pos < last)
        throw std::invalid_argument("splice: destination lies in the moved range");
    if (!same && last - first > target.max_size() - target.size())
        throw std::length_error("splice: combined size exceeds list max_size");
    if (first == last) return;
    using Difference = typename std::list<T>::difference_type;
    const auto destination = std::next(target.cbegin(), static_cast<Difference>(pos));
    if (!left) target.splice(destination, source);
    else {
        const auto begin = std::next(source.cbegin(), static_cast<Difference>(first));
        if (right) target.splice(destination, source, begin, std::next(begin, static_cast<Difference>(last - first)));
        else target.splice(destination, source, begin);
    }
}

template<class T>
void list_splice(std::list<T>& target, long long position, std::list<T>& source,
                 std::optional<long long> left = {}, std::optional<long long> right = {}) {
    checked_list_splice(target, position, source, left, right);
}

template<class T>
std::set<T> read_set(int size) {
    std::set<T> result;
    for (int i = 0; i < size; ++i)
        ::ac_detail::collection::insert_checked(result, read<T>());
    return result;
}

template<class C, class R,
         class Validate = decltype([](const auto& key) { ::ac_detail::validate_ordered_finite(key); })>
C associative_from_rows(const R& rows, Validate validate = {}) {
    C result;
    for (const auto& row : rows) {
        if constexpr (requires { typename C::mapped_type; }) {
            validate(std::get<0>(row));
            if constexpr (requires { result.insert_or_assign(std::get<0>(row), std::get<1>(row)); })
                result.insert_or_assign(std::get<0>(row), std::get<1>(row));
            else
                result.emplace(std::get<0>(row), std::get<1>(row));
        } else {
            validate(row);
            result.emplace(row);
        }
    }
    return result;
}

template<class C,
         class Validate = decltype([](const auto& key) { ::ac_detail::validate_ordered_finite(key); })>
C read_associative(long long n, Validate validate = {}) {
    return read_counted_associative<C>(dimension(n), validate);
}

template<class T, class Validate = decltype([](const T& key) { ::ac_detail::validate_ordered_finite(key); })>
SetPriorityQueue<T> read_setpq(long long count, const SetPriorityOrder<T>& order, Validate validate = {}) {
    return read_setpq_with<T>(dimension(count), order, [] { return read<T>(); }, std::ref(validate));
}

template<class Heap, class Validate = decltype([](const auto& value) { ::ac_detail::validate_ordered_finite(value); })>
Heap make_checked_heap(std::vector<typename Heap::value_type> values, Validate validate = {}) {
    for (const auto& value : values) validate(value);
    return Heap(typename Heap::value_compare{}, std::move(values));
}

template<class C, bool CheckFinite = false,
         class Validate = decltype([](const auto& value) { ::ac_detail::validate_ordered_finite(value); })>
C read_container(long long n, Validate validate = {}) {
    const int size = dimension(n);
    if constexpr (CheckFinite)
        return read_linear_container<C>(size, validate);
    else
        return read_linear_container<C>(size);
}

template<class K, class V>
std::map<K, V> read_dict(long long n) {
    const int size = dimension(n);
    std::map<K, V> result;
    for (int i = 0; i < size; ++i) {
        auto key = read<K>();
        ::ac_detail::validate_ordered_finite(key);
        auto value = read<V>();
        result.insert_or_assign(std::move(key), std::move(value));
    }
    return result;
}

template<class T>
std::set<T> set_from_vector(const std::vector<T>& values) {
    std::set<T> result;
    for (const auto& item : values)
        ::ac_detail::collection::insert_checked(result, item);
    return result;
}

template<class T>
std::vector<T> read_vec(long long n, long long base = 0) {
    const int padding = base > 0 ? dimension(base) : 0;
    const int size = dimension(static_cast<long long>(dimension(n)) + padding);
    if (static_cast<std::size_t>(size) > std::vector<T>{}.max_size()) {
        error("input vector exceeds max_size");
    }
    if (size == 0) return {};
    std::vector<T> values;
    values.reserve(size);
    values.resize(padding);
    for (int i = padding; i < size; ++i) values.push_back(read<T>());
    return values;
}

template<class T>
std::vector<std::vector<T>> read_mat(long long h, long long w, long long base = 0) {
    const int padding = base > 0 ? dimension(base) : 0;
    const int height = dimension(static_cast<long long>(dimension(h)) + padding);
    const int width = dimension(static_cast<long long>(dimension(w)) + padding);
    const auto rows = static_cast<std::size_t>(height);
    const auto cols = static_cast<std::size_t>(width);
    const auto element_limit = std::vector<T>{}.max_size();
    if (rows > std::vector<std::vector<T>>{}.max_size() || cols > element_limit) {
        error("input matrix dimension exceeds max_size");
    }
    if (cols != 0 && rows > std::numeric_limits<std::size_t>::max() / cols) {
        error("input matrix size overflows size_t");
    }
    if (rows * cols > element_limit) error("input matrix exceeds max_size");
    // in_mat constructs an inner row even when height is zero; avoid that allocation.
    if (height == 0 || width == 0) return std::vector<std::vector<T>>(rows);
    std::vector<std::vector<T>> values;
    values.reserve(height);
    for (int i = 0; i < padding; ++i) values.emplace_back(cols);
    for (int i = padding; i < height; ++i) values.push_back(read_vec<T>(w, padding));
    return values;
}

template<class T>
std::vector<std::vector<std::vector<T>>> read_mat3(long long n, long long m,
                                                  long long k, long long base = 0) {
    using Row = std::vector<T>;
    using Plane = std::vector<Row>;
    using Volume = std::vector<Plane>;
    const auto padding = base > 0 ? static_cast<std::size_t>(dimension(base)) : 0;
    const auto size_with_padding = [padding](long long extent) {
        const auto size = static_cast<long long>(dimension(extent)) + static_cast<long long>(padding);
        return static_cast<std::size_t>(dimension(size));
    };
    const auto depth = size_with_padding(n), height = size_with_padding(m), width = size_with_padding(k);
    const auto rows = static_cast<__int128>(depth) * height;
    if (depth > Volume{}.max_size() || height > Plane{}.max_size() || width > Row{}.max_size()
        || rows > Plane{}.max_size() || rows * width > Row{}.max_size()) {
        error("input 3D array exceeds max_size");
    }

    Volume values(depth);
    for (std::size_t i = 0; i < depth; ++i) {
        auto& plane = values[i];
        plane.resize(height);
        for (std::size_t j = 0; j < height; ++j) {
            auto& row = plane[j];
            if (i < padding || j < padding) {
                row.resize(width);
                continue;
            }
            row.reserve(width);
            row.resize(padding);
            while (row.size() < width) row.push_back(read<T>());
        }
    }
    return values;
}

template<class T>
std::vector<T> read_all() {
    std::vector<T> result;
    while (true) {
        std::cin >> std::ws;
        if (std::cin.bad()) error("input failed");
        if (std::cin.eof()) break;
        check_input();
        result.push_back(read<T>());
    }
    return result;
}

inline std::string read_line() {
    std::string value;
    std::getline(std::cin, value);
    check_input();
    if (!value.empty() && value.back() == '\r') value.pop_back();
    return value;
}

inline std::string read_line_after_whitespace() {
    std::cin >> std::ws;
    return read_line();
}

template<class T> requires std::is_same_v<T, std::string>
std::string read_line_as() {
    return read_line();
}

inline std::vector<std::string> read_all_lines() {
    std::vector<std::string> result;
    std::string line;
    while (std::getline(std::cin, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        check_input();
        result.push_back(std::move(line));
    }
    if (std::cin.bad()) error("input failed");
    if (!std::cin.eof()) check_input();
    return result;
}

template<class T> requires std::is_same_v<T, std::string>
std::vector<std::string> read_all_lines_as() {
    return read_all_lines();
}

inline void discard_line() {
    check_input();
    if (!std::cin.eof()) {
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        check_input();
    }
}

// Match the generated declaration itself, not C++ classes that inherit it.
template<class T>
concept GeneratedRecord = requires(const T& value) {
    requires std::same_as<typename T::kuma_gen_owned_record, void>;
    typename T::kuma_gen_value_types;
    { &T::kuma_gen_value_fields } ->
        std::same_as<decltype(value.kuma_gen_value_fields()) (T::*)() const>;
};

// One conversion puts this fallback below native insertion overloads,
// including user-defined operator templates with exact stream parameters.
struct RecordOutputFallback {
    std::ostream& stream;
    RecordOutputFallback(std::ostream& output) : stream(output) {}
};


// Native range/adaptor insertion templates do not constrain their elements.
// Check the formatter's leaves before advertising an ostream overload.
template<class T, class... Seen>
consteval bool record_output_supported() {
    using U = std::remove_cvref_t<T>;
    if constexpr ((std::same_as<U, Seen> || ...)) {
        return false;
    } else if constexpr (GeneratedRecord<U>) {
        return record_output_supported<decltype(std::declval<const U&>().kuma_gen_value_fields()), Seen..., U>();
    } else if constexpr (is_tuple<U>::value) {
        return []<std::size_t... I>(std::index_sequence<I...>) {
            return (record_output_supported<std::tuple_element_t<I, U>, Seen..., U>() && ...);
        }(std::make_index_sequence<std::tuple_size_v<U>>{});
    } else if constexpr (::ac_detail::io::is_range_v<U>) {
        return record_output_supported<decltype(*std::begin(std::declval<const U&>())), Seen..., U>();
    } else if constexpr (is_optional<U>::value || requires { typename U::container_type; typename U::value_type; }) {
        return record_output_supported<typename U::value_type, Seen..., U>() &&
            requires(std::ostream& out, const U& leaf) { out << leaf; };
    } else {
        return requires(std::ostream& out, const U& leaf) { out << leaf; };
    }
}

struct PrintOptions {
    std::string sep = " ";
    std::string row_sep = "\n";
    std::string end = "\n";
    bool flush = false;
};

template<class T>
void write_value_to(const T& value, const PrintOptions& options, std::ostream& output) {
    using U = std::remove_cvref_t<T>;
#ifdef kuma_gen_struct_format
    if constexpr (::kuma_struct_format::describes_any<T, 0, false>())
        ::kuma_struct_format::write(output, value, &output == &std::cerr);
    else
#endif
    if constexpr (is_vector<U>::value || is_deque<U>::value || is_cpp_sequence<U>::value || is_associative<U>::value || is_kuma_view<U>::value) {
        using E = typename U::value_type;
        const auto& separator = (is_vector<E>::value || is_deque<E>::value || is_cpp_sequence<E>::value || is_associative<E>::value || is_tuple<E>::value || requires(const E& v) { kuma_fields(v); })
            ? options.row_sep : options.sep;
        bool first = true;
        for (const auto& item : value) {
            if (!first && !std::is_same_v<E, char>) output << separator;
            first = false;
            if constexpr (is_vector<U>::value && std::is_same_v<E, bool>) write_value_to(static_cast<bool>(item), options, output);
            else write_value_to(item, options, output);
        }
    } else if constexpr (requires { kuma_fields(value); }) {
        write_value_to(kuma_fields(value), options, output);
    } else if constexpr (is_tuple<U>::value) {
        bool first = true;
        std::apply([&](const auto&... fields) {
            auto emit = [&](const auto& field) {
                if (!first) output << options.sep;
                first = false;
                write_value_to(field, options, output);
            };
            (emit(fields), ...);
        }, value);
    } else {
        write_scalar_value(output, value);
    }
}

template<class T>
void write_value(const T& value, const PrintOptions& options) {
    write_value_to(value, options, std::cout);
}

template<class Emit>
void print_with(const PrintOptions& options, Emit emit_values) {
    bool first = true;
    auto emit = [&](const auto& value) {
        if (!first) std::cout << options.sep;
        first = false;
        write_value(value, options);
    };
    emit_values(emit);
    std::cout << options.end;
    if (options.flush) std::cout.flush();
}

template<class... Ts>
void (print)(const PrintOptions& options, const Ts&... values) {
    print_with(options, [&](const auto& emit) { (emit(values), ...); });
}

struct Range;
class CombinationIndicesView;
template<class T> class CombinationsView;

// Only preview exact Kuma ranges that can be restarted without consuming input.
template<class T> inline constexpr bool debug_preview_range = false;
template<> inline constexpr bool debug_preview_range<Range> = true;
template<> inline constexpr bool debug_preview_range<CombinationIndicesView> = true;
template<class T> inline constexpr bool debug_preview_range<CombinationsView<T>> = true;
template<class T> inline constexpr bool debug_preview_range<SubmasksView<T>> = true;

template<class T>
void debug_write_value(const T& value, const PrintOptions& options) {
#ifdef kuma_gen_struct_format
    if constexpr (::kuma_struct_format::describes_any<T>())
        ::kuma_struct_format::write(std::cerr, value, true);
    else
#endif
    if constexpr (debug_preview_range<T>) {
        constexpr std::size_t max_elements = 100; // Same element limit as trace.
        auto it = value.begin();
        const auto end = value.end();
        using Item = std::remove_cvref_t<decltype(*it)>;
        // Match the existing Kuma writer for submasks and stock streaming for
        // the other exact views (including the formatting of combination rows).
        auto separate = [&] {
            if constexpr (is_kuma_view<T>::value) std::cerr << options.sep;
            else std::cerr << ac_detail::io::natural_range_sep_v<Item>;
        };
        std::size_t count = 0;
        for (; it != end && count < max_elements; ++it, ++count) {
            if (count != 0) separate();
            if constexpr (is_kuma_view<T>::value) write_value_to(*it, options, std::cerr);
            else ac_detail::output::write_item(std::cerr, *it);
        }
        if (it != end) {
            separate();
            std::cerr << "...";
        }
    } else {
        write_value_to(value, options, std::cerr);
    }
}

template<class... Ts>
void debug_print(const PrintOptions& options, const Ts&... values) {
    bool first = true;
    auto emit = [&](const auto& value) {
        if (!first) std::cerr << options.sep;
        first = false;
        debug_write_value(value, options);
    };
    (emit(values), ...);
    std::cerr << options.end;
    if (options.flush) std::cerr.flush();
}

template<class T>
auto sum(const std::vector<T>& values) {
    static_assert(std::is_arithmetic_v<T>, "sum requires a one-dimensional numeric vector");
    using Result = std::conditional_t<std::is_integral_v<T>, std::common_type_t<long long, T>, T>;
    Result result{};
    for (const auto& value : values) result += static_cast<Result>(value);
    return result;
}

template<class T, class F>
auto map(const std::vector<T>& values, F callback) {
    // The generated callback takes owned values; map_vec materializes its result.
    return ::map_vec(values, std::move(callback));
}

template<class T, class F>
std::vector<T> filter(const std::vector<T>& values, F callback) {
    // Evaluate every predicate now, retaining the input order and no callback.
    return ::filter_vec(values, std::move(callback));
}

template<bool CheckFinite = true, class R, class Key, class Compare>
auto argsort_by(const R& values, Key key, Compare compare) {
    using KeyValue = std::decay_t<std::invoke_result_t<Key&, std::ranges::range_reference_t<const R>>>;
    std::vector<KeyValue> keys;
    if constexpr (requires { values.size(); })
        keys.reserve(::ac_detail::checked_range_index(values.size()));
    for (const auto& value : values) {
        if (keys.size() == static_cast<std::size_t>(std::numeric_limits<int>::max()))
            throw std::length_error("argsort: input too large");
        auto projected = std::invoke(key, value);
        if constexpr (CheckFinite) ::ac_detail::validate_ordered_finite(projected);
        keys.push_back(std::move(projected));
    }
    return ::argsort(keys, std::move(compare));
}

template<class T>
void sort(std::vector<T>& values) {
    std::sort(values.begin(), values.end());
}

template<class T>
long long algorithm_index(T value) {
    static_assert(std::is_integral_v<T> && !std::is_same_v<T, bool>,
                  "algorithm start/end must be integer indices");
    return numeric_cast<long long>(value);
}

template<class T>
long long checked_algorithm_index(T value) {
    if (value < 0 || static_cast<u128>(value) > static_cast<u128>(std::numeric_limits<long long>::max()))
        error("algorithm range requires 0 <= start <= end <= size");
    return static_cast<long long>(value);
}

template<class R>
auto algorithm_bounds(R& values, long long start, std::optional<long long> end) {
    const auto size = numeric_cast<long long>(std::size(values));
    const auto stop = end.value_or(size);
    if (start < 0 || stop < start || stop > size)
        error("algorithm range requires 0 <= start <= end <= size");
    const auto first = std::begin(values);
    using Difference = std::iter_difference_t<decltype(first)>;
    const auto left = std::next(first, static_cast<Difference>(start));
    return std::pair{left, std::next(left, static_cast<Difference>(stop - start))};
}

template<class R, class F = std::less<>>
void sort_range(R& values, long long start, std::optional<long long> end, F compare = {}) {
    auto [first, last] = algorithm_bounds(values, start, end);
    std::sort(first, last, std::move(compare));
}

template<bool Stable, class R, class Validate, class Compare, class Projection = std::identity>
void sequence_sort(R& values, long long start, std::optional<long long> end, Validate validate,
                   Compare compare, Projection project = {}) {
    auto [first, last] = algorithm_bounds(values, start, end);
    if constexpr (!std::same_as<Validate, std::nullptr_t>)
        for (auto it = first; it != last; ++it) validate(*it);
    const auto less = [&](const auto& left, const auto& right) {
        return std::invoke(compare, std::invoke(project, left), std::invoke(project, right));
    };
    if constexpr (!std::ranges::random_access_range<R>) {
        if constexpr (is_index_edit_sequence<R>) {
            // Among the index-edit sequences, only std::list is non-random-access.
            if (first != values.begin() || last != values.end()) {
                std::vector<decltype(first)> order;
                order.reserve(end.value_or(numeric_cast<long long>(values.size())) - start);
                for (auto it = first; it != last; ++it) order.push_back(it);
                // Plan the order before splicing so callbacks see the list intact.
                std::stable_sort(order.begin(), order.end(),
                                 [&](auto left, auto right) { return less(*left, *right); });
                for (auto it : order) values.splice(last, values, it);
                return;
            }
        }
        values.sort(less);
    } else if constexpr (Stable) std::stable_sort(first, last, less);
    else std::sort(first, last, less);
}

template<class T, class A, class Compare = std::nullptr_t>
void sort_range(std::list<T, A>& values, long long start, std::optional<long long> end, Compare compare = {}) {
    if constexpr (std::same_as<Compare, std::nullptr_t>) {
        const auto validate = [](const auto& item) { ::ac_detail::validate_ordered_finite(item); };
        sequence_sort<false>(values, start, end, validate, std::less<>{});
    } else {
        sequence_sort<false>(values, start, end, nullptr, std::move(compare));
    }
}

template<class R>
auto sequence_sort_copy(R&& values) {
    if constexpr (std::same_as<std::remove_cvref_t<R>, std::string_view>)
        return std::string(values);
    else
        return std::remove_cvref_t<R>(std::forward<R>(values));
}

template<class T, std::size_t N>
auto sequence_sort_copy(std::span<T, N> values) {
    return std::vector<std::remove_cv_t<T>>(values.begin(), values.end());
}

template<bool Stable, class R, class Validate, class Compare, class Projection>
void sequence_sort_mixed(R& values, long long start, std::optional<long long> end,
                         Validate validate, Compare compare, Projection project) {
    sequence_sort<Stable>(values, start, end, std::move(validate), std::move(compare), std::move(project));
}

template<bool Stable, class T, class A, class Validate, class Compare, class Projection>
void sequence_sort_mixed(std::forward_list<T, A>& values, long long start, std::optional<long long> end,
                         Validate validate, Compare compare, Projection project) {
    if (start != 0 || end) error("list sort requires the whole sequence");
    if constexpr (!std::same_as<Validate, std::nullptr_t>)
        for (const auto& item : values) validate(item);
    values.sort([&](const auto& left, const auto& right) {
        return std::invoke(compare, std::invoke(project, left), std::invoke(project, right));
    });
}

template<class R>
void reverse_range(R& values, long long start, std::optional<long long> end) {
    auto [first, last] = algorithm_bounds(values, start, end);
    std::reverse(first, last);
}

template<class T>
std::vector<T> sorted(std::vector<T> values) {
    kuma_rt::sort(values);
    return values;
}

template<class T>
void reverse(std::vector<T>& values) {
    std::reverse(values.begin(), values.end());
}

template<class T>
std::vector<T> reversed(std::vector<T> values) {
    kuma_rt::reverse(values);
    return values;
}

enum class BoundKind { Lower, Upper, Equal };

template<class R, class Search>
auto checked_view_binary_search(const R& values, Search search) {
    const auto first = std::begin(values);
    const auto end = std::end(values);
    std::uint64_t count = 0;
    if constexpr (std::same_as<R, Range>) {
        if (first != end) {
            const __int128 difference = static_cast<__int128>(values.last) - values.first;
            const __int128 width = difference > 0 ? difference : -difference;
            const __int128 stride = values.step > 0 ? values.step : -static_cast<__int128>(values.step);
            count = static_cast<std::uint64_t>((width - 1) / stride + 1);
        }
    } else {
        for (auto it = first; it != end; ++it) ++count;
    }

    const auto advance = [](auto& it, std::uint64_t offset) {
        if constexpr (std::same_as<R, Range>) {
            const __int128 value = static_cast<__int128>(it.value) + static_cast<__int128>(it.step) * offset;
            it.done = it.step > 0 ? value >= it.stop : value <= it.stop;
            if (!it.done) it.value = static_cast<long long>(value);
        } else {
            for (; offset != 0; --offset) ++it;
        }
    };
    const auto boundary = [&](auto precedes) {
        auto position = first;
        auto remaining = count;
        std::uint64_t index = 0;
        while (remaining != 0) {
            const auto half = remaining / 2;
            auto middle = position;
            advance(middle, half);
            if (precedes(*middle)) {
                position = middle;
                ++position;
                index += half + 1;
                remaining -= half + 1;
            } else {
                remaining = half;
            }
        }
        return std::pair{position, index};
    };
    return search(boundary);
}

template<BoundKind Kind, class R, class T, class Compare = std::less<>, class Projection = std::identity>
auto checked_view_bound(const R& values, const T& target, Compare comp = {}, Projection projection = {}) {
    return checked_view_binary_search(values, [&](const auto& boundary) {
        const auto less_than = [&](const auto& item) { return std::invoke(comp, std::invoke(projection, item), target); };
        const auto at_most = [&](const auto& item) { return !std::invoke(comp, target, std::invoke(projection, item)); };
        if constexpr (Kind == BoundKind::Lower) return ::ac_detail::checked_range_index(boundary(less_than).second);
        else if constexpr (Kind == BoundKind::Upper) return ::ac_detail::checked_range_index(boundary(at_most).second);
        else {
            const int lower = ::ac_detail::checked_range_index(boundary(less_than).second);
            return std::pair{lower, ::ac_detail::checked_range_index(boundary(at_most).second)};
        }
    });
}

template<class R, class T, class Compare = std::less<>, class Projection = std::identity>
bool checked_view_contains(const R& values, const T& target, Compare comp = {}, Projection projection = {}) {
    return checked_view_binary_search(values, [&](const auto& boundary) {
        const auto lower = boundary([&](const auto& item) {
            return std::invoke(comp, std::invoke(projection, item), target);
        }).first;
        return lower != std::end(values) && !std::invoke(comp, target, std::invoke(projection, *lower));
    });
}

template<class R, class Predicate, class Projection = std::identity>
int checked_view_partition(const R& values, Predicate predicate, Projection projection = {}) {
    return checked_view_binary_search(values, [&](const auto& boundary) {
        const auto found = boundary([&](const auto& item) { return std::invoke(predicate, std::invoke(projection, item)); });
        return ::ac_detail::checked_range_index(found.second);
    });
}

template<class T>
concept kuma_mask_integral = std::integral<T> && !std::is_same_v<T, bool> &&
    !std::is_same_v<T, char> && !std::is_same_v<T, signed char> && !std::is_same_v<T, unsigned char> &&
    !std::is_same_v<T, wchar_t> && !std::is_same_v<T, char8_t> && !std::is_same_v<T, char16_t> &&
    !std::is_same_v<T, char32_t> && sizeof(T) <= 8;

template<class T>
void mask_reject_negative(T mask) {
    static_assert(kuma_mask_integral<T>);
    if constexpr (std::is_signed_v<T>) {
        if (mask < 0) error("integer mask must not be negative");
    }
}

template<kuma_mask_integral T, kuma_mask_integral I>
bool mask_has_bit(T mask, I index) {
    mask_reject_negative(mask);
    using U = std::make_unsigned_t<T>;
    constexpr int width = std::numeric_limits<U>::digits;
    // Check before narrowing, including unsigned C++ indices wider than int.
    if (!std::in_range<int>(index) || index < 0 || index >= width)
        throw std::out_of_range("has_bit: bit position out of range");
    return ((static_cast<U>(mask) >> static_cast<int>(index)) & U{1}) != 0;
}

template<class T>
int mask_bit_count(T mask) {
    static_assert(kuma_mask_integral<T>);
    mask_reject_negative(mask);
    using U = std::make_unsigned_t<T>;
    return std::popcount(static_cast<U>(mask));
}

template<class T>
struct SetBitsView {
    static_assert(kuma_mask_integral<T>);
    using value_type = int;
    using Sentinel = std::default_sentinel_t;
    T mask;
    explicit SetBitsView(T value) : mask(value) { mask_reject_negative(mask); }
    struct Iterator {
        using value_type = int;
        using difference_type = std::ptrdiff_t;
        using iterator_concept = std::input_iterator_tag;
        std::make_unsigned_t<T> bits;
        bool done = false;
        int operator*() const { return std::countr_zero(bits); }
        Iterator& operator++() {
            bits &= bits - 1;
            done = bits == 0;
            return *this;
        }
        void operator++(int) { ++*this; }
        bool operator==(Sentinel) const { return done; }
    };
    Iterator begin() const {
        using U = std::make_unsigned_t<T>;
        const U bits = static_cast<U>(mask);
        return {bits, bits == 0};
    }
    Sentinel end() const { return {}; }
};

template<class T>
struct SubmasksView {
    static_assert(kuma_mask_integral<T>);
    using value_type = T;
    using Sentinel = std::default_sentinel_t;
    T mask;
    explicit SubmasksView(T value) : mask(value) { mask_reject_negative(mask); }
    struct Iterator {
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using iterator_concept = std::input_iterator_tag;
        T sub;
        T mask;
        bool done = false;
        T operator*() const { return sub; }
        Iterator& operator++() {
            if (sub == T{0}) {
                done = true;
                return *this;
            }
            using U = std::make_unsigned_t<T>;
            sub = static_cast<T>((static_cast<U>(sub) - 1) & static_cast<U>(mask));
            return *this;
        }
        void operator++(int) { ++*this; }
        bool operator==(Sentinel) const { return done; }
    };
    Iterator begin() const { return {mask, mask, false}; }
    Sentinel end() const { return {}; }
};

template<class T>
concept CollectionInteger = std::same_as<T, int> || std::same_as<T, long long>
    || std::same_as<T, std::size_t>;

// Holds only the input length and choice count. Dereferencing yields an
// independent index row, so saved rows survive advancing the iterator.
class CombinationIndicesView {
    long long n_;
    unsigned long long k_;
public:
    using value_type = std::vector<long long>;
    using Sentinel = std::default_sentinel_t;
    template<CollectionInteger K>
    CombinationIndicesView(std::size_t n, K k) : n_(0), k_(0) {
        if (std::cmp_less(k, 0)) throw std::invalid_argument("combination_indices: negative k");
        if (!std::in_range<long long>(n))
            throw std::length_error("combination_indices: vector length exceeds i64");
        n_ = static_cast<long long>(n);
        k_ = static_cast<unsigned long long>(k);
    }
    struct Iterator {
        using value_type = std::vector<long long>;
        using difference_type = std::ptrdiff_t;
        using iterator_concept = std::input_iterator_tag;
        long long n;
        value_type row;
        bool done;
        value_type operator*() const { return row; }
        Iterator& operator++() {
            for (std::size_t i = row.size(); i != 0; ) {
                --i;
                if (row[i] != n - static_cast<long long>(row.size() - i)) {
                    ++row[i];
                    for (std::size_t j = i + 1; j < row.size(); ++j)
                        row[j] = row[j - 1] + 1;
                    return *this;
                }
            }
            done = true;
            return *this;
        }
        void operator++(int) { ++*this; }
        bool operator==(Sentinel) const { return done; }
    };
    Iterator begin() const {
        if (std::cmp_greater(k_, n_)) return {n_, {}, true};
        value_type row(static_cast<std::size_t>(k_));
        std::iota(row.begin(), row.end(), 0LL);
        return {n_, std::move(row), false};
    }
    Sentinel end() const { return {}; }
};

// Own the source snapshot, not all combinations. Iterators borrow the view;
// each emitted row owns its values and may outlive both iterator and view.
template<class T>
class CombinationsView {
    CombinationIndicesView indices_;
    std::vector<T> values_;
public:
    using value_type = std::vector<T>;
    using Sentinel = std::default_sentinel_t;
    template<CollectionInteger K>
    explicit CombinationsView(const std::vector<T>& values, K k)
        : indices_(values.size(), k),
          values_(k > 0 && std::cmp_less_equal(k, values.size()) ? values : value_type{}) {}
    template<CollectionInteger K>
    explicit CombinationsView(std::vector<T>&& values, K k)
        : indices_(values.size(), k),
          values_(k > 0 && std::cmp_less_equal(k, values.size()) ? std::move(values) : value_type{}) {}
    CombinationsView(const CombinationsView&) = default;
    CombinationsView& operator=(const CombinationsView&) = default;
    // Reset the old index range along with the source values, including when k == 0.
    CombinationsView(CombinationsView&& other) noexcept
        : indices_(std::exchange(other.indices_, CombinationIndicesView(0, 1))),
          values_(std::move(other.values_)) {}
    CombinationsView& operator=(CombinationsView&& other) noexcept {
        if (this != &other) {
            indices_ = std::exchange(other.indices_, CombinationIndicesView(0, 1));
            values_ = std::move(other.values_);
        }
        return *this;
    }
    struct Iterator {
        using value_type = std::vector<T>;
        using difference_type = std::ptrdiff_t;
        using iterator_concept = std::input_iterator_tag;
        CombinationIndicesView::Iterator indices;
        const std::vector<T>* values;
        value_type operator*() const {
            value_type result;
            result.reserve(indices.row.size());
            for (const long long i : indices.row)
                result.push_back((*values)[static_cast<std::size_t>(i)]);
            return result;
        }
        Iterator& operator++() { ++indices; return *this; }
        void operator++(int) { ++*this; }
        bool operator==(Sentinel end) const { return indices == end; }
    };
    Iterator begin() const & { return {indices_.begin(), &values_}; }
    Iterator begin() const && = delete;
    Sentinel end() const { return {}; }
};

// Keep non-vector calls native, including bit-field arguments and native
// overload resolution. Only vectors need dispatch through a fallback adaptor.
template<class R>
struct CombinationReceiver {
    R&& values;

    template<class K>
    decltype(auto) (combination_indices)(K&& k) {
        if constexpr (requires { (std::forward<R>(values).combination_indices)(std::forward<K>(k)); })
            return (std::forward<R>(values).combination_indices)(std::forward<K>(k));
        else if constexpr (CollectionInteger<std::remove_cvref_t<K>>)
            return CombinationIndicesView(std::forward<R>(values).size(), k);
        else
            return (std::forward<R>(values).combination_indices)(std::forward<K>(k));
    }

    template<class K>
    decltype(auto) (combinations)(K&& k) {
        if constexpr (requires { (std::forward<R>(values).combinations)(std::forward<K>(k)); }) {
            return (std::forward<R>(values).combinations)(std::forward<K>(k));
        } else if constexpr (CollectionInteger<std::remove_cvref_t<K>>) {
            using Elem = typename std::remove_cvref_t<R>::value_type;
            if constexpr (std::same_as<Elem, int> || std::same_as<Elem, long long> ||
                          std::same_as<Elem, double> || std::same_as<Elem, bool> ||
                          std::same_as<Elem, char> || std::same_as<Elem, std::string> ||
                          std::same_as<Elem, std::pair<long long, long long>> ||
                          std::same_as<Elem, std::pair<char, long long>>)
                return CombinationsView<Elem>(std::forward<R>(values), k);
            else
                return (std::forward<R>(values).combinations)(std::forward<K>(k));
        } else {
            return (std::forward<R>(values).combinations)(std::forward<K>(k));
        }
    }
};

template<class R>
constexpr decltype(auto) combination_receiver(R&& values) noexcept {
    if constexpr (is_plain_vector<std::remove_cvref_t<R>>)
        return CombinationReceiver<R>{std::forward<R>(values)};
    else
        return std::forward<R>(values);
}

template<class T>
SetBitsView<T> mask_set_bits(T mask) {
    return SetBitsView<T>(mask);
}

template<class T>
SubmasksView<T> mask_submasks(T mask) {
    return SubmasksView<T>(mask);
}

inline long long sum(const Range& values) {
    const __int128 first = values.first, stop = values.last, step = values.step;
    if (step == 0) error("range step must not be zero");
    if (step > 0 ? first >= stop : first <= stop) return 0;
    const __int128 distance = step > 0 ? stop - first : first - stop;
    const __int128 stride = step > 0 ? step : -step;
    const __int128 count = (distance - 1) / stride + 1;
    const __int128 last = first + (count - 1) * step;
    // A signed-64-bit arithmetic progression's exact sum fits signed 128-bit.
    const __int128 total = count % 2 == 0 ? (count / 2) * (first + last)
                                         : count * ((first + last) / 2);
    if (total < std::numeric_limits<long long>::min() ||
        total > std::numeric_limits<long long>::max())
        error("range sum exceeds signed 64-bit range");
    return static_cast<long long>(total);
}
inline long long cpp_sum(const Range& values) { return sum(values); }

template<class T>
long long range_bound(T value) {
    // Some strict-dialect standard libraries exclude the compiler's 128-bit types from these traits.
    static_assert((std::is_integral_v<T> || std::is_same_v<T, __int128>
                   || std::is_same_v<T, unsigned __int128>) && !std::is_same_v<T, bool>,
                  "Kuma range arguments must be integers (not bool)");
    constexpr auto maximum = std::numeric_limits<long long>::max();
    if constexpr (std::is_signed_v<T> || std::is_same_v<T, __int128>) {
        const auto wide = static_cast<__int128>(value);
        if (wide < std::numeric_limits<long long>::min() || wide > maximum)
            error("range argument exceeds signed 64-bit range");
    } else {
        if (static_cast<unsigned __int128>(value) > static_cast<unsigned __int128>(maximum))
            error("range argument exceeds signed 64-bit range");
    }
    return static_cast<long long>(value);
}
inline long long count(long long n) {
    if (n < 0) error("repeat count must not be negative");
    return n;
}

// Unlike checked_index, this guard never wraps a negative index.
template<class I>
concept guard_integer = !std::same_as<I, bool> &&
    (std::integral<I> || std::same_as<I, __int128> || std::same_as<I, unsigned __int128>);

template<class C>
concept guard_sequence = std::ranges::random_access_range<const C> &&
    requires(const C& c) { c.size(); c[std::size_t{}]; };

template<guard_sequence C, guard_integer I>
constexpr bool has_index(const C& sequence, I index) {
    if constexpr (std::is_signed_v<I> || std::same_as<I, __int128>) {
        if (index < 0) return false;
    }
    return static_cast<unsigned __int128>(index) <
           static_cast<unsigned __int128>(sequence.size());
}

template<guard_sequence C, guard_integer R, guard_integer I>
    requires guard_sequence<std::remove_cvref_t<decltype(std::declval<const C&>()[std::size_t{}])>>
constexpr bool has_index(const C& grid, R row, I column) {
    return ::kuma_rt::has_index(grid, row) &&
           ::kuma_rt::has_index(grid[static_cast<std::size_t>(row)], column);
}

#ifndef kuma_gen_without_mixed_sequence_adapters
template<class C, class... I>
constexpr decltype(auto) cpp_has_index(C&& sequence, I&&... indices) {
    if constexpr (requires { std::forward<C>(sequence).has_index(std::forward<I>(indices)...); })
        return std::forward<C>(sequence).has_index(std::forward<I>(indices)...);
    else
        return ::kuma_rt::has_index(sequence, std::forward<I>(indices)...);
}
#endif

template<class C>
decltype(auto) checked_index(C&& container, __int128 index) {
    const __int128 length = static_cast<__int128>(container.size());
    __int128 position = index;
    if (position < 0) position += length;
    if (position < 0 || position >= length) error("index out of range");
    return std::forward<C>(container)[static_cast<std::size_t>(position)];
}

template<class C, class I> requires std::same_as<I, ::u128>
decltype(auto) checked_index(C&& container, I index) {
    const auto position = checked_vector_index(index, container.size(), false, "index out of range");
    return std::forward<C>(container)[position];
}

#ifndef kuma_gen_without_mixed_sequence_adapters
template<class R>
struct AtWrapReceiver {
    R&& source;
    using Item = typename std::remove_cvref_t<R>::value_type;

    template<CollectionInteger I>
    Item at_wrap(I index) const {
        static_assert(ExtremaScalar<Item> || is_extrema_pair<Item>,
                      "at_wrap: expected an owning scalar or flat pair element");
        return static_cast<Item>(checked_index(source, index));
    }
};

template<class R>
constexpr decltype(auto) at_wrap_receiver(R&& source) noexcept {
    using C = std::remove_cvref_t<R>;
    if constexpr ((is_plain_vector<C> || is_deque<C>::value || std::same_as<C, std::string>)
                  && !std::is_volatile_v<std::remove_reference_t<R>>)
        return AtWrapReceiver<R>{std::forward<R>(source)};
    else
        return std::forward<R>(source);  // Native member keeps its exact signature and return type.
}
#endif

// Used only within a loop that holds the source alive.
template<class C, bool PairRow = false>
class BorrowedPairwiseView {
    const C* values_;
public:
    explicit BorrowedPairwiseView(const C& values) : values_(&values) {}
    struct Iterator {
        const C* values;
        std::size_t index;
        auto operator*() const {
            using Ref = typename C::const_reference;
            using Row = std::conditional_t<PairRow, std::pair<Ref, Ref>, std::tuple<Ref, Ref>>;
            return Row((*values)[index], (*values)[index + 1]);
        }
        Iterator& operator++() { ++index; return *this; }
        bool operator==(const Iterator&) const = default;
    };
    Iterator begin() const { return {values_, 0}; }
    Iterator end() const { return {values_, values_->empty() ? 0 : values_->size() - 1}; }
};

template<class T> inline constexpr bool is_borrowed_pairwise_view = false;
template<class C, bool PairRow>
inline constexpr bool is_borrowed_pairwise_view<BorrowedPairwiseView<C, PairRow>> = true;

#ifndef kuma_gen_without_mixed_sequence_adapters
template<bool FlatPair, bool PairRow = false, class R>
decltype(auto) cpp_member_pairwise_view(R&& values) {
    using C = std::remove_cvref_t<R>;
    if constexpr (requires { std::forward<R>(values).pairwise_view(); }) {
        return std::forward<R>(values).pairwise_view();
    } else if constexpr ((is_plain_vector<C> || std::same_as<C, std::string>)
                         && !std::is_volatile_v<std::remove_reference_t<R>>) {
        static_assert(FlatPair, "pairwise_view: use for (x, y) in a.pairwise_view()");
        return BorrowedPairwiseView<C, PairRow>{values};
    } else {
        return std::forward<R>(values).pairwise_view();
    }
}
#endif

// Eager adapters preserve left-to-right snapshot semantics in the compiler.
// Explicit element types materialize vector<bool> proxies and map const keys.
template<class C> requires (is_vector<C>::value || std::same_as<C, std::string>)
auto pairwise_copy(const C& values) {
    using Item = typename C::value_type;
    std::vector<std::tuple<Item, Item>> result;
    const auto n = values.size();
    if (n < 2) return result;
    result.reserve(n - 1);
    for (std::size_t i = 1; i < n; ++i)
        result.emplace_back(values[i - 1], values[i]);
    return result;
}

template<class C, SequenceWidth K>
    requires (is_vector<C>::value || std::same_as<C, std::string>)
auto chunks_copy(const C& values, K width) {
    using Chunk = std::conditional_t<std::same_as<C, std::string>,
                                     std::string, std::vector<typename C::value_type>>;
    if (width <= 0) error("chunks: width must be positive");
    std::vector<Chunk> result;
    const auto n = values.size();
    if (n == 0) return result;
    const auto k = static_cast<u128>(width) >= n ? n : static_cast<std::size_t>(width);
    result.reserve(n / k + (n % k != 0));
    for (std::size_t i = 0; i < n;) {
        const auto next = i + std::min(k, n - i);
        result.emplace_back(values.begin() + i, values.begin() + next);
        i = next;
    }
    return result;
}

#ifdef AC_HAS_ACL
template<int Id>
struct WindowModulus<DynamicModint<Id>> {
    DynamicModint<Id> generation{};

    void check() const { (void)generation.val(); }
    void validate(const auto& values) const { validate_current_modints(values); }
};
#endif

template<class R, class... Args>
class RecursiveSelf {
    const void* object_;
    R (*invoke_)(const void*, Args...);

public:
    template<class Self>
    static RecursiveSelf bind(Self& self) {
        return RecursiveSelf{std::addressof(self), [](const void* address, Args... args) -> R {
            // Recover the exact cv-qualification of the callable passed to bind.
            return (*static_cast<Self*>(const_cast<void*>(address)))(std::move(args)...);
        }};
    }

    R operator()(Args... args) const { return invoke_(object_, std::move(args)...); }

private:
    RecursiveSelf(const void* object, R (*invoke)(const void*, Args...))
        : object_(object), invoke_(invoke) {}
};

template<class R, class... Args>
struct RecursiveBody {
    std::function<R(RecursiveSelf<R, Args...>, Args...)> body;

    template<class Self>
    R operator()(Self& self, Args... args) const {
        return body(RecursiveSelf<R, Args...>::bind(self), std::move(args)...);
    }
};

template<class R, class... Args>
using Recursive = ::ac_detail::recursive_callable<RecursiveBody<R, Args...>>;

struct MemoKeyHash {
    template<class T>
    std::size_t operator()(const T& value) const {
        if constexpr (std::same_as<T, ::i128> || std::same_as<T, ::u128>) {
            const auto bits = static_cast<::u128>(value);
            return ::ac_detail::memo_tuple_hash<>{}(std::tuple{
                static_cast<std::uint64_t>(bits), static_cast<std::uint64_t>(bits >> 64)});
        } else {
            return std::hash<T>{}(value);
        }
    }

    template<class T>
    std::size_t operator()(const std::optional<T>& value) const {
        return value ? (*this)(*value) + 0x9e3779b97f4a7c15ULL : 0;
    }
};

template<class R, class... Args>
using Memoized = ::ac_detail::memoized<RecursiveBody<R, Args...>, R(Args...), MemoKeyHash>;

inline int checked_range_mex(const Range& values) {
    if (sequence_length(values) >= std::numeric_limits<int>::max())
        throw std::invalid_argument("mex: range is too large");
    if (!values.contains(0)) return 0;
    // For a contiguous range containing zero, mex is at most its length.
    if (values.step == 1) return static_cast<int>(values.last);
    if (values.step == -1) return static_cast<int>(values.first + 1);
    return 1;
}

template<class C>
__int128 acl_sequence_length(const C& values) {
    return bounded_sequence_length(values, static_cast<__int128>(std::numeric_limits<int>::max()) + 1);
}

template<class R, class M>
std::size_t checked_crt_size(const R& residues, const M& moduli) {
    constexpr auto limit = static_cast<__int128>(std::numeric_limits<int>::max()) + 1;
    const auto count = bounded_sequence_length(residues, limit);
    if (count != bounded_sequence_length(moduli, limit))
        throw std::invalid_argument("crt: arrays must have the same length");
    if (count == limit)
        throw std::length_error("crt: arrays are too long");
    return static_cast<std::size_t>(count);
}

template<class Query, class V, class R, class L>
void check_prefix_lis_lengths(const V& values, const R& rights, const L& limits) {
    constexpr auto value_limit = static_cast<__int128>(std::numeric_limits<int>::max()) + 1;
    if (bounded_sequence_length(values, value_limit) == value_limit)
        throw std::length_error("prefix_lis_query: values are too long");
    const auto capacity = std::min({std::vector<Query>{}.max_size(), std::vector<std::size_t>{}.max_size(),
                                   std::vector<int>{}.max_size()});
    const auto query_limit = static_cast<__int128>(capacity) + 1;
    const auto count = bounded_sequence_length(rights, query_limit);
    if (count != bounded_sequence_length(limits, query_limit))
        throw std::invalid_argument("prefix_lis_query: rights and limits must have the same length");
    if (count == query_limit)
        throw std::length_error("prefix_lis_query: too many queries");
}

template<bool Max, class T, class R, class Key, class Validate = std::nullptr_t>
requires CheckedExtremaProjection<Key, T, Validate>
int projected_extreme_view_index(const R& values, Key&& key, Validate validate = nullptr) {
    constexpr auto limit = static_cast<__int128>(std::numeric_limits<int>::max()) + 2;
    const auto size = static_cast<std::size_t>(bounded_sequence_length(values, limit));
    return projected_extreme_index<Max, T>(values, size, std::forward<Key>(key), validate);
}

template<class T, class R>
std::vector<T> checked_prefix_sum_values(const R& values) {
    std::vector<T> result;
    const auto count = bounded_sequence_length(values, result.max_size());
    if (count >= result.max_size())
        throw std::length_error("prefix_sum: result exceeds max_size");
    result.reserve(static_cast<std::size_t>(count) + 1);
    result.emplace_back();
    const auto append = [&](const auto& source) {
        for (const auto& value : source)
            result.push_back(checked_prefix_value<false, T>(result.back(), value));
    };
    if constexpr (requires { values.values_view(); }) append(values.values_view());
    else append(values);
    return result;
}

template<class T>
std::vector<T> checked_prefix_sum(const std::vector<T>& values) {
    return checked_prefix_sum_values<T>(values);
}

template<class T, bool CheckValues, bool CheckInitial, class R, class A, class F>
std::vector<A> prefix_scan_sequence(const R& values, A initial, F&& op) {
    const auto count = bounded_sequence_length(values, std::vector<A>{}.max_size());
    if (count >= std::vector<A>{}.max_size())
        throw std::length_error("prefix_scan: result exceeds max_size");
    const auto size = static_cast<std::size_t>(count);
    if constexpr (requires { values.values_view(); })
        return checked_prefix_scan_range<T, CheckValues, CheckInitial>(
            values.values_view(), size, initial, std::forward<F>(op));
    else
        return checked_prefix_scan_range<T, CheckValues, CheckInitial>(values, size, initial, std::forward<F>(op));
}

template<class Input, class Offsets>
std::vector<int> checked_lcp_offsets(const Input& input, const Offsets& offsets, const char* operation) {
    const auto size = acl_sequence_length(input);
    if (size >= std::numeric_limits<int>::max())
        throw std::length_error(std::string(operation) + ": input too large");
    if (sequence_length(offsets) != size)
        throw std::invalid_argument(std::string(operation) + ": suffix array size differs from input length");

    std::vector<int> result;
    result.reserve(static_cast<std::size_t>(size));
    const auto append = [&](const auto& values) {
        for (const auto offset : values) {
            if (offset < 0 || static_cast<u128>(offset) >= static_cast<u128>(size))
                throw std::invalid_argument(std::string(operation) + ": suffix array must be a permutation of input offsets");
            result.push_back(static_cast<int>(offset));
        }
    };
    if constexpr (requires { offsets.values_view(); }) append(offsets.values_view());
    else append(offsets);
    return result;
}

template<class T, class R>
decltype(auto) sequence_as_vector(const R& values, __int128 count) {
    if constexpr (std::same_as<R, std::vector<T>>) return (values);
    else if constexpr (requires { values.snapshot(); }) return values.snapshot();
    else {
        std::vector<T> result;
        result.reserve(static_cast<std::size_t>(count));
        for (const auto& value : values) result.emplace_back(value);
        return result;
    }
}

template<std::size_t Limit, class T, class Left = T, class Right = T, class A, class B, class Multiply>
std::vector<T> convolve_sequences(const A& left, const B& right, Multiply multiply, const char* length_error) {
    const auto n = sequence_length(left), m = sequence_length(right);
    if (n == 0 || m == 0) return {};
    if (n + m - 1 > Limit) throw std::length_error(length_error);
    return multiply(sequence_as_vector<Left>(left, n), sequence_as_vector<Right>(right, m));
}

enum class RangeExtrema { Min, Max, MinMax, Span };

template<RangeExtrema Kind>
auto range_extrema(const Range& values) {
    using Result = std::conditional_t<Kind == RangeExtrema::MinMax,
                                      std::pair<long long, long long>, long long>;
    const __int128 count = sequence_length(values);
    if (count == 0) return std::optional<Result>{};
    const auto tail = static_cast<long long>(
        static_cast<__int128>(values.first) + (count - 1) * values.step);
    const auto [low, high] = std::minmax(values.first, tail);
    if constexpr (Kind == RangeExtrema::Min) return std::optional<Result>{low};
    if constexpr (Kind == RangeExtrema::Max) return std::optional<Result>{high};
    if constexpr (Kind == RangeExtrema::MinMax) return std::optional<Result>{std::in_place, low, high};
    if constexpr (Kind == RangeExtrema::Span)
        return std::optional<Result>{::ac_detail::checked_ll(static_cast<__int128>(high) - low, "range_span")};
}

template<class R>
std::optional<long long> checked_range_span(const R& values) {
    const auto limits = ::range_minmax(values);
    if (!limits) return std::nullopt;
    const auto& [low, high] = *limits;
    // The ordered difference fits in u128 even across the full signed i128 range.
    const auto width = static_cast<::u128>(high) - static_cast<::u128>(low);
    if (width > static_cast<::u128>(std::numeric_limits<long long>::max()))
        throw std::overflow_error("range_span: result does not fit in long long");
    return static_cast<long long>(width);
}

template<class T, class Count>
requires ((std::integral<Count> || std::same_as<Count, i128> || std::same_as<Count, u128>)
          && !std::same_as<Count, bool>)
std::vector<T> checked_run_length_decode(const std::vector<std::pair<T, Count>>& encoded) {
    std::vector<T> result;
    const auto limit = result.max_size();
    std::size_t total = 0;
    for (const auto& item : encoded) {
        const auto count = item.second;
        if constexpr (std::numeric_limits<Count>::is_signed) {
            if (count < 0) throw std::invalid_argument("run_length_decode: negative count");
        }
        if constexpr (std::numeric_limits<Count>::digits > std::numeric_limits<int>::digits) {
            if (count > static_cast<Count>(std::numeric_limits<int>::max()))
                throw std::out_of_range("run_length_decode: count exceeds i32");
        }
        const auto length = static_cast<std::size_t>(count);
        if (length > limit - total) throw std::length_error("run_length_decode: output too large");
        total += length;
    }

    result.reserve(total);
    for (const auto& [value, count] : encoded)
        result.insert(result.end(), static_cast<std::size_t>(count), value);
    return result;
}

inline long long checked_range_axis_sum(const Range& values) {
    const __int128 count = sequence_length(values);
    if (count == 0) return 0;
    const __int128 first = values.first, step = values.step;
    const auto prefix_sum = [&](const __int128 length) {
        const __int128 endpoints = first + (first + (length - 1) * step);
        // One factor is even. Divide before multiplication so the signed-wide
        // intermediate fits even for a range spanning the entire i64 domain.
        return length % 2 == 0 ? (length / 2) * endpoints : length * (endpoints / 2);
    };
    const auto check = [](const __int128 value) {
        if (value < std::numeric_limits<long long>::min() || value > std::numeric_limits<long long>::max())
            throw std::overflow_error("axis_sum: intermediate value does not fit the element type");
        return static_cast<long long>(value);
    };
    // Prefix sums are monotone on either side of the terms' sign change.
    if ((step > 0 && first < 0) || (step < 0 && first > 0)) {
        const __int128 stride = step > 0 ? step : -step;
        const __int128 magnitude = first > 0 ? first : -first;
        const __int128 turning = (magnitude - 1) / stride + 1;
        if (turning < count) (void)check(prefix_sum(turning));
    }
    return check(prefix_sum(count));
}

template<RangeExtrema Kind>
long long checked_range_axis_extreme(const Range& values) {
    const auto result = range_extrema<Kind>(values);
    if (!result) throw std::invalid_argument("axis_min/axis_max: reduced axis must be non-empty");
    return *result;
}

inline Range bounded_multiple_divisors(long long limit, const Range& values) {
    if (limit <= 0) return range(0);
    const __int128 count = sequence_length(values);
    if (count == 0) return range(0);
    const __int128 first = values.first, step = values.step;
    const __int128 tail = first + (count - 1) * step;
    const __int128 minimum = std::min(first, tail);
    if (minimum <= 0)
        throw std::invalid_argument("count_multiples_union: divisors must be positive");
    if (minimum > limit) return range(0);
    const __int128 stride = step > 0 ? step : -step;
    const auto end = static_cast<long long>(minimum - 1);
    if (stride % minimum == 0) return range(static_cast<long long>(minimum), end, -1);

    // The raw count sorts the divisors. A descending range can include
    // LLONG_MAX while keeping its exclusive endpoint representable.
    const __int128 last_index = std::min(count - 1, (limit - minimum) / stride);
    const auto maximum = static_cast<long long>(minimum + last_index * stride);
    return range(maximum, end, static_cast<long long>(-stride));
}

inline long long range_inversion_count(const Range& values) {
    const auto count = static_cast<::u128>(sequence_length(values));
    if (values.step > 0 || count < 2) return 0;
    // A signed-i64 range has at most 2^64-1 elements, so the product fits u128.
    const auto pairs = count * (count - 1) / 2;
    return ::ac_detail::checked_ll(static_cast<::i128>(pairs), "inversion_count");
}

inline int range_lis_length(const Range& values, bool = true) {
    const auto count = sequence_length(values);
    return ::ac_detail::checked_range_index(values.step < 0 && count > 0 ? 1 : count);
}

template<bool AllMembers>
std::vector<int> range_lis_indices(const Range& values, bool = true) {
    const auto count = sequence_length(values);
    if (count == 0) return {};
    if constexpr (!AllMembers) {
        if (values.step < 0) return {::ac_detail::checked_range_index(count - 1)};
    }
    std::vector<int> result(::ac_detail::checked_range_index(count));
    std::iota(result.begin(), result.end(), 0);
    return result;
}

template<bool Minimum, class Width>
std::vector<long long> range_sliding_window(const Range& values, Width width) {
    const auto count = sequence_length(values);
    if (width <= 0 || static_cast<u128>(width) > static_cast<u128>(count)) return {};
    const auto span = static_cast<i128>(width);
    const int windows = ::ac_detail::checked_range_index(count - span + 1);
    const bool use_last = Minimum == (values.step < 0);
    ::i128 value = values.first;
    if (use_last) value += (span - 1) * values.step;
    std::vector<long long> result(windows);
    for (auto& item : result) {
        item = static_cast<long long>(value);
        value += values.step;
    }
    return result;
}

template<bool Greater>
std::vector<int> range_next_indices(const Range& values) {
    const int count = ::ac_detail::checked_range_index(sequence_length(values));
    std::vector<int> result(count, count);
    if (count > 1 && Greater == (values.step > 0))
        std::iota(result.begin(), result.end() - 1, 1);
    return result;
}

template<class C>
decltype(auto) sequence_algorithm_range(const C& input) {
    if constexpr (std::same_as<C, Range>) return forward_values<long long>(input);
    else return (input);
}

template<class R, class Count, class T, class Pred = std::ranges::equal_to, class Proj = std::identity>
int sequence_search_n_idx(const R& values, Count count, const T& target, Pred pred = {}, Proj project = {}) {
    if (count <= 0) return 0;
    const auto needed = static_cast<u128>(count);
    auto&& input = sequence_algorithm_range(values);
    using Difference = std::ranges::range_difference_t<decltype(input)>;
    if (needed <= static_cast<u128>(std::numeric_limits<Difference>::max()))
        return ::search_n_idx(input, static_cast<Difference>(count), target, std::move(pred), std::move(project));

    if constexpr (std::same_as<R, Range> || requires { values.size(); }) {
        const auto size = static_cast<u128>(sequence_length(values));
        if (needed > size) return ::ac_detail::checked_range_index(size);
    }
    // Iterator differences can be narrower than the requested run.
    u128 position = 0, matched = 0;
    for (auto&& item : input) {
        ++position;
        if (std::invoke(pred, std::invoke(project, item), target)) {
            if (++matched == needed) return ::ac_detail::checked_range_index(position - matched);
        } else {
            matched = 0;
        }
    }
    return ::ac_detail::checked_range_index(position);
}

template<class C, class View, class Compare, class Projection>
bool sequence_is_sorted(const C& input, const View& view, Compare& compare, Projection& key) {
    if constexpr (std::same_as<C, Range> && std::same_as<Compare, std::less<>>
                  && std::same_as<Projection, std::identity>) {
        return input.step > 0 || sequence_length(input) <= 1;
    } else {
        return std::ranges::is_sorted(view, std::ref(compare), std::ref(key));
    }
}

template<class R, class S, class Compare = std::less<>,
         class Proj1 = std::identity, class Proj2 = std::identity>
bool sequence_includes(const R& values, const S& subset, Compare compare = {},
                       Proj1 first = {}, Proj2 second = {}) {
    auto&& left = sequence_algorithm_range(values);
    auto&& right = sequence_algorithm_range(subset);
    if (!sequence_is_sorted(values, left, compare, first) || !sequence_is_sorted(subset, right, compare, second))
        throw std::invalid_argument("includes: both inputs must be sorted");
    return ::includes(left, right, std::ref(compare), std::ref(first), std::ref(second));
}

template<class T, class R, class S, class Compare = std::less<>,
         class Proj1 = std::identity, class Proj2 = std::identity>
std::vector<T> sequence_merge(const R& values, const S& other, Compare compare = {},
                              Proj1 first = {}, Proj2 second = {}) {
    std::vector<T> result;
    __int128 count = 0;
    if constexpr ((std::same_as<R, Range> || requires { values.size(); })
                  && (std::same_as<S, Range> || requires { other.size(); })) {
        count = sequence_length(values) + sequence_length(other);
        if (count > result.max_size()) throw std::length_error("merge: result exceeds max_size");
    }
    auto&& left = sequence_algorithm_range(values);
    auto&& right = sequence_algorithm_range(other);
    if (!sequence_is_sorted(values, left, compare, first) || !sequence_is_sorted(other, right, compare, second))
        throw std::invalid_argument("merge: both inputs must be sorted");
    if (count != 0) result.reserve(static_cast<std::size_t>(count));
    ::merge(left, right, std::back_inserter(result), std::ref(compare), std::ref(first), std::ref(second));
    return result;
}

enum class SequenceSetOperation { Union, Intersection, Difference, SymmetricDifference };

template<SequenceSetOperation Operation, class T, class R, class S, class Compare = std::less<>,
         class Proj1 = std::identity, class Proj2 = std::identity>
std::vector<T> sequence_set_operation(const R& values, const S& other, Compare compare = {},
                                      Proj1 first = {}, Proj2 second = {}) {
    auto&& left = sequence_algorithm_range(values);
    auto&& right = sequence_algorithm_range(other);
    if (!sequence_is_sorted(values, left, compare, first) || !sequence_is_sorted(other, right, compare, second))
        throw std::invalid_argument("set operation: both inputs must be sorted");
    std::vector<T> result;
    if constexpr (Operation == SequenceSetOperation::Union) {
        ::set_union(left, right, std::back_inserter(result),
                    std::ref(compare), std::ref(first), std::ref(second));
    } else if constexpr (Operation == SequenceSetOperation::SymmetricDifference) {
        ::set_symmetric_difference(left, right, std::back_inserter(result),
                                   std::ref(compare), std::ref(first), std::ref(second));
    } else {
        // Only left elements are emitted, even with differently typed inputs.
        // There is no iterator result that would need advancing to either end.
        auto a = std::begin(left);
        auto b = std::begin(right);
        const auto left_end = std::end(left);
        const auto right_end = std::end(right);
        while (a != left_end && b != right_end) {
            auto&& value = *a;
            auto&& candidate = *b;
            decltype(auto) x = std::invoke(first, value);
            decltype(auto) y = std::invoke(second, candidate);
            if (std::invoke(compare, x, y)) {
                if constexpr (Operation == SequenceSetOperation::Difference) result.emplace_back(value);
                ++a;
            } else if (std::invoke(compare, y, x)) {
                ++b;
            } else {
                if constexpr (Operation == SequenceSetOperation::Intersection) result.emplace_back(value);
                ++a;
                ++b;
            }
        }
        if constexpr (Operation == SequenceSetOperation::Difference)
            for (; a != left_end; ++a) result.emplace_back(*a);
    }
    return result;
}

#ifndef kuma_gen_without_sequence_reorder
template<class R, class Index, class Start, class End, class Validate, class Compare, class Projection = std::identity>
void sequence_inplace_merge(R& values, Index index, Start start, End end, Validate&& validate,
                            Compare compare, Projection key = {}) {
    const auto size = values.size();
    const auto left = checked_vector_index(start, size, true, "inplace_merge: start out of range");
    const auto split = checked_vector_index(index, size, true, "inplace_merge: middle out of range");
    const auto right = checked_vector_index(end, size, true, "inplace_merge: end out of range");
    if (left > split || split > right)
        throw std::invalid_argument("inplace_merge: expected start <= middle <= end");
    using Difference = std::iter_difference_t<decltype(std::begin(values))>;
    const auto first = std::next(std::begin(values), static_cast<Difference>(left));
    const auto middle = std::next(first, static_cast<Difference>(split - left));
    const auto last = std::next(middle, static_cast<Difference>(right - split));
    if constexpr (!std::same_as<std::remove_cvref_t<Validate>, std::nullptr_t>)
        for (auto it = first; it != last; ++it) validate(*it);
    if (!std::ranges::is_sorted(first, middle, std::ref(compare), std::ref(key))
            || !std::ranges::is_sorted(middle, last, std::ref(compare), std::ref(key)))
        throw std::invalid_argument("inplace_merge: both parts must be sorted");
    std::ranges::inplace_merge(first, middle, last, std::ref(compare), std::ref(key));
}

template<class R, class Index, class Validate, class Compare, class Projection = std::identity>
void sequence_inplace_merge(R& values, Index index, Validate validate,
                            Compare compare, Projection key = {}) {
    sequence_inplace_merge(values, index, 0, values.size(), validate,
                           std::ref(compare), std::ref(key));
}

template<class R, class Start, class End>
auto checked_reorder_interval(R& values, Start start, End end,
                              const char* start_error, const char* end_error, const char* order_error) {
    const auto size = values.size();
    const auto left = checked_vector_index(start, size, true, start_error);
    const auto right = checked_vector_index(end, size, true, end_error);
    if (left > right) throw std::invalid_argument(order_error);
    const auto begin = std::begin(values);
    using Difference = std::iter_difference_t<decltype(begin)>;
    const auto first = std::next(begin, static_cast<Difference>(left));
    return std::ranges::subrange(first, std::next(first, static_cast<Difference>(right - left)));
}

template<class R, class Start, class End>
auto checked_heap_interval(R& values, Start start, End end) {
    return checked_reorder_interval(values, start, end, "heap: start out of range",
                                    "heap: end out of range", "heap: start exceeds end");
}

template<class Start, class End>
Range checked_search_interval(const Range& values, Start start, End end) {
    const auto length = sequence_length(values);
    if (static_cast<u128>(length) > std::numeric_limits<std::size_t>::max())
        throw std::length_error("search interval: input size exceeds size_t");
    const auto size = static_cast<std::size_t>(length);
    const auto left = checked_vector_index(start, size, true, "search interval: start out of range");
    auto right = size;
    if constexpr (!std::same_as<End, std::nullopt_t>)
        right = checked_vector_index(end, size, true, "search interval: end out of range");
    if (left > right) throw std::invalid_argument("search interval: start exceeds end");
    if (left == right) return {0, 0, values.step};
    const auto value_at = [&](std::size_t index) {
        return static_cast<long long>(static_cast<::i128>(values.first) + static_cast<::i128>(index) * values.step);
    };
    return {value_at(left), right == size ? values.last : value_at(right), values.step};
}

template<class R, class Start, class End>
auto checked_search_interval(const R& values, Start start, End end) {
    auto first = std::begin(values);
    const auto sentinel = std::end(values);
    using Difference = std::iter_difference_t<decltype(first)>;
    const auto limit = static_cast<std::size_t>(std::numeric_limits<Difference>::max());
    const auto left = checked_vector_index(start, limit, true, "search interval: start out of range");
    if (std::ranges::advance(first, static_cast<Difference>(left), sentinel) != 0)
        throw std::out_of_range("search interval: start out of range");
    if constexpr (std::same_as<End, std::nullopt_t>) {
        return std::ranges::subrange(first, sentinel);
    } else {
        const auto right = checked_vector_index(end, limit, true, "search interval: end out of range");
        if (left > right) throw std::invalid_argument("search interval: start exceeds end");
        auto last = first;
        if (std::ranges::advance(last, static_cast<Difference>(right - left), sentinel) != 0)
            throw std::out_of_range("search interval: end out of range");
        return std::ranges::subrange(first, last);
    }
}

template<bool Next, class R, class Start, class End, class Validate, class Compare, class Projection = std::identity>
bool sequence_permutation(R& values, Start start, End end, Validate validate,
                          Compare compare, Projection project = {}) {
    const auto interval = checked_reorder_interval(values, start, end, "permutation: start out of range",
                                                  "permutation: end out of range", "permutation: start exceeds end");
    if constexpr (!std::same_as<Validate, std::nullptr_t>)
        for (const auto& value : interval) validate(value);
    if constexpr (Next) return ::next_permutation(interval, std::ref(compare), std::ref(project)).found;
    else return ::prev_permutation(interval, std::ref(compare), std::ref(project)).found;
}

template<class R, class Validate, class Compare, class Projection = std::identity>
void sequence_make_heap(R& values, Validate validate, Compare compare, Projection project = {}) {
    if constexpr (!std::same_as<Validate, std::nullptr_t>)
        for (const auto& value : values) validate(value);
    ::make_heap(values, std::ref(compare), std::ref(project));
}

template<class R, class Validate, class Compare, class Projection = std::identity>
void sequence_sort_heap(R& values, Validate validate, Compare compare, Projection project = {}) {
    if constexpr (!std::same_as<Validate, std::nullptr_t>)
        for (const auto& value : values) validate(value);
    if (!::is_heap(values, std::ref(compare), std::ref(project)))
        throw std::invalid_argument("sort_heap: input must be a heap");
    ::sort_heap(values, std::ref(compare), std::ref(project));
}

template<bool Push, class R, class Validate, class Compare, class Projection = std::identity>
void sequence_update_heap(R& values, Validate validate, Compare compare, Projection project = {}) {
    const auto size = values.size();
    if (size == 0)
        throw std::invalid_argument(Push ? "push_heap: empty sequence" : "pop_heap: empty sequence");

    const auto first = std::begin(values);
    const auto position = [&](std::size_t index) {
        return first + static_cast<std::iter_difference_t<decltype(first)>>(index);
    };
    const auto below = [&](std::size_t left, std::size_t right) {
        if constexpr (!std::same_as<Validate, std::nullptr_t>) {
            validate(*position(left));
            validate(*position(right));
        }
        return std::invoke(compare, std::invoke(project, *position(left)),
                           std::invoke(project, *position(right)));
    };

    const auto last = size - 1;
    if constexpr (!std::same_as<Validate, std::nullptr_t>) validate(*position(last));
    if constexpr (Push) {
        auto target = last;
        while (target > 0 && below((target - 1) / 2, last)) target = (target - 1) / 2;
        for (auto child = last; child != target;) {
            const auto parent = (child - 1) / 2;
            std::ranges::iter_swap(position(parent), position(child));
            child = parent;
        }
    } else {
        if (last == 0) return;
        if constexpr (!std::same_as<Validate, std::nullptr_t>) validate(*first);
        std::size_t target = 0;
        while (target < last / 2) {
            auto child = 2 * target + 1;
            if (child + 1 < last && below(child, child + 1)) ++child;
            if (!below(last, child)) break;
            target = child;
        }
        // Rotate the path from its bottom, carrying the displaced value in the last slot.
        const auto tail = position(last);
        while (true) {
            std::ranges::iter_swap(tail, position(target));
            if (target == 0) break;
            target = (target - 1) / 2;
        }
    }
}

template<bool Nth, class R, class Index, class Start, class End, class Validate, class Compare,
         class Projection = std::identity>
void sequence_select(R& values, Index position, Start start, End end,
                     Validate&& validate, Compare compare, Projection project = {}) {
    const auto size = values.size();
    const auto left = checked_vector_index(start, size, true,
        Nth ? "nth_element: start out of range" : "partial_sort: start out of range");
    const auto right = checked_vector_index(end, size, true,
        Nth ? "nth_element: end out of range" : "partial_sort: end out of range");
    if (left > right)
        throw std::invalid_argument(Nth ? "nth_element: start exceeds end" : "partial_sort: start exceeds end");
    const auto offset = checked_vector_index(position, Nth ? right : right - left, true,
        Nth ? "nth_element: index out of range" : "partial_sort: count out of range");
    if constexpr (Nth)
        if (offset < left) throw std::out_of_range("nth_element: index out of range");
    if (Nth ? offset == right : offset == 0) return;

    const auto begin = std::begin(values);
    using Difference = std::iter_difference_t<decltype(begin)>;
    const auto first = begin + static_cast<Difference>(left);
    const auto middle = begin + static_cast<Difference>(Nth ? offset : left + offset);
    const auto last = begin + static_cast<Difference>(right);
    if constexpr (!std::same_as<std::remove_cvref_t<Validate>, std::nullptr_t>)
        for (auto it = first; it != last; ++it) validate(*it);
    if constexpr (Nth) std::ranges::nth_element(first, middle, last, std::ref(compare), std::ref(project));
    else std::ranges::partial_sort(first, middle, last, std::ref(compare), std::ref(project));
}

template<bool Nth, class R, class Index, class Validate, class Compare, class Projection = std::identity>
void sequence_select(R& values, Index position, Validate validate,
                     Compare compare, Projection project = {}) {
    sequence_select<Nth>(values, position, 0, values.size(), validate,
                         std::ref(compare), std::ref(project));
}

template<class T, class R, class Count, class Validate, class Compare, class Projection = std::identity,
         class OutputProjection = std::nullptr_t>
std::vector<T> sequence_partial_sort_copy(const R& values, Count count, Validate validate,
                                          Compare compare, Projection project = {}, OutputProjection output_project = {}) {
    if (count < 0) throw std::invalid_argument("partial_sort_copy: count must be nonnegative");
    if (count == 0) return {};
    if constexpr (requires { values.snapshot(); }) {
        return sequence_partial_sort_copy<T>(values.snapshot(), count, validate, compare, project, output_project);
    } else {
        auto& project_output = [&]() -> auto& {
            if constexpr (std::same_as<OutputProjection, std::nullptr_t>) return project;
            else return output_project;
        }();
        std::vector<T> result;
        for (const auto& value : values) {
            if constexpr (!std::same_as<Validate, std::nullptr_t>) validate(value);
            if (static_cast<u128>(result.size()) < static_cast<u128>(count)) {
                result.emplace_back(value);
                std::ranges::push_heap(result, std::ref(compare), std::ref(project_output));
            } else {
                const bool replace = [&] {
                    auto&& input_key = std::invoke(project, value);
                    auto&& output_key = std::invoke(project_output, result.front());
                    return std::invoke(compare, std::forward<decltype(input_key)>(input_key),
                                       std::forward<decltype(output_key)>(output_key));
                }();
                if (replace) {
                    std::ranges::pop_heap(result, std::ref(compare), std::ref(project_output));
                    result.back() = value;
                    std::ranges::push_heap(result, std::ref(compare), std::ref(project_output));
                }
            }
        }
        std::ranges::sort_heap(result, std::ref(compare), std::ref(project_output));
        return result;
    }
}
#endif

template<bool Stable, class R, class Pred, class Proj = std::identity>
long long sequence_partition(R& values, Pred pred, Proj project = {}) {
    const auto tail = [&] {
        if constexpr (Stable) return ::stable_partition(values, std::move(pred), std::move(project));
        else return ::partition(values, std::move(pred), std::move(project));
    }();
    return static_cast<long long>(std::ranges::distance(std::begin(values), tail.begin()));
}

#ifndef kuma_gen_without_sequence_reorder
template<bool Stable, class R, class Start, class End, class Validate, class Pred, class Proj = std::identity>
long long sequence_partition(R& values, Start start, End end, Validate validate, Pred pred, Proj project = {}) {
    auto interval = checked_reorder_interval(values, start, end, "partition: start out of range",
                                              "partition: end out of range", "partition: start exceeds end");
    if constexpr (!std::same_as<Validate, std::nullptr_t>) validate(interval);
    const auto boundary = sequence_partition<Stable>(interval, std::move(pred), std::move(project));
    return ::ac_detail::checked_ll(static_cast<::i128>(start) + boundary, "partition");
}
#endif

template<class T, class R, class Pred, class Proj = std::identity>
std::pair<std::vector<T>, std::vector<T>> sequence_partition_copy(const R& values, Pred pred, Proj project = {}) {
    std::pair<std::vector<T>, std::vector<T>> parts;
    ::partition_copy(values, std::back_inserter(parts.first), std::back_inserter(parts.second),
                     std::move(pred), std::move(project));
    return parts;
}

#ifndef kuma_gen_without_sequence_reorder
template<class R, class Index>
long long sequence_rotate(R& values, Index index) {
    const auto size = values.size();
    const auto offset = checked_vector_index(index, size, true, "rotate: middle out of range");
    const auto first = std::begin(values);
    using Difference = std::iter_difference_t<decltype(first)>;
    if (static_cast<u128>(offset) > static_cast<u128>(std::numeric_limits<Difference>::max()))
        throw std::out_of_range("rotate: middle out of range");
    const auto boundary = ::ac_detail::checked_ll(size - offset, "rotate");
    const auto middle = std::next(first, static_cast<Difference>(offset));
    ::rotate(values, middle);
    return boundary;
}

template<class R, class Index, class Start, class End>
long long sequence_rotate(R& values, Index index, Start start, End end) {
    const auto size = values.size();
    const auto left = checked_vector_index(start, size, true, "rotate: start out of range");
    const auto split = checked_vector_index(index, size, true, "rotate: middle out of range");
    const auto right = checked_vector_index(end, size, true, "rotate: end out of range");
    if (left > split || split > right)
        throw std::invalid_argument("rotate: expected start <= middle <= end");
    const auto boundary = ::ac_detail::checked_ll(left + (right - split), "rotate");
    const auto begin = std::begin(values);
    using Difference = std::iter_difference_t<decltype(begin)>;
    if (static_cast<u128>(right) > static_cast<u128>(std::numeric_limits<Difference>::max()))
        throw std::out_of_range("rotate: end out of range");
    const auto first = std::next(begin, static_cast<Difference>(left));
    const auto middle = std::next(first, static_cast<Difference>(split - left));
    const auto last = std::next(middle, static_cast<Difference>(right - split));
    std::ranges::rotate(first, middle, last);
    return boundary;
}

template<class T, class R, class Index>
std::vector<T> sequence_rotate_copy(const R& values, Index index) {
    if (index < 0) throw std::out_of_range("rotate_copy: middle out of range");
    const auto offset = static_cast<u128>(index);
    std::vector<T> result;
    if constexpr (std::same_as<R, Range> || requires { values.size(); }) {
        const auto size = sequence_length(values);
        if (offset > static_cast<u128>(size)) throw std::out_of_range("rotate_copy: middle out of range");
        if (size > result.max_size()) throw std::length_error("rotate_copy: result exceeds max_size");
        result.reserve(static_cast<std::size_t>(size));
    }
    auto&& input = sequence_algorithm_range(values);
    auto middle = std::begin(input);
    using Difference = std::iter_difference_t<decltype(middle)>;
    if (offset > static_cast<u128>(std::numeric_limits<Difference>::max())
            || std::ranges::advance(middle, static_cast<Difference>(offset), std::end(input)) != 0)
        throw std::out_of_range("rotate_copy: middle out of range");
    ::rotate_copy(input, middle, std::back_inserter(result));
    return result;
}

template<bool Reverse, class T, class R, class Index, class Start, class End>
std::vector<T> sequence_reorder_interval_copy(const R& values, Index index, Start start, End end, std::size_t capacity) {
    const char* start_error = Reverse ? "reverse_copy: start out of range" : "rotate_copy: start out of range";
    const char* end_error = Reverse ? "reverse_copy: end out of range" : "rotate_copy: end out of range";
    constexpr bool sized = std::same_as<R, Range> || requires { values.size(); };
    auto limit = std::numeric_limits<std::size_t>::max();
    if constexpr (sized) {
        const auto size = sequence_length(values);
        if (static_cast<u128>(size) > limit)
            throw std::length_error(Reverse ? "reverse_copy: input size exceeds size_t"
                                            : "rotate_copy: input size exceeds size_t");
        limit = static_cast<std::size_t>(size);
    }
    const auto left = checked_vector_index(start, limit, true, start_error);
    const auto middle = Reverse ? left : checked_vector_index(index, limit, true, "rotate_copy: middle out of range");
    std::optional<std::size_t> right;
    if constexpr (!std::same_as<End, std::nullopt_t>)
        right = checked_vector_index(end, limit, true, end_error);
    else if constexpr (sized)
        right = limit;
    if (left > middle || (right && middle > *right))
        throw std::invalid_argument(Reverse ? "reverse_copy: start exceeds end"
                                            : "rotate_copy: expected start <= middle <= end");

    std::vector<T> result;
    const auto check_capacity = [&](std::size_t count) {
        if (count > capacity) throw std::out_of_range("copy: destination interval is too small");
        if (count > result.max_size())
            throw std::length_error(Reverse ? "reverse_copy: result exceeds max_size" : "rotate_copy: result exceeds max_size");
    };
    if (right) {
        check_capacity(*right - left);
        if constexpr (sized) result.reserve(*right - left);
    }
    if constexpr (std::same_as<R, Range>) {
        for (auto i = left; i < *right; ++i)
            result.emplace_back(static_cast<long long>(static_cast<::i128>(values.first)
                                                       + static_cast<::i128>(i) * values.step));
    } else {
        auto it = std::begin(values);
        const auto last = std::end(values);
        using Difference = std::iter_difference_t<decltype(it)>;
        if (static_cast<u128>(left) > static_cast<u128>(std::numeric_limits<Difference>::max())
                || std::ranges::advance(it, static_cast<Difference>(left), last) != 0)
            throw std::out_of_range(start_error);
        while (!right || result.size() < *right - left) {
            if (it == last) {
                if (right) throw std::out_of_range(end_error);
                break;
            }
            check_capacity(result.size() + 1);
            result.emplace_back(*it);
            if (right && result.size() == *right - left) break;
            ++it;
        }
    }
    if constexpr (Reverse) std::reverse(result.begin(), result.end());
    else sequence_rotate(result, middle - left);
    return result;
}

template<class T, class R, class Index, class Start, class End>
std::vector<T> sequence_rotate_copy(const R& values, Index index, Start start, End end,
                                    std::size_t capacity = std::numeric_limits<std::size_t>::max()) {
    return sequence_reorder_interval_copy<false, T>(values, index, start, end, capacity);
}

template<class T, class R, class Start, class End>
std::vector<T> sequence_reverse_copy(const R& values, Start start, End end,
                                     std::size_t capacity = std::numeric_limits<std::size_t>::max()) {
    return sequence_reorder_interval_copy<true, T>(values, start, start, end, capacity);
}

template<class T, class R>
std::vector<T> sequence_reverse_copy(const R& values) {
    std::vector<T> result;
    if constexpr (std::same_as<R, Range> || requires { values.size(); }) {
        const auto size = sequence_length(values);
        if (size > result.max_size()) throw std::length_error("reverse_copy: result exceeds max_size");
        result.reserve(static_cast<std::size_t>(size));
    }
    if constexpr (std::ranges::bidirectional_range<const R>) {
        ::reverse_copy(values, std::back_inserter(result));
    } else {
        for (const auto& value : values) result.emplace_back(value);
        std::reverse(result.begin(), result.end());
    }
    return result;
}
#endif

template<class R, class T>
void sequence_fill(R& values, const T& value) {
    if constexpr (requires { values.column_count(); }) {
        if (value.size() != static_cast<std::size_t>(values.column_count()))
            throw std::invalid_argument("fill: row width must match matrix columns");
    }
    ::fill(values, value);
}

template<class R, class Generator>
void sequence_generate(R& values, Generator generate_value) {
    if constexpr (requires { values.column_count(); }) {
        ::generate(values, [&] {
            auto row = std::invoke(generate_value);
            if (row.size() != static_cast<std::size_t>(values.column_count()))
                throw std::invalid_argument("generate: row width must match matrix columns");
            return row;
        });
    } else {
        ::generate(values, std::move(generate_value));
    }
}

template<class T, class R>
std::vector<T> checked_ordered_rows(const R& rows, const char* size_error) {
    constexpr auto limit = static_cast<std::size_t>(std::numeric_limits<int>::max());
    if (bounded_sequence_length(rows, static_cast<__int128>(limit) + 1) > limit)
        throw std::out_of_range(size_error);
    std::vector<T> values;
    if constexpr (requires { rows.size(); }) {
        values.reserve(rows.size());
    }
    for (const auto& row : rows) {
        if (values.size() == limit) throw std::out_of_range(size_error);
        values.emplace_back(row);
    }
    return values;
}

inline bool compress_bytes(std::vector<char>& values) {
    std::array<int, 256> ranks{};
    for (unsigned char value : values) ranks[value] = 1;
    int next = 0;
    for (int& rank : ranks) {
        const bool present = rank != 0;
        rank = next;
        next += present;
    }
    for (char& value : values) value = static_cast<char>(ranks[static_cast<unsigned char>(value)]);
    return true;
}

template<class R, class Start>
void sequence_iota(R& values, Start start) {
    using T = typename R::value_type;
    if constexpr (std::integral<T> || std::same_as<T, i128> || std::same_as<T, u128>) {
        const auto size = values.size();
        if (size == 0) return;
        constexpr const char* overflow = "iota: values do not fit the element type";
        constexpr auto maximum = static_cast<u128>(std::numeric_limits<T>::max());
        bool negative = false;
        if constexpr (std::numeric_limits<Start>::is_signed) negative = start < 0;
        if (negative) {
            if (static_cast<i128>(start) < static_cast<i128>(std::numeric_limits<T>::min()))
                throw std::overflow_error(overflow);
        } else if (static_cast<u128>(start) > maximum) {
            throw std::overflow_error(overflow);
        }
        auto next = static_cast<T>(start);
        // Unsigned subtraction also gives the exact distance from a negative start.
        if (static_cast<u128>(size - 1) > maximum - static_cast<u128>(next))
            throw std::overflow_error(overflow);
        auto remaining = size;
        for (auto&& value : values) {
            value = next;
            if (--remaining != 0) next = static_cast<T>(next + 1);
        }
#ifdef AC_HAS_ACL
    } else {
        validate_current_modints(start);
        const T one(1);
        for (auto& value : values) {
            value = start;
            start += one;
        }
#endif
    }
}

template<class T, class R, class Function, class Projection = std::identity>
std::vector<T> sequence_transform(const R& values, Function operation, Projection project = {}) {
    std::vector<T> result;
    if constexpr (std::same_as<R, Range> || requires { values.size(); }) {
        const auto size = sequence_length(values);
        if (size > result.max_size()) throw std::length_error("transform: result exceeds max_size");
        result.reserve(static_cast<std::size_t>(size));
    }
    auto&& input = sequence_algorithm_range(values);
    ::transform(input, std::back_inserter(result), std::move(operation), std::move(project));
    return result;
}

template<class T, class R>
std::vector<T> sequence_copy(const R& values) {
    std::vector<T> result;
    if constexpr (std::same_as<R, Range> || requires { values.size(); }) {
        const auto size = sequence_length(values);
        if (size > result.max_size()) throw std::length_error("copy: result exceeds max_size");
        result.reserve(static_cast<std::size_t>(size));
    }
    auto&& input = sequence_algorithm_range(values);
    if constexpr (std::ranges::input_range<decltype(input)>)
        ::copy(input, std::back_inserter(result));
    else
        for (const auto& value : input) result.emplace_back(value);
    return result;
}

template<class Count>
u128 checked_sample_count(Count requested) {
    if constexpr (std::numeric_limits<Count>::is_signed)
        if (requested < 0) throw std::invalid_argument("sample: count must be nonnegative");
    return static_cast<u128>(requested);
}

template<class T, class R, class Count>
std::vector<T> sequence_sample(const R& values, Count requested, std::mt19937_64& engine) {
    const auto limit = checked_sample_count(requested);
    std::vector<T> result;
    if (limit == 0) return result;
    if constexpr (std::same_as<R, Range>) {
        // Sample positions without walking a potentially enormous integer range.
        const auto size = static_cast<std::uint64_t>(sequence_length(values));
        const auto count = static_cast<std::uint64_t>(std::min(static_cast<u128>(size), limit));
        if (count == size) return sequence_copy<T>(values);
        if (count > result.max_size()) throw std::length_error("sample: result exceeds max_size");
        result.reserve(static_cast<std::size_t>(count));
        std::set<std::uint64_t> positions;
        for (auto j = size - count; j < size; ++j) {
            const auto i = std::uniform_int_distribution<std::uint64_t>(0, j)(engine);
            if (!positions.insert(i).second) positions.insert(j);
        }
        for (const auto i : positions)
            result.emplace_back(static_cast<long long>(static_cast<__int128>(values.first)
                                                       + static_cast<__int128>(values.step) * i));
    } else {
        if constexpr (requires { values.size(); }) {
            const auto size = static_cast<u128>(sequence_length(values));
            if (size <= limit) return sequence_copy<T>(values);
            if (limit > result.max_size()) throw std::length_error("sample: result exceeds max_size");
            result.reserve(static_cast<std::size_t>(limit));
        }
        using Difference = std::ranges::range_difference_t<const R>;
        const auto count = std::min(limit, static_cast<u128>(std::numeric_limits<Difference>::max()));
        ::sample(values, std::back_inserter(result), static_cast<Difference>(count), engine);
    }
    return result;
}

template<bool Right, class T, class R, class Function>
auto sequence_fold_order(const R& values, Function consume) {
    if constexpr (!Right) {
        return consume(std::begin(values), std::end(values));
    } else if constexpr (std::same_as<R, Range>) {
        const auto count = static_cast<std::uint64_t>(sequence_length(values));
        auto reversed = std::views::iota(std::uint64_t{0}, count) | std::views::reverse
            | std::views::transform([&](std::uint64_t i) {
                return static_cast<long long>(static_cast<__int128>(values.first)
                                             + static_cast<__int128>(values.step) * i);
            });
        return consume(reversed.begin(), reversed.end());
    } else if constexpr (std::ranges::bidirectional_range<const R> && std::ranges::common_range<const R>) {
        return consume(std::make_reverse_iterator(std::end(values)),
                       std::make_reverse_iterator(std::begin(values)));
    } else {
        const auto copy = sequence_copy<T>(values);
        return consume(copy.rbegin(), copy.rend());
    }
}

template<bool Right, bool Seeded, bool WithIndex, class T, class U,
         class R, class Seed, class First, class Step = std::nullptr_t>
auto sequence_fold(const R& values, std::optional<Seed> seed, First first, Step step = nullptr) {
    if constexpr (WithIndex && (std::same_as<R, Range> || requires { values.size(); })) {
        if (sequence_length(values) > std::numeric_limits<long long>::max())
            throw std::overflow_error("fold: position does not fit i64");
    }
    return sequence_fold_order<Right, T>(values, [&](auto it, auto end) {
        long long position = 0;
        const auto advance = [&] {
            if constexpr (WithIndex) {
                if (position == std::numeric_limits<long long>::max())
                    throw std::overflow_error("fold: position does not fit i64");
                ++position;
            }
            ++it;
        };
        const auto apply = [&](auto& operation, auto&& acc) -> U {
            if constexpr (Right) return std::invoke(operation, *it, std::move(acc));
            else return std::invoke(operation, std::move(acc), *it);
        };
        if constexpr (!Seeded) {
            if (it != end) {
                seed.emplace(*it);
                advance();
            }
        }
        std::optional<U> result;
        if (seed) {
            if (it == end) {
                result.emplace(std::move(*seed));
            } else {
                result.emplace(apply(first, *seed));
                advance();
                for (; it != end; advance()) {
                    if constexpr (std::same_as<Step, std::nullptr_t>) *result = apply(first, *result);
                    else *result = apply(step, *result);
                }
            }
        }
        if constexpr (WithIndex && Seeded) return std::pair{position, std::move(*result)};
        else if constexpr (WithIndex) return std::pair{position, std::move(result)};
        else if constexpr (Seeded) return std::move(*result);
        else return result;
    });
}

template<class T, class R, class Pred, class Proj = std::identity>
std::vector<T> sequence_copy_if(const R& values, Pred predicate, Proj project = {}) {
    std::vector<T> result;
    auto&& input = sequence_algorithm_range(values);
    ::copy_if(input, std::back_inserter(result), std::move(predicate), std::move(project));
    return result;
}

template<class R, class S>
void validate_copy_row_widths(const R& input, const S& destination) {
    if constexpr (requires { destination.column_count(); }) {
        for (const auto& row : input)
            if (row.size() != static_cast<std::size_t>(destination.column_count()))
                throw std::invalid_argument("copy: row width must match destination columns");
    }
}

template<class S, class Index, class... R>
void validate_sized_copy_capacity(const S& destination, Index index, const R&... values) {
    const auto offset = checked_vector_index(index, destination.size(), true, "copy: destination out of range");
    if constexpr ((... && (std::same_as<R, Range> || requires(const R& input) { input.size(); }))) {
        if ((sequence_length(values) + ...) > destination.size() - offset)
            throw std::out_of_range("copy: destination interval is too small");
    }
}

template<bool Backward, class R, class S, class Index>
long long sequence_copy_to(const R& values, S& destination, Index index) {
    const auto offset = checked_vector_index(index, destination.size(), true, "copy: destination out of range");
    const auto capacity = Backward ? offset : destination.size() - offset;
    auto&& input = sequence_algorithm_range(values);
    std::size_t count = 0;
    if constexpr (std::same_as<R, Range> || requires { values.size(); }) {
        const auto size = sequence_length(values);
        if (size > capacity) throw std::out_of_range("copy: destination interval is too small");
        count = static_cast<std::size_t>(size);
    } else {
        const auto end = std::end(input);
        for (auto it = std::begin(input); it != end; ++it) {
            if (count == capacity) throw std::out_of_range("copy: destination interval is too small");
            ++count;
        }
    }
    const auto boundary = ::ac_detail::checked_ll(Backward ? offset - count : offset + count, "copy");
    if (count == 0) return boundary;
    if constexpr (std::same_as<R, S>) {
        if (&values == &destination) return boundary;
    }
    validate_copy_row_widths(input, destination);
    using Difference = std::iter_difference_t<decltype(std::begin(destination))>;
    if constexpr (Backward && std::ranges::bidirectional_range<decltype(input)>) {
        ::copy_backward(input, std::next(std::begin(destination), static_cast<Difference>(offset)));
    } else {
        const auto start = Backward ? offset - count : offset;
        ::copy(input, std::next(std::begin(destination), static_cast<Difference>(start)));
    }
    return boundary;
}

template<class T, class Y, class YesIndex, class N, class NoIndex>
std::pair<long long, long long> sequence_partition_write(
    const std::pair<std::vector<T>, std::vector<T>>& parts, Y& yes, YesIndex yes_index,
    N& no, NoIndex no_index) {
    const auto yes_start = checked_vector_index(yes_index, yes.size(), true, "partition_copy: destination out of range");
    const auto no_start = checked_vector_index(no_index, no.size(), true, "partition_copy: destination out of range");
    if (parts.first.size() > yes.size() - yes_start || parts.second.size() > no.size() - no_start)
        throw std::out_of_range("partition_copy: destination interval is too small");
    constexpr auto result_limit = std::numeric_limits<long long>::max();
    if (yes_start + parts.first.size() > static_cast<u128>(result_limit)
            || no_start + parts.second.size() > static_cast<u128>(result_limit))
        throw std::overflow_error("partition_copy: result does not fit in i64");
    if constexpr (std::same_as<Y, N>) {
        if (std::addressof(yes) == std::addressof(no) && !parts.first.empty() && !parts.second.empty()
            && yes_start < no_start + parts.second.size() && no_start < yes_start + parts.first.size())
            throw std::invalid_argument("partition_copy: destination intervals overlap");
    }
    validate_copy_row_widths(parts.first, yes);
    validate_copy_row_widths(parts.second, no);
    const auto yes_end = sequence_copy_to<false>(parts.first, yes, yes_index);
    const auto no_end = sequence_copy_to<false>(parts.second, no, no_index);
    return {yes_end, no_end};
}

template<class T, class R, class S, class Index, class Count>
long long sequence_sample_to(const R& values, S& destination, Index index,
                             Count requested, std::mt19937_64& engine) {
    const auto limit = checked_sample_count(requested);
    const auto offset = checked_vector_index(index, destination.size(), true, "sample: destination out of range");
    if (limit == 0) return ::ac_detail::checked_ll(offset, "sample");
    if constexpr (std::same_as<R, Range> || requires { values.size(); }) {
        if (std::min(static_cast<u128>(sequence_length(values)), limit) > destination.size() - offset)
            throw std::out_of_range("sample: destination interval is too small");
    }
    auto pending_engine = engine;
    const auto picked = sequence_sample<T>(values, requested, pending_engine);
    const auto end = sequence_copy_to<false>(picked, destination, index);
    engine = pending_engine;
    return end;
}

template<bool Backward, class R, class Left, class Right, class Index>
long long sequence_copy_within(R& values, Left left, Right right, Index index) {
    const auto size = values.size();
    const auto first = checked_vector_index(left, size, true, "copy: source out of range");
    const auto last = checked_vector_index(right, size, true, "copy: source out of range");
    const auto offset = checked_vector_index(index, size, true, "copy: destination out of range");
    if (first > last) throw std::out_of_range("copy: source endpoints are reversed");
    const auto count = last - first;
    if (count > (Backward ? offset : size - offset))
        throw std::out_of_range("copy: destination interval is too small");
    const auto start = Backward ? offset - count : offset;
    const auto boundary = ::ac_detail::checked_ll(Backward ? start : offset + count, "copy");
    if (count == 0 || start == first) return boundary;
    if (Backward ? start < first && offset > first : start > first && start < last)
        throw std::invalid_argument("copy: overlap requires the opposite copy direction");
    const auto begin = std::begin(values);
    using Difference = std::iter_difference_t<decltype(begin)>;
    const auto range = std::ranges::subrange(std::next(begin, static_cast<Difference>(first)),
                                            std::next(begin, static_cast<Difference>(last)));
    const auto out = std::next(begin, static_cast<Difference>(offset));
    if constexpr (Backward) ::copy_backward(range, out);
    else ::copy(range, out);
    return boundary;
}

template<class R, class Item>
auto take_sequence_element(const R& source, Item& item) {
    using T = std::iter_value_t<decltype(std::begin(source))>;
    if constexpr (requires { source.column_count(); }) {
        return std::exchange(item, T(static_cast<std::size_t>(source.column_count())));
    } else if constexpr (std::is_arithmetic_v<T> || ::ac_detail::io::is_modint_v<T>
                         || is_checked_dynamic_modint<T>::value) {
        return static_cast<T>(item);
    } else {
        return std::exchange(item, T{});
    }
}

template<bool Backward, class R, class S, class Left, class Right, class Index>
long long sequence_move_interval(R& source, Left left, Right right, S& destination, Index index) {
    const auto first = checked_vector_index(left, source.size(), true, "move: source out of range");
    const auto last = checked_vector_index(right, source.size(), true, "move: source out of range");
    const auto offset = checked_vector_index(index, destination.size(), true, "move: destination out of range");
    if (first > last) throw std::out_of_range("move: source endpoints are reversed");
    const auto count = last - first;
    if (count > (Backward ? offset : destination.size() - offset))
        throw std::out_of_range("move: destination interval is too small");
    const auto start = Backward ? offset - count : offset;
    const auto end = Backward ? offset : offset + count;
    const auto boundary = ::ac_detail::checked_ll(Backward ? start : end, "move");
    if (count == 0) return boundary;
    if constexpr (std::same_as<R, S>) {
        if (std::addressof(source) == std::addressof(destination)) {
            if (start == first) return boundary;
            if (Backward ? start < first && end > first : start > first && start < last)
                throw std::invalid_argument("move: overlap requires the opposite move direction");
        }
    }
    using InputDifference = std::iter_difference_t<decltype(std::begin(source))>;
    using OutputDifference = std::iter_difference_t<decltype(std::begin(destination))>;
    const auto begin = std::begin(source);
    const auto from = std::next(begin, static_cast<InputDifference>(first));
    const auto to = std::next(from, static_cast<InputDifference>(count));
    validate_copy_row_widths(std::ranges::subrange(from, to), destination);
    auto output = std::next(std::begin(destination), static_cast<OutputDifference>(Backward ? end : start));
    if constexpr (Backward) {
        auto input = to;
        while (input != from) {
            --input;
            --output;
            auto&& item = *input;
            *output = take_sequence_element(source, item);
        }
    } else {
        for (auto input = from; input != to; ++input, ++output) {
            auto&& item = *input;
            *output = take_sequence_element(source, item);
        }
    }
    return boundary;
}

template<bool Backward, class R, class S, class Index>
long long sequence_move_to(R& source, S& destination, Index index) {
    return sequence_move_interval<Backward>(source, 0, source.size(), destination, index);
}

template<bool Backward, class R, class Left, class Right, class Index>
long long sequence_move_within(R& source, Left left, Right right, Index index) {
    return sequence_move_interval<Backward>(source, left, right, source, index);
}

template<class R, class S>
long long sequence_swap_ranges(R& left, S& right) {
    const auto count = std::min(left.size(), right.size());
    if (count == 0) return 0;
    if constexpr (std::same_as<R, S>) {
        if (&left == &right) return static_cast<long long>(count);
    }
    const auto check_width = [count]<class Destination, class Source>(
                                 const Destination& destination, const Source& source) {
        if constexpr (requires { destination.column_count(); }) {
            const auto width = static_cast<std::size_t>(destination.column_count());
            if constexpr (requires { source.column_count(); }) {
                if (width != static_cast<std::size_t>(source.column_count()))
                    throw std::invalid_argument("swap_ranges: row widths must match matrix columns");
            } else {
                auto row = std::begin(source);
                for (std::size_t i = 0; i < count; ++i, ++row)
                    if ((*row).size() != width)
                        throw std::invalid_argument("swap_ranges: row widths must match matrix columns");
            }
        }
    };
    check_width(left, right);
    check_width(right, left);
    ::swap_ranges(left, right);
    return static_cast<long long>(count);
}

template<class T, class R, class S, class Function, class Proj1 = std::identity, class Proj2 = std::identity>
std::vector<T> sequence_transform_binary(const R& left, const S& right, Function operation,
                                         Proj1 first = {}, Proj2 second = {}) {
    constexpr bool left_sized = std::same_as<R, Range> || requires { left.size(); };
    constexpr bool right_sized = std::same_as<S, Range> || requires { right.size(); };
    std::vector<T> result;
    std::optional<__int128> remaining;
    if constexpr (left_sized) remaining = sequence_length(left);
    if constexpr (right_sized) {
        const auto size = sequence_length(right);
        remaining = remaining ? std::min(*remaining, size) : size;
    }
    if (remaining == 0) return result;
    if constexpr (left_sized && right_sized) {
        if (*remaining > result.max_size()) throw std::length_error("transform: result exceeds max_size");
        result.reserve(static_cast<std::size_t>(*remaining));
    }
    auto a = std::begin(left);
    auto b = std::begin(right);
    const auto left_end = std::end(left);
    const auto right_end = std::end(right);
    while (a != left_end && b != right_end) {
        auto&& value1 = *a;
        auto&& value2 = *b;
        decltype(auto) x = std::invoke(first, value1);
        decltype(auto) y = std::invoke(second, value2);
        result.emplace_back(std::invoke(operation, std::forward<decltype(x)>(x), std::forward<decltype(y)>(y)));
        // At a known shorter boundary, even advancing the other view can check its tail.
        if (remaining && --*remaining == 0) break;
        ++a;
        ++b;
    }
    return result;
}

template<class T, class R, class Pred, class Proj = std::identity>
std::vector<T> sequence_replace_copy(const R& values, Pred pred, const T& replacement, Proj project = {}) {
    std::vector<T> result;
    if constexpr (std::same_as<R, Range> || requires { values.size(); }) {
        const auto size = sequence_length(values);
        if (size > result.max_size()) throw std::length_error("replace_copy: result exceeds max_size");
        result.reserve(static_cast<std::size_t>(size));
    }
    auto&& input = sequence_algorithm_range(values);
    ::replace_copy_if(input, std::back_inserter(result), std::move(pred), replacement, std::move(project));
    return result;
}

template<bool PreserveShape, class R, class Pred, class Proj = std::identity>
long long sequence_remove(R& values, Pred pred, Proj project = {}) {
    if constexpr (PreserveShape) {
        // Swapping whole rows keeps the shape valid, including the unused tail.
        auto out = std::begin(values);
        const auto end = std::end(values);
        long long kept = 0;
        for (auto it = out; it != end; ++it) {
            if (std::invoke(pred, std::invoke(project, *it))) continue;
            if (out != it) std::ranges::iter_swap(out, it);
            ++out;
            ++kept;
        }
        return kept;
    } else {
        const auto tail = ::remove_if(values, std::move(pred), std::move(project));
        return static_cast<long long>(std::ranges::distance(std::begin(values), tail.begin()));
    }
}

template<class Entry, class R, class Pred>
long long checked_erase_if(R& values, Pred pred) {
    if (!std::in_range<long long>(values.size()))
        throw std::length_error("erase_if: count exceeds i64");
    std::vector<bool> drop;
    drop.reserve(values.size());
    long long removed = 0;
    for (const auto& item : std::as_const(values)) {
        const bool selected = [&] {
            if constexpr (std::same_as<Entry, std::remove_cvref_t<decltype(item)>>)
                return std::invoke(pred, item);
            else
                return std::invoke(pred, Entry(item));
        }();
        drop.push_back(selected);
        removed += selected;
    }
    if (removed == 0) return 0;
    auto it = values.begin();
    if constexpr (std::ranges::random_access_range<R>) {
        auto out = it;
        for (bool erase : drop) {
            if (!erase) {
                if (out != it) *out = std::ranges::iter_move(it);
                ++out;
            }
            ++it;
        }
        values.erase(out, it);
    } else {
        for (bool erase : drop) {
            if (erase) it = values.erase(it);
            else ++it;
        }
    }
    return removed;
}

template<class T, class R, class Pred, class Proj = std::identity>
std::vector<T> sequence_remove_copy(const R& values, Pred pred, Proj project = {}) {
    std::vector<T> result;
    auto&& input = sequence_algorithm_range(values);
    ::remove_copy_if(input, std::back_inserter(result), std::move(pred), std::move(project));
    return result;
}

template<bool PreserveShape, class R, class Pred = std::ranges::equal_to, class Proj = std::identity>
long long sequence_unique(R& values, Pred pred = {}, Proj project = {}) {
    auto last_kept = std::begin(values);
    const auto end = std::end(values);
    if (last_kept == end) return 0;
    long long kept = 1;
    for (auto it = std::next(last_kept); it != end; ++it) {
        if (std::invoke(pred, std::invoke(project, *last_kept), std::invoke(project, *it))) continue;
        ++last_kept;
        if (last_kept != it) {
            if constexpr (PreserveShape) std::ranges::iter_swap(last_kept, it);
            else *last_kept = std::ranges::iter_move(it);
        }
        ++kept;
    }
    return kept;
}

template<class T, class R, class Pred = std::ranges::equal_to, class Proj = std::identity>
std::vector<T> sequence_unique_copy(const R& values, Pred pred = {}, Proj project = {}) {
    std::vector<T> result;
    for (const auto& value : values)
        if (result.empty() || !std::invoke(pred, std::invoke(project, std::as_const(result).back()),
                                           std::invoke(project, value)))
            result.emplace_back(value);
    return result;
}

template<class R, class S, class Pred = std::ranges::equal_to,
         class Proj1 = std::identity, class Proj2 = std::identity>
bool sequence_contains_subrange(const R& values, const S& pattern, Pred pred = {}, Proj1 first = {}, Proj2 second = {}) {
    if (std::ranges::begin(pattern) == std::ranges::end(pattern)) return true;
    return !std::ranges::search(values, pattern, std::move(pred), std::move(first), std::move(second)).empty();
}

template<class R, class S, class Pred = std::ranges::equal_to,
         class Proj1 = std::identity, class Proj2 = std::identity>
bool sequence_starts_with(const R& values, const S& prefix, Pred pred = {}, Proj1 first = {}, Proj2 second = {}) {
    auto part = std::begin(prefix);
    const auto part_end = std::end(prefix);
    if (part == part_end) return true;
    auto current = std::begin(values);
    const auto end = std::end(values);
    for (;;) {
        if (current == end || !std::invoke(pred, std::invoke(first, *current), std::invoke(second, *part)))
            return false;
        if (++part == part_end) return true;
        ++current;
    }
}

template<class R, class S, class Pred = std::ranges::equal_to,
         class Proj1 = std::identity, class Proj2 = std::identity>
bool sequence_ends_with(const R& values, const S& suffix, Pred pred = {}, Proj1 first = {}, Proj2 second = {}) {
    auto tail = std::begin(suffix);
    const auto tail_end = std::end(suffix);
    if (tail == tail_end) return true;

    const auto length = []<class C>(const C& input) -> __int128 {
        if constexpr (std::same_as<C, Range> || requires { input.size(); }) {
            return sequence_length(input);
        } else {
            __int128 count = 0;
            const auto end = std::end(input);
            for (auto it = std::begin(input); it != end; ++it) ++count;
            return count;
        }
    };
    auto current = std::begin(values);
    if (current == std::end(values)) return false;
    const auto size = length(values);
    const auto skip = size - length(suffix);
    if (skip < 0) return false;
    if constexpr (std::same_as<R, Range>) {
        current.value = static_cast<long long>(static_cast<__int128>(values.first) + values.step * skip);
    } else if constexpr (std::random_access_iterator<decltype(current)>) {
        current += static_cast<std::iter_difference_t<decltype(current)>>(skip);
    } else {
        for (auto i = skip; i > 0; --i) ++current;
    }
    for (; tail != tail_end; ++tail, ++current)
        if (!std::invoke(pred, std::invoke(first, *current), std::invoke(second, *tail))) return false;
    return true;
}

template<class C>
void check_eager_enumerate(const C& values, long long start) {
    if (sequence_length(values) > static_cast<__int128>(std::numeric_limits<long long>::max()) - start + 1)
        error("enumerate index overflows i64");
}
template<class C, class... Cs>
void check_eager_zip(bool strict, const C& first, const Cs&... rest) {
    if (strict && ((sequence_length(first) != sequence_length(rest)) || ...))
        error("zip strict: input lengths differ");
}

// Compiler-only immediate borrows. Input lifetimes cover the entire reduction;
// no borrowed view can be stored or returned from Kuma source.
template<class Item, class C>
auto borrow_enumerate(const C& values, long long start) {
    return EnumerateView<Item, const C&>{values, start};
}
template<class Item, class... Cs>
auto borrow_zip(bool strict, const Cs&... values) {
    return ZipView<Item, const Cs&...>{strict, values...};
}

template<class C>
void pop_back(C& values) {
    if (values.empty()) error("pop_back on an empty container");
    values.pop_back();
}

template<class K, class V>
V dict_get(const std::map<K, V>& values, const K& key, const V& fallback) {
    const auto it = values.find(key);
    return it == values.end() ? fallback : it->second;
}

#ifndef kuma_gen_without_mixed_sequence_adapters
template<class> inline constexpr bool is_std_map = false;
template<class K, class V, class Compare, class Allocator>
inline constexpr bool is_std_map<std::map<K, V, Compare, Allocator>> = true;
#endif

#ifndef kuma_gen_without_mixed_dict_spread
template<class T>
concept DictSpreadScalar = std::same_as<T, int> || std::same_as<T, long long> ||
    std::same_as<T, double> || std::same_as<T, bool> || std::same_as<T, char> ||
    std::same_as<T, std::string>;

template<class> inline constexpr bool is_spread_dict = false;
template<DictSpreadScalar K, DictSpreadScalar V>
inline constexpr bool is_spread_dict<std::map<K, V>> = true;
template<DictSpreadScalar K, DictSpreadScalar V, class Hash, class KeyEqual, class Allocator>
inline constexpr bool is_spread_dict<std::unordered_map<K, V, Hash, KeyEqual, Allocator>> =
    std::same_as<Hash, std::hash<K>> && std::same_as<KeyEqual, std::equal_to<K>> &&
    std::same_as<Allocator, std::allocator<std::pair<const K, V>>>;

template<class Row> struct DictSpreadRow { using dictionary = void; };
template<DictSpreadScalar K, DictSpreadScalar V>
struct DictSpreadRow<std::pair<K, V>> { using dictionary = std::map<K, V>; };
template<DictSpreadScalar K, DictSpreadScalar V>
struct DictSpreadRow<std::tuple<K, V>> : DictSpreadRow<std::pair<K, V>> {};

template<class Source> struct DictSpreadRows { using dictionary = void; };
template<class Row> struct DictSpreadRows<std::vector<Row>> : DictSpreadRow<Row> {};
template<class Row> struct DictSpreadRows<std::deque<Row>> : DictSpreadRow<Row> {};
template<class Row> struct DictSpreadRows<std::list<Row>> : DictSpreadRow<Row> {};
template<class Row, std::size_t N>
struct DictSpreadRows<std::array<Row, N>> : DictSpreadRow<Row> {};

template<class Source>
inline constexpr bool is_dict_spread_rows = !std::same_as<typename DictSpreadRows<Source>::dictionary, void>;

template<class Source>
using dict_spread_destination_t = std::conditional_t<is_dict_spread_rows<Source>,
                                                     typename DictSpreadRows<Source>::dictionary, Source>;

template<class To, class From>
To dict_spread_value(From&& value) {
    using Input = std::remove_cvref_t<From>;
    if constexpr (std::same_as<To, Input> || (std::same_as<To, long long> && std::same_as<Input, int>))
        return static_cast<To>(std::forward<From>(value));
    else
        static_assert(false, "dictionary entry type must match the dictionary (i32 to i64 is allowed)");
}

template<class Dest, class Source>
void dict_spread_into(Dest& dest, const Source& source) {
    if constexpr (is_spread_dict<Dest> && std::same_as<Dest, Source>) {
        for (const auto& [key, value] : source) {
            ::ac_detail::validate_ordered_finite(key);
            dest.insert_or_assign(key, value);
        }
    } else if constexpr (is_spread_dict<Dest> && is_dict_spread_rows<Source>) {
        for (const auto& [entry_key, entry_value] : source) {
            auto key = dict_spread_value<typename Dest::key_type>(entry_key);
            ::ac_detail::validate_ordered_finite(key);
            auto value = dict_spread_value<typename Dest::mapped_type>(entry_value);
            dest.insert_or_assign(std::move(key), std::move(value));
        }
    } else {
        static_assert(false, "dictionary spread requires matching standard dictionaries or key/value sequences with basic types");
    }
}
#endif

#ifndef kuma_gen_without_mixed_sequence_adapters
template<class Map>
struct DictGetReceiver {
    const Map& values;

    template<class Key, class Default>
    auto (get)(const Key& key, Default&& fallback) const -> typename Map::mapped_type {
        return ::get_or<Map, Key, Default>(values, key, std::forward<Default>(fallback));
    }
};

// Adapt only actual std::map specializations, not derived or map-like types.
// For native members, leave the arguments in the caller's full expression.
template<class Receiver>
constexpr decltype(auto) dict_get_receiver(Receiver&& receiver) noexcept {
    using Map = std::remove_cvref_t<Receiver>;
    if constexpr (is_std_map<Map> && !std::is_volatile_v<std::remove_reference_t<Receiver>>)
        return DictGetReceiver<Map>{receiver};
    else
        return std::forward<Receiver>(receiver);
}
#endif

inline std::vector<long long> slice(const Range& values, std::optional<i128> first,
                                    std::optional<i128> last, std::optional<i128> stride) {
    return range_slice(values, first, last, stride);
}

template<class T, std::size_t N>
std::vector<std::remove_cv_t<T>> slice(const T (&values)[N], std::optional<i128> first,
                                      std::optional<i128> last, std::optional<i128> stride) {
    const auto [start, stop, step, count] = slice_bounds(N, first, last, stride);
    std::vector<std::remove_cv_t<T>> result;
    result.reserve(static_cast<std::size_t>(count));
    for (__int128 index = start; step > 0 ? index < stop : index > stop; index += step)
        result.push_back(values[static_cast<std::size_t>(index)]);
    return result;
}

inline std::string slice(const std::string_view& values, std::optional<i128> first,
                         std::optional<i128> last, std::optional<i128> stride) {
    const auto [start, stop, step, count] = slice_bounds(values.size(), first, last, stride);
    std::string result;
    result.reserve(static_cast<std::size_t>(count));
    for (__int128 index = start; step > 0 ? index < stop : index > stop; index += step)
        result.push_back(values[static_cast<std::size_t>(index)]);
    return result;
}

template<class T, std::size_t N>
std::vector<std::remove_cv_t<T>> slice(const std::span<T, N>& values, std::optional<i128> first,
                                      std::optional<i128> last, std::optional<i128> stride) {
    const auto [start, stop, step, count] = slice_bounds(values.size(), first, last, stride);
    std::vector<std::remove_cv_t<T>> result;
    result.reserve(static_cast<std::size_t>(count));
    for (__int128 index = start; step > 0 ? index < stop : index > stop; index += step)
        result.push_back(values[static_cast<std::size_t>(index)]);
    return result;
}

template<class T, class K>
std::vector<T> slice(const SortedList<T,K>& values, std::optional<i128> first,
                                    std::optional<i128> last, std::optional<i128> stride) {
    return sorted_list_slice(values, first, last, stride);
}

#ifndef kuma_gen_without_mixed_sequence_adapters
template<class C>
auto cpp_slice(CppSliceRequest<C> request) {
    return slice(request.values, request.first, request.last, request.stride);
}
#endif

template<class Item, class C, class F, class Acc>
Acc fold(const C& values, F callback, Acc initial) {
    for (const auto& value : values)
        initial = callback(std::move(initial), Item(value));
    return initial;
}

template<class Item, class C, class F>
bool any_matching(const C& values, F predicate) {
    for (const auto& value : values) if (predicate(Item(value))) return true;
    return false;
}

template<class Item, class C, class F>
bool all_matching(const C& values, F predicate) {
    for (const auto& value : values) if (!predicate(Item(value))) return false;
    return true;
}

template<class Item, class C, class F>
long long count_matching(const C& values, F predicate) {
    long long result = 0;
    for (const auto& value : values) if (predicate(Item(value))) {
        if (result == std::numeric_limits<long long>::max()) error("count overflows i64");
        ++result;
    }
    return result;
}

template<class T, class F>
void sort(std::vector<T>& values, F compare) {
    std::sort(values.begin(), values.end(), std::move(compare));
}

template<class K, class V, class C>
std::map<K, V> dict_from_rows(const C& rows) {
    std::map<K, V> result;
    for (const auto& row : rows) result.insert_or_assign(std::get<0>(row), std::get<1>(row));
    return result;
}
}  // namespace kuma_rt

// Generated records are emitted in the global namespace. ADL also finds
// this when the native range writer or trace visits a nested record.
template<kuma_rt::GeneratedRecord T> requires (kuma_rt::record_output_supported<T>())
std::ostream& operator<<(kuma_rt::RecordOutputFallback output, const T& value) {
    kuma_rt::write_value_to(value.kuma_gen_value_fields(), kuma_rt::PrintOptions{}, output.stream);
    return output.stream;
}

// M6 helpers operate on ordinary C++ values. The native compiler resolves types.
// They do not claim M1-M5 borrow checking for arbitrary user-defined C++ code.
namespace kuma_rt {
#ifndef kuma_gen_without_mixed_sequence_adapters
template<class R>
using cpp_item = std::conditional_t<std::is_same_v<std::remove_cvref_t<R>, std::vector<bool>>,
    bool, std::remove_cvref_t<decltype(*std::begin(std::declval<const R&>()))>>;

template<class T> inline constexpr bool is_owned_iteration_view = false;
template<class Item, class... Cs>
inline constexpr bool is_owned_iteration_view<ZipView<Item, Cs...>> = true;
template<class Item, class C>
inline constexpr bool is_owned_iteration_view<EnumerateView<Item, C>> = true;
#endif

#ifndef kuma_gen_without_mixed_sequence_adapters
// Check nested values as well as the outer range. A vector of string_views
// or a tuple containing a reference is not an owning snapshot.
template<class T> struct CppViewOwns : std::bool_constant<std::is_arithmetic_v<T>> {};
template<> struct CppViewOwns<std::string> : std::true_type {};
template<> struct CppViewOwns<Range> : std::true_type {};
template<class T> struct CppViewOwns<const T> : CppViewOwns<T> {};
template<class T> struct CppViewOwns<std::vector<T>> : CppViewOwns<T> {};
template<class T, std::size_t N> struct CppViewOwns<std::array<T, N>> : CppViewOwns<T> {};
template<class K> struct CppViewOwns<std::set<K>> : CppViewOwns<K> {};
template<class K, class V>
struct CppViewOwns<std::map<K, V>> : std::conjunction<CppViewOwns<K>, CppViewOwns<V>> {};
template<class A, class B>
struct CppViewOwns<std::pair<A, B>> : std::conjunction<CppViewOwns<A>, CppViewOwns<B>> {};
template<class... Ts>
struct CppViewOwns<std::tuple<Ts...>> : std::conjunction<CppViewOwns<Ts>...> {};
template<class Item, class... Cs>
struct CppViewOwns<ZipView<Item, Cs...>> : std::conjunction<CppViewOwns<Cs>...> {};
template<class Item, class C> struct CppViewOwns<EnumerateView<Item, C>> : CppViewOwns<C> {};

template<class R>
concept CppViewSource = CppViewOwns<R>::value && requires (const R& r) { r.begin(); r.end(); };

// Dereference may produce tuples of references (including nested tuples from
// nested views). Preserve these while reading, but never let an eager Kuma
// collection store reference-bearing rows from a temporary/saved view.
template<class T> struct MixedSortedByView : std::false_type {};
template<class Item, class C> struct MixedSortedByView<EnumerateView<Item, C>> : std::true_type {};
template<class Item, class... Cs> struct MixedSortedByView<ZipView<Item, Cs...>> : std::true_type {};

template<class T> struct CppViewValue;
template<class T> using cpp_view_value_t = typename CppViewValue<std::remove_cvref_t<T>>::type;
template<class R, class T> using cpp_view_result_t = std::conditional_t<
    is_owned_iteration_view<std::remove_cvref_t<R>>, cpp_view_value_t<T>, T>;
template<class T> struct CppViewValue { using type = T; };
template<class... Ts>
struct CppViewValue<std::tuple<Ts...>> { using type = std::tuple<cpp_view_value_t<Ts>...>; };
template<class A, class B>
struct CppViewValue<std::pair<A, B>> { using type = std::pair<cpp_view_value_t<A>, cpp_view_value_t<B>>; };
template<class T>
struct CppViewValue<std::vector<T>> { using type = std::vector<cpp_view_value_t<T>>; };

#ifndef count_by
template<class R, class Key>
auto cpp_count_by_owned(R&& values, Key&& key) {
    using Reference = std::ranges::range_reference_t<R>;
    using ResultKey = std::decay_t<std::invoke_result_t<Key&, Reference>>;
    static_assert(KumaOrderedValue<ResultKey>::value, "count_by: expected an owning ordered key");
    return ::count_by(std::forward<R>(values), std::forward<Key>(key));
}
#endif
#endif

#ifndef kuma_gen_without_mixed_sequence_adapters
#ifndef sum_by_key
template<class Receiver, class Key, class Project>
decltype(auto) cpp_member_sum_by_key(Receiver&& receiver, Key&& key, Project&& project) {
    if constexpr (requires {
        std::forward<Receiver>(receiver).sum_by_key(std::forward<Key>(key), std::forward<Project>(project));
    }) {
        return std::forward<Receiver>(receiver).sum_by_key(std::forward<Key>(key), std::forward<Project>(project));
    } else {
        auto&& source = mixed_iteration_range(receiver);
        using Source = std::remove_reference_t<decltype(source)>;
        using Bare = std::remove_cv_t<Source>;
        auto sum = [&]<class R>(const R& values) {
            using Reference = std::ranges::range_reference_t<const R>;
            using ResultKey = std::decay_t<std::invoke_result_t<Key&, Reference>>;
            static_assert(KumaOrderedValue<ResultKey>::value, "sum_by_key: expected an owning ordered key");
            return ::sum_by_key(values, std::forward<Key>(key), std::forward<Project>(project));
        };
        if constexpr (MixedSortedByView<Bare>::value) {
            using Item = typename Bare::value_type;
            static_assert(CppViewOwns<Item>::value, "sum_by_key: view elements must have owning values");
            return sum(forward_values<Item>(source));
        } else if constexpr (std::ranges::input_range<const Source> && !is_kuma_view<Bare>::value) {
            using Original = std::ranges::range_value_t<const Source>;
            using Item = cpp_view_value_t<Original>;
            if constexpr (std::same_as<Original, Item> ||
                          !std::is_constructible_v<Item, std::ranges::range_reference_t<const Source>>)
                return sum(source);
            else
                return sum(forward_values<Item>(source));
        } else {
            static_assert(std::ranges::input_range<const Source> && !is_kuma_view<Bare>::value,
                          "sum_by_key: expected a const input range");
        }
    }
}
#endif

template<class R, class T>
decltype(auto) cpp_materialize_view_result(T&& value) {
    using Input = std::remove_cvref_t<T>;
    using Output = cpp_view_value_t<T>;
    if constexpr (!is_owned_iteration_view<std::remove_cvref_t<R>> || std::is_same_v<Input, Output>) {
        return std::forward<T>(value);
    } else if constexpr (is_plain_vector<Input>) {
        Output result;
        result.reserve(value.size());
        for (auto&& item : value)
            result.emplace_back(cpp_materialize_view_result<R>(std::forward<decltype(item)>(item)));
        return result;
    } else {
        return std::apply([](auto&&... item) {
            return Output{cpp_materialize_view_result<R>(std::forward<decltype(item)>(item))...};
        }, std::forward<T>(value));
    }
}

template<class F, class T>
auto mixed_lazy_map_value(F& callback, const T& value) {
    using Result = std::remove_cvref_t<std::invoke_result_t<F&, const T&>>;
    if constexpr (ExtremaScalar<Result>) {
        return std::invoke(callback, value);
    } else {
        static_assert(ExtremaScalar<Result>,
                      "mixed lazy.map: expected int, long long, double, bool, char or std::string");
        return 0;  // Avoid cascading invalid variable/array declarations.
    }
}

template<class Acc, class F, class T>
void mixed_lazy_fold_step(Acc& acc, F& callback, const T& value) {
    static_assert(ExtremaScalar<Acc>,
                  "mixed lazy.fold: expected int, long long, double, bool, char or std::string seed");
    if constexpr (ExtremaScalar<Acc>) {
        using Result = std::invoke_result_t<F&, const Acc&, const T&>;
        static_assert(implicit_fold_assignment<Result, Acc>,
                      "mixed lazy.fold: callback result must match the seed type or widen implicitly");
        if constexpr (implicit_fold_assignment<Result, Acc>)
            acc = static_cast<Acc>(std::invoke(callback, std::as_const(acc), value));
    }
}

template<class F, class T>
auto mixed_lazy_extreme_key(F& project, const char* nan_error, const T& item) {
    if constexpr (ExtremaProjection<F, T>) {
        auto key = std::invoke(project, item);
        if constexpr (std::same_as<decltype(key), double>) {
            if (std::isnan(key)) throw std::domain_error(nan_error);
        }
        return key;
    } else {
        static_assert(ExtremaProjection<F, T>,
                      "mixed lazy.min_by/max_by: expected int, long long or double key");
        return 0;
    }
}

template<class R, class F, class P>
auto cpp_collect(const R& values, F transform, P predicate) {
    using Mapped = std::decay_t<decltype(transform(std::declval<const cpp_item<R>&>()))>;
    using Out = cpp_view_result_t<R, Mapped>;
    static_assert(!is_owned_iteration_view<R> || CppViewOwns<Out>::value,
                  "mixed owned view collection: expected owning result values");
    std::vector<Out> result;
    for (const auto& raw : values) {
        if constexpr (std::is_same_v<std::remove_cvref_t<R>, std::vector<bool>>) {
            const bool item = raw;
            if (predicate(item)) result.push_back(transform(item));
        } else if (predicate(raw)) result.emplace_back(cpp_materialize_view_result<R>(transform(raw)));
    }
    return result;
}
template<class R, class F, class P>
auto cpp_flat_collect(const R& values, F transform, P predicate) {
    using Inner = std::decay_t<decltype(transform(std::declval<const cpp_item<R>&>()))>;
    using Out = cpp_view_result_t<R, typename Inner::value_type>;
    static_assert(!is_owned_iteration_view<R> || CppViewOwns<Out>::value,
                  "mixed owned view collection: expected owning result values");
    std::vector<Out> result;
    for (const auto& raw : values) {
        if constexpr (std::is_same_v<std::remove_cvref_t<R>, std::vector<bool>>) {
            const bool item = raw;
            if (!predicate(item)) continue;
            auto inner = transform(item);
            result.insert(result.end(), std::make_move_iterator(inner.begin()), std::make_move_iterator(inner.end()));
        } else if (predicate(raw)) {
            auto inner = transform(raw);
            if constexpr (!std::is_same_v<Out, typename Inner::value_type>) {
                for (auto&& item : inner)
                    result.emplace_back(cpp_materialize_view_result<R>(std::move(item)));
            } else result.insert(result.end(), std::make_move_iterator(inner.begin()), std::make_move_iterator(inner.end()));
        }
    }
    return result;
}
// Immediate opt-in pipeline: own a source snapshot, allocate only final output,
// and do not advance past the last accepted item.
template<class T>
concept IterOwnedScalar = std::same_as<T, int> || std::same_as<T, long long>
    || std::same_as<T, double> || std::same_as<T, bool>
    || std::same_as<T, char> || std::same_as<T, std::string>;

template<IterOwnedScalar T, class P, class F, CollectionInteger K>
    requires IterOwnedScalar<std::remove_cvref_t<std::invoke_result_t<F&, const T&>>>
auto cpp_iter_filter_map_take_collect(std::vector<T> source, P&& pred, F&& map, K count) {
    using Result = std::remove_cvref_t<std::invoke_result_t<F&, const T&>>;
    std::vector<Result> collected;
    if (std::cmp_less(count, 0)) throw std::invalid_argument("iter.take: negative count");
    if (count == 0) return collected;
    for (const T& item : source) {
        if (!std::invoke(pred, item)) continue;
        collected.emplace_back(std::invoke(map, item));
        if (--count == 0) break;
    }
    return collected;
}

template<class R, class F>
auto cpp_map(const R& values, F callback) {
    return cpp_collect(values, std::move(callback), [](const auto&) { return true; });
}
template<class R, class F>
auto cpp_filter(const R& values, F callback) {
    return cpp_collect(values, [](const auto& x) { return x; }, std::move(callback));
}
template<class R>
auto cpp_sum(const R& values) {
    using E = cpp_item<R>;
    static_assert(std::is_arithmetic_v<E>, "Kuma sum requires numeric elements");
    using Out = std::conditional_t<std::is_integral_v<E>, std::common_type_t<long long, E>, E>;
    Out result{};
    for (const auto& item : values) result += item;
    return result;
}
template<class R>
long long cpp_len(const R& values) { return numeric_cast<long long>(std::size(values)); }
// Own a Kuma literal without dropping embedded NULs or keeping the C++ terminator.
template<std::size_t N>
std::string cpp_reduce_string_literal(const char (&literal)[N]) {
    return std::string(literal, N - 1);
}
template<class R, class F, class A>
auto cpp_reduce(const R& values, F callback, A initial) {
    for (const auto& item : values) initial = callback(std::move(initial), item);
    return initial;
}
template<class R, class F>
bool cpp_any(const R& values, F predicate) {
    for (const auto& item : values) if (predicate(item)) return true;
    return false;
}
template<class R, class F>
bool cpp_all(const R& values, F predicate) {
    for (const auto& item : values) if (!predicate(item)) return false;
    return true;
}
template<class R> bool cpp_any(const R& values) {
    return cpp_any(values, [](const auto& x) { return static_cast<bool>(x); });
}
template<class R> bool cpp_all(const R& values) {
    return cpp_all(values, [](const auto& x) { return static_cast<bool>(x); });
}
template<class R, class... Args>
void cpp_sort(R& values, Args... args) { std::sort(std::begin(values), std::end(values), std::move(args)...); }
template<class R, class... Args>
auto cpp_sorted(R values, Args... args) { cpp_sort(values, std::move(args)...); return values; }
template<class... Args>
std::string cpp_sorted(std::string_view values, Args... args) {
    std::string result(values);
    cpp_sort(result, std::move(args)...);
    return result;
}
template<class T, class A, class... Args>
auto cpp_sorted(std::list<T, A> values, Args... args) {
    values.sort(std::move(args)...);
    return values;
}
template<class T, class A, class... Args>
auto cpp_sorted(std::forward_list<T, A> values, Args... args) {
    values.sort(std::move(args)...);
    return values;
}
template<class R>
void cpp_reverse(R& values) { std::reverse(std::begin(values), std::end(values)); }
template<class T, class A>
void cpp_reverse(std::forward_list<T, A>& values) { values.reverse(); }
template<class R>
auto cpp_reversed(R values) { cpp_reverse(values); return values; }
inline std::string cpp_reversed(std::string_view values) {
    std::string result(values);
    cpp_reverse(result);
    return result;
}
template<class... Args>
std::vector<long long> cpp_sorted(Range values, Args&&... args) {
    auto vec = cpp_map(values, [](long long x) { return x; });
    cpp_sort(vec, std::forward<Args>(args)...);
    return vec;
}
inline std::vector<long long> cpp_reversed(Range values) {
    auto vec = cpp_map(values, [](long long x) { return x; });
    cpp_reverse(vec);
    return vec;
}
template<class R>
auto cpp_enumerate(const R& values, long long start) { return enumerate<cpp_view_result_t<R, cpp_item<R>>>(values, start); }
template<class R, class I> requires std::is_integral_v<std::remove_cvref_t<I>>
auto cpp_enumerate(const R& values, I&& start) {
    return enumerate<cpp_view_result_t<R, cpp_item<R>>>(values, checked_enumerate_start(start));
}
template<class... Rs>
auto cpp_zip(bool strict, const Rs&... values) { return zip<std::tuple<cpp_view_result_t<Rs, cpp_item<Rs>>...>>(strict, values...); }

template<class R>
auto cpp_view_snapshot(R&& source) {
    using RangeType = std::remove_cvref_t<R>;
    static_assert(CppViewSource<RangeType>,
                  "mixed owned view: expected a stock range of owning values (vector, array, string, set, map, Kuma range or owned view)");
    if constexpr (CppViewSource<RangeType>)
        return RangeType(std::forward<R>(source));
    else return Range{};  // Avoid secondary diagnostics for an invalid range.
}

template<class T>
bool cpp_view_strict(T value) {
    static_assert(std::is_same_v<T, bool>, "zip_view strict must be bool");
    if constexpr (std::is_same_v<T, bool>) return value;
    else return false;
}

template<class T>
long long cpp_view_start(T value) {
    static_assert(std::is_integral_v<T> && !std::is_same_v<T, bool>,
                  "enumerate_view start must be an integer, not bool");
    if constexpr (std::is_integral_v<T>) return checked_enumerate_start(value);
    else return 0;
}

template<class... Rs>
struct CppZipViewRequest { std::tuple<Rs...> sources; bool strict; };
template<class... Rs>
auto cpp_zip_view(CppZipViewRequest<Rs...>&& request) {
    using Row = std::tuple<cpp_view_value_t<cpp_item<Rs>>...>;
    return std::apply([&](auto&&... source) {
        return ZipView<Row, Rs...>{request.strict, std::move(source)...};
    }, std::move(request.sources));
}

template<class R>
struct CppEnumerateViewRequest { R source; long long start; };
template<class R>
auto cpp_enumerate_view(CppEnumerateViewRequest<R>&& request) {
    return EnumerateView<cpp_view_value_t<cpp_item<R>>, R>{std::move(request.source), request.start};
}
} // namespace kuma_rt

namespace kuma_rt {
template<class R, class... As>
decltype(auto) cpp_member_map(R&& values, As&&... args) {
    if constexpr (requires { std::forward<R>(values).map(std::forward<As>(args)...); })
        return std::forward<R>(values).map(std::forward<As>(args)...);
    else
        return kuma_rt::cpp_map(std::forward<R>(values), std::forward<As>(args)...);
}
template<class R, class... As>
decltype(auto) cpp_member_filter(R&& values, As&&... args) {
    if constexpr (requires { std::forward<R>(values).filter(std::forward<As>(args)...); })
        return std::forward<R>(values).filter(std::forward<As>(args)...);
    else
        return kuma_rt::cpp_filter(std::forward<R>(values), std::forward<As>(args)...);
}
template<class R, class... As>
decltype(auto) cpp_member_sum(R&& values, As&&... args) {
    if constexpr (requires { std::forward<R>(values).sum(std::forward<As>(args)...); })
        return std::forward<R>(values).sum(std::forward<As>(args)...);
    else
        return kuma_rt::cpp_sum(std::forward<R>(values), std::forward<As>(args)...);
}
template<class R, class... As>
decltype(auto) cpp_member_sort(R&& values, As&&... args) {
    if constexpr (requires { std::forward<R>(values).sort(std::forward<As>(args)...); })
        return std::forward<R>(values).sort(std::forward<As>(args)...);
    else
        return kuma_rt::cpp_sort(std::forward<R>(values), std::forward<As>(args)...);
}
template<class R, class... As>
decltype(auto) cpp_member_sorted(R&& values, As&&... args) {
    if constexpr (requires { std::forward<R>(values).sorted(std::forward<As>(args)...); })
        return std::forward<R>(values).sorted(std::forward<As>(args)...);
    else
        return kuma_rt::cpp_sorted(std::forward<R>(values), std::forward<As>(args)...);
}
template<bool IntegerLiteral = false, bool StringLiteral = false, class R, class F, class Acc>
decltype(auto) cpp_member_reduce(R&& values, F&& callback, Acc&& initial) {
    if constexpr (requires { std::forward<R>(values).reduce(std::forward<F>(callback), std::forward<Acc>(initial)); })
        return std::forward<R>(values).reduce(std::forward<F>(callback), std::forward<Acc>(initial));
    else if constexpr (is_stock_windows_view<std::remove_cvref_t<R>>) {
        if constexpr (IntegerLiteral)
            return values.reduce_rows(std::forward<F>(callback), static_cast<long long>(initial));
        else if constexpr (StringLiteral)
            return values.reduce_rows(std::forward<F>(callback), kuma_rt::cpp_reduce_string_literal(initial));
        else
            return values.reduce_rows(std::forward<F>(callback), std::forward<Acc>(initial));
    } else if constexpr (StringLiteral)
        return kuma_rt::cpp_reduce(std::forward<R>(values), std::forward<F>(callback), kuma_rt::cpp_reduce_string_literal(initial));
    else
        return kuma_rt::cpp_reduce(std::forward<R>(values), std::forward<F>(callback), std::forward<Acc>(initial));
}

template<class R, class... As> requires (sizeof...(As) != 2)
decltype(auto) cpp_member_reduce(R&& values, As&&... args) {
    if constexpr (requires { std::forward<R>(values).reduce(std::forward<As>(args)...); })
        return std::forward<R>(values).reduce(std::forward<As>(args)...);
    else
        return kuma_rt::cpp_reduce(std::forward<R>(values), std::forward<As>(args)...);
}
template<class R, class... As>
decltype(auto) cpp_member_reverse(R&& values, As&&... args) {
    if constexpr (requires { std::forward<R>(values).reverse(std::forward<As>(args)...); })
        return std::forward<R>(values).reverse(std::forward<As>(args)...);
    else
        return kuma_rt::cpp_reverse(std::forward<R>(values), std::forward<As>(args)...);
}
template<class R, class... As>
decltype(auto) cpp_member_reversed(R&& values, As&&... args) {
    if constexpr (requires { std::forward<R>(values).reversed(std::forward<As>(args)...); })
        return std::forward<R>(values).reversed(std::forward<As>(args)...);
    else
        return kuma_rt::cpp_reversed(std::forward<R>(values), std::forward<As>(args)...);
}
template<class R, class... As>
decltype(auto) cpp_member_len(R&& values, As&&... args) {
    if constexpr (requires { std::forward<R>(values).len(std::forward<As>(args)...); })
        return std::forward<R>(values).len(std::forward<As>(args)...);
    else
        return kuma_rt::cpp_len(std::forward<R>(values), std::forward<As>(args)...);
}
template<class R, class... As>
decltype(auto) cpp_member_any(R&& values, As&&... args) {
    if constexpr (requires { std::forward<R>(values).any(std::forward<As>(args)...); })
        return std::forward<R>(values).any(std::forward<As>(args)...);
    else
        return kuma_rt::cpp_any(std::forward<R>(values), std::forward<As>(args)...);
}
template<class R, class... As>
decltype(auto) cpp_member_some(R&& values, As&&... args) {
    if constexpr (requires { std::forward<R>(values).some(std::forward<As>(args)...); })
        return std::forward<R>(values).some(std::forward<As>(args)...);
    else
        return kuma_rt::cpp_any(std::forward<R>(values), std::forward<As>(args)...);
}
template<class R, class... As>
decltype(auto) cpp_member_all(R&& values, As&&... args) {
    if constexpr (requires { std::forward<R>(values).all(std::forward<As>(args)...); })
        return std::forward<R>(values).all(std::forward<As>(args)...);
    else
        return kuma_rt::cpp_all(std::forward<R>(values), std::forward<As>(args)...);
}
template<class R, class... As>
decltype(auto) cpp_member_every(R&& values, As&&... args) {
    if constexpr (requires { std::forward<R>(values).every(std::forward<As>(args)...); })
        return std::forward<R>(values).every(std::forward<As>(args)...);
    else
        return kuma_rt::cpp_all(std::forward<R>(values), std::forward<As>(args)...);
}
template<class R, class... As>
decltype(auto) cpp_member_zip(bool strict, R&& values, As&&... args) {
    if constexpr (requires { std::forward<R>(values).zip(std::forward<As>(args)...); })
        return std::forward<R>(values).zip(std::forward<As>(args)...);
    else
        return kuma_rt::cpp_zip(strict, std::forward<R>(values), std::forward<As>(args)...);
}
// Adapt only stock sequences without a native count member. Keep the call
// itself outside the adapter so native braced arguments and temporaries work.
template<class C>
struct CountReceiver {
    const C& values;
    using Item = typename C::value_type;

    template<class T>
    long long count(T&& argument) const {
        using Arg = std::remove_cvref_t<T>;
        if constexpr (std::is_invocable_v<T&, Item>) {
            using Result = std::remove_cvref_t<std::invoke_result_t<T&, Item>>;
            constexpr bool valid = std::same_as<Result, bool> || CollectionInteger<Result>
                || std::same_as<Result, double>;
            static_assert(valid, "count: predicate must return bool or a number");
            if constexpr (valid) {
                return kuma_rt::count_matching<Item>(values, [&](Item item) {
                    return static_cast<bool>(std::invoke(argument, std::move(item)));
                });
            } else {
                return 0;
            }
        } else if constexpr (CollectionInteger<Item> && CollectionInteger<Arg>) {
            return kuma_rt::count_matching<Item>(values, [&](Item item) {
                return std::cmp_equal(item, argument);
            });
        } else {
            constexpr bool valid =
                std::same_as<Item, Arg> ||
                (std::same_as<Item, double> && CollectionInteger<Arg>) ||
                (std::same_as<Item, bool> && std::same_as<Arg, std::vector<bool>::reference>) ||
                (std::same_as<Item, std::string> && std::is_convertible_v<T&&, Item>);
            static_assert(valid, "count: expected an element value or a unary predicate");
            if constexpr (valid) {
                const Item needle(std::forward<T>(argument));
                return kuma_rt::count_matching<Item>(values, [&](Item item) {
                    return item == needle;
                });
            } else {
                return 0;
            }
        }
    }
};

template<class R>
constexpr decltype(auto) count_receiver(R&& receiver) noexcept {
    using C = std::remove_cvref_t<R>;
    if constexpr ((is_plain_vector<C> || is_deque<C>::value || std::same_as<C, std::string>)
                  && !std::is_volatile_v<std::remove_reference_t<R>>)
        return CountReceiver<C>{receiver};
    else
        return std::forward<R>(receiver);
}

template<class C>
struct ContainsReceiver {
    const C& values;

    template<class Key>
    bool (contains)(const Key& key) const {
        return std::find(values.begin(), values.end(), key) != values.end();
    }
};

// Only actual stock sequences need a fallback. Leave native member
// arguments (including braces and bit-fields) in the caller's full expression.
template<class R>
constexpr decltype(auto) contains_receiver(R&& values) noexcept {
    using C = std::remove_cvref_t<R>;
    if constexpr ((is_vector<C>::value || is_deque<C>::value)
                  && !std::is_volatile_v<std::remove_reference_t<R>>)
        return ContainsReceiver<C>{values};
    else
        return std::forward<R>(values);
}

template<class C>
struct ChunksReceiver {
    const C& values;

    template<CollectionInteger K>
    auto chunks(K width) const { return kuma_rt::chunks_copy(values, width); }
};

// Leave native member arguments in the caller's full expression.
template<class Receiver>
constexpr decltype(auto) chunks_receiver(Receiver&& receiver) noexcept {
    using C = std::remove_cvref_t<Receiver>;
    if constexpr ((is_vector<C>::value || std::same_as<C, std::string>)
                  && !std::is_volatile_v<std::remove_reference_t<Receiver>>)
        return ChunksReceiver<C>{receiver};
    else
        return std::forward<Receiver>(receiver);
}

template<std::size_t Arity, bool IntegerLiteral, bool StringLiteral, class R>
struct WindowsReduceReceiver {
    R&& values;
    template<class F, class Acc>
    auto reduce(F&& callback, Acc&& initial) const {
        if constexpr (IntegerLiteral)
            return values.template reduce_fields<Arity>(std::forward<F>(callback), static_cast<long long>(initial));
        else if constexpr (StringLiteral)
            return values.template reduce_fields<Arity>(std::forward<F>(callback), kuma_rt::cpp_reduce_string_literal(initial));
        else
            return values.template reduce_fields<Arity>(std::forward<F>(callback), std::forward<Acc>(initial));
    }
};

template<std::size_t Arity, bool IntegerLiteral, bool StringLiteral = false, class R>
constexpr decltype(auto) windows_reduce_receiver(R&& values) noexcept {
    if constexpr (is_stock_windows_view<std::remove_cvref_t<R>>)
        return WindowsReduceReceiver<Arity, IntegerLiteral, StringLiteral, R>{std::forward<R>(values)};
    else
        return std::forward<R>(values);  // Native member receives the original callback.
}

template<class Receiver, std::size_t Arity = 0>
struct WindowsReceiver {
    Receiver&& values;

    template<WindowsWidth K>
    auto windows(K width) const {
        if constexpr (Arity != 0) width = checked_window_binding_width<Arity>(width);
        return WindowsView<std::remove_cvref_t<Receiver>>(std::forward<Receiver>(values), width);
    }
};

template<class Receiver>
constexpr decltype(auto) windows_receiver(Receiver&& receiver) noexcept {
    using C = std::remove_cvref_t<Receiver>;
    // An allocator tied to an external resource cannot guarantee row ownership.
    constexpr bool owning_vector = is_vector<C>::value && requires {
        requires std::same_as<C, std::vector<typename C::value_type>>;
    };
    if constexpr ((owning_vector || std::same_as<C, std::string>)
                  && !std::is_volatile_v<std::remove_reference_t<Receiver>>)
        return WindowsReceiver<Receiver>{std::forward<Receiver>(receiver)};
    else
        return std::forward<Receiver>(receiver);
}

template<std::size_t Arity, long long Width, class Receiver>
constexpr decltype(auto) windows_binding_receiver(Receiver&& receiver) noexcept {
    if constexpr (std::same_as<
            decltype(windows_receiver(std::forward<Receiver>(receiver))), WindowsReceiver<Receiver>>) {
        if constexpr (Width > 0) {
            static_assert(std::cmp_equal(Arity, Width), "windows: width must match binding count");
            return windows_receiver(std::forward<Receiver>(receiver));
        } else {
            return WindowsReceiver<Receiver, Arity>{std::forward<Receiver>(receiver)};
        }
    } else {
        return std::forward<Receiver>(receiver);
    }
}

template<class T> inline constexpr bool is_stock_tuple_or_pair = false;
template<class... T> inline constexpr bool is_stock_tuple_or_pair<std::tuple<T...>> = true;
template<class T, class U> inline constexpr bool is_stock_tuple_or_pair<std::pair<T, U>> = true;

template<std::size_t I, class T, class Index>
decltype(auto) cpp_lazy_view_index(T&& value, Index index) {
    if constexpr (is_stock_tuple_or_pair<std::remove_cvref_t<T>>)
        return std::get<I>(std::forward<T>(value));
    else return std::forward<T>(value)[index];
}


template<long long I, class Receiver>
struct TupleGetReceiver {
    Receiver&& value;

    template<class Key>
    constexpr decltype(auto) (get)(Key&& key) const {
        using Tuple = std::remove_cvref_t<Receiver>;
        if constexpr (requires { (std::forward<Receiver>(value).get)(std::forward<Key>(key)); }) {
            return (std::forward<Receiver>(value).get)(std::forward<Key>(key));
        } else if constexpr (I < 0) {
            static_assert(I >= 0, "tuple/pair get: expected a nonnegative integer literal");
        } else if constexpr (!std::cmp_less(I, std::tuple_size_v<Tuple>)) {
            static_assert(std::cmp_less(I, std::tuple_size_v<Tuple>), "tuple/pair get: index out of range");
        } else if constexpr (std::is_lvalue_reference_v<Receiver>) {
            return std::get<I>(value);
        } else {
            using Element = std::remove_cvref_t<decltype(std::get<I>(std::forward<Receiver>(value)))>;
            return Element(std::get<I>(std::forward<Receiver>(value)));
        }
    }
};

template<long long I, class Receiver>
constexpr decltype(auto) tuple_get_receiver(Receiver&& value) noexcept {
    if constexpr (is_stock_tuple_or_pair<std::remove_cvref_t<Receiver>>
                  && !std::is_volatile_v<std::remove_reference_t<Receiver>>) {
        return TupleGetReceiver<I, Receiver>{std::forward<Receiver>(value)};
    } else {
        return std::forward<Receiver>(value);
    }
}

template<std::size_t Arity, class T>
constexpr bool arrow_tuple_arity() {
    if constexpr (is_stock_tuple_or_pair<T>) return std::tuple_size_v<T> == Arity;
    return false;
}

template<class Row>
auto copy_lazy_adjacent_row(const Row& row) {
    static_assert(arrow_tuple_arity<2, Row>(), "mixed lazy pairwise: expected an adjacent pair");
    if constexpr (arrow_tuple_arity<2, Row>()) {
        using A = std::remove_cvref_t<decltype(std::get<0>(row))>;
        using B = std::remove_cvref_t<decltype(std::get<1>(row))>;
        static_assert(ExtremaScalar<A> && ExtremaScalar<B>,
                      "mixed lazy pairwise: expected two owning scalar values");
        if constexpr (ExtremaScalar<A> && ExtremaScalar<B>)
            return std::tuple<A, B>{std::get<0>(row), std::get<1>(row)};
        else return std::tuple<int, int>{};
    } else return std::tuple<int, int>{};  // Keep diagnostics on the assertions above.
}

template<std::size_t Arity, bool Filter, bool Member, class R, class F>
decltype(auto) cpp_map_filter_tuple_arrow(R&& values, F&& callback) {
    if constexpr (Member && is_stock_windows_view<std::remove_cvref_t<R>>)
        return values.template row_fields<Arity, Filter>(std::forward<F>(callback));
    else if constexpr (Member && Filter && requires { std::forward<R>(values).filter(std::forward<F>(callback)); })
        return std::forward<R>(values).filter(std::forward<F>(callback));
    else if constexpr (Member && !Filter && requires { std::forward<R>(values).map(std::forward<F>(callback)); })
        return std::forward<R>(values).map(std::forward<F>(callback));
    else if constexpr (is_plain_vector<std::remove_cvref_t<R>>) {
        using Elem = typename std::remove_cvref_t<R>::value_type;
        if constexpr (arrow_tuple_arity<Arity, Elem>()) {
            auto apply = [&callback](const Elem& row) { return std::apply(callback, row); };
            if constexpr (Filter) return cpp_filter(values, apply);
            else return cpp_map(values, apply);
        } else {
            static_assert(arrow_tuple_arity<Arity, Elem>(), "map/filter arrow: expected a pair or tuple with matching arity");
        }
    } else if constexpr (Filter) {
        return cpp_filter(values, std::forward<F>(callback));
    } else {
        return cpp_map(values, std::forward<F>(callback));
    }
}

template<class T> inline constexpr bool is_two_tuple = false;
template<class A, class B> inline constexpr bool is_two_tuple<std::tuple<A, B>> = true;

template<std::size_t I, class T>
decltype(auto) tuple_alias(T& value) {
    if constexpr (I == 0 && requires { value.first; }) return (value.first);
    else if constexpr (I == 1 && requires { value.second; }) return (value.second);
    else return std::get<I>(value);
}

template<class R>
constexpr decltype(auto) cpp_member_pairwise(R&& values) {
    if constexpr (requires { std::forward<R>(values).pairwise(); })
        return std::forward<R>(values).pairwise();
    else
        return kuma_rt::pairwise_copy(std::forward<R>(values));
}
template<class R>
decltype(auto) cpp_member_enumerate(R&& values) {
    if constexpr (requires { std::forward<R>(values).enumerate(); })
        return std::forward<R>(values).enumerate();
    else
        return kuma_rt::cpp_enumerate(std::forward<R>(values), 0LL);
}
template<class R, class A0, class... Rest>
decltype(auto) cpp_member_enumerate(R&& values, A0&& a0, Rest&&... rest) {
    if constexpr (requires { std::forward<R>(values).enumerate(std::forward<A0>(a0), std::forward<Rest>(rest)...); })
        return std::forward<R>(values).enumerate(std::forward<A0>(a0), std::forward<Rest>(rest)...);
    else if constexpr (sizeof...(Rest) == 0)
        return kuma_rt::cpp_enumerate(std::forward<R>(values), std::forward<A0>(a0));
    else
        static_assert(sizeof...(Rest) == 0, "Kuma enumerate fallback accepts at most one start value");
}
#endif
} // namespace kuma_rt

namespace kuma_rt {
template <class Rank>
concept kth_rank = (std::integral<Rank> && !std::same_as<Rank, bool>)
    || std::same_as<Rank, __int128> || std::same_as<Rank, unsigned __int128>;

template <kth_rank Rank>
std::size_t kth_offset(std::size_t size, Rank k) {
    constexpr auto bounds_error = "kth selection: rank must be in [1, size]";
    if (k == 0) throw std::out_of_range(bounds_error);
    return checked_vector_index(k, size, true, bounds_error) - 1;
}

template <class K>
consteval bool kth_owned_key() {
    if constexpr (std::is_reference_v<K>) return false;
    else if constexpr (std::is_arithmetic_v<K> || kth_rank<std::remove_cv_t<K>>
                       || std::same_as<std::remove_cv_t<K>, std::string>) return true;
    else if constexpr (::ac_detail::io::is_tuple_v<K> || ::ac_detail::io::is_pair_v<K>) {
        return []<std::size_t... I>(std::index_sequence<I...>) {
            return (kth_owned_key<std::tuple_element_t<I, K>>() && ...);
        }(std::make_index_sequence<std::tuple_size_v<K>>{});
    } else return false;
}

template <bool Largest, class T, class R, kth_rank Rank, class Key, class Validate = std::nullptr_t>
T kth_by(const R& values, std::size_t size, Rank k, Key&& key, Validate validate = nullptr) {
    const auto offset = ::kuma_rt::kth_offset(size, k);
    using K = std::decay_t<std::invoke_result_t<Key&, const T&>>;
    static_assert(!std::same_as<Validate, std::nullptr_t> || kth_owned_key<K>(),
                  "kth selection requires scalar or owning tuple/pair keys");
    std::vector<K> keys;
    std::vector<std::size_t> order;
    keys.reserve(size);
    order.reserve(size);
    for (const T& row : values) {
        auto&& projected = std::invoke(key, row);
        if constexpr (std::same_as<Validate, std::nullptr_t>)
            ::ac_detail::validate_ordered_finite(projected);
        else validate(projected);
        keys.emplace_back(std::forward<decltype(projected)>(projected));
        order.push_back(order.size());
    }
    const auto nth = order.begin() + offset;
    // Reorder only indices: owned keys can have const components, and
    // moving a large compound key is unnecessary during selection.
    std::nth_element(order.begin(), nth, order.end(), [&](std::size_t a, std::size_t b) {
        const auto& lhs = std::as_const(keys)[a];
        const auto& rhs = std::as_const(keys)[b];
        if constexpr (Largest) {
            if (rhs < lhs) return true;
            if (lhs < rhs) return false;
        } else {
            if (lhs < rhs) return true;
            if (rhs < lhs) return false;
        }
        return a < b;
    });
    auto first = values.begin();
    return *std::ranges::next(first, static_cast<std::iter_difference_t<decltype(first)>>(*nth));
}

template <bool Largest, class T, class Alloc, kth_rank Rank, class Key>
T kth_by(const std::vector<T, Alloc>& values, Rank k, Key&& key) {
    return ::kuma_rt::kth_by<Largest, T>(values, values.size(), k, std::forward<Key>(key));
}

template <bool Largest, class T, class R, kth_rank Rank, class Key, class Validate = std::nullptr_t>
T kth_view(const R& values, Rank k, Key&& key, Validate validate = nullptr) {
    using K = std::decay_t<std::invoke_result_t<Key&, const T&>>;
    const auto capacity = std::min(std::vector<K>{}.max_size(), std::vector<std::size_t>{}.max_size());
    const auto size = bounded_sequence_length(values, static_cast<__int128>(capacity) + 1);
    if (size > capacity) throw std::length_error("kth selection: view exceeds max_size");
    return ::kuma_rt::kth_by<Largest, T>(
        forward_values<T>(values), static_cast<std::size_t>(size), k, std::forward<Key>(key), validate);
}

// kth_smallest — (vector, k) -> T — 1始まりで k 番目に小さい要素
/// 重複を数え、元の配列を変更しない。平均O(N)時間、追加O(N)領域。範囲外は out_of_range。
template <class T, class Alloc, kth_rank Rank>
T kth_smallest(const std::vector<T, Alloc>& values, Rank k) {
    return ::kuma_rt::kth_by<false>(values, k, std::identity{});
}

// kth_largest — (vector, k) -> T — 1始まりで k 番目に大きい要素
/// 重複を数え、元の配列を変更しない。平均O(N)時間、追加O(N)領域。範囲外は out_of_range。
template <class T, class Alloc, kth_rank Rank>
T kth_largest(const std::vector<T, Alloc>& values, Rank k) {
    return ::kuma_rt::kth_by<true>(values, k, std::identity{});
}

// kth_smallest_by — (vector, k, key) -> T — キー昇順で k 番目の元要素
/// keyは入力順に1回ずつ。キーが等しい場合も入力順。平均O(N)時間、追加O(N)領域。
template <class T, class Alloc, kth_rank Rank, class Key>
T kth_smallest_by(const std::vector<T, Alloc>& values, Rank k, Key&& key) {
    return ::kuma_rt::kth_by<false>(values, k, std::forward<Key>(key));
}

// kth_largest_by — (vector, k, key) -> T — キー降順で k 番目の元要素
/// keyは入力順に1回ずつ。キーが等しい場合も入力順。平均O(N)時間、追加O(N)領域。
template <class T, class Alloc, kth_rank Rank, class Key>
T kth_largest_by(const std::vector<T, Alloc>& values, Rank k, Key&& key) {
    return ::kuma_rt::kth_by<true>(values, k, std::forward<Key>(key));
}
} // namespace kuma_rt

// Included only for a source with a checked adaptor declaration, so ordinary
// C++ source macros cannot interfere with these new names.
#ifndef kuma_gen_without_mixed_adaptors
#ifdef kuma_gen_enable_mixed_adaptors
namespace kuma_rt {
// Explicit standard queue and stack types are not changed.
template <bool Stack>
class MixedAdaptor {
    std::deque<long long> storage_;
    void check_nonempty() const {
        if (storage_.empty()) throw std::out_of_range(Stack ? "stack: empty" : "queue: empty");
    }
    long long peek() const {
        check_nonempty();
        if constexpr (Stack) return storage_.back();
        else return storage_.front();
    }
    void remove() {
        if constexpr (Stack) storage_.pop_back();
        else storage_.pop_front();
    }
public:
    MixedAdaptor() = default;
    template<class R> explicit MixedAdaptor(const R& values) { push_range(values); }
    bool empty() const { return storage_.empty(); }
    long long size() const {
        if (std::cmp_greater(storage_.size(), std::numeric_limits<long long>::max()))
            throw std::length_error(Stack ? "stack: size too large" : "queue: size too large");
        return static_cast<long long>(storage_.size());
    }
    void push(long long value) { storage_.push_back(value); }
    template<class R>
    void push_range(const R& values) {
        auto&& input = mixed_iteration_range(values);
        using Element = std::remove_cvref_t<decltype(*std::begin(input))>;
        constexpr bool integer = std::same_as<Element, int> || std::same_as<Element, long> || std::same_as<Element, long long>;
        static_assert(integer, "queue/stack push_range requires a signed integer sequence");
        if constexpr (integer)
            for (const auto& value : input) push(value);
    }
    void emplace(long long value = 0) { push(value); }
    void swap(MixedAdaptor& other) { storage_.swap(other.storage_); }
    long long front() const requires (!Stack) { return peek(); }
    long long back() const requires (!Stack) {
        check_nonempty();
        return storage_.back();
    }
    long long top() const requires Stack { return peek(); }
    void pop() {
        check_nonempty();
        remove();
    }
    long long popv() {
        const auto value = peek();
        remove();
        return value;
    }
    friend std::ostream& operator<<(std::ostream& os, const MixedAdaptor& adaptor) {
        // Match the stock trace display limit without depending on its macros.
        constexpr std::size_t limit = 100;
        const auto n = adaptor.storage_.size();
        os << (Stack ? "stack[" : "queue[");
        for (std::size_t i = 0; i < n && i < limit; ++i) {
            if (i != 0) os << ", ";
            os << adaptor.storage_[Stack ? n - 1 - i : i];
        }
        if (n > limit) os << ", ...";
        return os << ']';
    }
};
using MixedQueue = MixedAdaptor<false>;
using MixedStack = MixedAdaptor<true>;
} // namespace kuma_rt
#endif
#endif

#ifdef AC_HAS_ACL
namespace ac_detail::io {
template<int Id>
struct is_modint<kuma_rt::DynamicModint<Id>> : std::true_type {};
}
#endif
