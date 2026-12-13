#pragma once
// Library: https://github.com/facedolid/atcoder-headers

#include "ac.hpp"
#include "ac_enumeration.hpp"
#ifndef kuma_gen_number_only
#include "ac_matrix.hpp"
#ifndef kuma_gen_without_matrix_elimination
#include "ac_matrix_elimination.hpp"
#endif
#endif

#ifndef kuma_gen_without_number_algorithms
// 数論・組合せ・行列。アルゴリズム本体はコアから移動し、仕様は維持する。

// @acf fn arith_sum — (a, d, n) -> ll / modint — 等差数列和

/// 等差数列の先頭n項の和を求める。
///
/// 引数 `a`: 初項。
///
/// 引数 `d`: 公差。Mint版では整数または同じMint型。
///
/// 引数 `n`: 0以上の項数。
///
/// 戻り値: 整数版はll、Mint版は同じMint型。n=0は0。n<0はinvalid_argument。整数版で結果がll、または中間計算がi128を超えるとoverflow_error。
///
/// 注意: 入力は値渡し。整数版は広い中間計算を検査。Mint版は同じ法で計算。2の逆元を使わず整数因子を先に約分します。
///
/// 呼び分け: arith_sum(ll,ll,ll) / arith_sum(Mint,integer-or-Mint,ll)。Mint版にはACLが必要。
inline ll arith_sum(ll a, ll d, ll n) {
    if (n < 0) throw invalid_argument("arith_sum: n must be non-negative");
    if (n == 0) return 0;
    i128 count = n;
    i128 edge_sum = i128(2) * a + i128(n - 1) * d;
    if (count % 2 == 0) count /= 2;
    else edge_sum /= 2;
    return ac_detail::checked_ll(
        ac_detail::checked_mul_i128(count, edge_sum, "arith_sum"), "arith_sum");
}

namespace ac_detail {
template<class Count>
u128 kuma_series_count(Count count, const char* operation) {
    if constexpr (numeric_limits<Count>::is_signed)
        if (count < 0) throw invalid_argument(string(operation) + ": n must be non-negative");
    return static_cast<u128>(count);
}

template<class T>
pair<bool, u128> kuma_series_magnitude(T value) {
    const auto bits = static_cast<u128>(value);
    if constexpr (numeric_limits<T>::is_signed) {
        if (value < 0) return {true, u128{0} - bits};
    }
    return {false, bits};
}

template<class Result>
Result kuma_series_result(u128 magnitude, u128 multiplier, bool negative, const char* overflow) {
    constexpr auto maximum = static_cast<u128>(numeric_limits<Result>::max());
    const auto limit = maximum + (negative && numeric_limits<Result>::is_signed);
    if (magnitude > limit / multiplier) throw overflow_error(overflow);
    const auto product = magnitude * multiplier;
    if constexpr (numeric_limits<Result>::is_signed) {
        if (negative) {
            if (product == maximum + 1) return numeric_limits<Result>::min();
            return -static_cast<Result>(product);
        }
    }
    return static_cast<Result>(product);
}

template<class Result, class First, class Diff, class Count>
Result kuma_arith_sum_integer(First first, Diff step, Count count) {
    using Wide = algorithm::ExactInt128Sum<u128>;
    constexpr auto overflow = "arith_sum: result does not fit in the result type";
    const auto n = kuma_series_count(count, "arith_sum");
    if (n == 0) return 0;

    const auto [first_negative, first_magnitude] = kuma_series_magnitude(first);
    const auto [step_negative, step_magnitude] = kuma_series_magnitude(step);
    const bool even = n % 2 == 0;
    const auto multiplier = even ? n / 2 : n;
    const auto step_count = even ? n - 1 : n / 2;
    Wide first_part(first_magnitude);
    if (even) first_part += first_part;

    constexpr auto maximum = static_cast<u128>(numeric_limits<Result>::max());
    constexpr auto largest_magnitude = maximum + numeric_limits<Result>::is_signed;
    // Any larger step contribution cannot fit even after cancellation.
    Wide cap = first_part;
    cap += largest_magnitude / multiplier;
    Wide step_part;
    Wide factor(step_magnitude);
    for (auto remaining = step_count; step_magnitude != 0 && remaining != 0;) {
        if (remaining & 1) {
            step_part += factor;
            if ((cap - step_part).is_negative()) throw overflow_error(overflow);
        }
        remaining >>= 1;
        if (remaining != 0) {
            factor += factor;
            if ((cap - factor).is_negative()) throw overflow_error(overflow);
        }
    }

    auto inner = first_negative ? Wide{} - first_part : first_part;
    if (step_negative) inner -= step_part;
    else inner += step_part;
    const bool negative = inner.is_negative();
    const auto magnitude = (negative ? Wide{} - inner : inner).value(overflow);
    return kuma_series_result<Result>(magnitude, multiplier, negative, overflow);
}

template<class Result, class First, class Ratio, class Count>
Result kuma_geom_sum_integer(First first, Ratio ratio, Count count) {
    constexpr auto overflow = "geom_sum: result does not fit in the result type";
    const auto n = kuma_series_count(count, "geom_sum");
    if (n == 0 || first == 0) return 0;

    const auto [first_negative, first_magnitude] = kuma_series_magnitude(first);
    const auto [ratio_negative, ratio_magnitude] = kuma_series_magnitude(ratio);
    u128 sum = 1;
    bool sum_negative = false;
    if (ratio_magnitude == 1) {
        sum = ratio_negative ? n % 2 : n;
    } else if (ratio_magnitude > 1) {
        constexpr auto maximum = static_cast<u128>(numeric_limits<Result>::max());
        constexpr auto largest_magnitude = maximum + numeric_limits<Result>::is_signed;
        const auto cap = largest_magnitude / first_magnitude;
        for (u128 remaining = n - 1; remaining != 0; --remaining) {
            // S(n+1) = 1 + r*S(n). Its magnitude never decreases for |r| >= 2.
            sum_negative = ratio_negative && !sum_negative;
            const auto factor = sum_negative ? sum - 1 : sum;
            const auto offset = sum_negative ? ratio_magnitude - 1 : u128{1};
            if (offset > cap || factor > (cap - offset) / ratio_magnitude)
                throw overflow_error(overflow);
            sum = factor * ratio_magnitude + offset;
        }
    }
    return kuma_series_result<Result>(sum, first_magnitude, sum_negative != first_negative, overflow);
}
}  // namespace ac_detail

#ifdef AC_HAS_ACL
namespace ac_detail {
template<class Mint, class Diff, class Count>
Mint kuma_arith_sum(Mint a, Diff d, Count count) {
    const auto n = kuma_series_count(count, "arith_sum");
    if (n == 0) return Mint(0);
    u128 left = n;
    u128 right = n - 1;
    if (left % 2 == 0) left /= 2;
    else right /= 2;
    return a * Mint(n) + Mint(d) * Mint(left) * Mint(right);
}
}  // namespace ac_detail

/// 等差数列の先頭n項の和を求める。
///
/// 引数 `a`: 初項。
///
/// 引数 `d`: 公差。Mint版では整数または同じMint型。
///
/// 引数 `n`: 0以上の項数。
///
/// 戻り値: 整数版はll、Mint版は同じMint型。n=0は0。n<0はinvalid_argument。整数版で結果がll、または中間計算がi128を超えるとoverflow_error。
///
/// 注意: 入力は値渡し。整数版は広い中間計算を検査。Mint版は同じ法で計算。2の逆元を使わず整数因子を先に約分します。
///
/// 呼び分け: arith_sum(ll,ll,ll) / arith_sum(Mint,integer-or-Mint,ll)。Mint版にはACLが必要。
template <class Mint, class Diff,
          enable_if_t<
              ac_detail::io::is_modint_v<Mint> &&
                  (is_integral_v<remove_cvref_t<Diff>> ||
                   is_same_v<remove_cvref_t<Diff>, remove_cvref_t<Mint>>),
              int> = 0>
Mint arith_sum(Mint a, Diff d, ll n) {
    return ac_detail::kuma_arith_sum(a, d, n);
}
#endif

namespace ac_detail {
// 1 + r + ... + r^{n-1} と r^n を同時に返す。
inline pair<i128, i128> geom_pow_sum(i128 r, ll n) {
    if (n == 0) return {0, 1};
    if (n % 2 == 0) {
        const auto [s, p] = geom_pow_sum(r, n / 2);
        const i128 one_plus_p = checked_add_i128(1, p, "geom_sum");
        return {checked_mul_i128(s, one_plus_p, "geom_sum"),
                checked_mul_i128(p, p, "geom_sum")};
    }
    const auto [s, p] = geom_pow_sum(r, n - 1);
    return {checked_add_i128(s, p, "geom_sum"),
            checked_mul_i128(p, r, "geom_sum")};
}


#ifdef AC_HAS_ACL
template <class Mint, enable_if_t<io::is_modint_v<Mint>, int> = 0>
pair<Mint, Mint> geom_pow_sum(Mint r, u128 n) {
    if (n == 0) return {Mint(0), Mint(1)};
    const auto [half_sum, half_power] = geom_pow_sum(r, n / 2);
    const Mint even_sum = half_sum * (Mint(1) + half_power);
    const Mint even_power = half_power * half_power;
    if (n % 2 == 0) return {even_sum, even_power};
    return {even_sum + even_power, even_power * r};
}

template<class Mint, class Ratio, class Count>
Mint kuma_geom_sum(Mint a, Ratio r, Count count) {
    const auto n = kuma_series_count(count, "geom_sum");
    if (n == 0 || a == Mint(0)) return Mint(0);
    return a * geom_pow_sum(Mint(r), n).first;
}
#endif
}  // namespace ac_detail

// @acf fn geom_sum — (a, r, n) -> ll / modint — 等比数列和

/// 等比数列の先頭n項の和を求める。
///
/// 引数 `a`: 初項。
///
/// 引数 `r`: 公比。Mint版では整数または同じMint型。
///
/// 引数 `n`: 0以上の項数。
///
/// 戻り値: 整数版はll、Mint版は同じMint型。n=0は0。n<0はinvalid_argument。整数版で結果がll、または中間計算がi128を超えるとoverflow_error。
///
/// 注意: 入力は値渡し。整数版は広い中間計算を検査。Mint版は同じ法で計算。除算を使わず二分して計算します。
///
/// 呼び分け: geom_sum(ll,ll,ll) / geom_sum(Mint,integer-or-Mint,ll)。Mint版にはACLが必要。
inline ll geom_sum(ll a, ll r, ll n) {
    if (n < 0) throw invalid_argument("geom_sum: n must be non-negative");
    if (n == 0 || a == 0) return 0;
    const i128 series = ac_detail::geom_pow_sum(r, n).first;
    return ac_detail::checked_ll(
        ac_detail::checked_mul_i128(a, series, "geom_sum"), "geom_sum");
}

#ifdef AC_HAS_ACL
/// 等比数列の先頭n項の和を求める。
///
/// 引数 `a`: 初項。
///
/// 引数 `r`: 公比。Mint版では整数または同じMint型。
///
/// 引数 `n`: 0以上の項数。
///
/// 戻り値: 整数版はll、Mint版は同じMint型。n=0は0。n<0はinvalid_argument。整数版で結果がll、または中間計算がi128を超えるとoverflow_error。
///
/// 注意: 入力は値渡し。整数版は広い中間計算を検査。Mint版は同じ法で計算。除算を使わず二分して計算します。
///
/// 呼び分け: geom_sum(ll,ll,ll) / geom_sum(Mint,integer-or-Mint,ll)。Mint版にはACLが必要。
template <class Mint, class Ratio,
          enable_if_t<
              ac_detail::io::is_modint_v<Mint> &&
                  (is_integral_v<remove_cvref_t<Ratio>> ||
                   is_same_v<remove_cvref_t<Ratio>, remove_cvref_t<Mint>>),
              int> = 0>
Mint geom_sum(Mint a, Ratio r, ll n) {
    return ac_detail::kuma_geom_sum(a, r, n);
}
#endif

namespace ac_detail {
template<class T>
array<T, 3> square_sum_factors(T n) {
    array<T, 3> factors{n, n + 1, 2 * n + 1};
    for (T divisor : {T{2}, T{3}}) {
        for (auto& factor : factors) {
            if (factor % divisor == 0) {
                factor /= divisor;
                break;
            }
        }
    }
    return factors;
}

template<class T>
pair<T, T> triangular_factors(T n) {
    if (n % 2 == 0) return {n / 2, n + 1};
    return {n, n / 2 + 1};
}

template<bool Cubes, class Result, class Count>
Result kuma_integer_power_sum(Count count) {
    constexpr const char* operation = Cubes ? "sum_cu" : "sum_sq";
    const auto n = kuma_series_count(count, operation);
    const auto multiply = [operation](u128 left, u128 right) {
        constexpr auto limit = static_cast<u128>(numeric_limits<Result>::max());
        if (left != 0 && right > limit / left)
            throw overflow_error(string(operation) + ": result does not fit in the result type");
        return left * right;
    };
    if constexpr (Cubes) {
        const auto [left, right] = triangular_factors(n);
        const auto half = multiply(left, right);
        return static_cast<Result>(multiply(half, half));
    } else {
        if (n > numeric_limits<u128>::max() / 2)
            throw overflow_error("sum_sq: result does not fit in the result type");
        const auto [first, second, third] = square_sum_factors(n);
        return static_cast<Result>(multiply(multiply(first, second), third));
    }
}
}  // namespace ac_detail

