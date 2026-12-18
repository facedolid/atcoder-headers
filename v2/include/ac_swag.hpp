#pragma once
// Library: https://github.com/facedolid/atcoder-headers

// Sliding-window aggregation. No dependency on other ac headers.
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
