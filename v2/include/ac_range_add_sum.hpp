#pragma once
// Library: https://github.com/facedolid/atcoder-headers

// Shared ACL range-add tree and checked range-sum interface.
#include "ac.hpp"
#ifdef AC_HAS_ACL
namespace ac_detail::algorithm {
// Mode: 0 = 和、1 = 最小、2 = 最大。空ノードには加算しない。
template <class T, int Mode>
class range_add_tree {
    struct node { T value; int len; };
    static T identity() {
        if constexpr (Mode == 0) return T{};
        if constexpr (Mode == 1) return numeric_limits<T>::max();
        return numeric_limits<T>::lowest();
    }
    static node op(node a, node b) {
        if (a.len == 0) return b;
        if (b.len == 0) return a;
        if constexpr (Mode == 0) return {a.value + b.value, a.len + b.len};
        if constexpr (Mode == 1) return {std::min(a.value, b.value), a.len + b.len};
        return {std::max(a.value, b.value), a.len + b.len};
    }
    static node e() { return {identity(), 0}; }
    static node mapping(T delta, node x) {
        if (x.len == 0) return x;
        if constexpr (Mode == 0) {
            if constexpr (requires { delta.scaled(x.len); }) x.value += delta.scaled(x.len);
            else x.value += delta * static_cast<T>(x.len);
        }
        else x.value += delta;
        return x;
    }
    static T composition(T f, T g) { return f + g; }
    static T id() { return T{}; }
    static vector<node> initial(const vector<T>& values) {
        assert(values.size() <= static_cast<size_t>(numeric_limits<int>::max()));
        vector<node> result;
        result.reserve(values.size());
        for (T x : values) result.push_back({x, 1});
        return result;
    }
    atcoder::lazy_segtree<node, op, e, T, mapping, composition, id> tree_;
    int size_;
public:
    /// 配列をコピーして構築する。元の配列は変更しない。O(n)。
    explicit range_add_tree(const vector<T>& values)
        : tree_(initial(values)), size_(static_cast<int>(values.size())) {}
    /// 管理する要素数を返す。O(1)。
    int size() const { return size_; }
    /// 添字iの値をxに上書きする。0 <= i < size()。O(log n)。
    void set(int i, T x) { tree_.set(i, {x, 1}); }
    /// 添字iの現在値を返す。0 <= i < size()。O(log n)。
    T get(int i) { return tree_.get(i).value; }
    /// 半開区間[l,r)を集約する。0 <= l <= r <= size()。O(log n)。
    /// 空区間は和なら0、最小ならTの最大値、最大ならTの最小値。
    T prod(int l, int r) { return tree_.prod(l, r).value; }
    /// 全体の集約値を返す。空配列の結果はprod(0,0)と同じ。O(1)。
    T all_prod() { return tree_.all_prod().value; }
    /// 半開区間[l,r)の各要素にdeltaを足す。空区間は何もしない。
    /// 0 <= l <= r <= size()。負のdeltaで減算できる。O(log n)。
    void apply(int l, int r, T delta) { tree_.apply(l, r, delta); }
};
} // namespace ac_detail::algorithm

// Checked i64 interface over ACL's range-add/range-sum preset.
namespace ac_detail {
class RangeAddRangeSum {
    using Wide = __int128;
    using Tree = ac_detail::algorithm::range_add_tree<Wide, 0>;
    // ACL stores 2 * bit_ceil(n) in int.
    static constexpr int max_size = 1 << 29;
    // Every stored sum or delta * len has magnitude at most 2^(96+29).
    // Reserve 2^63 for the magnitude of any initial i64 element.
    static constexpr Wide max_update_budget = (Wide{1} << 96) - (Wide{1} << 63);
    mutable Tree tree_;
    Wide used_update_budget_ = 0;

    static int checked_size(long long n) {
        if (n < 0 || n > max_size) throw std::length_error("range_add_range_sum: invalid size");
        return static_cast<int>(n);
    }
    template <class T>
    static vector<Wide> widen(const vector<T>& values) {
        if (values.size() > static_cast<size_t>(max_size))
            throw std::length_error("range_add_range_sum: invalid size");
        return vector<Wide>(values.begin(), values.end());
    }
    void check_interval(long long l, long long r) const {
        if (l < 0 || r < l || r > size())
            throw std::out_of_range("range_add_range_sum: invalid interval");
    }
    int checked_index(long long i) const {
        if (i < 0 || i >= size()) throw std::out_of_range("range_add_range_sum: invalid index");
        return static_cast<int>(i);
    }
public:
    explicit RangeAddRangeSum(long long n) : tree_(vector<Wide>(checked_size(n))) {}
    template <class T>
    requires (std::same_as<T, int> || std::same_as<T, long long>)
    explicit RangeAddRangeSum(const vector<T>& values) : tree_(widen(values)) {}

    int size() const { return tree_.size(); }
    long long get(long long i) const {
        const Wide value = tree_.get(checked_index(i));
        if (value < std::numeric_limits<long long>::min() || value > std::numeric_limits<long long>::max())
            throw std::overflow_error("range_add_range_sum: value does not fit i64");
        return static_cast<long long>(value);
    }
    void set(long long i, long long value) {
        const int index = checked_index(i);
        const Wide delta = static_cast<Wide>(value) - tree_.get(index);
        const Wide magnitude = delta < 0 ? -delta : delta;
        if (magnitude > max_update_budget - used_update_budget_)
            throw std::overflow_error("range_add_range_sum: cumulative update magnitude too large");
        used_update_budget_ += magnitude;
        tree_.apply(index, index + 1, delta);
    }
    long long all_prod() const { return sum(0, size()); }
    void add(long long l, long long r, long long delta) {
        check_interval(l, r);
        if (l == r) return;
        const Wide d = delta;
        const Wide cost = d < 0 ? -d : d;
        if (cost > max_update_budget - used_update_budget_)
            throw std::overflow_error("range_add_range_sum: cumulative addition magnitude too large");
        used_update_budget_ += cost;
        tree_.apply(static_cast<int>(l), static_cast<int>(r), d);
    }
    long long sum(long long l, long long r) const {
        check_interval(l, r);
        const Wide value = tree_.prod(static_cast<int>(l), static_cast<int>(r));
        if (value < std::numeric_limits<long long>::min() || value > std::numeric_limits<long long>::max())
            throw std::overflow_error("range_add_range_sum: sum does not fit i64");
        return static_cast<long long>(value);
    }
};
}
#endif