// @acf fn sum_sq — (ll n) -> ll / Mint — 1^2+...+n^2

/// 1からnまでの2乗の和を求める。
///
/// 引数 `n`: 0以上の上端。
///
/// 引数 `Mint`: 指定すると法の下の値を返す別オーバーロード。
///
/// 戻り値: 通常はll、Mint指定時はMint。n=0は0、n<0はinvalid_argument。通常版はll結果/i128中間値の超過をoverflow_errorで検出。
///
/// 注意: 入力を変更しません。Mint版も逆元に依存せず因子を約分するので合成数法で使用できます。
///
/// 呼び分け: sum_sq(n) / `sum_sq<Mint>`(n)。
///
/// 例: `print(sum_sq(3),sum_sq<mint998244353>(3).val());`
inline ll sum_sq(ll n) {
    if (n < 0) throw invalid_argument("sum_sq: n must be non-negative");
    const auto factors = ac_detail::square_sum_factors(i128(n));
    const i128 first = ac_detail::checked_mul_i128(factors[0], factors[1], "sum_sq");
    return ac_detail::checked_ll(
        ac_detail::checked_mul_i128(first, factors[2], "sum_sq"), "sum_sq");
}

#ifdef AC_HAS_ACL
/// 1からnまでの2乗の和を求める。
///
/// 引数 `n`: 0以上の上端。
///
/// 引数 `Mint`: 指定すると法の下の値を返す別オーバーロード。
///
/// 戻り値: 通常はll、Mint指定時はMint。n=0は0、n<0はinvalid_argument。通常版はll結果/i128中間値の超過をoverflow_errorで検出。
///
/// 注意: 入力を変更しません。Mint版も逆元に依存せず因子を約分するので合成数法で使用できます。
///
/// 呼び分け: sum_sq(n) / `sum_sq<Mint>`(n)。
///
/// 例: `print(sum_sq(3),sum_sq<mint998244353>(3).val());`
template <class Mint, enable_if_t<ac_detail::io::is_modint_v<Mint>, int> = 0>
Mint sum_sq(ll n) {
    if (n < 0) throw invalid_argument("sum_sq: n must be non-negative");
    const auto factors = ac_detail::square_sum_factors(static_cast<ull>(n));
    return Mint(factors[0]) * Mint(factors[1]) * Mint(factors[2]);
}
#endif

// @acf fn sum_cu — (ll n) -> ll / Mint — 1^3+...+n^3

/// 1からnまでの3乗の和を求める。
///
/// 引数 `n`: 0以上の上端。
///
/// 引数 `Mint`: 指定すると法の下の値を返す別オーバーロード。
///
/// 戻り値: 通常はll、Mint指定時はMint。n=0は0、n<0はinvalid_argument。通常版はll結果/i128中間値の超過をoverflow_errorで検出。
///
/// 注意: 入力を変更しません。Mint版も逆元に依存せず因子を約分するので合成数法で使用できます。
///
/// 呼び分け: sum_cu(n) / `sum_cu<Mint>`(n)。
///
/// 例: `print(sum_cu(3),sum_cu<mint998244353>(3).val());`
inline ll sum_cu(ll n) {
    if (n < 0) throw invalid_argument("sum_cu: n must be non-negative");
    const auto [left, right] = ac_detail::triangular_factors(i128(n));
    const i128 half = ac_detail::checked_mul_i128(left, right, "sum_cu");
    return ac_detail::checked_ll(
        ac_detail::checked_mul_i128(half, half, "sum_cu"), "sum_cu");
}

#ifdef AC_HAS_ACL
/// 1からnまでの3乗の和を求める。
///
/// 引数 `n`: 0以上の上端。
///
/// 引数 `Mint`: 指定すると法の下の値を返す別オーバーロード。
///
/// 戻り値: 通常はll、Mint指定時はMint。n=0は0、n<0はinvalid_argument。通常版はll結果/i128中間値の超過をoverflow_errorで検出。
///
/// 注意: 入力を変更しません。Mint版も逆元に依存せず因子を約分するので合成数法で使用できます。
///
/// 呼び分け: sum_cu(n) / `sum_cu<Mint>`(n)。
///
/// 例: `print(sum_cu(3),sum_cu<mint998244353>(3).val());`
template <class Mint, enable_if_t<ac_detail::io::is_modint_v<Mint>, int> = 0>
Mint sum_cu(ll n) {
    if (n < 0) throw invalid_argument("sum_cu: n must be non-negative");
    const auto [left, right] = ac_detail::triangular_factors(static_cast<ull>(n));
    const Mint half = Mint(left) * Mint(right);
    return half * half;
}

namespace ac_detail {
template<bool Cubes, class Mint, class Count>
Mint kuma_modular_power_sum(Count count) {
    const auto n = kuma_series_count(count, Cubes ? "sum_cu" : "sum_sq");
    // Reducing n modulo divisor * modulus preserves the polynomial numerator
    // modulo that period, so dividing exactly still gives the same residue.
    const auto period = (Cubes ? 2ULL : 6ULL) * Mint{}.mod();
    const auto reduced = static_cast<ll>(n % period);
    if constexpr (Cubes) return ::sum_cu<Mint>(reduced);
    else return ::sum_sq<Mint>(reduced);
}
}  // namespace ac_detail
#endif

namespace ac_detail::prime_detail {
inline ull mul_mod_u64(ull a, ull b, ull mod) {
    return static_cast<ull>(static_cast<u128>(a) * b % mod);
}

inline ull pow_mod_u64(ull a, ull n, ull mod) {
    ull result = 1;
    while (n > 0) {
        if (n & 1) result = mul_mod_u64(result, a, mod);
        a = mul_mod_u64(a, a, mod);
        n >>= 1;
    }
    return result;
}

inline bool is_prime_u64(ull n) {
    if (n < 2) return false;
    for (ull p : {2ULL, 3ULL, 5ULL, 7ULL, 11ULL, 13ULL, 17ULL, 19ULL,
                  23ULL, 29ULL, 31ULL, 37ULL}) {
        if (n % p == 0) return n == p;
    }

    ull d = n - 1;
    int s = 0;
    while ((d & 1) == 0) {
        d >>= 1;
        ++s;
    }
    // 64bit 整数全域で決定的になる Miller-Rabin の底。
    for (ull a : {2ULL, 325ULL, 9375ULL, 28178ULL, 450775ULL,
                  9780504ULL, 1795265022ULL}) {
        if (a % n == 0) continue;
        ull x = pow_mod_u64(a % n, d, n);
        if (x == 1 || x == n - 1) continue;
        bool composite = true;
        for (int r = 1; r < s; ++r) {
            x = mul_mod_u64(x, x, n);
            if (x == n - 1) {
                composite = false;
                break;
            }
        }
        if (composite) return false;
    }
    return true;
}

inline ull splitmix64(ull& state) {
    ull z = (state += 0x9e3779b97f4a7c15ULL);
    z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ULL;
    z = (z ^ (z >> 27)) * 0x94d049bb133111ebULL;
    return z ^ (z >> 31);
}

inline ull rho_step(ull x, ull c, ull mod) {
    return static_cast<ull>((static_cast<u128>(x) * x + c) % mod);
}

inline ull abs_diff(ull a, ull b) {
    return a >= b ? a - b : b - a;
}

// Pollard's Rho の Brent 版。n は合成数。
inline ull pollard_rho(ull n) {
    for (ull p : {2ULL, 3ULL, 5ULL, 7ULL, 11ULL, 13ULL, 17ULL, 19ULL,
                  23ULL, 29ULL, 31ULL, 37ULL}) {
        if (n % p == 0) return p;
    }

    ull state = n ^ 0xd1b54a32d192ed03ULL;
    constexpr ull block_size = 128;
    while (true) {
        ull y = splitmix64(state) % (n - 1) + 1;
        const ull c = splitmix64(state) % (n - 1) + 1;
        ull x = 0, ys = 0;
        ull divisor = 1;
        ull cycle_length = 1;

        while (divisor == 1) {
            x = y;
            for (ull i = 0; i < cycle_length; ++i) y = rho_step(y, c, n);

            for (ull offset = 0; offset < cycle_length && divisor == 1;
                 offset += block_size) {
                ys = y;
                ull product = 1;
                const ull count = min(block_size, cycle_length - offset);
                for (ull i = 0; i < count; ++i) {
                    y = rho_step(y, c, n);
                    product = mul_mod_u64(product, abs_diff(x, y), n);
                }
                divisor = gcd(product, n);
            }
            if (cycle_length > numeric_limits<ull>::max() / 2) break;
            cycle_length <<= 1;
        }

        if (divisor == n) {
            do {
                ys = rho_step(ys, c, n);
                divisor = gcd(abs_diff(x, ys), n);
            } while (divisor == 1);
        }
        if (1 < divisor && divisor < n) return divisor;
    }
}

inline void collect_prime_factors(ull n, vector<ull>& factors) {
    if (n < 2) return;
    if (is_prime_u64(n)) {
        factors.push_back(n);
        return;
    }
    const ull divisor = pollard_rho(n);
    collect_prime_factors(divisor, factors);
    collect_prime_factors(n / divisor, factors);
}

template <class T>
inline vector<T> sieve(T n) {
    if (n < 2) return {};
    vector<char> prime(static_cast<size_t>(n) + 1, true);
    prime[0] = prime[1] = false;
    for (T p = 2; p <= n / p; ++p) {
        if (!prime[static_cast<size_t>(p)]) continue;
        for (T x = p * p; ; x += p) {
            prime[static_cast<size_t>(x)] = false;
            if (x > n - p) break;
        }
    }
    vector<T> result;
    for (T x = 2; ; ++x) {
        if (prime[static_cast<size_t>(x)]) result.push_back(x);
        if (x == n) break;
    }
    return result;
}
}  // namespace ac_detail::prime_detail

namespace ac_detail {
template<class Integer>
ull checked_kuma_prime_input(Integer n, const char* operation) {
    if (n <= 0) return 0;
    const auto value = static_cast<u128>(n);
    if (value > numeric_limits<ull>::max())
        throw out_of_range(string(operation) + ": input exceeds u64");
    return static_cast<ull>(value);
}
}  // namespace ac_detail

// @acf fn is_prime — (integer n) -> bool — 64bit 整数の高速な素数判定

/// 64ビットまでの整数が素数かを判定する。
///
/// 引数 `n`: sizeof(T)<=8の整数型。符号付き・符号なしに対応。
///
/// 戻り値: bool。負数・0・1はfalse。64ビットの範囲では決定的Miller–Rabinで判定します。
///
/// 注意: 入力を変更しません。
///
/// 呼び分け: 浮動小数点やi128はこのオーバーロードの対象外。連続した全素数にはprimes_up_to。
///
/// 例: `print(is_prime(2),is_prime(9),is_prime(-7));`
template <class T,
          enable_if_t<is_integral_v<remove_cv_t<T>> && (sizeof(T) <= 8), int> = 0>
inline bool is_prime(T n) {
    if constexpr (is_signed_v<T>) {
        if (n < 2) return false;
    }
    return ac_detail::prime_detail::is_prime_u64(static_cast<ull>(n));
}

// @acf fn prime_factorize — (integer n) -> vector<pair<ull,int>> — 64bit 整数を高速に素因数分解

/// 64ビット整数を素因数と指数へ分解する。
///
/// 引数 `n`: sizeof(T)<=8の整数型。符号付き・符号なしに対応。
///
/// 戻り値: `vector<pair<ull,int>>`で{素因数,指数}を素因数の昇順に返します。n<2は空。
///
/// 注意: 入力を変更せず、Miller–RabinとPollard–Rhoで分解してソートします。負数の絶対値の分解ではありません。
///
/// 呼び分け: 小さい整数を大量に分解するならsmallest_prime_factor_sieveとprime_factorize_with_sieve。
///
/// 例: `for(auto [prime,count]:prime_factorize(72)) print(prime,count);`
template <class T,
          enable_if_t<is_integral_v<remove_cv_t<T>> && (sizeof(T) <= 8), int> = 0>
inline vector<pair<ull, int>> prime_factorize(T n) {
    if constexpr (is_signed_v<T>) {
        if (n < 2) return {};
    }
    const ull value = static_cast<ull>(n);
    if (value < 2) return {};

    vector<ull> factors;
    ac_detail::prime_detail::collect_prime_factors(value, factors);
    sort(factors.begin(), factors.end());

    vector<pair<ull, int>> result;
    for (ull factor : factors) {
        if (result.empty() || result.back().first != factor) {
            result.push_back({factor, 1});
        } else {
            ++result.back().second;
        }
    }
    return result;
}

// @acf fn smallest_prime_factor_sieve — (int n) -> vi — n 以下の各整数の最小素因数

