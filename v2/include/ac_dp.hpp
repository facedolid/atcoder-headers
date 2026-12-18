#pragma once
// Library: https://github.com/facedolid/atcoder-headers

#include "ac.hpp"

// Exact DP strategies. A forced strategy still obeys the resource budgets.
/// DPの解法の指定。Autoは予算内の候補から選び、Denseは重さ・和、Valueは価値を軸にする。
/// Enumerateは全列挙、MeetInMiddleは半分ずつ列挙する。指定しても予算制限は無効にならない。
enum class DpMethod { Auto, Dense, Value, Enumerate, MeetInMiddle };
/// 部分和・ナップサックで使う解法と、メモリ・計算量の予算。
struct DpOptions {
    /// 使用する解法。既定のAutoなら予算に収まる候補から選ぶ。
    DpMethod method;
    /// メモリ予算のバイト数。既定は128MiB。
    size_t memory_limit_bytes;
    /// 推定する処理量の上限。実行時間のミリ秒指定ではない。既定は2億。
    ull work_limit;
    /// 解法・メモリ予算・処理量予算を指定する。省略した項目には既定値を使う。
    DpOptions(DpMethod method = DpMethod::Auto,
              size_t memory_limit_bytes = 128ULL * 1024 * 1024,
              ull work_limit = 200'000'000)
        : method(method), memory_limit_bytes(memory_limit_bytes), work_limit(work_limit) {}
};

