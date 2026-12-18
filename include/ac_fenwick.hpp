#pragma once
// Library: https://github.com/facedolid/atcoder-headers

#include "ac.hpp"

// @acf fn Fenwick — (int n) -> Fenwick<T> — 0-indexの一点加算・半開区間和

/// 更新される配列の区間和を保持する型です。add(i,x) で一点に加算し、sum(l,r) で [l,r) の総和を求めます。頻度表や更新のある累積和に使います。
///
/// 引数 `n / values`: 初期要素数 n>=0（全要素 T{}）、または初期配列。T は加算・減算を扱える型。
///
/// 戻り値: 構築される`Fenwick<T>`。`sum(right)`は`[0,right)`の和、`sum(left,right)`は`[left,right)`の和を`T`型で返す。空区間は`T{}`。`get(i)`は現在値。`lower_bound_prefix(target)`は累積値が`target`以上になる最初の要素の添字で、該当なしは`size()`、`target<=T{}`は0。
///
/// 注意: add / set は内部の配列集計を更新します。添字は 0-indexed。add/get/set は 0<=i<size()、sum は 0<=left<=right<=size()。lower_bound_prefix には非負の要素を登録して使います。初期配列はコピーして集計するため、元配列の変更とは同期しません。n=INT_MAXは内部添字の上限を超えるため、配列確保前にlength_errorを送出します。
///
/// 呼び分け: `Fenwick<T>`() は要素0、`Fenwick<T>`(n) は零初期化、`Fenwick<T>`(values) は配列から構築。sum(right) と sum(left,right) はどちらも右端を含みません。
template <class T>
class Fenwick {
    int n_ = 0;
    vector<T> bit_;

public:
    /// 要素数0のFenwick木を作る。
    Fenwick() = default;

    /// 要素数 `n` のFenwick木を構築する。
    explicit Fenwick(int n) : n_(n) {
        assert(n >= 0);
        if (n == numeric_limits<int>::max())
            throw length_error("Fenwick: size is too large for int indexing");
        bit_.assign(static_cast<size_t>(n) + 1, T{});
    }
    /// 初期配列 `values` の各値を登録したFenwick木を構築する。
    explicit Fenwick(const vector<T>& values) : Fenwick(sz(values)) {
        for (int i = 0; i < n_; ++i) add(i, values[i]);
    }

    /// 要素数を返す。
    int size() const { return n_; }

    /// 添字 `index` に `value` を加算する。
    void add(int index, const T& value) {
        assert(0 <= index && index < n_);
        for (unsigned i = static_cast<unsigned>(index) + 1;
             i <= static_cast<unsigned>(n_); i += i & -i) bit_[i] += value;
    }

    /// 半開区間 `[0,right)` の総和を返す。
    T sum(int right) const {
        assert(0 <= right && right <= n_);
        T result{};
        for (int i = right; i > 0; i -= i & -i) result += bit_[i];
        return result;
    }

    /// 半開区間 `[left,right)` の総和を返す。
    T sum(int left, int right) const {
        assert(0 <= left && left <= right && right <= n_);
        return sum(right) - sum(left);
    }

    /// 添字 `index` の現在値を返す。
    T get(int index) const {
        assert(0 <= index && index < n_);
        return sum(index, index + 1);
    }

    /// 添字 `index` の値を `value` に置き換える。
    void set(int index, const T& value) { add(index, value - get(index)); }

    /// 全要素の総和を返す。
    T total() const { return sum(n_); }

    // 非負値を登録したとき、prefix sum が target 以上になる最小の添字。
    // 存在しなければ size()、target<=0 なら 0 を返す。
    /// prefix sumが `target` 以上になる最小の境界を返す。
    int lower_bound_prefix(const T& target) const {
        if (!(T{} < target)) return 0;
        int index = 0;
        T accumulated{};
        int step = 1;
        while (step <= n_ / 2) step <<= 1;
        for (; step > 0; step >>= 1) {
            int next = index + step;
            if (next <= n_ && accumulated + bit_[next] < target) {
                index = next;
                accumulated += bit_[next];
            }
        }
        return index;
    }
};

namespace ac_detail::algorithm {
template<class T>
struct FenwickIndexProduct {
    static decltype(auto) multiply(auto&& value, int width) {
        return std::forward<decltype(value)>(value) * static_cast<T>(width);
    }
};
}

// @acf fn RangeFenwick — (int n) -> RangeFenwick<T> — 0-indexの半開区間加算・区間和

/// 半開区間加算と区間和をオンラインで管理する。
///
/// 引数 `n / values`: 非負の要素数の零配列、または初期配列。サイズはintに収まること。
///
/// 戻り値: `RangeFenwick<T>`。add(l,r,x)とsum(l,r)は0-index半開区間、sum(r)は[0,r)。get/setは1要素、totalは全体和。空区間の和は0。
///
/// 注意: add/setは内部を更新、時間O(log n)。サイズ構築O(n)、配列構築O(n log n)、メモリO(n)。Tの加減算・添字との積を中間値まで表せること。範囲はassert。n=INT_MAXは内部Fenwickの添字上限を超えるため、配列確保前にlength_errorを送出します。
///
/// 呼び分け: RangeFenwickは上の引数順で呼び出します。
template <class T>
class RangeFenwick {
    int n_ = 0;
    Fenwick<T> slope_;
    Fenwick<T> intercept_;

    using IndexProduct = ac_detail::algorithm::FenwickIndexProduct<T>;

    /// 区間加算の差分イベントを登録する内部処理。
    void add_event(int index, const T& slope, const T& intercept) {
        if (index == n_) return;
        slope_.add(index, slope);
        intercept_.add(index, intercept);
    }