/// n以下の整数の最小素因数表を作る。
///
/// 引数 `n`: 表の上端。n>=2の場合はn+1要素を確保できること。
///
/// 戻り値: vi。n>=2ならspf[x]がxの最小素因数、spf[0]=spf[1]=0。n<2は空。
///
/// 注意: 線形篩。時間・追加メモリO(n)。
///
/// 呼び分け: 表をprime_factorize_with_sieveへ再利用します。
inline vi smallest_prime_factor_sieve(int n) {
    if (n < 2) return {};

    vi smallest_prime(static_cast<size_t>(n) + 1);
    vi primes;
    for (int x = 2; x <= n; ++x) {
        if (smallest_prime[x] == 0) {
            smallest_prime[x] = x;
            primes.push_back(x);
        }
        for (int prime : primes) {
            if (prime > smallest_prime[x] ||
                static_cast<i128>(x) * prime > n) {
                break;
            }
            smallest_prime[x * prime] = prime;
        }
    }
    return smallest_prime;
}

namespace ac_detail::prime_detail {
template<class Table>
vector<pair<ull, int>> factorize_with_sieve(int n, const Table& smallest_prime_factors) {
    if (n < 2) return {};
    if (static_cast<size_t>(n) >= smallest_prime_factors.size()) {
        throw invalid_argument(
            "prime_factorize_with_sieve: SPF table is too small");
    }

    vector<pair<ull, int>> result;
    while (n > 1) {
        const auto factor = smallest_prime_factors[n];
        if (factor < 2 || factor > n || n % factor != 0) {
            throw invalid_argument(
                "prime_factorize_with_sieve: invalid SPF table");
        }
        const int prime = static_cast<int>(factor);
        int exponent = 0;
        while (n > 1 && n % prime == 0) {
            n /= prime;
            ++exponent;
        }
        result.push_back({static_cast<ull>(prime), exponent});
    }
    return result;
}
}

// @acf fn prime_factorize_with_sieve — (int n, vi smallest_prime_factors) -> vector<pair<ull,int>> — SPF表を使う小さい整数の素因数分解

/// 既存の最小素因数表を使って整数を分解する。
///
/// 引数 `n`: 分解する値。
///
/// 引数 `smallest_prime_factors`: nを覆う正確なSPF表。
///
/// 戻り値: `vector<pair<ull,int>>`の{素因数,指数}。n<2は空。表が小さい、または読んだ因子が不正ならinvalid_argument。表の正しさ全体を検証するAPIではありません。
///
/// 注意: nは値渡しで割りながら分解。表は変更しません。
///
/// 呼び分け: prime_factorize_with_sieveは上の引数順で呼び出します。
inline vector<pair<ull, int>> prime_factorize_with_sieve(
    int n, const vi& smallest_prime_factors) {
    return ac_detail::prime_detail::factorize_with_sieve(n, smallest_prime_factors);
}

namespace ac_detail {
template<class Integer>
int checked_kuma_sieve_bound(Integer bound) {
    if (bound >= numeric_limits<int>::max())
        throw length_error("sieve: bound must be less than INT_MAX");
    if constexpr (numeric_limits<Integer>::is_signed)
        if (bound < 0) return 0;
    return static_cast<int>(bound);
}

template<class Integer, class Table, class Prime = ll>
vector<pair<Prime, int>> checked_kuma_sieve_factors(
        Integer n, const Table& table, std::type_identity<Prime> = {}) {
    if (n < 2) return {};
    if (n > numeric_limits<int>::max())
        throw out_of_range("prime_factorize_with_sieve: value exceeds INT_MAX");
    auto factors = prime_detail::factorize_with_sieve(static_cast<int>(n), table);
    ull previous = 1;
    for (const auto& factor : factors) {
        const auto prime = factor.first;
        if (prime <= previous || !::is_prime(prime))
            throw invalid_argument("prime_factorize_with_sieve: invalid SPF factor sequence");
        previous = prime;
    }
    if constexpr (std::same_as<Prime, ull>) return factors;
    else return vector<pair<Prime, int>>(factors.begin(), factors.end());
}
}

// @acf fn euler_phi — (integer n) -> ull — オイラーのトーシェント関数

/// n以下でnと互いに素な正整数の個数を求める。
///
/// 引数 `n`: sizeof(T)<=8の整数型。符号付き・符号なしに対応。
///
/// 戻り値: ull。n=1は1、n<1は0。
///
/// 注意: nを素因数分解し、各異なる素因数へ結果を更新。入力は変更しません。
///
/// 呼び分け: euler_phiは上の引数順で呼び出します。
///
/// 例: `print(euler_phi(12),euler_phi(1),euler_phi(0));`
template <class T,
          enable_if_t<is_integral_v<remove_cv_t<T>> && (sizeof(T) <= 8), int> = 0>
inline ull euler_phi(T n) {
    if constexpr (is_signed_v<T>) {
        if (n < 1) return 0;
    }
    const ull value = static_cast<ull>(n);
    if (value < 1) return 0;

    ull result = value;
    for (auto [prime, exponent] : prime_factorize(value)) {
        (void)exponent;
        result = result / prime * (prime - 1);
    }
    return result;
}

// @acf fn multiplicative_order_prime — (ull a, ull p, factors) -> ull — 素数法での乗法位数

/// 素数法でaの累乗が1へ戻る最小の正指数を求める。
///
/// 引数 `a`: 1<=a<p。
///
/// 引数 `p`: 素数。
///
/// 引数 `factors_of_p_minus_one`: p-1の正確な素因数分解。
///
/// 戻り値: ullの乗法位数。p<2、a=0、a>=pはinvalid_argument。素数性と因数表の正しさは利用者が保証します。
///
/// 注意: p-1を候補位数とし、素因数で割れるかを法の累乗で検査。入力表を変更しません。
///
/// 呼び分け: multiplicative_order_primeは上の引数順で呼び出します。
///
/// 例: `print(multiplicative_order_prime(2,7,prime_factorize(6)));`
inline ull multiplicative_order_prime(
    ull a, ull p, const vector<pair<ull, int>>& factors_of_p_minus_one) {
    if (p < 2 || a == 0 || a >= p) {
        throw invalid_argument(
            "multiplicative_order_prime: require p >= 2 and 1 <= a < p");
    }

    ull order = p - 1;
    for (auto [prime, exponent] : factors_of_p_minus_one) {
        for (int i = 0; i < exponent; ++i) {
            if (ac_detail::prime_detail::pow_mod_u64(a, order / prime, p) != 1)
                break;
            order /= prime;
        }
    }
    return order;
}

// @acf fn primitive_root_prime — (ull p, factors) -> ull — 素数法の原始根

/// 素数法の原始根を1つ求める。
///
/// 引数 `p`: 素数。
///
/// 引数 `factors_of_p_minus_one`: p-1の正確な素因数分解。
///
/// 戻り値: ull。p=2は1、p<2はinvalid_argument。候補が見つからない場合はlogic_error。ただし素数性/因数表の検証として使わず、前提を満たします。
///
/// 注意: 候補を2から順に検査します。入力表を変更しません。
///
/// 呼び分け: primitive_root_primeは上の引数順で呼び出します。
///
/// 例: `print(primitive_root_prime(7,prime_factorize(6)));`
inline ull primitive_root_prime(
    ull p, const vector<pair<ull, int>>& factors_of_p_minus_one) {
    if (p < 2) {
        throw invalid_argument("primitive_root_prime: p must be at least 2");
    }
    if (p == 2) return 1;

    for (ull candidate = 2; candidate < p; ++candidate) {
        bool ok = true;
        for (auto [prime, exponent] : factors_of_p_minus_one) {
            (void)exponent;
            if (ac_detail::prime_detail::pow_mod_u64(
                    candidate, (p - 1) / prime, p) == 1) {
                ok = false;
                break;
            }
        }
        if (ok) return candidate;
    }
    throw logic_error("primitive_root_prime: p must be prime");
}

// @acf fn divisors — (integer n / factors) -> vull — 正の約数を昇順で列挙

/// 全ての正の約数を素因数分解から求める。
///
/// 引数 `n`: sizeof(T)<=8の整数型。符号付き・符号なしに対応。
///
/// 引数 `factors`: prime_factorizeの正確な結果。異なる素因数と正の指数。積・中間値が戻り型に収まること。
///
/// 戻り値: `vector<ull>`。整数版のn<1は空。空の因数表は整数1を表すので{1}。約数は昇順。
///
/// 注意: 入力を変更せず、指数の組合せや積を計算。因数表を手で渡すときは正確な分解と、途中の積が型に収まることを保証します。
///
/// 呼び分け: divisors(n) / divisors(factors)。
///
/// 例: `print(divisors(12));`
inline vector<ull> divisors(const vector<pair<ull, int>>& factors) {
    vector<ull> result{1};
    for (auto [prime, exponent] : factors) {
        const size_t current_size = result.size();
        ull power = 1;
        for (int e = 1; e <= exponent; ++e) {
            power *= prime;
            for (size_t i = 0; i < current_size; ++i) {
                result.push_back(result[i] * power);
            }
        }
    }
    sort(result.begin(), result.end());
    return result;
}

/// 全ての正の約数を素因数分解から求める。
///
/// 引数 `n`: sizeof(T)<=8の整数型。符号付き・符号なしに対応。
///
/// 引数 `factors`: prime_factorizeの正確な結果。異なる素因数と正の指数。積・中間値が戻り型に収まること。
///
/// 戻り値: `vector<ull>`。整数版のn<1は空。空の因数表は整数1を表すので{1}。約数は昇順。
///
/// 注意: 入力を変更せず、指数の組合せや積を計算。因数表を手で渡すときは正確な分解と、途中の積が型に収まることを保証します。
///
/// 呼び分け: divisors(n) / divisors(factors)。
///
/// 例: `print(divisors(12));`
template <class T,
          enable_if_t<is_integral_v<remove_cv_t<T>> && (sizeof(T) <= 8), int> = 0>
inline vector<ull> divisors(T n) {
    if constexpr (is_signed_v<T>) {
        if (n < 1) return {};
    }
    const ull value = static_cast<ull>(n);
    if (value < 1) return {};
    return divisors(prime_factorize(value));
}

// @acf fn divisor_count — (integer n / factors) -> ull — 正の約数の個数

/// 正の約数の個数を素因数分解から求める。
///
/// 引数 `n`: sizeof(T)<=8の整数型。符号付き・符号なしに対応。
///
/// 引数 `factors`: prime_factorizeの正確な結果。異なる素因数と正の指数。積・中間値が戻り型に収まること。
///
/// 戻り値: `ull`。整数版のn<1は0。空の因数表は整数1を表すので1。
///
/// 注意: 入力を変更せず、指数の組合せや積を計算。因数表を手で渡すときは正確な分解と、途中の積が型に収まることを保証します。
///
/// 呼び分け: divisor_count(n) / divisor_count(factors)。
///
/// 例: `print(divisor_count(12));`
inline ull divisor_count(const vector<pair<ull, int>>& factors) {
    ull result = 1;
    for (auto [prime, exponent] : factors) {
        (void)prime;
        result *= static_cast<ull>(exponent + 1);
    }
    return result;
}

/// 正の約数の個数を素因数分解から求める。
///
/// 引数 `n`: sizeof(T)<=8の整数型。符号付き・符号なしに対応。
///
/// 引数 `factors`: prime_factorizeの正確な結果。異なる素因数と正の指数。積・中間値が戻り型に収まること。
///
/// 戻り値: `ull`。整数版のn<1は0。空の因数表は整数1を表すので1。
///
/// 注意: 入力を変更せず、指数の組合せや積を計算。因数表を手で渡すときは正確な分解と、途中の積が型に収まることを保証します。
///
/// 呼び分け: divisor_count(n) / divisor_count(factors)。
///
/// 例: `print(divisor_count(12));`
template <class T,
          enable_if_t<is_integral_v<remove_cv_t<T>> && (sizeof(T) <= 8), int> = 0>
inline ull divisor_count(T n) {
    if constexpr (is_signed_v<T>) {
        if (n < 1) return 0;
    }
    const ull value = static_cast<ull>(n);
    if (value < 1) return 0;
    return divisor_count(prime_factorize(value));
}

// @acf fn divisor_sum — (integer n / factors) -> u128 / Mint — 正の約数の総和

/// 正の約数の和を素因数分解から求める。
///
/// 引数 `n`: sizeof(T)<=8の整数型。符号付き・符号なしに対応。
///
/// 引数 `factors`: prime_factorizeの正確な結果。異なる素因数と正の指数。積・中間値が戻り型に収まること。
///
/// 戻り値: `u128 / Mint`。整数版のn<1は0。空の因数表は整数1を表すので1。
///
/// 注意: 入力を変更せず、指数の組合せや積を計算。因数表を手で渡すときは正確な分解と、途中の積が型に収まることを保証します。
///
/// 呼び分け: divisor_sum(n) / divisor_sum(factors)。`divisor_sum<Mint>`(n-or-factors)はACL modintで同じ法の結果を返します。
///
/// 例: `print(divisor_sum(12));`
inline u128 divisor_sum(const vector<pair<ull, int>>& factors) {
    u128 result = 1;
    for (auto [prime, exponent] : factors) {
        u128 term = 1;
        u128 power = 1;
        for (int e = 1; e <= exponent; ++e) {
            power *= prime;
            term += power;
        }
        result *= term;
    }
    return result;
}