namespace ac_detail::dp {
inline std::string kuma_method_name(DpMethod method) {
    switch (method) {
        case DpMethod::Auto: return "auto";
        case DpMethod::Dense: return "dense";
        case DpMethod::Value: return "value";
        case DpMethod::Enumerate: return "enumerate";
        case DpMethod::MeetInMiddle: return "meet_in_middle";
    }
    throw invalid_argument("dp_options: unknown method");
}

inline DpMethod checked_kuma_method(std::string_view method) {
    if (method == "auto") return DpMethod::Auto;
    if (method == "dense") return DpMethod::Dense;
    if (method == "value") return DpMethod::Value;
    if (method == "enumerate") return DpMethod::Enumerate;
    if (method == "meet_in_middle") return DpMethod::MeetInMiddle;
    throw invalid_argument("dp_options: unknown method");
}

template<class Limit, class Value>
Limit checked_kuma_limit(Value value) {
    if (static_cast<u128>(value) > numeric_limits<Limit>::max())
        throw out_of_range("dp_options: limits must be non-negative and representable");
    return static_cast<Limit>(value);
}

inline DpOptions checked_kuma_options(std::string_view method, auto memory_limit, auto work_limit) {
    return {checked_kuma_method(method), checked_kuma_limit<size_t>(memory_limit),
            checked_kuma_limit<ull>(work_limit)};
}

inline void validate(DpOptions o, bool value_axis) {
    switch (o.method) {
        case DpMethod::Auto: case DpMethod::Dense:
        case DpMethod::Enumerate: case DpMethod::MeetInMiddle: return;
        case DpMethod::Value: if (value_axis) return; break;
    }
    throw invalid_argument("DP: unsupported method for this function");
}
inline void require_budget(i128 bytes, i128 work, DpOptions o) {
    if (bytes > static_cast<i128>(o.memory_limit_bytes) ||
        work > static_cast<i128>(o.work_limit))
        throw length_error("DP: no exact method fits the memory/work limits");
}
template <class T>
void append(vector<T>& items, T item, DpOptions o) {
    // Allow for geometric growth, including the old buffer during reallocation.
    require_budget((static_cast<i128>(items.size()) + 1) * sizeof(T) * 4,
                   static_cast<i128>(items.size()) + 1, o);
    items.push_back(std::move(item));
}
struct Planner {
    DpOptions options;
    i128 input_bytes, best_work = -1, best_bytes = 0;
    DpMethod best = DpMethod::Auto;
    void offer(DpMethod method, i128 bytes, i128 work) {
        if (options.method != DpMethod::Auto && options.method != method) return;
        bytes += input_bytes;
        if (bytes > static_cast<i128>(options.memory_limit_bytes) ||
            work > static_cast<i128>(options.work_limit)) return;
        if (best_work < 0 || work < best_work || (work == best_work && bytes < best_bytes)) {
            best = method; best_work = work; best_bytes = bytes;
        }
    }
    DpMethod finish() const {
        if (best == DpMethod::Auto)
            throw length_error("DP: no exact method fits the memory/work limits");
        return best;
    }
};
inline i128 states(size_t n) {
    return n < 63 ? (i128(1) << n) : -1;
}
inline void offer_enumeration(Planner& p, size_t n, size_t item_bytes) {
    const i128 all = states(n), left = states(n / 2), right = states(n - n / 2);
    if (all >= 0) p.offer(DpMethod::Enumerate, i128(n + 1) * 128, 2 * all);
    if (left >= 0 && right >= 0)
        p.offer(DpMethod::MeetInMiddle, (left + right) * item_bytes,
                (left + right) * (n - n / 2 + 2));
}

inline ll subset_max(const vector<ll>& items, ll limit, DpOptions o) {
    validate(o, false);
    if (items.empty() || limit == 0) return 0;
    const i128 words = static_cast<i128>(limit) / 64 + 1;
    Planner plan{o, static_cast<i128>(items.capacity()) * sizeof(ll)};
    plan.offer(DpMethod::Dense, words * sizeof(ull), (items.size() + i128(1)) * words);
    offer_enumeration(plan, items.size(), sizeof(ll));
    const auto method = plan.finish();
    if (method == DpMethod::Dense) {
        vector<ull> bits(static_cast<size_t>(words), 0);
        bits[0] = 1;
        for (ll x : items) {
            const size_t whole = static_cast<size_t>(x / 64);
            const unsigned shift = static_cast<unsigned>(x % 64);
            for (size_t j = bits.size(); j-- > whole;) {
                ull added = bits[j - whole] << shift;
                if (shift && j > whole) added |= bits[j - whole - 1] >> (64 - shift);
                bits[j] |= added;
            }
        }
        const unsigned last = static_cast<unsigned>(limit % 64);
        if (last != 63) bits.back() &= (ull(1) << (last + 1)) - 1;
        for (size_t j = bits.size(); j-- > 0;)
            if (bits[j]) return static_cast<ll>(j * 64 + 63 - countl_zero(bits[j]));
        return 0;
    }
    ll best = 0;
    if (method == DpMethod::Enumerate) {
        auto visit = [&](auto&& self, size_t i, ll sum) -> void {
            if (i == items.size()) { best = max(best, sum); return; }
            self(self, i + 1, sum);
            if (items[i] <= limit - sum) self(self, i + 1, sum + items[i]);
        };
        visit(visit, 0, 0);
        return best;
    }
    const size_t middle = items.size() / 2;
    auto enumerate_half = [&](size_t first, size_t last) {
        vector<ll> sums;
        sums.reserve(static_cast<size_t>(states(last - first)));
        sums.push_back(0);
        for (size_t i = first; i < last; ++i) {
            const size_t old = sums.size();
            for (size_t j = 0; j < old; ++j)
                if (items[i] <= limit - sums[j]) sums.push_back(sums[j] + items[i]);
        }
        return sums;
    };
    auto left = enumerate_half(0, middle);
    auto right = enumerate_half(middle, items.size());
    sort(right.begin(), right.end());
    for (ll x : left) {
        auto it = upper_bound(right.begin(), right.end(), limit - x);
        best = max(best, x + *prev(it));
    }
    return best;
}

using Item = pair<i128, i128>; // non-negative weight/gain and value/cost
// cover=false: maximize value with weight <= bound.
// cover=true: minimize cost with gain >= bound.
inline optional<i128> optimize(const vector<Item>& items, ll bound, bool cover, DpOptions o) {
    validate(o, true);
    i128 total_weight = 0, total_value = 0;
    for (auto [w, v] : items) {
        total_weight = checked_add_i128(total_weight, w, "DP");
        total_value = checked_add_i128(total_value, v, "DP");
    }
    if (cover && bound == 0) return i128(0);
    if (cover && total_weight < bound) return nullopt;
    if (items.empty()) return i128(0);
    const i128 width = cover ? i128(bound) : min(i128(bound), total_weight);
    Planner plan{o, static_cast<i128>(items.capacity()) * sizeof(Item)};
    // Check indexing before narrowing; memory/work products remain in i128.
    if (width < static_cast<i128>(numeric_limits<size_t>::max() / sizeof(i128)))
        plan.offer(DpMethod::Dense, (width + 1) * sizeof(i128), (width + 1) * items.size());
    if (total_value < static_cast<i128>(numeric_limits<size_t>::max() / sizeof(i128)))
        plan.offer(DpMethod::Value, (total_value + 1) * sizeof(i128), (total_value + 1) * items.size());
    offer_enumeration(plan, items.size(), sizeof(Item));
    const auto method = plan.finish();
    if (method == DpMethod::Dense) {
        const size_t cap = static_cast<size_t>(width);
        vector<i128> dp(cap + 1, cover ? -1 : 0);
        dp[0] = 0;
        for (auto [w, v] : items) {
            const size_t delta = static_cast<size_t>(min(w, width));
            for (size_t j = cap + 1; j-- > 0;) {
                if (cover) {
                    if (dp[j] < 0) continue;
                    const size_t to = j + min(delta, cap - j);
                    const i128 candidate = checked_add_i128(dp[j], v, "min_cost_to_reach");
                    if (dp[to] < 0 || candidate < dp[to]) dp[to] = candidate;
                } else if (w <= static_cast<i128>(j)) {
                    dp[j] = max(dp[j], checked_add_i128(dp[j - delta], v, "knapsack01_max_value"));
                }
            }
        }
        if (cover && dp.back() < 0) return nullopt;
        return dp.back();
    }
    if (method == DpMethod::Value) {
        const size_t cap = static_cast<size_t>(total_value);
        vector<i128> dp(cap + 1, -1);
        dp[0] = 0;
        for (auto [w, v] : items) {
            const size_t delta = static_cast<size_t>(v);
            for (size_t j = cap + 1; j-- > delta;) {
                if (dp[j - delta] < 0) continue;
                i128 candidate = checked_add_i128(dp[j - delta], w, "DP");
                if (cover) dp[j] = max(dp[j], min(i128(bound), candidate));
                else if (candidate <= bound && (dp[j] < 0 || candidate < dp[j])) dp[j] = candidate;
            }
        }
        if (cover) {
            for (size_t j = 0; j <= cap; ++j) if (dp[j] >= bound) return i128(j);
            return nullopt;
        }
        for (size_t j = cap + 1; j-- > 0;) if (dp[j] >= 0) return i128(j);
    }
    optional<i128> best = cover ? nullopt : optional<i128>(0);
    auto accept = [&](i128 w, i128 v) {
        if (cover ? w >= bound : w <= bound)
            if (!best || (cover ? v < *best : v > *best)) best = v;
    };
    if (method == DpMethod::Enumerate) {
        auto visit = [&](auto&& self, size_t i, i128 w, i128 v) -> void {
            if (i == items.size()) { accept(w, v); return; }
            self(self, i + 1, w, v);
            auto [dw, dv] = items[i];
            if (cover || dw <= i128(bound) - w)
                self(self, i + 1, cover ? min(i128(bound), w + dw) : w + dw, v + dv);
        };
        visit(visit, 0, 0, 0);
        return best;
    }
    const size_t middle = items.size() / 2;
    auto enumerate_half = [&](size_t first, size_t last) {
        vector<Item> sums;
        sums.reserve(static_cast<size_t>(states(last - first)));
        sums.emplace_back(0, 0);
        for (size_t i = first; i < last; ++i) {
            auto [w, v] = items[i];
            const size_t old = sums.size();
            for (size_t j = 0; j < old; ++j)
                if (cover || w <= i128(bound) - sums[j].first)
                    sums.emplace_back(cover ? min(i128(bound), sums[j].first + w) : sums[j].first + w,
                                      sums[j].second + v);
        }
        return sums;
    };
    auto left = enumerate_half(0, middle);
    auto right = enumerate_half(middle, items.size());
    sort(right.begin(), right.end());
    if (cover) {
        for (size_t j = right.size() - 1; j > 0; --j)
            right[j - 1].second = min(right[j - 1].second, right[j].second);
        for (auto [w, v] : left) {
            auto it = lower_bound(right.begin(), right.end(), Item{max(i128(0), i128(bound) - w), -1});
            if (it != right.end()) accept(i128(bound), v + it->second);
        }
    } else {
        for (size_t j = 1; j < right.size(); ++j)
            right[j].second = max(right[j].second, right[j - 1].second);
        for (auto [w, v] : left) {
            auto it = upper_bound(right.begin(), right.end(), i128(bound) - w,
                                  [](i128 x, const Item& item) { return x < item.first; });
            if (it != right.begin()) accept(i128(bound), v + prev(it)->second);
        }
    }
    return best;
}
} // namespace ac_detail::dp

