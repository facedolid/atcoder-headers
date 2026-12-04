#pragma once
// Library: https://github.com/facedolid/atcoder-headers

// Opt-in advanced data structures. No dependency on other ac headers.
// Algorithmic choices informed by qandori/cp-library (CC0).
#include <algorithm>
#include <bit>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <iterator>
#include <limits>
#include <map>
#include <optional>
#include <stdexcept>
#include <type_traits>
#include <utility>
#include <vector>

// @acf fn DisjointSparseTable — (vector<T>, identity[, op]) -> DisjointSparseTable<T,Op> — 更新なしの一般区間集約
/// 結合的な演算で、更新のない配列の半開区間[l,r)を集約します。
/// 引数valuesは初期配列、identityは両側単位元、opは順序を保つ二項演算です。
/// prod(l,r)は区間の集約値を返し、空区間ではidentityを返します。queryはprodと同じです。
/// build(values)で配列を再構築できます。元配列は変更しません。点更新はできません。
/// 構築時間・空間O(N log N)、問い合わせO(1)回の演算。演算・要素コピーの費用は別です。
/// 0<=l<=r<=size()が必要です。結合則・単位元の条件は自動検証しません。
template <class T, class Op = std::plus<T>>
class DisjointSparseTable {
    int n_ = 0;
    T identity_;
    Op op_;
    std::vector<T> values_;
    std::vector<std::vector<T>> table_;

public:
    DisjointSparseTable()
        requires (std::is_default_constructible_v<T> && std::is_default_constructible_v<Op>)
        : identity_{}, op_{} {}

    explicit DisjointSparseTable(const std::vector<T>& values, T identity = T{}, Op op = Op{})
        : identity_(std::move(identity)), op_(std::move(op)) { build(values); }

    void build(const std::vector<T>& values) {
        if (values.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()))
            throw std::length_error("DisjointSparseTable: size exceeds int");
        const std::size_t n = values.size();
        std::vector<T> next_values(values);
        std::vector<std::vector<T>> next_table;
        if (n > 1) next_table.reserve(std::bit_width(static_cast<unsigned>(n - 1)));
        for (std::size_t half = 1; half < n; half <<= 1) {
            next_table.push_back(values);
            auto& row = next_table.back();
            const std::size_t block = half << 1;
            for (std::size_t start = 0; start < n; start += block) {
                const std::size_t mid = std::min(start + half, n);
                const std::size_t end = std::min(start + block, n);
                if (mid == end) continue;
                for (std::size_t i = mid - 1; i > start; --i)
                    row[i - 1] = op_(values[i - 1], row[i]);
                for (std::size_t i = mid + 1; i < end; ++i)
                    row[i] = op_(row[i - 1], values[i]);
            }
        }
        values_.swap(next_values);
        table_.swap(next_table);
        n_ = static_cast<int>(n);
    }

    int size() const { return n_; }
    bool empty() const { return n_ == 0; }
    T get(int i) const {
        assert(0 <= i && i < n_);
        return values_[i];
    }
    T prod(int l, int r) const {
        assert(0 <= l && l <= r && r <= n_);
        if (l == r) return identity_;
        if (r - l == 1) return values_[l];
        const unsigned level = std::bit_width(static_cast<unsigned>(l ^ (r - 1))) - 1;
        return op_(table_[level][l], table_[level][r - 1]);
    }
    T query(int l, int r) const { return prod(l, r); }
    T all_prod() const { return prod(0, n_); }
};

// @acf fn SlidingWindowAggregation — (identity[, op]) -> SlidingWindowAggregation<T,Op> — キュー全体のモノイド集約
/// 末尾へ追加し先頭から削除する列について、順番どおりの集約値を保持します。
/// push_back(x)、pop_front()は償却O(1)、prod()・front()・back()はO(1)回の操作です。
/// opは結合則を満たし、identityは両側単位元である必要があります。非可換演算にも対応します。
/// 空のprod()はidentityです。空のfront/back/pop_frontは呼び出せません。
/// Tのコピー・移動・演算コストは別です。push_backなどは列を変更します。
template <class T, class Op = std::plus<T>>
class SlidingWindowAggregation {
    template<class Value, class Operation> friend class CheckedSlidingWindowAggregation;
    struct Entry {
        T value;
        T product;
    };
    T identity_;
    Op op_;
    std::vector<Entry> front_, back_;