/// 正の約数の和を素因数分解から求める。
///
/// 引数 `n`: sizeof(T)<=8の整数型。符号付き・符号なしに対応。
///
/// 引数 `factors`: prime_factorizeの正確な結果。異なる素因数と正の指数。積・中間値が戻り型に収まること。
///
/// 戻り値: `u128 / Mint`。整数版のn<1は0。空の因数表は整数1を表すので1。
///
/// 注意: 入力を変更せず、指数の組合せや積を計算。因数表を手で渡すときは正確な分解と、途中の積が型に収まることを保証します。
///
/// 呼び分け: divisor_sum(n) / divisor_sum(factors)。`divisor_sum<Mint>`(n-or-factors)はACL modintで同じ法の結果を返します。
///
/// 例: `print(divisor_sum(12));`
template <class T,
          enable_if_t<is_integral_v<remove_cv_t<T>> && (sizeof(T) <= 8), int> = 0>
inline u128 divisor_sum(T n) {
    if constexpr (is_signed_v<T>) {
        if (n < 1) return 0;
    }
    const ull value = static_cast<ull>(n);
    if (value < 1) return 0;
    return divisor_sum(prime_factorize(value));
}

#ifdef AC_HAS_ACL
/// 正の約数の和を素因数分解から求める。
///
/// 引数 `n`: sizeof(T)<=8の整数型。符号付き・符号なしに対応。
///
/// 引数 `factors`: prime_factorizeの正確な結果。異なる素因数と正の指数。積・中間値が戻り型に収まること。
///
/// 戻り値: `u128 / Mint`。整数版のn<1は0。空の因数表は整数1を表すので1。
///
/// 注意: 入力を変更せず、指数の組合せや積を計算。因数表を手で渡すときは正確な分解と、途中の積が型に収まることを保証します。
///
/// 呼び分け: divisor_sum(n) / divisor_sum(factors)。`divisor_sum<Mint>`(n-or-factors)はACL modintで同じ法の結果を返します。
///
/// 例: `print(divisor_sum(12));`
template <class Mint, enable_if_t<ac_detail::io::is_modint_v<Mint>, int> = 0>
Mint divisor_sum(const vector<pair<ull, int>>& factors) {
    Mint result{1};
    for (auto [prime, exponent] : factors) {
        result *= geom_sum(Mint(1), prime, static_cast<ll>(exponent) + 1);
    }
    return result;
}

/// 正の約数の和を素因数分解から求める。
///
/// 引数 `n`: sizeof(T)<=8の整数型。符号付き・符号なしに対応。
///
/// 引数 `factors`: prime_factorizeの正確な結果。異なる素因数と正の指数。積・中間値が戻り型に収まること。
///
/// 戻り値: `u128 / Mint`。整数版のn<1は0。空の因数表は整数1を表すので1。
///
/// 注意: 入力を変更せず、指数の組合せや積を計算。因数表を手で渡すときは正確な分解と、途中の積が型に収まることを保証します。
///
/// 呼び分け: divisor_sum(n) / divisor_sum(factors)。`divisor_sum<Mint>`(n-or-factors)はACL modintで同じ法の結果を返します。
///
/// 例: `print(divisor_sum(12));`
template <class Mint, class T,
          enable_if_t<ac_detail::io::is_modint_v<Mint> &&
                          is_integral_v<remove_cv_t<T>> && (sizeof(T) <= 8),
                      int> = 0>
Mint divisor_sum(T n) {
    if constexpr (is_signed_v<T>) {
        if (n < 1) return Mint(0);
    }
    const ull value = static_cast<ull>(n);
    if (value < 1) return Mint(0);
    return divisor_sum<Mint>(prime_factorize(value));
}
#endif

// @acf fn primes_up_to — (int n) -> vi — n 以下の素数をふるいで列挙

/// n以下の素数をふるいで求める。
///
/// 引数 `n`: 上端。n+1規模の表を確保できること。
///
/// 戻り値: vi。素数を昇順。n<2は空。
///
/// 注意: 新しい表を確保。エラトステネスの篩。
///
/// 呼び分け: 1値の判定・分解はis_prime/prime_factorize。
///
/// 例: `print(primes_up_to(10));`
inline vi primes_up_to(int n) {
    return ac_detail::prime_detail::sieve(n);
}

namespace ac_detail {
template<class Range>
vector<pair<ull, int>> checked_kuma_divisor_factors(const Range& input) {
    constexpr const char* invalid = "divisor factors: expected distinct primes and positive i32 exponents";
    vector<pair<ull, int>> factors;
    if constexpr (requires { input.size(); }) factors.reserve(input.size());
    unordered_set<ull> seen;
    for (const auto& factor : input) {
        const auto value = std::get<0>(factor);
        const auto exponent = std::get<1>(factor);
        if (value < 2 || exponent <= 0 || exponent > numeric_limits<int>::max())
            throw invalid_argument(invalid);
        if (static_cast<u128>(value) > numeric_limits<ull>::max())
            throw out_of_range("divisor factors: prime exceeds u64");
        const auto prime = static_cast<ull>(value);
        if (!::is_prime(prime) || !seen.insert(prime).second)
            throw invalid_argument(invalid);
        factors.emplace_back(prime, static_cast<int>(exponent));
    }
    return factors;
}

template<class Result, std::integral Number>
// Scalar inputs are 64-bit. They have at most 2*sqrt(n) divisors.
Result kuma_divisor_count(Number n) { return static_cast<Result>(::divisor_count(n)); }

template<class Result, std::integral Number>
Result kuma_euler_phi(Number n) {
    const ull result = ::euler_phi(n);
    if constexpr (std::same_as<Result, ll>) return checked_ll(result, "euler_phi");
    else return result;
}

template<class Result, class Range> requires io::is_range_v<Range>
Result kuma_euler_phi(const Range& input) {
    constexpr u128 limit = static_cast<u128>(numeric_limits<Result>::max());
    u128 result = 1;
    const auto multiply = [&](ull factor) {
        if (result > limit / factor)
            throw overflow_error("euler_phi: result does not fit in the result type");
        result *= factor;
    };
    // Multiply phi(p^e) over distinct primes without reconstructing n.
    for (const auto& [prime, exponent] : checked_kuma_divisor_factors(input)) {
        multiply(prime - 1);
        for (int i = 1; i < exponent; ++i) multiply(prime);
    }
    return static_cast<Result>(result);
}

template<class Result, std::integral Number>
vector<Result> kuma_divisors(Number n) {
    if constexpr (std::same_as<Result, ll> && std::is_unsigned_v<Number>)
        if (n > static_cast<ull>(numeric_limits<ll>::max()))
            throw overflow_error("divisors: result does not fit in long long");
    auto values = ::divisors(n);
    if constexpr (std::same_as<Result, ull>) return values;
    else return vector<Result>(values.begin(), values.end());
}

template<class Result, class Range> requires io::is_range_v<Range>
vector<Result> kuma_divisors(const Range& input) {
    const auto factors = checked_kuma_divisor_factors(input);
    constexpr auto value_limit = static_cast<ull>(numeric_limits<Result>::max());
    constexpr const char* overflow = std::same_as<Result, ull> ? "divisors: result does not fit in u64" :
                                                                "divisors: result does not fit in long long";
    ull product = 1;
    for (const auto& [prime, exponent] : factors)
        for (int e = 0; e < exponent; ++e) {
            if (product > value_limit / prime) throw overflow_error(overflow);
            product *= prime;
        }
    size_t count = 1;
    const auto limit = std::min(vector<Result>().max_size(), vector<ull>().max_size());
    for (const auto& [prime, exponent] : factors) {
        const auto choices = static_cast<size_t>(exponent) + 1;
        if (count > limit / choices) throw length_error("divisors: too many divisors");
        count *= choices;
    }
    auto values = ::divisors(factors);
    if constexpr (std::same_as<Result, ull>) return values;
    else return vector<Result>(values.begin(), values.end());
}

template<std::integral Number, class Range>
vector<pair<ull, int>> checked_kuma_prime_group_factors(Number p, const Range& input) {
    if (p < 2 || !::is_prime(p)) throw invalid_argument("prime group: modulus must be prime");
    auto factors = checked_kuma_divisor_factors(input);
    ull remainder = static_cast<ull>(p - 1);
    for (const auto& [prime, exponent] : factors)
        for (int k = 0; k < exponent; ++k) {
            if (remainder % prime != 0)
                throw invalid_argument("prime group: factors must decompose p - 1");
            remainder /= prime;
        }
    if (remainder != 1) throw invalid_argument("prime group: factors must decompose p - 1");
    return factors;
}

template<class Result, class Base, class Modulus, class Range>
Result kuma_multiplicative_order_prime(Base a, Modulus p, const Range& input) {
    const auto modulus = checked_kuma_prime_input(p, "multiplicative_order_prime");
    if (a < 1 || static_cast<u128>(a) >= modulus)
        throw invalid_argument("multiplicative_order_prime: require 1 <= a < p");
    const auto factors = checked_kuma_prime_group_factors(modulus, input);
    const ull result = ::multiplicative_order_prime(static_cast<ull>(a), modulus, factors);
    if constexpr (std::same_as<Result, ll>) return checked_ll(result, "multiplicative_order_prime");
    else return result;
}

template<class Result, class Number, class Range>
Result kuma_primitive_root_prime(Number p, const Range& input) {
    const auto modulus = checked_kuma_prime_input(p, "primitive_root_prime");
    const auto factors = checked_kuma_prime_group_factors(modulus, input);
    const ull result = ::primitive_root_prime(modulus, factors);
    if constexpr (std::same_as<Result, ll>) return checked_ll(result, "primitive_root_prime");
    else return result;
}

template<class Result, class Range> requires io::is_range_v<Range>
Result kuma_divisor_count(const Range& input) {
    constexpr const char* overflow = std::same_as<Result, ull> ? "divisor_count: result does not fit in u64" :
                                                                "divisor_count: result does not fit in long long";
    u128 count = 1;
    for (const auto& factor : checked_kuma_divisor_factors(input)) {
        count *= static_cast<ull>(factor.second) + 1;
        if (count > numeric_limits<Result>::max()) throw overflow_error(overflow);
    }
    return static_cast<Result>(count);
}

template<class Result, std::integral Number>
Result kuma_divisor_sum(Number n) {
    if constexpr (std::same_as<Result, ll>) {
        const auto total = ::divisor_sum(n);
        if (total > static_cast<u128>(numeric_limits<ll>::max()))
            throw overflow_error("divisor_sum: result does not fit in i64");
        return static_cast<ll>(total);
    } else if constexpr (std::same_as<Result, u128>) {
        return ::divisor_sum(n);
    } else {
        return ::divisor_sum<Result>(n);
    }
}

template<class Result, class Range> requires io::is_range_v<Range>
Result kuma_divisor_sum(const Range& input) {
    const auto factors = checked_kuma_divisor_factors(input);
    if constexpr (std::same_as<Result, ll> || std::same_as<Result, u128>) {
        constexpr bool wide = std::same_as<Result, u128>;
        constexpr u128 limit = wide ? ~u128{0} : static_cast<u128>(numeric_limits<ll>::max());
        constexpr const char* overflow = wide ? "divisor_sum: result does not fit in u128" :
                                                "divisor_sum: result does not fit in long long";
        u128 total = 1;
        for (const auto& [prime, exponent] : factors) {
            u128 term = 1, power = 1;
            for (int k = 0; k < exponent; ++k) {
                if (power > (limit - term) / prime) throw overflow_error(overflow);
                power *= prime;
                term += power;
            }
            if (total > limit / term) throw overflow_error(overflow);
            total *= term;
        }
        return static_cast<Result>(total);
    } else {
        return ::divisor_sum<Result>(factors);
    }
}
}

// @acf fn mobius_sieve — (int n) -> vi — n 以下のメビウス関数をふるいで列挙

/// 各整数のメビウス関数をふるいで求める。
///
/// 引数 `n`: 上端。n+1規模の表を確保できること。
///
/// 戻り値: vi。添字0は0、添字1は1、各xに関数値。n<1は空。
///
/// 注意: 新しい表を確保。線形篩で時間・追加メモリO(n)。
///
/// 呼び分け: 1値の判定・分解はis_prime/prime_factorize。
///
/// 例: `print(mobius_sieve(4));`
inline vi mobius_sieve(int n) {
    if (n < 1) return {};

    vi mu(static_cast<size_t>(n) + 1);
    vi least_prime(static_cast<size_t>(n) + 1);
    vi primes;
    mu[1] = 1;
    for (int x = 2; x <= n; ++x) {
        if (least_prime[x] == 0) {
            least_prime[x] = x;
            primes.push_back(x);
            mu[x] = -1;
        }
        for (int p : primes) {
            if (p > least_prime[x] || static_cast<i128>(x) * p > n)
                break;
            const int y = x * p;
            least_prime[y] = p;
            if (x % p == 0) {
                mu[y] = 0;
                break;
            }
            mu[y] = -mu[x];
        }
    }
    return mu;
}