namespace ac_detail::dp {

template <class R>
ll subset_sum_max_leq(const R& values, ll limit, DpOptions options = {}) {
    using T = ac_detail::algorithm::range_value_t<R>;
    static_assert(is_integral_v<T>, "subset_sum_max_leq requires an integral range");
    if (limit < 0) throw invalid_argument("subset_sum_max_leq: limit must be non-negative");
    ac_detail::dp::validate(options, false);
    vector<ll> items;
    i128 total = 0;
    for (const T& value : values) {
        const i128 x = static_cast<i128>(value);
        if (x < 0) throw invalid_argument("subset_sum_max_leq: values must be non-negative");
        const ll item = ac_detail::checked_ll(x, "subset_sum_max_leq");
        if (item > 0 && item <= limit) {
            ac_detail::dp::append(items, item, options);
            total = min(i128(limit), total + item);
        }
    }
    return ac_detail::dp::subset_max(items, static_cast<ll>(total), options);
}

template <class R>
bool subset_sum_possible(const R& values, ll target, DpOptions options = {}) {
    if (target < 0) return false;
    return ::ac_detail::dp::subset_sum_max_leq(values, target, options) == target;
}

template <class VR, class CR>
bool bounded_subset_sum_possible(const VR& values, const CR& counts, ll target, DpOptions options = {}) {
    using V = ac_detail::algorithm::range_value_t<VR>;
    using C = ac_detail::algorithm::range_value_t<CR>;
    static_assert(is_integral_v<V> && is_integral_v<C>, "bounded_subset_sum_possible requires integral ranges");
    if (target < 0) return false;
    ac_detail::dp::validate(options, false);
    vector<ll> items;
    i128 total = 0;
    auto it = begin(values); auto jt = begin(counts);
    for (; it != end(values) && jt != end(counts); ++it, ++jt) {
        const i128 x = static_cast<i128>(*it), count = static_cast<i128>(*jt);
        if (x < 0 || count < 0) throw invalid_argument("bounded_subset_sum_possible: values/counts must be non-negative");
        if (x == 0 || x > target) continue;
        i128 remaining = min(count, i128(target) / x);
        for (i128 block = 1; remaining > 0; block *= 2) {
            const i128 take = min(block, remaining);
            ac_detail::dp::append(items, static_cast<ll>(x * take), options);
            total = min(i128(target), total + x * take);
            remaining -= take;
        }
    }
    if (it != end(values) || jt != end(counts))
        throw invalid_argument("bounded_subset_sum_possible: values and counts must have the same length");
    if (total < target) return false;
    return ac_detail::dp::subset_max(items, target, options) == target;
}

template <class WR, class VR>
ll knapsack01_max_value(const WR& weights, const VR& values, ll capacity, DpOptions options = {}) {
    using W = ac_detail::algorithm::range_value_t<WR>;
    using V = ac_detail::algorithm::range_value_t<VR>;
    static_assert(is_integral_v<W> && is_integral_v<V>, "knapsack01_max_value requires integral ranges");
    if (capacity < 0) throw invalid_argument("knapsack01_max_value: capacity must be non-negative");
    ac_detail::dp::validate(options, true);
    vector<ac_detail::dp::Item> items;
    auto it = begin(weights); auto jt = begin(values);
    for (; it != end(weights) && jt != end(values); ++it, ++jt) {
        const i128 w = static_cast<i128>(*it), v = static_cast<i128>(*jt);
        if (w < 0) throw invalid_argument("knapsack01_max_value: weights must be non-negative");
        if (w <= capacity && v > 0) ac_detail::dp::append(items, ac_detail::dp::Item{w, v}, options);
    }
    if (it != end(weights) || jt != end(values))
        throw invalid_argument("knapsack01_max_value: weights and values must have the same length");
    return ac_detail::checked_ll(*ac_detail::dp::optimize(items, capacity, false, options), "knapsack01_max_value");
}

template <class GR, class CR>
optional<ll> min_cost_to_reach(const GR& gains, const CR& costs, ll target, DpOptions options = {}) {
    using G = ac_detail::algorithm::range_value_t<GR>;
    using C = ac_detail::algorithm::range_value_t<CR>;
    static_assert(is_integral_v<G> && is_integral_v<C>, "min_cost_to_reach requires integral ranges");
    if (target < 0) throw invalid_argument("min_cost_to_reach: target must be non-negative");
    ac_detail::dp::validate(options, true);
    vector<ac_detail::dp::Item> items;
    auto it = begin(gains); auto jt = begin(costs);
    for (; it != end(gains) && jt != end(costs); ++it, ++jt) {
        const i128 gain = static_cast<i128>(*it), cost = static_cast<i128>(*jt);
        if (gain < 0 || cost < 0) throw invalid_argument("min_cost_to_reach: gains/costs must be non-negative");
        if (gain > 0 && target > 0)
            ac_detail::dp::append(items, ac_detail::dp::Item{min(i128(target), gain), cost}, options);
    }
    if (it != end(gains) || jt != end(costs))
        throw invalid_argument("min_cost_to_reach: gains and costs must have the same length");
    const auto result = ac_detail::dp::optimize(items, target, true, options);
    if (!result) return nullopt;
    return ac_detail::checked_ll(*result, "min_cost_to_reach");
}

template <class R>
ll min_partition_max_sum(const R& values, DpOptions options = {}) {
    using T = ac_detail::algorithm::range_value_t<R>;
    static_assert(is_integral_v<T>, "min_partition_max_sum requires an integral range");
    ac_detail::dp::validate(options, false);
    vector<ll> items;
    i128 total = 0;
    for (const T& value : values) {
        const i128 x = static_cast<i128>(value);
        if (x < 0) throw invalid_argument("min_partition_max_sum: values must be non-negative");
        const ll item = ac_detail::checked_ll(x, "min_partition_max_sum");
        total = ac_detail::checked_add_i128(total, x, "min_partition_max_sum");
        if (item > 0) ac_detail::dp::append(items, item, options);
    }
    const ll half = ac_detail::checked_ll(total / 2, "min_partition_max_sum");
    items.erase(remove_if(items.begin(), items.end(), [&](ll x) { return x > half; }), items.end());
    return ac_detail::checked_ll(total - ac_detail::dp::subset_max(items, half, options), "min_partition_max_sum");
}

inline int lcs_length(string_view s, string_view t, DpOptions options = {}) {
    if (options.method != DpMethod::Auto && options.method != DpMethod::Dense)
        throw invalid_argument("lcs_length: only Auto/Dense is supported");
    if (min(s.size(), t.size()) > static_cast<size_t>(numeric_limits<int>::max()))
        throw overflow_error("lcs_length: result may exceed int range");
    if (s.empty() || t.empty()) return 0;
    ac_detail::dp::require_budget((i128(min(s.size(), t.size())) + 1) * sizeof(int),
                                 i128(s.size()) * t.size(), options);
    if (s.size() < t.size()) swap(s, t);
    vi dp(t.size() + 1);
    for (char x : s) {
        int diagonal = 0;
        for (size_t j = 1; j <= t.size(); ++j) {
            const int above = dp[j];
            if (x == t[j - 1]) dp[j] = diagonal + 1;
            else dp[j] = max(dp[j], dp[j - 1]);
            diagonal = above;
        }
    }
    return dp.back();
}

inline int edit_distance(string_view s, string_view t, DpOptions options = {}) {
    if (options.method != DpMethod::Auto && options.method != DpMethod::Dense)
        throw invalid_argument("edit_distance: only Auto/Dense is supported");
    if (max(s.size(), t.size()) > static_cast<size_t>(numeric_limits<int>::max()))
        throw overflow_error("edit_distance: result may exceed int range");
    if (s.empty() || t.empty()) return static_cast<int>(max(s.size(), t.size()));
    ac_detail::dp::require_budget((i128(min(s.size(), t.size())) + 1) * sizeof(int),
                                 i128(s.size()) * t.size(), options);
    if (s.size() < t.size()) swap(s, t);
    vi dp(t.size() + 1);
    iota(dp.begin(), dp.end(), 0);
    for (size_t i = 1; i <= s.size(); ++i) {
        int diagonal = dp[0];
        dp[0] = static_cast<int>(i);
        for (size_t j = 1; j <= t.size(); ++j) {
            const int above = dp[j];
            if (s[i - 1] == t[j - 1]) {
                dp[j] = diagonal;
            } else {
                dp[j] = 1 + min({diagonal, above, dp[j - 1]});
            }
            diagonal = above;
        }
    }
    return dp.back();
}

template <class Mint>
class SubsetSumCounterStorage {
    int target_ = 0;
    vector<Mint> ways_;
    vector<int> multiplicity_;