    void transfer() {
        while (!back_.empty()) {
            T value = std::move(back_.back().value);
            back_.pop_back();
            T product = front_.empty() ? value : op_(value, front_.back().product);
            front_.push_back({std::move(value), std::move(product)});
        }
    }

public:
    SlidingWindowAggregation()
        requires (std::is_default_constructible_v<T> && std::is_default_constructible_v<Op>)
        : identity_{}, op_{} {}

    explicit SlidingWindowAggregation(T identity, Op op = Op{})
        : identity_(std::move(identity)), op_(std::move(op)) {}

    explicit SlidingWindowAggregation(const std::vector<T>& values, T identity = T{}, Op op = Op{})
        : identity_(std::move(identity)), op_(std::move(op)) {
        back_.reserve(values.size());
        for (const T& value : values) push_back(value);
    }

    std::size_t size() const { return front_.size() + back_.size(); }
    bool empty() const { return front_.empty() && back_.empty(); }
    void clear() { front_.clear(); back_.clear(); }
    void reserve(std::size_t n) { front_.reserve(n); back_.reserve(n); }

    void push_back(T value) {
        T product = back_.empty() ? value : op_(back_.back().product, value);
        back_.push_back({std::move(value), std::move(product)});
    }
    void pop_front() {
        assert(!empty());
        if (front_.empty()) transfer();
        front_.pop_back();
    }
    const T& front() const {
        assert(!empty());
        return front_.empty() ? back_.front().value : front_.back().value;
    }
    const T& back() const {
        assert(!empty());
        return back_.empty() ? front_.front().value : back_.back().value;
    }
    T prod() const {
        if (front_.empty() && back_.empty()) return identity_;
        if (front_.empty()) return back_.back().product;
        if (back_.empty()) return front_.back().product;
        return op_(front_.back().product, back_.back().product);
    }
};

template<class T, class Op>
class CheckedSlidingWindowAggregation {
    using Queue = SlidingWindowAggregation<T, Op>;
    Queue queue_;

    void require_nonempty() const {
        if (queue_.empty()) throw std::out_of_range("sliding_window_aggregation: queue is empty");
    }

public:
    CheckedSlidingWindowAggregation(const std::vector<T>& values, T identity, Op op)
        : queue_(values, std::move(identity), std::move(op)) {}

    static std::size_t initial_capacity() { return std::vector<typename Queue::Entry>{}.max_size(); }

    long long size() const {
        if (queue_.size() > static_cast<unsigned long long>(std::numeric_limits<long long>::max()))
            throw std::overflow_error("sliding_window_aggregation: size does not fit in i64");
        return static_cast<long long>(queue_.size());
    }

    bool empty() const { return queue_.empty(); }
    void clear() { queue_.clear(); }
    T prod() const { return queue_.prod(); }

    void reserve(long long capacity) {
        reserve_wide(capacity);
    }

    template<class I>
    requires (std::numeric_limits<I>::is_integer && !std::is_same_v<I, bool>)
    void reserve_wide(I capacity) {
        bool valid = true;
        if constexpr (std::numeric_limits<I>::is_signed) valid = capacity >= 0;
        if constexpr (std::numeric_limits<I>::digits > std::numeric_limits<std::size_t>::digits)
            valid = valid && capacity <= static_cast<I>(std::numeric_limits<std::size_t>::max());
        if (!valid)
            throw std::out_of_range("sliding_window_aggregation: invalid capacity");
        queue_.reserve(static_cast<std::size_t>(capacity));
    }

    void push_back(T value) { queue_.push_back(std::move(value)); }

    void pop_front() {
        require_nonempty();
        if (!queue_.front_.empty()) {
            queue_.pop_front();
            return;
        }
        std::vector<typename Queue::Entry> next;
        next.reserve(queue_.back_.size() - 1);
        for (std::size_t index = queue_.back_.size(); index > 1; --index) {
            const auto& value = queue_.back_[index - 1].value;
            T product = next.empty() ? value : queue_.op_(value, next.back().product);
            next.push_back({value, std::move(product)});
        }
        queue_.front_.swap(next);
        queue_.back_.clear();
    }

    T front() const {
        require_nonempty();
        return queue_.front();
    }

    T back() const {
        require_nonempty();
        return queue_.back();
    }
};

namespace ac_detail::algorithm {
#ifdef __SIZEOF_INT128__
using IntervalSetWideSize = unsigned __int128;
#else
using IntervalSetWideSize = std::uint64_t;
#endif
}

