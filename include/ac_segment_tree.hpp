#pragma once
// Library: https://github.com/facedolid/atcoder-headers

#include "ac.hpp"

namespace ac_detail::algorithm {
template<class T>
T checked_segment_sum(T a, T b) {
    T sum;
    if (__builtin_add_overflow(a, b, &sum))
        throw overflow_error("make_sum_segtree: sum does not fit the element type");
    return sum;
}

template<class T>
T checked_segment_gcd(T a, T b) {
    if constexpr (numeric_limits<T>::is_signed) {
        if (a < 0 || b < 0) throw invalid_argument("make_gcd_segtree: values must be nonnegative");
    }
    if constexpr (same_as<T, i128> || same_as<T, u128>) {
        while (b != 0) {
            const T remainder = a % b;
            a = b;
            b = remainder;
        }
        return a;
    } else {
        return std::gcd(a, b);
    }
}
}  // namespace ac_detail::algorithm

// @acf fn SegmentTree — (vector<T>, identity[, op]) -> SegmentTree<T> — 汎用の静的モノイド区間木

/// 結合演算で半開区間を集約し、1点更新する。
///
/// 引数 `n / values`: 非負の要素数の単位元配列、または初期配列。内部の2冪配列がintに収まるサイズ。
///
/// 引数 `identity`: 演算の両側の単位元。省略時は `T{}`。
///
/// 引数 `op`: 結合則を満たす二項演算。省略時は `Op{}（既定plus<T>）`。
///
/// 戻り値: `SegmentTree<T,Op>`。prod(l,r)は0-index半開区間の左からの集約、空区間はidentity。all_prod/get/setも利用可能。max_right/min_leftは条件を保つ端点を返します。
///
/// 注意: setは内部を変更しO(log n)。構築時間/メモリO(n)、prod/端点探索O(log n)、get/all_prodはO(1)（演算費用は別）。callbackは副作用なく安定した判定、identityでtrue、区間を伸ばすとtrue→falseの単調性が必要です。内部の2冪配列の要素数がintに収まらないサイズは、配列確保前にlength_errorを送出します。
///
/// 呼び分け: max_right(left,pred) / min_left(right,pred)。範囲とidentityの条件はassert、結合則や単調性は自動検証しません。
template <class T, class Op = plus<T>>
class SegmentTree {
    int n_ = 0, size_ = 1;
    T identity_;
    Op op_;
    vector<T> data_;

    static int checked_count(size_t n) {
        if (n > static_cast<size_t>(numeric_limits<int>::max()))
            throw length_error("SegmentTree: size is too large for int indexing");
        return static_cast<int>(n);
    }

    /// 指定済みの単位元で内部配列を初期化する。
    void init(int n) {
        assert(n >= 0);
        n_ = n;
        size_ = 1;
        while (size_ < n_) {
            if (size_ > numeric_limits<int>::max() / 4)
                throw length_error("SegmentTree: size is too large for int indexing");
            size_ <<= 1;
        }
        data_.assign(2 * size_, identity_);
    }

public:
    /// 要素数0の木を作る。TとOpがデフォルト構築できる場合のみ利用可能。
    SegmentTree() requires (is_default_constructible_v<T> && is_default_constructible_v<Op>)
        : SegmentTree(0, T{}, Op{}) {}

    /// n要素を単位元で初期化する。通常の初期値と単位元を混同しないこと。
    explicit SegmentTree(int n, T identity = T{}, Op op = Op{})
        : identity_(std::move(identity)), op_(std::move(op)) {
        init(n);
    }
    /// 配列をコピーして構築する。単位元と演算を渡せば非default構築型・capture付きラムダも使える。
    explicit SegmentTree(const vector<T>& values, T identity = T{}, Op op = Op{})
        : identity_(std::move(identity)), op_(std::move(op)) {
        init(checked_count(values.size()));
        for (int i = 0; i < n_; ++i) data_[size_ + i] = values[i];
        for (int i = size_ - 1; i > 0; --i)
            data_[i] = op_(data_[i << 1], data_[i << 1 | 1]);
    }

    /// 元配列の要素数を返す。
    int size() const { return n_; }