// @acf fn totient_sieve — (int n) -> vi — n 以下のオイラーのトーシェント関数を線形篩で列挙

/// 各整数のトーシェント関数をふるいで求める。
///
/// 引数 `n`: 上端。n+1規模の表を確保できること。
///
/// 戻り値: vi。添字0は0、添字1は1、各xに関数値。n<1は空。
///
/// 注意: 新しい表を確保。線形篩で時間・追加メモリO(n)。
///
/// 呼び分け: 1値の判定・分解はis_prime/prime_factorize。
///
/// 例: `print(totient_sieve(4));`
inline vi totient_sieve(int n) {
    if (n < 1) return {};

    vi phi(static_cast<size_t>(n) + 1);
    vi least_prime(static_cast<size_t>(n) + 1);
    vi primes;
    phi[1] = 1;
    for (int x = 2; x <= n; ++x) {
        if (least_prime[x] == 0) {
            least_prime[x] = x;
            primes.push_back(x);
            phi[x] = x - 1;
        }
        for (int p : primes) {
            if (p > least_prime[x] || static_cast<i128>(x) * p > n)
                break;
            const int y = x * p;
            least_prime[y] = p;
            if (x % p == 0) {
                phi[y] = phi[x] * p;
                break;
            }
            phi[y] = phi[x] * (p - 1);
        }
    }
    return phi;
}

namespace ac_detail::prime_detail {
// The caller has clamped the lower endpoint to 2 and checked the interval.
template<class T>
vector<T> segmented_primes(T left, T right) {
    const auto lower = static_cast<u128>(left);
    const auto upper = static_cast<u128>(right);
    const auto width = upper - lower + 1;
    assert(width <= static_cast<u128>(numeric_limits<size_t>::max()));
    vector<char> prime(static_cast<size_t>(width), true);

    ll limit = static_cast<ll>(sqrtl(static_cast<long double>(right)));
    while (static_cast<u128>(limit) * limit > upper) --limit;
    while (static_cast<u128>(limit + 1) * (limit + 1) <= upper) ++limit;
    for (ll p : sieve(limit)) {
        const auto step = static_cast<u128>(p);
        const auto start = max(step * step, ((lower + step - 1) / step) * step);
        for (auto x = start; x <= upper; x += step)
            prime[static_cast<size_t>(x - lower)] = false;
    }

    vector<T> result;
    for (size_t i = 0; i < prime.size(); ++i) {
        if (prime[i]) result.push_back(static_cast<T>(lower + i));
    }
    return result;
}
}

// @acf fn primes_in_range — (ll left, ll right) -> vll — 区間内の素数を区間ふるいで列挙

/// 閉区間に入る素数を昇順で列挙する。
///
/// 引数 `left`: 含む下端。2未満は2へ切り上げます。
///
/// 引数 `right`: 含む上端。区間幅とsqrt(right)規模の配列を確保できること。
///
/// 戻り値: vll。left>rightまたはright<2は空。両端を含みます。
///
/// 注意: 区間ふるい。入力を変更せず、区間幅とsqrt(right)に応じた表を確保します。
///
/// 呼び分け: primes_in_rangeは上の引数順で呼び出します。
///
/// 例: `print(primes_in_range(10,20));`
inline vll primes_in_range(ll left, ll right) {
    if (left > right || right < 2) return {};
    return ac_detail::prime_detail::segmented_primes(max(2LL, left), right);
}

namespace ac_detail {
template<class Result = ll, class Left, class Right>
vector<Result> checked_kuma_primes_in_range(Left lower, Right upper) {
    if (upper < 2) return {};
    const auto first = lower < 2 ? u128{2} : static_cast<u128>(lower);
    const auto last = static_cast<u128>(upper);
    if (first > last) return {};
    if (last > static_cast<u128>(numeric_limits<Result>::max()))
        throw out_of_range(std::same_as<Result, ll> ? "primes_in_range: upper bound exceeds i64"
                                                  : "primes_in_range: upper bound exceeds u64");
    const auto left = static_cast<Result>(first), right = static_cast<Result>(last);
    const auto width = last - first + 1;
    if (width <= last / width) {
        vector<Result> result;
        for (auto candidate = left; ; ++candidate) {
            if (::is_prime(candidate)) result.push_back(candidate);
            if (candidate == right) break;
        }
        return result;
    }
    if (width > vector<char>{}.max_size())
        throw length_error("primes_in_range: interval is too large");
    return prime_detail::segmented_primes(left, right);
}
}

// @acf fn lcm_bounded — (ll a, ll b, ll limit) -> optional<ll> — 上限を超えたLCMをnulloptにする

/// 最小公倍数を、指定上限に収まる場合だけ返す。
///
/// 引数 `a`: 正の整数。
///
/// 引数 `b`: 正の整数。
///
/// 引数 `limit`: 0以上の許容上限。
///
/// 戻り値: `optional<ll>`。上限以下はLCM、超過はnullopt。a/b<=0またはlimit<0はinvalid_argument。limit=0なら正のLCMは入りません。
///
/// 注意: gcdで割ってから積の前に上限を検査。入力を変更しません。
///
/// 呼び分け: lcm_boundedは上の引数順で呼び出します。
inline optional<ll> lcm_bounded(ll a, ll b, ll limit) {
    if (a <= 0 || b <= 0) {
        throw invalid_argument("lcm_bounded: a and b must be positive");
    }
    if (limit < 0) {
        throw invalid_argument("lcm_bounded: limit must be non-negative");
    }
    const ll reduced = a / gcd(a, b);
    if (reduced > limit / b) return nullopt;
    return reduced * b;
}

// @acf fn gcd_range — (range) -> ull — 整数列全体の最大公約数を非負で畳み込む

/// 整数列の絶対値の最大公約数を求める。
///
/// 引数 `values`: bool以外、64bit以下の整数の列。
///
/// 戻り値: ull。空列は0、負数は絶対値として扱い、符号付き最小値にも対応。
///
/// 注意: 入力を変更せず左からgcdへ畳み込み。列の長さ×gcd計算費用、追加メモリO(1)。
///
/// 呼び分け: gcd_rangeは上の引数順で呼び出します。
///
/// 例: `print(gcd_range(vll{-12,18}));`
template <class R>
ull gcd_range(const R& values) {
    using T = ac_detail::algorithm::range_value_t<R>;
    static_assert(is_integral_v<T>, "gcd_range requires an integral range");
    static_assert(!is_same_v<T, bool>, "gcd_range does not accept bool ranges");
    static_assert(sizeof(T) <= sizeof(ull),
                  "gcd_range requires values no wider than unsigned long long");

    ull current = 0;
    for (const T& raw : values) {
        ull value;
        if constexpr (is_signed_v<T>) {
            const i128 signed_value = static_cast<i128>(raw);
            const i128 magnitude = signed_value < 0 ? -signed_value : signed_value;
            value = static_cast<ull>(magnitude);
        } else {
            value = static_cast<ull>(raw);
        }
        current = std::gcd(current, value);
    }
    return current;
}

// @acf fn lcm_bounded_range — (range, ll limit) -> optional<ll> — 正整数列のLCMを上限内で安全に畳み込む

/// 正整数列の最小公倍数を上限内で求める。
///
/// 引数 `values`: 整数列。要素数・添字はintに収まり、各関数の数値制約を満たすこと。
///
/// 引数 `limit`: 非負の上限。
///
/// 戻り値: `optional<ll>`。上限以下ならLCM、超過はnullopt。空列は1（limit=0ならnullopt）。0/負要素・負limitはinvalid_argument、要素がllに収まらなければoverflow_error。
///
/// 注意: 入力を変更せず安全なLCMを左から計算。超過時点で終了するため後続の不正要素を検査するとは限りません。
///
/// 呼び分け: lcm_bounded_rangeは上の引数順で呼び出します。
template <class R>
optional<ll> lcm_bounded_range(const R& values, ll limit) {
    using T = ac_detail::algorithm::range_value_t<R>;
    static_assert(is_integral_v<T>,
                  "lcm_bounded_range requires an integral range");
    if (limit < 0) {
        throw invalid_argument(
            "lcm_bounded_range: limit must be non-negative");
    }

    ll current = 1;
    for (const T& raw : values) {
        ll item;
        if constexpr (is_signed_v<T>) {
            const i128 value = static_cast<i128>(raw);
            if (value <= 0) {
                throw invalid_argument(
                    "lcm_bounded_range: values must be positive");
            }
            item = ac_detail::checked_ll(value, "lcm_bounded_range");
        } else {
            const u128 value = static_cast<u128>(raw);
            if (value == 0) {
                throw invalid_argument(
                    "lcm_bounded_range: values must be positive");
            }
            if (value > static_cast<u128>(numeric_limits<ll>::max())) {
                throw overflow_error(
                    "lcm_bounded_range: value does not fit in long long");
            }
            item = static_cast<ll>(value);
        }
        if (current > limit) return nullopt;
        const auto next = lcm_bounded(current, item, limit);
        if (!next) return nullopt;
        current = *next;
    }
    return current <= limit ? optional<ll>(current) : nullopt;
}

// @acf fn inclusion_exclusion_sum — (int n, callback term(mask) -> T) -> T — 非空部分集合の包除符号付き和

/// 非空部分集合の値を包除原理の符号で合計する。
///
/// 引数 `n`: 条件の数0..20。
///
/// 引数 `term`: 非空maskを受け取りTへ変換可能な項を返すcallable。
///
/// 戻り値: T。奇数個のbitの項を加算、偶数個は減算。n=0はT{}でcallbackなし。範囲外nはinvalid_argument。
///
/// 注意: mask=1..2^n-1順にcallbackを実行。時間O(2^n)と項の計算費用、メモリO(1)。Tの加減算の中間値が表現できること。
///
/// 呼び分け: 戻り値型Tはテンプレート引数で明示します。
///
/// 例: `print(inclusion_exclusion_sum<ll>(2,[](int mask){return mask==3?1:3;}));`
template <class T, class F>
T inclusion_exclusion_sum(int n, F&& term) {
    return ::ac_detail::algorithm::inclusion_exclusion_sum<T>(n, std::forward<F>(term));
}

namespace ac_detail {
template <class Wide, class R>
ll count_multiples_union_impl(ll limit, const R& divisors) {
    using T = ac_detail::algorithm::range_value_t<R>;
    if (limit <= 0) return 0;

    vector<ll> candidates;
    for (const T& divisor : divisors) {
        const Wide d = static_cast<Wide>(divisor);
        if (d <= 0) {
            throw invalid_argument(
                "count_multiples_union: divisors must be positive");
        }
        if (d <= static_cast<Wide>(limit)) {
            candidates.push_back(static_cast<ll>(d));
        }
    }
    sort(ALL(candidates));
    candidates.erase(unique(ALL(candidates)), candidates.end());

    // If d is a multiple of a smaller retained divisor, its multiples are
    // already covered and it can be omitted from inclusion-exclusion.
    vector<ll> minimal;
    for (ll divisor : candidates) {
        bool redundant = false;
        for (ll smaller : minimal) {
            if (divisor % smaller == 0) {
                redundant = true;
                break;
            }
        }
        if (!redundant) minimal.push_back(divisor);
    }
    if (minimal.empty()) return 0;
    if (minimal.size() > 20) {
        throw invalid_argument(
            "count_multiples_union: at most 20 non-redundant divisors are supported");
    }

    const int m = static_cast<int>(minimal.size());
    const i128 result = inclusion_exclusion_sum<i128>(m, [&](int mask) -> i128 {
        ll lcm = 1;
        for (int i = 0; i < m; ++i) {
            if (!(mask & (1 << i))) continue;
            const auto next = lcm_bounded(lcm, minimal[i], limit);
            if (!next) return 0;
            lcm = *next;
        }
        return static_cast<i128>(limit / lcm);
    });
    assert(0 <= result && result <= static_cast<i128>(limit));
    return static_cast<ll>(result);
}
}  // namespace ac_detail

// @acf fn count_multiples_union — (ll limit, range divisors) -> ll — いずれかの正の約数で割り切れる数を包除で数える

/// 1..limitで、指定した少なくとも1つの数で割り切れる整数を数える。
///
/// 引数 `limit`: 数える上限。0以下は直ちに0。
///
/// 引数 `divisors`: 正の整数列。上限超過・重複・他の約数の倍数を除いた後に20個以下。値はi128で扱えること。
///
/// 戻り値: llの個数。空列は0。limit>0で非正の約数または整理後21個以上はinvalid_argument。limit<=0は約数を検査せず0。
///
/// 注意: 入力を変更せず約数を整理し、安全なLCMを包除項に使用。m個の残った約数についてO(m*2^m)、元列のsortと冗長性検査は別。
///
/// 呼び分け: count_multiples_unionは上の引数順で呼び出します。
///
/// 例: `print(count_multiples_union(10,vi{2,3,4,2}));`
template <class R>
ll count_multiples_union(ll limit, const R& divisors) {
    using T = ac_detail::algorithm::range_value_t<R>;
    static_assert(is_integral_v<T>, "count_multiples_union requires an integral range");
    return ac_detail::count_multiples_union_impl<i128>(limit, divisors);
}