// @acf fn IntervalSet — () -> IntervalSet<T> — 半開区間の集合・mex・次/前の整数
/// 整数集合を交わらない半開区間[l,r)として管理します。隣接区間は自動で結合します。
/// insert(l,r)、erase(l,r)は実際に増減した整数の個数を返します。
/// contains(x)・mex(x)・next(x)・prev(x)は区間数Kに対してO(log K)です。
/// 座標Tはbool以外の64bit以下の整数型、または128bit整数型です。区間はl<=r、空区間は変更なしです。
/// Tの最大値は右端や検索位置には使えますが、集合の要素としては格納できません。
/// insert/eraseはO(log K + M log K)、Mは操作で触れる区間数です。
/// sizeの戻り値は64bit以下の座標ではuint64_t、128bit座標では符号なし128bitです。next/prevの不在はnulloptです。
template <class T = long long>
class IntervalSet {
    template<class, class> friend class CheckedIntervalSetAs;
    using WideSize = ac_detail::algorithm::IntervalSetWideSize;
    static_assert(std::numeric_limits<T>::is_integer && !std::is_same_v<T, bool> && sizeof(T) <= sizeof(WideSize),
                  "IntervalSet<T> requires a supported integer type");
    static constexpr bool wide_coordinates = sizeof(T) > sizeof(std::uint64_t);

public:
    using size_type = std::conditional_t<wide_coordinates, WideSize, std::uint64_t>;
    using const_iterator = typename std::map<T, T>::const_iterator;

private:
    std::map<T, T> intervals_;
    size_type count_ = 0;

    static size_type length(T l, T r) {
        if constexpr (wide_coordinates) {
            return static_cast<size_type>(r) - static_cast<size_type>(l);
        } else {
            using U = std::make_unsigned_t<T>;
            return static_cast<U>(static_cast<U>(r) - static_cast<U>(l));
        }
    }

public:
    bool empty() const { return intervals_.empty(); }
    size_type size() const { return count_; }
    std::size_t interval_count() const { return intervals_.size(); }
    const_iterator begin() const { return intervals_.begin(); }
    const_iterator end() const { return intervals_.end(); }
    void clear() { intervals_.clear(); count_ = 0; }

    size_type insert(T l, T r) {
        if (r < l) throw std::invalid_argument("IntervalSet: l must not exceed r");
        if (l == r) return 0;
        auto it = intervals_.lower_bound(l);
        if (it != intervals_.begin() && std::prev(it)->second >= l) --it;
        T left = l, right = r;
        size_type covered = 0;
        while (it != intervals_.end() && it->first <= right) {
            left = std::min(left, it->first);
            right = std::max(right, it->second);
            covered += length(it->first, it->second);
            it = intervals_.erase(it);
        }
        const auto added = length(left, right) - covered;
        intervals_.emplace_hint(it, left, right);
        count_ += added;
        return added;
    }

    size_type erase(T l, T r) {
        if (r < l) throw std::invalid_argument("IntervalSet: l must not exceed r");
        if (l == r) return 0;
        auto it = intervals_.upper_bound(l);
        if (it != intervals_.begin()) --it;
        size_type removed = 0;
        while (it != intervals_.end() && it->first < r) {
            const T a = it->first, b = it->second;
            if (b <= l) { ++it; continue; }
            removed += length(std::max(a, l), std::min(b, r));
            if (a < l && r < b) {
                it->second = l;
                intervals_.emplace(r, b);
                break;
            }
            if (a < l) {
                it->second = l;
                ++it;
                continue;
            }
            if (r < b) {
                it = intervals_.erase(it);
                intervals_.emplace_hint(it, r, b);
                break;
            }
            it = intervals_.erase(it);
        }
        count_ -= removed;
        return removed;
    }

    bool contains(T x) const {
        auto it = intervals_.upper_bound(x);
        return it != intervals_.begin() && x < std::prev(it)->second;
    }
    bool contains(T l, T r) const {
        if (r < l) throw std::invalid_argument("IntervalSet: l must not exceed r");
        if (l == r) return true;
        auto it = intervals_.upper_bound(l);
        return it != intervals_.begin() && std::prev(it)->second >= r;
    }
    bool intersects(T l, T r) const {
        if (r < l) throw std::invalid_argument("IntervalSet: l must not exceed r");
        if (l == r) return false;
        auto it = intervals_.lower_bound(l);
        if (it != intervals_.begin() && std::prev(it)->second > l) return true;
        return it != intervals_.end() && it->first < r;
    }
    T mex(T x = T{}) const {
        auto it = intervals_.upper_bound(x);
        return it != intervals_.begin() && x < std::prev(it)->second ? std::prev(it)->second : x;
    }
    std::optional<T> next(T x) const {
        auto it = intervals_.upper_bound(x);
        if (it != intervals_.begin() && x < std::prev(it)->second) return x;
        it = intervals_.lower_bound(x);
        if (it == intervals_.end()) return std::nullopt;
        return it->first;
    }
    std::optional<T> prev(T x) const {
        auto it = intervals_.upper_bound(x);
        if (it == intervals_.begin()) return std::nullopt;
        --it;
        return x < it->second ? x : static_cast<T>(it->second - 1);
    }
};