    /// 添字 `index` の値を更新する。
    void set(int index, const T& value) {
        assert(0 <= index && index < n_);
        index += size_;
        data_[index] = value;
        while (index >>= 1)
            data_[index] = op_(data_[index << 1], data_[index << 1 | 1]);
    }

    void set_checked(int index, T value)
        requires (((same_as<T, int> || same_as<T, ll>) && same_as<Op, T (*)(T, T)>)
                  || (same_as<Op, std::function<T(T, T)>> && std::is_nothrow_move_assignable_v<T>)) {
        assert(0 <= index && index < n_);
        if constexpr (same_as<T, int> || same_as<T, ll> || same_as<T, i128>) {
            using Pointer = T (*)(T, T);
            Pointer pointer;
            if constexpr (same_as<Op, Pointer>) pointer = op_;
            else {
                const auto* stored = op_.template target<Pointer>();
                pointer = stored ? *stored : nullptr;
            }
            if (pointer == &ac_detail::algorithm::checked_segment_gcd<T> && value < 0)
                throw invalid_argument("make_gcd_segtree: values must be nonnegative");
            if constexpr (!same_as<T, i128>) {
                if (pointer && pointer != &ac_detail::algorithm::checked_segment_sum<T>) {
                    set(index, value);
                    return;
                }
            }
        }
        // Calculate all new sums before publishing the leaf or any ancestor.
        array<T, numeric_limits<int>::digits> sums;
        const int leaf = index + size_;
        int levels = 0;
        sums[levels++] = value;
        for (int node = leaf; node > 1; node >>= 1) {
            value = node & 1 ? op_(data_[node - 1], value) : op_(value, data_[node + 1]);
            sums[levels++] = value;
        }
        int node = leaf;
        for (int level = 0; level < levels; ++level, node >>= 1)
            data_[node] = std::move(sums[level]);
    }

    /// 添字 `index` の値を返す。
    T get(int index) const {
        assert(0 <= index && index < n_);
        return data_[size_ + index];
    }

    /// 半開区間 `[left,right)` を演算 `op` で畳み込む。
    T prod(int left, int right) const {
        assert(0 <= left && left <= right && right <= n_);
        T left_result = identity_, right_result = identity_;
        left += size_;
        right += size_;
        while (left < right) {
            if (left & 1) left_result = op_(left_result, data_[left++]);
            if (right & 1) right_result = op_(data_[--right], right_result);
            left >>= 1;
            right >>= 1;
        }
        return op_(left_result, right_result);
    }

    /// 全要素を演算 `op` で畳み込む。
    T all_prod() const { return data_[1]; }

    /// `predicate` を保つ最長の左からの半開区間の右端を返す。
    template <class F>
    int max_right(int left, F predicate) const {
        assert(0 <= left && left <= n_ && predicate(identity_));
        if (left == n_) return n_;
        left += size_;
        T accumulated = identity_;
        do {
            while ((left & 1) == 0) left >>= 1;
            if (!predicate(op_(accumulated, data_[left]))) {
                while (left < size_) {
                    left <<= 1;
                    T candidate = op_(accumulated, data_[left]);
                    if (predicate(candidate)) {
                        accumulated = std::move(candidate);
                        ++left;
                    }
                }
                return left - size_;
            }
            accumulated = op_(accumulated, data_[left]);
            ++left;
        } while ((left & -left) != left);
        return n_;
    }

    /// `predicate` を保つ最長の右からの半開区間の左端を返す。
    template <class F>
    int min_left(int right, F predicate) const {
        assert(0 <= right && right <= n_ && predicate(identity_));
        if (right == 0) return 0;
        right += size_;
        T accumulated = identity_;
        do {
            --right;
            while (right > 1 && (right & 1)) right >>= 1;
            if (!predicate(op_(data_[right], accumulated))) {
                while (right < size_) {
                    right = right * 2 + 1;
                    T candidate = op_(data_[right], accumulated);
                    if (predicate(candidate)) {
                        accumulated = std::move(candidate);
                        --right;
                    }
                }
                return right + 1 - size_;
            }
            accumulated = op_(data_[right], accumulated);
        } while ((right & -right) != right);
        return 0;
    }
};