// @acf fn ipow — (ll base, ll exp) -> ll — 整数の累乗

/// 法を取らず整数の累乗を求める。
///
/// 引数 `base`: 累乗の底。負数も可。
///
/// 引数 `exp`: 0以上の指数。
///
/// 戻り値: ll。exp=0は1（0^0も1）。exp<0はinvalid_argument。llに収まらない計算はoverflow_error。
///
/// 注意: 繰り返し二乗法でO(log exp)。入力を変更せず、中間の積をi128経由で検査。
///
/// 呼び分け: 法の下で計算する場合はpow_mod。
///
/// 例: `print(ipow(-2,3),ipow(0,0));`
inline ll ipow(ll base, ll exp) {
    return ac_detail::checked_ipow(base, exp);
}

namespace ac_detail {
template<class Integer>
optional<Integer> bounded_root_power(Integer base, int degree, Integer limit) {
    const Integer largest_factor = limit / base;
    Integer product = 1;
    for (int i = 0; i < degree; ++i) {
        if (product > largest_factor) return nullopt;
        product *= base;
    }
    return product;
}

template<class Integer>
Integer integer_nth_root(Integer x, u128 degree) {
    if (x <= 1 || degree == 1) return x;
    if (degree >= numeric_limits<Integer>::digits) return 1;
    const auto n = static_cast<int>(degree);
    Integer lo = 1;
    Integer hi = x;
    while (lo < hi) {
        const Integer diff = hi - lo;
        const Integer mid = lo + diff / 2 + diff % 2;
        if (bounded_root_power(mid, n, x)) lo = mid;
        else hi = mid - 1;
    }
    return lo;
}

template<class Integer>
optional<Integer> exact_integer_nth_root(Integer x, u128 degree) {
    if (x <= 1 || degree == 1) return x;
    const Integer root = integer_nth_root(x, degree);
    if (root == 1) return nullopt;
    if (bounded_root_power(root, static_cast<int>(degree), x) == x) return root;
    return nullopt;
}
}  // namespace ac_detail

// @acf fn nth_root — (ll x, ll n) -> ll — x の整数 n 乗根を切り捨て

/// 非負整数のn乗根を整数へ切り捨てる。
///
/// 引数 `x`: 0以上の値。
///
/// 引数 `n`: 1以上の根の次数。
///
/// 戻り値: ll。floor(x^(1/n))。x=0/1、n=1にも対応。前提違反はassert対象。
///
/// 注意: 浮動小数点に頼らず二分探索/除算で積の超過を避けます。入力を変更しません。
///
/// 呼び分け: nth_rootは上の引数順で呼び出します。
///
/// 例: `print(nth_root(27,3),nth_root(26,3));`
inline ll nth_root(ll x, ll n) {
    assert(x >= 0 && n >= 1);
    return ac_detail::integer_nth_root(x, static_cast<u128>(n));
}

// @acf fn exact_nth_root — (ll x, ll n) -> ll — x が完全な n 乗なら根、違えば -1

/// 非負整数のn乗根を完全な整数根のときだけ返す。
///
/// 引数 `x`: 0以上の値。
///
/// 引数 `n`: 1以上の根の次数。
///
/// 戻り値: ll。完全なn乗でなければ-1。x=0/1、n=1にも対応。前提違反はassert対象。
///
/// 注意: 浮動小数点に頼らず二分探索/除算で積の超過を避けます。入力を変更しません。
///
/// 呼び分け: exact_nth_rootは上の引数順で呼び出します。
///
/// 例: `print(exact_nth_root(27,3),exact_nth_root(26,3));`
inline ll exact_nth_root(ll x, ll n) {
    assert(x >= 0 && n >= 1);
    return ac_detail::exact_integer_nth_root(x, static_cast<u128>(n)).value_or(-1);
}

// @acf fn pow_mod — (ll x, ll n, int m) -> ll / (Mint x, ll n) -> Mint — mod 上の累乗

/// 整数またはmodintを、法の下で非負整数乗する。
///
/// 引数 `x`: 累乗の底。整数版は負数も法へ正規化。
///
/// 引数 `n`: 0以上の指数。
///
/// 引数 `m`: 1以上の法。modint版は型の法を使用。
///
/// 戻り値: 整数版はllで[0,m)。modint版は同じMint型。n=0なら1（m=1なら0）。整数版の不正なn/mはassert対象、modint版のn<0はinvalid_argument。
///
/// 注意: 底のコピーを計算し、入力を変更しません。繰り返し二乗法。整数版はACLがあればその公開pow_modを使用、なければヘッダー内実装。
///
/// 呼び分け: pow_mod(x,n,m) / pow_mod(modint,n)。modint版にはACLが必要。
#ifndef AC_HAS_ACL
inline ll pow_mod(ll x, ll n, int m) {
    assert(0 <= n && 1 <= m);
    if (m == 1) return 0;
    ll res = 1;
    x %= m;
    if (x < 0) x += m;
    while (n) {
        if (n & 1) res = mul_mod(res, x, m);
        x = mul_mod(x, x, m);
        n >>= 1;
    }
    return res;
}
#endif

#ifdef AC_HAS_ACL
/// 整数またはmodintを、法の下で非負整数乗する。
///
/// 引数 `x`: 累乗の底。整数版は負数も法へ正規化。
///
/// 引数 `n`: 0以上の指数。
///
/// 引数 `m`: 1以上の法。modint版は型の法を使用。
///
/// 戻り値: 整数版はllで[0,m)。modint版は同じMint型。n=0なら1（m=1なら0）。整数版の不正なn/mはassert対象、modint版のn<0はinvalid_argument。
///
/// 注意: 底のコピーを計算し、入力を変更しません。繰り返し二乗法。整数版はACLがあればその公開pow_modを使用、なければヘッダー内実装。
///
/// 呼び分け: pow_mod(x,n,m) / pow_mod(modint,n)。modint版にはACLが必要。
template <class Mint, enable_if_t<ac_detail::io::is_modint_v<Mint>, int> = 0>
Mint pow_mod(Mint x, ll n) {
    if (n < 0) throw invalid_argument("pow_mod: n must be non-negative");
    return x.pow(n);
}
#endif

namespace ac_detail {
template<class A, class B>
tuple<u128, i128, i128> kuma_extended_gcd(A a, B b) {
    const auto signed_magnitude = []<class T>(T value) {
        const auto bits = static_cast<u128>(value);
        if constexpr (numeric_limits<T>::is_signed) {
            if (value < 0) return pair{true, u128{0} - bits};
        }
        return pair{false, bits};
    };
    const auto [negative_a, abs_a] = signed_magnitude(a);
    const auto [negative_b, abs_b] = signed_magnitude(b);
    if (abs_a == 0 && abs_b == 0) return {0, 0, 0};

    u128 old_r = abs_a, r = abs_b;
    u128 old_x = 1, x = 0;
    u128 old_y = 0, y = 1;
    bool old_x_negative = false;
    while (r != 0) {
        const auto quotient = old_r / r;
        const auto next_r = old_r % r;
        old_r = r;
        r = next_r;

        // Consecutive coefficient vectors have opposite signs in each
        // component. Their magnitudes grow up to |b|/g and |a|/g.
        const auto next_x = old_x + quotient * x;
        const auto next_y = old_y + quotient * y;
        old_x = x;
        x = next_x;
        old_y = y;
        y = next_y;
        old_x_negative = !old_x_negative;
    }

    const auto coefficient = [](u128 magnitude, bool negative) -> i128 {
        constexpr auto maximum = static_cast<u128>(numeric_limits<i128>::max());
        if (negative && magnitude == maximum + 1) return numeric_limits<i128>::min();
        if (magnitude > maximum) throw overflow_error("extended_gcd: coefficient does not fit in i128");
        const auto value = static_cast<i128>(magnitude);
        return negative ? -value : value;
    };
    return {old_r, coefficient(old_x, old_x_negative != negative_a),
            coefficient(old_y, old_x_negative == negative_b)};
}
}  // namespace ac_detail

// @acf fn extended_gcd — (ll a, ll b, ll& x, ll& y) -> ll — ax+by=gcd(a,b) の係数も返す拡張ユークリッド互除法

/// 最大公約数と、ax+by=gcdを満たす係数を求める。
///
/// 引数 `a`: 第1整数。負数も可。
///
/// 引数 `b`: 第2整数。負数も可。
///
/// 引数 `x`: 係数xの出力先。
///
/// 引数 `y`: 係数yの出力先。2つの係数が必要ならxと別の変数。
///
/// 戻り値: llの非負gcd。(0,0)は0、x=y=0。gcdまたは係数がllに収まらなければoverflow_error。
///
/// 注意: a/bは値渡し。成功時にxとyを書き込みます。広い中間値でユークリッド互除法を計算します。
///
/// 呼び分け: extended_gcdは上の引数順で呼び出します。
inline ll extended_gcd(ll a, ll b, ll& x, ll& y) {
    const auto [gcd, coefficient_x, coefficient_y] = ac_detail::kuma_extended_gcd(a, b);
    const i128 max_ll = static_cast<i128>(numeric_limits<ll>::max());
    if (gcd > static_cast<u128>(max_ll)) {
        throw overflow_error("extended_gcd: gcd does not fit in long long");
    }
    if (coefficient_x < static_cast<i128>(numeric_limits<ll>::min()) ||
        coefficient_x > max_ll || coefficient_y < static_cast<i128>(numeric_limits<ll>::min()) ||
        coefficient_y > max_ll) {
        throw overflow_error("extended_gcd: coefficient does not fit in long long");
    }
    x = static_cast<ll>(coefficient_x);
    y = static_cast<ll>(coefficient_y);
    return static_cast<ll>(gcd);
}

// @acf fn inv_mod — (ll x, ll m) -> ll / (Mint x) -> Mint — mod での逆元（値と法が互いに素）

/// 値と法が互いに素な場合の乗法逆元を求める。
///
/// 引数 `x`: 逆元を求める値。
///
/// 引数 `m`: 1以上の法。gcd(x,m)=1が必要。
///
/// 戻り値: 整数版はllの非負代表値。Mint版は同じMint型。整数版の前提違反はassert対象、Mint版で互いに素でなければinvalid_argument。
///
/// 注意: 入力を変更しません。ACLがあれば整数版はその公開APIを使用します。
///
/// 呼び分け: inv_mod(x,m) / inv_mod(Mint)。modint版は型の法を使います。0除算相当の逆元は作りません。
#ifndef AC_HAS_ACL
inline ll inv_mod(ll x, ll m) {
    assert(1 <= m);
    ll coefficient = 0;
    ll unused = 0;
    const ll g = extended_gcd(x, m, coefficient, unused);
    assert(g == 1);
    coefficient %= m;
    if (coefficient < 0) coefficient += m;
    return coefficient;
}
#endif

#ifdef AC_HAS_ACL
/// 値と法が互いに素な場合の乗法逆元を求める。
///
/// 引数 `x`: 逆元を求める値。
///
/// 引数 `m`: 1以上の法。gcd(x,m)=1が必要。
///
/// 戻り値: 整数版はllの非負代表値。Mint版は同じMint型。整数版の前提違反はassert対象、Mint版で互いに素でなければinvalid_argument。
///
/// 注意: 入力を変更しません。ACLがあれば整数版はその公開APIを使用します。
///
/// 呼び分け: inv_mod(x,m) / inv_mod(Mint)。modint版は型の法を使います。0除算相当の逆元は作りません。
template <class Mint, enable_if_t<ac_detail::io::is_modint_v<Mint>, int> = 0>
Mint inv_mod(Mint x) {
    if (gcd(static_cast<ll>(x.val()), static_cast<ll>(Mint::mod())) != 1) {
        throw invalid_argument("inv_mod: value and mod must be coprime");
    }
    return x.inv();
}
#endif

// @acf fn nCr — (ll n, ll r) -> ll / Mint — 組合せ（O(r)）

/// 重複なしの組合せの個数を求める。
///
/// 引数 `n`: 選べる種類/要素数。
///
/// 引数 `r`: 選ぶ個数。
///
/// 引数 `Mint`: 指定時は法の下の値。
///
/// 戻り値: 通常はll、Mint指定はMint。n/r<0は0。r>nは0、r=0は1。通常版のll結果超過はoverflow_error。
///
/// 注意: 入力を変更せず個数分の積を計算。整数版は超過を検査。Mint版はnCr内部の縮約後の分母が法と互いに素である必要があり、不成立はinvalid_argument。
///
/// 呼び分け: nCr(n,r) / `nCr<Mint>`(n,r)。大量の同じ法のクエリにはComb系の前計算。
///
/// 例: `print(nCr(5,2),nCr<mint998244353>(5,2).val());`
inline ll nCr(ll n, ll r) {
    if (r < 0 || n < 0 || r > n) return 0;
    r = min(r, n - r);
    ll res = 1;
    for (ll i = 1; i <= r; ++i) {
        ll numerator = n - r + i;
        ll denominator = i;
        const ll g = gcd(numerator, denominator);
        numerator /= g;
        denominator /= g;

        // C(k,i-1) * numerator / denominator は整数。先に割ることで
        // 乗算中間値も最終結果と同じ範囲に抑える。
        if (res % denominator != 0) {
            throw logic_error("nCr: internal division is not exact");
        }
        res /= denominator;
        if (numerator != 0 && res > numeric_limits<ll>::max() / numerator) {
            throw overflow_error("nCr: result does not fit in long long");
        }
        res *= numerator;
    }
    return res;
}