namespace ac_detail::algorithm {
template<class T, class Wide>
requires (std::numeric_limits<T>::is_integer && std::numeric_limits<Wide>::is_integer)
T checked_interval_endpoint(Wide endpoint) {
    if constexpr (std::numeric_limits<Wide>::is_signed) {
        if (endpoint < 0) {
            if constexpr (!std::numeric_limits<T>::is_signed) {
                throw std::out_of_range("interval_set: endpoint does not fit the coordinate type");
            } else if constexpr (std::numeric_limits<Wide>::digits > std::numeric_limits<T>::digits) {
                if (endpoint < static_cast<Wide>(std::numeric_limits<T>::lowest()))
                    throw std::out_of_range("interval_set: endpoint does not fit the coordinate type");
            }
            return static_cast<T>(endpoint);
        }
    }
    if constexpr (std::numeric_limits<Wide>::digits > std::numeric_limits<T>::digits) {
        if (endpoint > static_cast<Wide>(std::numeric_limits<T>::max()))
            throw std::out_of_range("interval_set: endpoint does not fit the coordinate type");
    }
    return static_cast<T>(endpoint);
}
}

template<class T, class Count = long long>
class CheckedIntervalSetAs {
    static_assert(std::is_same_v<Count, long long> || std::is_same_v<Count, unsigned long long>
                  || std::is_same_v<Count, ac_detail::algorithm::IntervalSetWideSize>);
    using Size = typename IntervalSet<T>::size_type;
    IntervalSet<T> values_;

    void require_room(T left, T right) const {
        auto added = values_.length(left, right);
        const auto room = static_cast<Size>(std::numeric_limits<Count>::max()) - values_.size();
        if (added > room) {
            const auto& intervals = values_.intervals_;
            auto item = intervals.lower_bound(left);
            if (item != intervals.begin() && std::prev(item)->second > left) --item;
            for (; item != intervals.end() && item->first < right; ++item) {
                const auto overlap_left = std::max(left, item->first);
                const auto overlap_right = std::min(right, item->second);
                if (overlap_left < overlap_right) added -= values_.length(overlap_left, overlap_right);
            }
            if (added > room) throw std::overflow_error(std::is_same_v<Count, long long>
                ? "interval_set: size does not fit in i64" : "interval_set: size does not fit in u64");
        }
    }

public:
    Count insert(T left, T right) {
        if (right < left) throw std::invalid_argument("interval_set: left must not exceed right");
        if constexpr (std::numeric_limits<Count>::digits < std::numeric_limits<Size>::digits) require_room(left, right);
        return static_cast<Count>(values_.insert(left, right));
    }

    Count erase(T left, T right) {
        return static_cast<Count>(values_.erase(left, right));
    }

    void clear() { values_.clear(); }
    bool empty() const { return values_.empty(); }
    Count size() const { return static_cast<Count>(values_.size()); }
    Count interval_count() const { return static_cast<Count>(values_.interval_count()); }
    bool contains(T value) const { return values_.contains(value); }
    bool contains(T left, T right) const { return values_.contains(left, right); }
    bool intersects(T left, T right) const { return values_.intersects(left, right); }
    T mex(T value = T{}) const { return values_.mex(value); }

    std::pair<bool, T> next(T value) const {
        const auto found = try_next(value);
        return {found.has_value(), found.value_or(0)};
    }

    std::pair<bool, T> prev(T value) const {
        const auto found = try_prev(value);
        return {found.has_value(), found.value_or(0)};
    }

    std::optional<T> try_next(T value) const { return values_.next(value); }
    std::optional<T> try_prev(T value) const { return values_.prev(value); }

    std::vector<std::pair<T, T>> intervals() const {
        return {values_.begin(), values_.end()};
    }
    const IntervalSet<T>& interval_view() const { return values_; }
};

using CheckedIntervalSet = CheckedIntervalSetAs<long long>;
