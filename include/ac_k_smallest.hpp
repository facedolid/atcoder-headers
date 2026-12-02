#pragma once
// Library: https://github.com/facedolid/atcoder-headers

#include "ac_exact_sum.hpp"

template <class T = ll>
class KSmallestSum {
    static constexpr bool kuma_real = std::same_as<T, ac_detail::algorithm::KumaKSmallestReal>;
    using Sum = conditional_t<kuma_real, ac_detail::algorithm::ExactBinary64Sum, T>;
    size_t k_;
    multiset<T> small_, large_;
    Sum sum_{};

    // 全 small_ <= 全 large_ を保ったまま、small_ の個数だけを調整する。
    void rebalance() {
        while (small_.size() > k_) {
            auto it = std::prev(small_.end());
            sum_ -= *it;
            if constexpr (kuma_real) large_.insert(small_.extract(it));
            else {
                large_.insert(*it);
                small_.erase(it);
            }
        }
        while (small_.size() < k_ && !large_.empty()) {
            auto it = large_.begin();
            sum_ += *it;
            if constexpr (kuma_real) small_.insert(large_.extract(it));
            else {
                small_.insert(*it);
                large_.erase(it);
            }
        }
    }

public:
    /// 小さい方から選ぶ個数を `k>=0` に固定して空の集合を作る。
    explicit KSmallestSum(int k) : k_(static_cast<size_t>(k)) {
        if (k < 0) throw invalid_argument("KSmallestSum: k must be non-negative");
    }

    /// 重複を含めた全要素数を返す。
    size_t size() const { return small_.size() + large_.size(); }

    /// 小さい方から `min(k,size())` 個の和を返す。空集合と `k=0` は0。
    auto sum() const {
        if constexpr (kuma_real) return sum_.value();
        else return sum_;
    }

    /// 小さい方から `k` 番目の値。`k=0` または要素数不足なら nullopt。
    optional<T> kth() const {
        if (k_ == 0 || small_.size() < k_) return nullopt;
        return *small_.rbegin();
    }

    /// 値を1個追加する。重複・負数も扱う。
    void insert(const T& value) {
        if (!small_.empty() && !(*small_.rbegin() < value)) {
            small_.insert(value);
            sum_ += value;
        } else {
            large_.insert(value);
        }
        rebalance();
    }

    /// 等しい値を1個だけ削除して true。不在なら変更せず false。
    bool erase_one(const T& value) {
        auto it = small_.find(value);
        if (it != small_.end()) {
            sum_ -= *it;
            small_.erase(it);
        } else {
            it = large_.find(value);
            if (it == large_.end()) return false;
            large_.erase(it);
        }
        rebalance();
        return true;
    }
};

template<class T>
class CheckedKSmallestSumAs {
    static constexpr bool real = std::same_as<T, double>;
    using Key = conditional_t<real, ac_detail::algorithm::KumaKSmallestReal, i128>;
    KSmallestSum<Key> values_;

    static Key key(T value) {
        if constexpr (real) {
            if (!std::isfinite(value)) throw domain_error("k_smallest_sum: value must be finite");
            return Key{value};
        } else return value;
    }

    static int checked_count(ll count) {
        if (count < 0 || count > numeric_limits<int>::max())
            throw out_of_range("k_smallest_sum: k must be in [0, INT_MAX]");
        return static_cast<int>(count);
    }

public:
    explicit CheckedKSmallestSumAs(ll count) : values_(checked_count(count)) {}

    void insert(T value) {
        if (values_.size() == static_cast<unsigned long long>(numeric_limits<ll>::max()))
            throw length_error("k_smallest_sum: too many elements");
        values_.insert(key(value));
    }

    bool erase_one(T value) { return values_.erase_one(key(value)); }
    ll size() const { return static_cast<ll>(values_.size()); }

    T sum() const {
        if constexpr (real) return values_.sum();
        else {
            const i128 total = values_.sum();
            if (total < numeric_limits<T>::min() || total > numeric_limits<T>::max())
                throw overflow_error(std::same_as<T, int> ? "k_smallest_sum: sum does not fit in i32" :
                                                           "k_smallest_sum: sum does not fit in i64");
            return static_cast<T>(total);
        }
    }

    pair<bool, T> kth() const {
        const auto value = try_kth();
        return {value.has_value(), value.value_or(T{})};
    }

    optional<T> try_kth() const {
        const auto value = values_.kth();
        if (!value) return nullopt;
        if constexpr (real) return value->value;
        else return static_cast<T>(*value);
    }
};

using CheckedKSmallestSum = CheckedKSmallestSumAs<ll>;

namespace ac_detail::algorithm {
using ::CheckedKSmallestSumAs;
using ::CheckedKSmallestSum;
}