    /// `value` が対象範囲に入っていることを確認する。
    void check_value(int value) const {
        if (value <= 0 || value > target_)
            throw invalid_argument("SubsetSumCounter: value must be in [1, target]");
    }

public:
    /// 目標和 `target` 以下の部分和カウンタを構築する。
    explicit SubsetSumCounterStorage(int target, size_t memory_limit_bytes = 128ULL * 1024 * 1024) : target_(target) {
        if (target < 0) throw invalid_argument("SubsetSumCounter: target must be non-negative");
        if (target == numeric_limits<int>::max())
            throw length_error("SubsetSumCounter: target is too large for int indexing");
        const size_t cells = static_cast<size_t>(target) + 1;
        if (i128(cells) * (sizeof(Mint) + sizeof(int)) > i128(memory_limit_bytes))
            throw length_error("SubsetSumCounter: memory limit exceeded");
        ways_.assign(cells, Mint{});
        multiplicity_.assign(cells, 0);
        if constexpr (std::is_assignable_v<Mint&, int>) ways_[0] = 1;
        else ways_[0] = Mint(1);
    }

    /// 値 `value` を1個追加する。
    void add(int value) {
        check_value(value);
        if (multiplicity_[value] == numeric_limits<int>::max())
            throw overflow_error("SubsetSumCounter: multiplicity exceeds int range");
        for (int sum = target_; sum >= value; --sum) ways_[sum] += ways_[sum - value];
        ++multiplicity_[value];
    }

    friend void kuma_checked_subset_sum_add(SubsetSumCounterStorage& counter, int value)
        requires (numeric_limits<Mint>::is_integer && !std::same_as<Mint, bool>) {
        counter.check_value(value);
        // Descending updates read only coefficients from before this insertion.
        for (int sum = counter.target_; sum >= value; --sum) {
            Mint next;
            if (__builtin_add_overflow(counter.ways_[sum], counter.ways_[sum - value], &next))
                throw overflow_error("subset_sum_counter: count does not fit the element type");
        }
        counter.add(value);
    }

    /// 値 `value` を1個削除する。
    void erase(int value) {
        check_value(value);
        if (multiplicity_[value] == 0)
            throw invalid_argument("SubsetSumCounter: cannot erase a value that is not present");
        for (int sum = value; sum <= target_; ++sum) ways_[sum] -= ways_[sum - value];
        --multiplicity_[value];
    }

    /// 和 `sum` を作る部分集合の通り数を返す。
    Mint count(int sum) const {
        if (sum < 0 || sum > target_)
            throw invalid_argument("SubsetSumCounter: sum must be in [0, target]");
        return ways_[sum];
    }

    /// 扱える最大の和を返す。
    int target() const { return target_; }
};

} // namespace ac_detail::dp