#ifdef AC_HAS_ACL
/// 重複なしの組合せの個数を求める。
///
/// 引数 `n`: 選べる種類/要素数。
///
/// 引数 `r`: 選ぶ個数。
///
/// 引数 `Mint`: 指定時は法の下の値。
///
/// 戻り値: 通常はll、Mint指定はMint。n/r<0は0。r>nは0、r=0は1。通常版のll結果超過はoverflow_error。
///
/// 注意: 入力を変更せず個数分の積を計算。整数版は超過を検査。Mint版はnCr内部の縮約後の分母が法と互いに素である必要があり、不成立はinvalid_argument。
///
/// 呼び分け: nCr(n,r) / `nCr<Mint>`(n,r)。大量の同じ法のクエリにはComb系の前計算。
///
/// 例: `print(nCr(5,2),nCr<mint998244353>(5,2).val());`
template <class Mint, enable_if_t<ac_detail::io::is_modint_v<Mint>, int> = 0>
Mint nCr(ll n, ll r) {
    if (r < 0 || n < 0 || r > n) return Mint(0);
    r = min(r, n - r);
    Mint result(1);
    const ll mod = result.mod();
    for (ll i = 1; i <= r; ++i) {
        if (gcd(i, mod) != 1) {
            throw invalid_argument("nCr: r! must be invertible modulo Mint::mod()");
        }
        result *= Mint(n - r + i);
        result /= Mint(i);
    }
    return result;
}
#endif

// @acf fn nPr — (ll n, ll r) -> ll / Mint — 順列（O(r)）

/// 順列の個数を求める。
///
/// 引数 `n`: 選べる種類/要素数。
///
/// 引数 `r`: 選ぶ個数。
///
/// 引数 `Mint`: 指定時は法の下の値。
///
/// 戻り値: 通常はll、Mint指定はMint。n/r<0は0。r>nは0、r=0は1。通常版のll結果超過はoverflow_error。
///
/// 注意: 入力を変更せず個数分の積を計算。整数版は超過を検査。Mint版は除算を使いません。
///
/// 呼び分け: nPr(n,r) / `nPr<Mint>`(n,r)。大量の同じ法のクエリにはComb系の前計算。
///
/// 例: `print(nPr(5,2),nPr<mint998244353>(5,2).val());`
inline ll nPr(ll n, ll r) {
    if (r < 0 || n < 0 || r > n) return 0;
    ll res = 1;
    for (ll i = 0; i < r; ++i) {
        const ll factor = n - i;
        if (factor != 0 && res > numeric_limits<ll>::max() / factor) {
            throw overflow_error("nPr: result does not fit in long long");
        }
        res *= factor;
    }
    return res;
}

#ifdef AC_HAS_ACL
/// 順列の個数を求める。
///
/// 引数 `n`: 選べる種類/要素数。
///
/// 引数 `r`: 選ぶ個数。
///
/// 引数 `Mint`: 指定時は法の下の値。
///
/// 戻り値: 通常はll、Mint指定はMint。n/r<0は0。r>nは0、r=0は1。通常版のll結果超過はoverflow_error。
///
/// 注意: 入力を変更せず個数分の積を計算。整数版は超過を検査。Mint版は除算を使いません。
///
/// 呼び分け: nPr(n,r) / `nPr<Mint>`(n,r)。大量の同じ法のクエリにはComb系の前計算。
///
/// 例: `print(nPr(5,2),nPr<mint998244353>(5,2).val());`
template <class Mint, enable_if_t<ac_detail::io::is_modint_v<Mint>, int> = 0>
Mint nPr(ll n, ll r) {
    if (r < 0 || n < 0 || r > n) return Mint(0);
    Mint result(1);
    for (ll i = 0; i < r; ++i) result *= Mint(n - i);
    return result;
}
#endif

// @acf fn nHr — (ll n, ll r) -> ll / Mint — 重複組合せ H(n,r)=C(n+r-1,r)

/// 重複組合せの個数を求める。
///
/// 引数 `n`: 選べる種類/要素数。
///
/// 引数 `r`: 選ぶ個数。
///
/// 引数 `Mint`: 指定時は法の下の値。
///
/// 戻り値: 通常はll、Mint指定はMint。n/r<0は0。n=0,r>0は0、r=0は1。通常版のll結果超過はoverflow_error。n+r-1のll超過もoverflow_error。
///
/// 注意: 入力を変更せず個数分の積を計算。整数版は超過を検査。Mint版はnCr内部の縮約後の分母が法と互いに素である必要があり、不成立はinvalid_argument。
///
/// 呼び分け: nHr(n,r) / `nHr<Mint>`(n,r)。H(n,r)=C(n+r-1,r)。
///
/// 例: `print(nHr(5,2),nHr<mint998244353>(5,2).val());`
inline ll nHr(ll n, ll r) {
    if (n < 0 || r < 0) return 0;
    if (r == 0) return 1;
    if (n == 0) return 0;
    if (n == 1) return 1;
    if (r > numeric_limits<ll>::max() - (n - 1)) {
        throw overflow_error("nHr: n + r - 1 does not fit in long long");
    }
    return nCr((n - 1) + r, r);
}

#ifdef AC_HAS_ACL
/// 重複組合せの個数を求める。
///
/// 引数 `n`: 選べる種類/要素数。
///
/// 引数 `r`: 選ぶ個数。
///
/// 引数 `Mint`: 指定時は法の下の値。
///
/// 戻り値: 通常はll、Mint指定はMint。n/r<0は0。n=0,r>0は0、r=0は1。通常版のll結果超過はoverflow_error。n+r-1のll超過もoverflow_error。
///
/// 注意: 入力を変更せず個数分の積を計算。整数版は超過を検査。Mint版はnCr内部の縮約後の分母が法と互いに素である必要があり、不成立はinvalid_argument。
///
/// 呼び分け: nHr(n,r) / `nHr<Mint>`(n,r)。H(n,r)=C(n+r-1,r)。
///
/// 例: `print(nHr(5,2),nHr<mint998244353>(5,2).val());`
template <class Mint, enable_if_t<ac_detail::io::is_modint_v<Mint>, int> = 0>
Mint nHr(ll n, ll r) {
    if (n < 0 || r < 0) return Mint(0);
    if (r == 0) return Mint(1);
    if (n == 0) return Mint(0);
    if (n == 1) return Mint(1);
    if (r > numeric_limits<ll>::max() - (n - 1)) {
        throw overflow_error("nHr: n + r - 1 does not fit in long long");
    }
    return nCr<Mint>((n - 1) + r, r);
}

namespace ac_detail {
template<class Mint>
Mint kuma_nCr(ll n, ll r) {
    const ll mod = Mint{}.mod();
    if (mod == 1) return Mint(0);
    if (n >= 0 && r >= 0 && r <= n && std::min(r, n - r) >= mod)
        throw invalid_argument("nCr: r! must be invertible modulo Mint::mod()");
    return ::nCr<Mint>(n, r);
}

template<class Mint>
Mint kuma_nPr(ll n, ll r) {
    if (n >= 0 && r <= n && r > n % Mint{}.mod()) return Mint(0);
    return ::nPr<Mint>(n, r);
}

template<class Mint>
Mint kuma_nHr(ll n, ll r) {
    if (n > 1 && r > 0 && r <= numeric_limits<ll>::max() - (n - 1))
        return kuma_nCr<Mint>((n - 1) + r, r);
    return ::nHr<Mint>(n, r);
}
}
#endif
// 実行時mod指定の互換用クラス。新規コードは数字付きCombを推奨。
struct Comb {
    int mod = MOD1000000007;
    int max_n = -1;
    vector<ll> fac, ifac;
    /// 未初期化の組合せ前計算器を作る。
    Comb() = default;

    /// 法 `m`、最大 `n` までの組合せ前計算器を構築する。
    explicit Comb(int n, int m = MOD1000000007) { init(n, m); }

    /// 法 `m` で0から `n` までの階乗・逆階乗を前計算する。
    bool init(int n, int m = MOD1000000007) {
        if (n < 0) throw invalid_argument("Comb: max_n must be non-negative");
        if (m < 2 || !is_prime(m)) throw invalid_argument("Comb: mod must be prime");
        if (n >= m) throw invalid_argument("Comb: max_n must be smaller than mod");
        mod = m;
        max_n = n;
        fac.assign(n + 1, 1);
        ifac.assign(n + 1, 1);
        for (int i = 1; i <= n; ++i) fac[i] = mul_mod(fac[i - 1], i, mod);
        ifac[n] = pow_mod(fac[n], mod - 2, mod);
        for (int i = n; i > 0; --i) ifac[i - 1] = mul_mod(ifac[i], i, mod);
        return true;
    }
    /// 前計算範囲内の添字か検査する内部メソッド。
    void require_index(ll n, const char* operation) const {
        if (n < 0 || n > max_n) {
            throw out_of_range(string("Comb::") + operation + ": n is outside precomputed range");
        }
    }
    /// `n! mod mod` を返す。
    ll fact(int n) const {
        require_index(n, "fact");
        return fac[n];
    }
    /// `(n!)^{-1} mod mod` を返す。
    ll inv_fact(int n) const {
        require_index(n, "inv_fact");
        return ifac[n];
    }
    /// `n` 個から `r` 個を選ぶ組合せを返す。
    ll C(ll n, ll r) const {
        if (n < 0 || r < 0 || n < r) return 0;
        require_index(n, "C");
        return mul_mod(mul_mod(fac[n], ifac[r], mod), ifac[n - r], mod);
    }
    /// `n` 個から `r` 個を選ぶ順列を返す。
    ll P(ll n, ll r) const {
        if (n < 0 || r < 0 || n < r) return 0;
        require_index(n, "P");
        return mul_mod(fac[n], ifac[n - r], mod);
    }
    /// 重複組合せ `H(n,r)=C(n+r-1,r)` を返す。
    ll H(ll n, ll r) const {
        if (n < 0 || r < 0) return 0;
        if (r == 0) return 1;
        if (n == 0) return 0;
        if (r > numeric_limits<ll>::max() - (n - 1)) {
            throw overflow_error("Comb::H: n + r - 1 does not fit in long long");
        }
        return C((n - 1) + r, r);
    }
    // カタラン数。前計算上限は 2*n 以上
    /// n番目のカタラン数を返す。`2*n` まで前計算済みである必要がある。
    ll catalan(ll n) const {
        if (n < 0) return 0;
        if (n > max_n / 2) {
            throw out_of_range("Comb::catalan: 2*n is outside precomputed range");
        }
        const ll twice_n = n * 2;
        ll result = C(twice_n, n) - C(twice_n, n + 1);
        if (result < 0) result += mod;
        return result;
    }
};

#ifdef AC_HAS_ACL
namespace ac_detail {
template <class Mint>
struct ModintComb {
    static_assert(io::is_modint_v<Mint>, "Comb requires an ACL modint type");

    int max_n = -1;
    vector<Mint> fac, ifac;

    /// 未初期化のmodint組合せ前計算器を作る。
    ModintComb() = default;

    /// `Mint::mod()` を法として `n` まで前計算する。
    explicit ModintComb(int n) { init(n); }

    /// `Mint::mod()` を法として0から `n` までの階乗を前計算する。
    bool init(int n) {
        const int mod = Mint{}.mod();
        if (n < 0) throw invalid_argument("Comb: max_n must be non-negative");
        if (mod < 2 || !is_prime(mod)) {
            throw invalid_argument("Comb: Mint::mod() must be prime");
        }
        if (n >= mod) {
            throw invalid_argument("Comb: max_n must be smaller than Mint::mod()");
        }

        max_n = n;
        fac.assign(n + 1, Mint(1));
        ifac.assign(n + 1, Mint(1));
        for (int i = 1; i <= n; ++i) fac[i] = fac[i - 1] * Mint(i);
        ifac[n] = fac[n].inv();
        for (int i = n; i > 0; --i) ifac[i - 1] = ifac[i] * Mint(i);
        return true;
    }

    /// 前計算範囲内の添字か検査する内部メソッド。
    void require_index(ll n, const char* operation) const {
        if (n < 0 || n > max_n) {
            throw out_of_range(string("Comb::") + operation +
                               ": n is outside precomputed range");
        }
    }