    /// `[0,right)` の総和を計算する内部処理。
    T prefix_sum(int right) const {
        return IndexProduct::multiply(slope_.sum(right), right) + intercept_.sum(right);
    }

public:
    /// 要素数0のRangeFenwickを作る。
    RangeFenwick() = default;

    /// 要素数 `n` の区間加算Fenwick木を構築する。
    explicit RangeFenwick(int n) : n_(n), slope_(n), intercept_(n) {
        assert(n >= 0);
    }
    /// 初期配列 `values` を登録したRangeFenwickを構築する。
    explicit RangeFenwick(const vector<T>& values) : RangeFenwick(sz(values)) {
        for (int i = 0; i < n_; ++i) add(i, i + 1, values[i]);
    }

    /// 要素数を返す。
    int size() const { return n_; }

    /// 半開区間 `[left,right)` に `value` を加算する。
    void add(int left, int right, const T& value) {
        assert(0 <= left && left <= right && right <= n_);
        if (left == right) return;
        add_event(left, value, IndexProduct::multiply(-value, left));
        add_event(right, -value, IndexProduct::multiply(value, right));
    }

    /// 半開区間 `[0,right)` の総和を返す。
    T sum(int right) const {
        assert(0 <= right && right <= n_);
        return prefix_sum(right);
    }

    /// 半開区間 `[left,right)` の総和を返す。
    T sum(int left, int right) const {
        assert(0 <= left && left <= right && right <= n_);
        return sum(right) - sum(left);
    }

    /// 添字 `index` の現在値を返す。
    T get(int index) const {
        assert(0 <= index && index < n_);
        return sum(index, index + 1);
    }

    /// 添字 `index` の値を `value` に置き換える。
    void set(int index, const T& value) {
        assert(0 <= index && index < n_);
        add(index, index + 1, value - get(index));
    }

    /// 全要素の総和を返す。
    T total() const { return sum(n_); }
};

namespace ac_detail::algorithm {
inline void checked_fenwick_set(Fenwick<ll>& tree, int index, ll value) {
    const auto delta = ac_detail::checked_ll(static_cast<i128>(value) - tree.get(index), "fenwick set");
    tree.add(index, delta);
}

inline void checked_fenwick_set(RangeFenwick<ll>& tree, int index, ll value) {
    const i128 wide = static_cast<i128>(value) - tree.get(index);
    const auto delta = ac_detail::checked_ll(wide, "range_fenwick set");
    ac_detail::checked_ll(-wide, "range_fenwick set");
    ac_detail::checked_ll(-wide * index, "range_fenwick set");
    ac_detail::checked_ll(wide * (index + 1), "range_fenwick set");
    tree.add(index, index + 1, delta);
}

template<class T, bool Ranged>
class CheckedFenwickInteger {
    static_assert(is_same_v<T, int> || is_same_v<T, long long> ||
                  is_same_v<T, unsigned int> || is_same_v<T, unsigned long long>);
    std::conditional_t<Ranged, RangeFenwick<i128>, Fenwick<i128>> tree_;
    i128 update_magnitude_ = 0;

    static int checked_length(std::size_t size) {
        if (size >= static_cast<std::size_t>(numeric_limits<int>::max()))
            throw length_error("fenwick: size too large");
        return static_cast<int>(size);
    }

    static T narrow(i128 sum) {
        if (sum < static_cast<i128>(numeric_limits<T>::min()) || sum > static_cast<i128>(numeric_limits<T>::max())) {
            constexpr const char* type = is_same_v<T, int> ? "i32" :
                                         is_same_v<T, long long> ? "i64" :
                                         is_same_v<T, unsigned int> ? "u32" : "u64";
            throw overflow_error(string("fenwick: result does not fit in ") + type);
        }
        return static_cast<T>(sum);
    }

    void update(int left, int right, i128 delta) {
        if (left == right) return;
        const i128 magnitude = delta < 0 ? -delta : delta;
        // Each difference moment is bounded by the update magnitude times an
        // i32 index. This leaves room for the intermediate prefix arithmetic.
        constexpr i128 limit = i128{1} << (is_same_v<T, int> ? 94 : 95);
        if (magnitude > limit - update_magnitude_)
            throw overflow_error("fenwick: internal update magnitude exceeded");
        if constexpr (Ranged) tree_.add(left, right, delta);
        else tree_.add(left, delta);
        update_magnitude_ += magnitude;
    }

public:
    CheckedFenwickInteger() = default;
    explicit CheckedFenwickInteger(int size) : tree_(size) {}
    explicit CheckedFenwickInteger(const vector<T>& values) : tree_(checked_length(values.size())) {
        for (int i = 0; i < size(); ++i) update(i, i + 1, values[i]);
    }

    int size() const { return tree_.size(); }
    T get(int index) const { return narrow(tree_.get(index)); }
    T sum(int right) const { return narrow(tree_.sum(right)); }
    T sum(int left, int right) const { return narrow(tree_.sum(left, right)); }
    T total() const { return narrow(tree_.total()); }

    void add(int index, T delta) requires (!Ranged) { update(index, index + 1, delta); }
    void add(int left, int right, T delta) requires (Ranged) { update(left, right, delta); }
    void set(int index, T value) { update(index, index + 1, i128(value) - tree_.get(index)); }
    int lower_bound_prefix(T target) const requires (!Ranged) { return tree_.lower_bound_prefix(target); }
};

template<bool Ranged>
using CheckedFenwick32 = CheckedFenwickInteger<int, Ranged>;
}