    /// `n!` を `Mint` で返す。
    Mint fact(int n) const {
        require_index(n, "fact");
        return fac[n];
    }
    /// `(n!)^{-1}` を `Mint` で返す。
    Mint inv_fact(int n) const {
        require_index(n, "inv_fact");
        return ifac[n];
    }
    /// `n` 個から `r` 個を選ぶ組合せを `Mint` で返す。
    Mint C(ll n, ll r) const {
        if (n < 0 || r < 0 || n < r) return Mint(0);
        require_index(n, "C");
        return fac[n] * ifac[r] * ifac[n - r];
    }
    /// `n` 個から `r` 個を選ぶ順列を `Mint` で返す。
    Mint P(ll n, ll r) const {
        if (n < 0 || r < 0 || n < r) return Mint(0);
        require_index(n, "P");
        return fac[n] * ifac[n - r];
    }
    /// 重複組合せ `H(n,r)` を `Mint` で返す。
    Mint H(ll n, ll r) const {
        if (n < 0 || r < 0) return Mint(0);
        if (r == 0) return Mint(1);
        if (n == 0) return Mint(0);
        if (r > numeric_limits<ll>::max() - (n - 1)) {
            throw overflow_error("Comb::H: n + r - 1 does not fit in long long");
        }
        return C((n - 1) + r, r);
    }
    /// n番目のカタラン数を `Mint` で返す。
    Mint catalan(ll n) const {
        if (n < 0) return Mint(0);
        if (n > max_n / 2) {
            throw out_of_range("Comb::catalan: 2*n is outside precomputed range");
        }
        const ll twice_n = n * 2;
        return C(twice_n, n) - C(twice_n, n + 1);
    }
};
}  // namespace ac_detail

// @acf using Comb1000000007 — mod 1,000,000,007 の推奨組合せクラス

/// 法 1000000007 での組合せ計算に必要な階乗と逆階乗の表を保持する前計算型です。同じ上限内の C・P・H・カタラン数を繰り返し求めるときに使います。
///
/// 注意: `max_n` は前計算上限、`fac[i]` は i!、`ifac[i]` はその逆元。`init(n)` は `0<=n<1000000007` で表を置き換えます。未初期化の `max_n` は -1。通常の問い合わせは前計算範囲内で使い、範囲外は `out_of_range`。`C`と`P`は`n<0`、`r<0`または`r>n`なら0を返します。`H(n,r)` は n+r-1、`catalan(n)` は2nが上限内に収まるよう前計算します。
using Comb1000000007 = ac_detail::ModintComb<mint1000000007>;
// @acf using Comb998244353 — mod 998,244,353 の推奨組合せクラス

/// 「998244353で割った余り」の組合せに使う。`Comb998244353 comb(max_n); comb.C(n,r)`
using Comb998244353 = ac_detail::ModintComb<mint998244353>;
#endif

namespace ac_detail {
template<class Result>
struct KumaCombBackend;

template<>
struct KumaCombBackend<ll> { using type = ::Comb; };

#ifdef AC_HAS_ACL
template<class Result>
struct KumaCombBackend { using type = ModintComb<Result>; };
#endif

enum class KumaCombCount { choose, permute, repeat };

template<KumaCombCount Count, class Result, class N, class R>
Result kuma_wide_count(N n, R r) {
    if (n < 0 || r < 0) return Result(0);
    const auto items = static_cast<u128>(n);
    auto picks = static_cast<u128>(r);
    u128 base;
    if constexpr (Count == KumaCombCount::repeat) {
        if (picks == 0) return Result(1);
        if (items == 0) return Result(0);
        // H(n,r) chooses min(n-1,r) from (n-1)+r, which can exceed u128.
        base = std::max(items - 1, picks);
        picks = std::min(items - 1, picks);
    } else {
        if (picks > items) return Result(0);
        if constexpr (Count == KumaCombCount::choose) picks = std::min(picks, items - picks);
        base = items - picks;
    }
    if (picks == 0) return Result(1);

    if constexpr (std::same_as<Result, ll>) {
        constexpr auto limit = static_cast<u128>(numeric_limits<ll>::max());
        if (base > limit || picks > limit - base)
            throw overflow_error("combinatorial count does not fit in i64");
        const auto total = static_cast<ll>(base + picks);
        if constexpr (Count == KumaCombCount::permute) return ::nPr(total, static_cast<ll>(picks));
        else return ::nCr(total, static_cast<ll>(picks));
    }
#ifdef AC_HAS_ACL
    else {
        const auto modulus = static_cast<u128>(Result{}.mod());
        if constexpr (Count == KumaCombCount::permute) {
            const auto residue = items % modulus;
            if (picks > residue) return Result(0);
            return ::nPr<Result>(static_cast<ll>(residue), static_cast<ll>(picks));
        } else {
            if (modulus == 1) return Result(0);
            if (picks >= modulus)
                throw invalid_argument("nCr: r! must be invertible modulo Mint::mod()");
            // Preserve the numerator residues and keep n-r >= r in the existing routine.
            const auto reduced_base = base % modulus + modulus;
            return ::nCr<Result>(static_cast<ll>(reduced_base + picks), static_cast<ll>(picks));
        }
    }
#endif
}

template<class Result>
class CheckedComb {
    using Table = typename KumaCombBackend<Result>::type;
    static constexpr bool tracks_generation = requires { typename Result::ModulusLock; };
    struct NoGeneration {};
    [[no_unique_address]] std::conditional_t<tracks_generation, Result, NoGeneration> generation_{};
    Table table_;

    const Table& current() const {
        if constexpr (tracks_generation) (void)generation_.val();
        return table_;
    }

    static int checked_int(ll value, const char* operation) {
        if (value < 0 || value > numeric_limits<int>::max())
            throw out_of_range(string("comb: ") + operation + " outside i32 range");
        return static_cast<int>(value);
    }

public:
    CheckedComb() = default;
    explicit CheckedComb(ll n) { init(n); }
    CheckedComb(ll n, ll modulus) requires std::same_as<Result, ll> { init(n, modulus); }

    bool init(ll n) {
        table_ = Table(checked_int(n, "precompute bound"));
        if constexpr (tracks_generation) generation_ = Result{};
        return true;
    }

    bool init(ll n, ll modulus) requires std::same_as<Result, ll> {
        table_ = Table(checked_int(n, "precompute bound"), checked_int(modulus, "modulus"));
        return true;
    }

    int max_n() const { return current().max_n; }
    int mod() const {
        if constexpr (std::same_as<Result, ll>) return table_.mod;
        else if constexpr (tracks_generation) return generation_.mod();
        else return Result::mod();
    }
    const vector<Result>& fac() const { return current().fac; }
    const vector<Result>& ifac() const { return current().ifac; }

    Result fact(ll n) const { return current().fact(checked_int(n, "factorial index")); }
    Result inv_fact(ll n) const { return current().inv_fact(checked_int(n, "factorial index")); }
    Result C(ll n, ll r) const { return current().C(n, r); }
    Result P(ll n, ll r) const { return current().P(n, r); }
    Result H(ll n, ll r) const { return current().H(n, r); }
    Result catalan(ll n) const { return current().catalan(n); }

    template<KumaCombCount Count, class N, class R>
    Result kuma_count(N n, R r) const {
        const auto& table = current();
        if (n < 0 || r < 0) return Result(0);
        const auto items = static_cast<u128>(n);
        const auto picks = static_cast<u128>(r);
        constexpr bool repeated = Count == KumaCombCount::repeat;
        if constexpr (repeated) {
            if (picks == 0) return Result(1);
            if (items == 0) return Result(0);
        } else if (picks > items) {
            return Result(0);
        }
        const auto base = repeated ? items - 1 : items;
        if (table.max_n < 0 || base > static_cast<u128>(table.max_n)
                || (repeated && picks > static_cast<u128>(table.max_n) - base))
            throw out_of_range("comb: n is outside precomputed range");
        const auto small_n = static_cast<ll>(items);
        const auto small_r = static_cast<ll>(picks);
        if constexpr (Count == KumaCombCount::choose) return table.C(small_n, small_r);
        else if constexpr (Count == KumaCombCount::permute) return table.P(small_n, small_r);
        else return table.H(small_n, small_r);
    }

    template<class N>
    Result kuma_catalan(N n) const {
        const auto& table = current();
        if (n < 0) return Result(0);
        if (n > numeric_limits<int>::max() / 2)
            throw out_of_range("Comb::catalan: 2*n is outside precomputed range");
        return table.catalan(static_cast<ll>(n));
    }
};
}  // namespace ac_detail

namespace ac_detail {
template<class T, class C, class Index>
T linear_recurrence_term(const vector<T>& initial, const vector<C>& coefficients, Index index) {
    if (initial.empty()) {
        throw invalid_argument("linear_recurrence_nth: initial must not be empty");
    }
    if (initial.size() != coefficients.size()) {
        throw invalid_argument(
            "linear_recurrence_nth: initial and coefficients must have the same size");
    }
    if (index < initial.size()) return initial[static_cast<size_t>(index)];

    const size_t order = initial.size();
    vector<T> recurrence_coefficients;
    recurrence_coefficients.reserve(order);
    for (const auto& coefficient : coefficients) {
        recurrence_coefficients.emplace_back(coefficient);
    }

    const auto accumulate_product = [](T& sum, const T& a, const T& b) {
        if constexpr ((is_integral_v<T> || is_same_v<T, i128> || is_same_v<T, u128>) &&
                      !is_same_v<T, bool>) {
            T product, total;
            if (__builtin_mul_overflow(a, b, &product) ||
                __builtin_add_overflow(sum, product, &total))
                throw overflow_error("linear_recurrence_nth: intermediate overflow");
            sum = total;
        } else {
            sum += a * b;
        }
    };
    const auto combine = [&](const vector<T>& lhs, const vector<T>& rhs) {
        vector<T> product(order * 2 - 1, T{});
        for (size_t i = 0; i < order; ++i) {
            for (size_t j = 0; j < order; ++j) {
                accumulate_product(product[i + j], lhs[i], rhs[j]);
            }
        }
        for (size_t degree = product.size(); degree-- > order;) {
            for (size_t lag = 0; lag < order; ++lag) {
                accumulate_product(product[degree - 1 - lag],
                                   product[degree], recurrence_coefficients[lag]);
            }
        }
        product.resize(order);
        return product;
    };

    vector<T> weights(order, T{});
    weights[0] = T{1};
    vector<T> power_of_x(order, T{});
    if (order == 1) power_of_x[0] = recurrence_coefficients[0];
    else power_of_x[1] = T{1};

    while (index > 0) {
        if (index & 1ULL) weights = combine(weights, power_of_x);
        index >>= 1;
        if (index > 0) power_of_x = combine(power_of_x, power_of_x);
    }

    T result{};
    for (size_t i = 0; i < order; ++i)
        accumulate_product(result, weights[i], initial[i]);
    return result;
}
}  // namespace ac_detail

// @acf fn linear_recurrence_nth — (initial,coefficients,index) -> T — 定数係数線形漸化式の第 index 項

/// 定数係数線形漸化式の0始まり第index項を求める。
///
/// 引数 `initial`: a_0..a_(k-1)のk個の初期値。k>=1。
///
/// 引数 `coefficients`: c[0]a_(n-1)+...+c[k-1]a_(n-k)のk係数。Tへ構築可能。
///
/// 引数 `index`: 求める0始まりの項番号。
///
/// 戻り値: T。index<kなら対応する初期値。初期値が空、または係数と長さ不一致はinvalid_argument。
///
/// 注意: 入力を変更せずKitamasa法。時間O(k^2 log index)、追加メモリO(k)。整数Tの中間積や和が型の範囲外ならoverflow_error。最終値が範囲内でも中間値を検査する。係数の型変換は従来どおり。modintは型の法を使う。
///
/// 呼び分け: 全ての先頭項を生成するrecurrenceとは用途が異なります。遠い1項の計算に使用します。
///
/// 例: `print(linear_recurrence_nth(vll{0,1},vi{1,1},10));`
template <class T, class C>
T linear_recurrence_nth(const vector<T>& initial,
                        const vector<C>& coefficients, ull index) {
    return ac_detail::linear_recurrence_term(initial, coefficients, index);
}

inline ostream& operator<<(ostream& os, const Comb& comb) {
    return os << "Comb{mod=" << comb.mod
              << ", fac=" << comb.fac
              << ", ifac=" << comb.ifac << '}';
}

#ifdef AC_HAS_ACL
/// Polynomial multiplication modulo 998244353. Empty input gives an empty result.
/// Signed coefficients are reduced modulo the prime; the input is not modified.
/// The output length is n+m-1 and must not exceed 2^23.
template<class A, class B>
    requires ((std::same_as<A, int> || std::same_as<A, long long>) &&
              (std::same_as<B, int> || std::same_as<B, long long>))
std::vector<long long> convolution998(const std::vector<A>& a, const std::vector<B>& b) {
    if (a.empty() || b.empty()) return {};
    constexpr std::size_t max_length = std::size_t{1} << 23;
    if (a.size() > max_length || b.size() > max_length + 1 - a.size())
        throw std::length_error("convolution998: output length must be at most 2^23");
    if constexpr (std::same_as<A, long long> && std::same_as<B, long long>) {
        return ::atcoder::convolution<998244353>(a, b);
    } else {
        auto coefficients = []<class T>(const std::vector<T>& values) -> decltype(auto) {
            if constexpr (std::same_as<T, long long>) return (values);
            else return std::vector<long long>(values.begin(), values.end());
        };
        return ::atcoder::convolution<998244353>(coefficients(a), coefficients(b));
    }
}
#endif
#endif
