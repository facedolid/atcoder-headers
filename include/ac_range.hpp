#pragma once
// Library: https://github.com/facedolid/atcoder-headers

#include "ac.hpp"
#include "ac_coordinate_compressor.hpp"

#ifndef kuma_gen_coordinate_compressor_only
#include "ac_segment_tree.hpp"
#include "ac_fenwick.hpp"
#include "ac_ordered_subsequences.hpp"

#ifndef kuma_gen_ordered_subsequences_only
#include "ac_wavelet.hpp"
// @ac-acl-begin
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

template<int Mode>
class RangeAddRangeExtremum {
    static_assert(Mode == 1 || Mode == 2);
    using Wide = i128;
    using Tree = algorithm::range_add_tree<Wide, Mode>;
    static constexpr const char* operation = Mode == 1 ? "range_add_range_min" : "range_add_range_max";
    static constexpr int max_size = 1 << 29;
    static constexpr Wide max_update_budget = (Wide{1} << 96) - (Wide{1} << 63);
    mutable Tree tree_;
    Wide used_update_budget_ = 0;

    static int checked_size(ll n) {
        if (n < 0 || n > max_size) throw length_error(string(operation) + ": invalid size");
        return static_cast<int>(n);
    }
    template<class T>
    static vector<Wide> widen(const vector<T>& values) {
        if (values.size() > static_cast<size_t>(max_size)) throw length_error(string(operation) + ": invalid size");
        return vector<Wide>(values.begin(), values.end());
    }
    void check_interval(ll l, ll r) const {
        if (l < 0 || r < l || r > size()) throw out_of_range(string(operation) + ": invalid interval");
    }
    int index(ll i) const {
        if (i < 0 || i >= size()) throw out_of_range(string(operation) + ": invalid index");
        return static_cast<int>(i);
    }
    ll extremum(ll l, ll r) const {
        check_interval(l, r);
        if (l == r) throw out_of_range(string(operation) + ": empty interval");
        return checked_ll(tree_.prod(static_cast<int>(l), static_cast<int>(r)), operation);
    }

public:
    explicit RangeAddRangeExtremum(ll n) : tree_(vector<Wide>(checked_size(n))) {}
    template<class T>
        requires (same_as<T, int> || same_as<T, ll>)
    explicit RangeAddRangeExtremum(const vector<T>& values) : tree_(widen(values)) {}

    int size() const { return tree_.size(); }
    ll get(ll i) const { return checked_ll(tree_.get(index(i)), operation); }
    void set(ll i, ll value) { tree_.set(index(i), value); }
    ll min(ll l, ll r) const requires (Mode == 1) { return extremum(l, r); }
    ll max(ll l, ll r) const requires (Mode == 2) { return extremum(l, r); }
    ll all_prod() const {
        if (size() == 0) throw out_of_range(string(operation) + ": empty interval");
        return checked_ll(tree_.all_prod(), operation);
    }

    void add(ll l, ll r, ll delta) {
        check_interval(l, r);
        if (l == r) return;
        const Wide d = delta;
        const Wide cost = d < 0 ? -d : d;
        if (cost > max_update_budget - used_update_budget_)
            throw overflow_error(string(operation) + ": cumulative addition magnitude too large");
        used_update_budget_ += cost;
        tree_.apply(static_cast<int>(l), static_cast<int>(r), d);
    }
};
} // namespace ac_detail

// Checked i64 interface for assigning intervals and querying their minimum.
template<class T>
class RangeAssignRangeMinAs {
    using Cell = std::optional<T>;
    static constexpr int max_size = 1 << 29; // ACL stores 2 * bit_ceil(n) in int.

    static Cell combine(Cell a, Cell b) {
        if (!a) return b;
        if (!b) return a;
        return std::min(*a, *b);
    }
    static Cell empty() { return std::nullopt; }
    static Cell apply_assignment(Cell assignment, Cell current) {
        return assignment && current ? assignment : current;
    }
    static Cell newer_assignment(Cell newer, Cell older) {
        return newer ? newer : older;
    }
    using Tree = atcoder::lazy_segtree<Cell, combine, empty, Cell,
                                       apply_assignment, newer_assignment, empty>;
    int size_;
    mutable Tree tree_;

    static int checked_size(long long n) {
        if (n < 0 || n > max_size) throw std::length_error("range_assign_range_min: invalid size");
        return static_cast<int>(n);
    }
    static int checked_vector_size(std::size_t n) {
        if (n > static_cast<std::size_t>(max_size))
            throw std::length_error("range_assign_range_min: invalid size");
        return static_cast<int>(n);
    }
    template <class Input>
    static vector<Cell> initial(const vector<Input>& values) {
        return vector<Cell>(values.begin(), values.end());
    }
    void check_interval(long long l, long long r) const {
        if (l < 0 || r < l || r > size_)
            throw std::out_of_range("range_assign_range_min: invalid interval");
    }
public:
    explicit RangeAssignRangeMinAs(long long n)
        : size_(checked_size(n)), tree_(vector<Cell>(size_, T{})) {}
    template <class Input>
    requires (std::same_as<Input, T> || (std::same_as<T, long long> && std::same_as<Input, int>))
    explicit RangeAssignRangeMinAs(const vector<Input>& values)
        : size_(checked_vector_size(values.size())), tree_(initial(values)) {}

    int size() const { return size_; }
    void assign(long long l, long long r, T value) {
        check_interval(l, r);
        tree_.apply(static_cast<int>(l), static_cast<int>(r), value);
    }
    T min(long long l, long long r) const {
        check_interval(l, r);
        if (l == r) throw std::out_of_range("range_assign_range_min: empty interval");
        return *tree_.prod(static_cast<int>(l), static_cast<int>(r));
    }
};

class RangeAssignRangeMin : public RangeAssignRangeMinAs<long long> {
public:
    using RangeAssignRangeMinAs::RangeAssignRangeMinAs;

    int size() const { return RangeAssignRangeMinAs::size(); }
    void assign(long long l, long long r, long long value) { RangeAssignRangeMinAs::assign(l, r, value); }
    long long min(long long l, long long r) const { return RangeAssignRangeMinAs::min(l, r); }
};

// Checked results for interval assignment and sum.
template<class T>
class RangeAssignRangeSumAs {
    static constexpr bool wide_element = std::same_as<T, i128> || std::same_as<T, u128>;
    using Wide = std::conditional_t<wide_element, ac_detail::algorithm::ExactInt128Sum<T>, i128>;
    struct Cell {
        Wide sum;
        int len;
    };
    using Tag = std::optional<T>;

    static Cell combine(Cell a, Cell b) {
        a.sum += b.sum;
        a.len += b.len;
        return a;
    }
    static Cell empty() { return {Wide{}, 0}; }
    static Cell apply_assignment(Tag assignment, Cell current) {
        if (!assignment) return current;
        if constexpr (wide_element) current.sum = Wide::repeated(*assignment, static_cast<uint32_t>(current.len));
        else current.sum = static_cast<Wide>(*assignment) * current.len;
        return current;
    }
    static Tag newer_assignment(Tag newer, Tag older) { return newer ? newer : older; }
    static Tag no_assignment() { return std::nullopt; }
    using Tree = atcoder::lazy_segtree<Cell, combine, empty, Tag,
                                       apply_assignment, newer_assignment, no_assignment>;

    static constexpr int max_size = 1 << 29; // ACL stores 2 * bit_ceil(n) in int.
    int size_;
    // prod propagates pending tags without changing the represented array.
    mutable Tree tree_;

    static int checked_size(long long n) {
        if (n < 0 || n > max_size) throw std::length_error("range_assign_range_sum: invalid size");
        return static_cast<int>(n);
    }
    static int checked_vector_size(std::size_t n) {
        if (n > static_cast<std::size_t>(max_size))
            throw std::length_error("range_assign_range_sum: invalid size");
        return static_cast<int>(n);
    }
    template <class Input>
    static std::vector<Cell> initial(const std::vector<Input>& values) {
        std::vector<Cell> cells;
        cells.reserve(values.size());
        for (T value : values) cells.push_back({Wide(value), 1});
        return cells;
    }
    void check_interval(long long l, long long r) const {
        if (l < 0 || r < l || r > size_)
            throw std::out_of_range("range_assign_range_sum: invalid interval");
    }
public:
    explicit RangeAssignRangeSumAs(long long n)
        : size_(checked_size(n)), tree_(std::vector<Cell>(size_, Cell{Wide{}, 1})) {}
    template <class Input>
    requires (std::same_as<Input, T> || (std::same_as<T, long long> && std::same_as<Input, int>))
    explicit RangeAssignRangeSumAs(const std::vector<Input>& values)
        : size_(checked_vector_size(values.size())), tree_(initial(values)) {}

    int size() const { return size_; }
    void assign(long long l, long long r, T value) {
        check_interval(l, r);
        tree_.apply(static_cast<int>(l), static_cast<int>(r), value);
    }
    T sum(long long l, long long r) const {
        check_interval(l, r);
        const Wide result = tree_.prod(static_cast<int>(l), static_cast<int>(r)).sum;
        if constexpr (wide_element) {
            if constexpr (std::same_as<T, i128>) return result.value("range_assign_range_sum: sum does not fit i128");
            else return result.value("range_assign_range_sum: sum does not fit u128");
        } else {
            if (result < std::numeric_limits<T>::lowest() || result > std::numeric_limits<T>::max()) {
                if constexpr (std::same_as<T, unsigned int>) throw std::overflow_error("range_assign_range_sum: sum does not fit u32");
                else if constexpr (std::same_as<T, unsigned long long>) throw std::overflow_error("range_assign_range_sum: sum does not fit u64");
                else throw std::overflow_error("range_assign_range_sum: sum does not fit i64");
            }
            return static_cast<T>(result);
        }
    }
};

class RangeAssignRangeSum : public RangeAssignRangeSumAs<long long> {
public:
    using RangeAssignRangeSumAs::RangeAssignRangeSumAs;

    int size() const { return RangeAssignRangeSumAs::size(); }
    void assign(long long l, long long r, long long value) { RangeAssignRangeSumAs::assign(l, r, value); }
    long long sum(long long l, long long r) const { return RangeAssignRangeSumAs::sum(l, r); }
};

namespace ac_detail::algorithm {
template <class I>
concept lazy_segment_index = std::integral<I> && !std::same_as<I, bool>
                             && (sizeof(I) <= sizeof(long long));

template <class Predicate, class S>
concept lazy_segment_predicate = requires(Predicate& predicate, S value) {
    { predicate(std::move(value)) } -> std::same_as<bool>;
};

template <class S, class F, auto op, auto e, auto mapping, auto composition, auto id>
class checked_lazy_segment_tree {
    static constexpr int max_size = 1 << 29; // ACL stores 2 * bit_ceil(n) in int.
    int size_;
    mutable atcoder::lazy_segtree<S, op, e, F, mapping, composition, id> tree_;

    static int checked_size(std::size_t n) {
        if (n > static_cast<std::size_t>(max_size))
            throw std::length_error("lazy_segment_tree: too many elements");
        return static_cast<int>(n);
    }
    static int checked_length(long long length) {
        if (length < 0 || length > max_size)
            throw std::out_of_range("lazy_segment_tree: invalid length");
        return static_cast<int>(length);
    }
    // Widen before comparing: negative signed values become larger than any valid endpoint.
    template <lazy_segment_index I>
    static unsigned long long endpoint(I i) { return static_cast<unsigned long long>(i); }

    template <lazy_segment_index I>
    int checked_index(I i) const {
        if (endpoint(i) >= endpoint(size_))
            throw std::out_of_range("lazy_segment_tree: expected 0 <= i < size");
        return static_cast<int>(i);
    }
    template <lazy_segment_index L, lazy_segment_index R>
    void check_interval(L l, R r) const {
        if (endpoint(l) > endpoint(r) || endpoint(r) > endpoint(size_))
            throw std::out_of_range("lazy_segment_tree: expected 0 <= l <= r <= size");
    }

    template <lazy_segment_index I, lazy_segment_predicate<S> Predicate>
    int checked_boundary(I i, Predicate& predicate) const {
        if (endpoint(i) > endpoint(size_))
            throw std::out_of_range("lazy_segment_tree: expected 0 <= endpoint <= size");
        if (!predicate(e()))
            throw std::invalid_argument("lazy_segment_tree: predicate must accept identity");
        return static_cast<int>(i);
    }

public:
    explicit checked_lazy_segment_tree(const std::vector<S>& values)
        : size_(checked_size(values.size())), tree_(values) {}

    explicit checked_lazy_segment_tree(long long length)
        : size_(checked_length(length)), tree_(size_) {}

    int size() const { return size_; }
    template <lazy_segment_index I>
    void set(I i, const S& value) { tree_.set(checked_index(i), value); }
    template <lazy_segment_index I>
    S get(I i) const { return tree_.get(checked_index(i)); }
    template <lazy_segment_index I>
    void apply(I i, const F& tag) { tree_.apply(checked_index(i), tag); }
    template <lazy_segment_index L, lazy_segment_index R>
    void apply(L l, R r, const F& tag) {
        check_interval(l, r);
        tree_.apply(static_cast<int>(l), static_cast<int>(r), tag);
    }
    template <lazy_segment_index L, lazy_segment_index R>
    S prod(L l, R r) const {
        check_interval(l, r);
        return tree_.prod(static_cast<int>(l), static_cast<int>(r));
    }
    S all_prod() const { return tree_.all_prod(); }

    // As in ACL, the predicate must be deterministic, side-effect-free and monotone.
    template <lazy_segment_index I, lazy_segment_predicate<S> Predicate>
    int max_right(I l, Predicate&& predicate) const {
        return tree_.max_right(checked_boundary(l, predicate), std::ref(predicate));
    }
    template <lazy_segment_index I, lazy_segment_predicate<S> Predicate>
    int min_left(I r, Predicate&& predicate) const {
        return tree_.min_left(checked_boundary(r, predicate), std::ref(predicate));
    }
};
} // namespace ac_detail::algorithm

#endif
// @ac-acl-end

namespace ac_detail::algorithm {
template <class T>
struct min_op {
    /// 2値の小さい方を返す。
    constexpr T operator()(const T& a, const T& b) const {
        return std::min(a, b);
    }
};

template <class T, class Op = ac_detail::algorithm::min_op<T>>
class SparseTableStorage {
    vector<vector<T>> table_;
    vector<int> logarithm_;
    Op op_{};

public:
    /// 空のSparseTableを作る。
    SparseTableStorage() = default;

    /// 初期配列 `values` からSparseTableを構築する。
    explicit SparseTableStorage(const vector<T>& values, Op&& op = Op{})
        : op_(std::move(op)) {
        build(values);
    }

    /// 初期配列から区間畳み込み表を再構築する。
    void build(const vector<T>& values) {
        int n = sz(values);
        logarithm_.assign(n + 1, 0);
        for (int i = 2; i <= n; ++i) logarithm_[i] = logarithm_[i / 2] + 1;
        table_.clear();
        if (n == 0) return;
        table_.push_back(values);
        for (int k = 1; (1 << k) <= n; ++k) {
            int length = n - (1 << k) + 1;
            table_.emplace_back(length);
            for (int i = 0; i < length; ++i)
                table_[k][i] = op_(table_[k - 1][i],
                                   table_[k - 1][i + (1 << (k - 1))]);
        }
    }

    /// 元配列の要素数を返す。
    int size() const { return table_.empty() ? 0 : sz(table_[0]); }

    /// 半開区間 `[left,right)` を一般の演算で畳み込む。
    T query(int left, int right) const {
        assert(0 <= left && left < right && right <= size());
        int length = right - left;
        int first = logarithm_[length];
        T result = table_[first][left];
        left += 1 << first;
        length -= 1 << first;
        for (int k = logarithm_[length]; k >= 0; --k) {
            if ((1 << k) > length) continue;
            result = op_(result, table_[k][left]);
            left += 1 << k;
            length -= 1 << k;
        }
        return result;
    }

    /// 冪等演算の半開区間 `[left,right)` をO(1)で畳み込む。
    T idempotent_query(int left, int right) const {
        assert(0 <= left && left < right && right <= size());
        int k = logarithm_[right - left];
        return op_(table_[k][left], table_[k][right - (1 << k)]);
    }
};

}  // namespace ac_detail::algorithm

template<class T, class Op>
class CheckedSparseTable {
    Op op_;
    using Validate = void (*)(const vector<T>&);
    Validate validate_ = nullptr;
    using Storage = ac_detail::algorithm::SparseTableStorage<T, Op>;
    Storage table_;

    static T minimum_value(T a, T b) { return std::min(a, b); }

    static const vector<T>& checked_array(const vector<T>& values, Validate validate) {
        if (values.size() >= (size_t{1} << 30))
            throw length_error("sparse_table: size must be less than 2^30");
        if (validate) validate(values);
        return values;
    }

    CheckedSparseTable(const vector<T>& values, Op op, Validate validate)
        : op_(std::move(op)), validate_(validate),
          table_(checked_array(values, validate_), Op(op_)) {}

    void check_interval(ll left, ll right) const {
        if (left < 0 || left >= right || right > table_.size())
            throw out_of_range("sparse_table: invalid nonempty interval");
    }

public:
    explicit CheckedSparseTable(const vector<T>& values, Op op)
        : op_(std::move(op)), table_(checked_array(values, nullptr), Op(op_)) {}

    static CheckedSparseTable minimum(const vector<T>& values)
        requires (std::is_constructible_v<Op, T (*)(T, T)> && requires(const T& a, const T& b) { a < b; }) {
        return minimum_with_validator(values, [](const vector<T>& values) {
            for (const auto& value : values) ::ac_detail::validate_ordered_finite(value);
        });
    }

    static CheckedSparseTable minimum_with_validator(const vector<T>& values, Validate validate)
        requires (std::is_constructible_v<Op, T (*)(T, T)> && requires(const T& a, const T& b) { a < b; }) {
        return CheckedSparseTable(values, &minimum_value, validate);
    }

    int size() const { return table_.size(); }

    void build(const vector<T>& values) {
        table_ = Storage(checked_array(values, validate_), Op(op_));
    }

    T query(ll left, ll right) const {
        check_interval(left, right);
        return table_.query(static_cast<int>(left), static_cast<int>(right));
    }

    T idempotent_query(ll left, ll right) const {
        check_interval(left, right);
        return table_.idempotent_query(static_cast<int>(left), static_cast<int>(right));
    }
};

// Immutable checked minimum queries for the pure Kuma preset.
template<class T>
requires (std::default_initializable<T> && std::copyable<T> && requires(const T& a, const T& b) { a < b; })
class RangeMinStatic {
    ac_detail::algorithm::SparseTableStorage<T> table_;
    using Validate = void (*)(const std::vector<T>&);

    static const std::vector<T>& checked_values(const std::vector<T>& values, Validate validate) {
        // The stock table computes its levels with signed int shifts.
        if (values.size() >= (std::size_t{1} << 30))
            throw std::length_error("range_min_static: too many elements");
        if (validate) validate(values);
        return values;
    }

public:
    explicit RangeMinStatic(const std::vector<T>& values, Validate validate = nullptr)
        : table_(checked_values(values, validate)) {}

    int size() const { return table_.size(); }

    T min(long long l, long long r) const {
        if (l < 0 || l >= r || r > size())
            throw std::out_of_range("range_min_static: expected 0 <= l < r <= size");
        return table_.idempotent_query(static_cast<int>(l), static_cast<int>(r));
    }
};

#endif // kuma_gen_ordered_subsequences_only
#endif // kuma_gen_coordinate_compressor_only

#ifndef kuma_gen_coordinate_compressor_only

#ifndef kuma_gen_ordered_subsequences_only
// @acf fn Imos — (int n) -> Imos<T> — 1次元の半開区間加算をまとめて反映

/// 半開区間への加算をまとめて登録し、配列へ復元する。
///
/// 引数 `n`: 非負の要素数。n+1がintに収まること。
///
/// 戻り値: `Imos<T>`。add(l,r,x)で0<=l<=r<=nの区間加算、build()は長さnの結果。初期は0、空区間は変化なし。T{}が加算単位元で加減算が必要。
///
/// 注意: addは内部差分を変更しO(1)、buildは差分を変更せずO(n)。中間値もTに収まること。サイズと範囲はassert。
///
/// 呼び分け: `Imos<T>`(n)または既定構築で0要素。build後も追加可能で再buildに反映。
template <class T>
class Imos {
    int n_ = 0;
    vector<T> difference_;

public:
    /// 要素数0の差分配列を作る。
    Imos() = default;

    /// 要素数 `n` の1次元いもす法を構築する。
    explicit Imos(int n)
        : n_(n), difference_(n >= 0 ? n + 1 : 0, T{}) {
        assert(n >= 0);
    }

    /// 対象配列の要素数を返す。
    int size() const { return n_; }

    /// 半開区間 `[l,r)` に `value` を加算登録する。
    void add(int l, int r, const T& value) {
        assert(0 <= l && l <= r && r <= n_);
        if (l == r) return;
        difference_[l] += value;
        difference_[r] -= value;
    }

    friend void kuma_finite_imos_add(Imos& imos, int l, int r, T value)
        requires (std::same_as<T, double> || std::same_as<T, long double>) {
        if (l == r) return;
        if (!std::isfinite(value)) throw domain_error("imos: update must be finite");
        if (!std::isfinite(imos.difference_[l] + value) || !std::isfinite(imos.difference_[r] - value))
            throw overflow_error("imos: difference must be finite");
        imos.add(l, r, value);
    }

    /// 登録した全区間を反映した配列を返す。
    vector<T> build() const {
        vector<T> result(n_);
        T current{};
        for (int i = 0; i < n_; ++i) {
            current += difference_[i];
            result[i] = current;
        }
        return result;
    }
};

// @acf fn Imos2D — (int h, int w) -> Imos2D<T> — 2次元の半開矩形加算をまとめて反映

/// 半開矩形への加算をまとめて登録し、グリッドへ復元する。
///
/// 引数 `h / w`: 非負の高さ/幅。h+1,w+1がintに収まること。
///
/// 戻り値: `Imos2D<T>`。add(r1,c1,r2,c2,x)は行[r1,r2)、列[c1,c2)への加算。buildはh×wの配列。空矩形は変化なし。
///
/// 注意: addは内部差分を変更しO(1)、buildは差分を変更せずO((h+1)(w+1))、配列を確保。Tの加減算と中間値を表せること。範囲はassert。
///
/// 呼び分け: 左上(r1,c1)、右下の除外端(r2,c2)の順。既定構築は高さ・幅0。空矩形の追加は何も変更しません。
template <class T>
class Imos2D {
    int h_ = 0, w_ = 0;
    vector<vector<T>> difference_;

public:
    /// 高さ・幅0の差分グリッドを作る。
    Imos2D() = default;

    /// `h`×`w` の2次元いもす法を構築する。
    Imos2D(int h, int w)
        : h_(h),
          w_(w),
          difference_(h >= 0 && w >= 0 ? h + 1 : 0,
                      vector<T>(w >= 0 ? w + 1 : 0)) {
        assert(h >= 0 && w >= 0);
    }

    /// `(高さ, 幅)` を返す。
    pair<int, int> size() const { return {h_, w_}; }

    /// 半開矩形 `[r1,r2)×[c1,c2)` に `value` を加算登録する。
    void add(int r1, int c1, int r2, int c2, const T& value) {
        assert(0 <= r1 && r1 <= r2 && r2 <= h_);
        assert(0 <= c1 && c1 <= c2 && c2 <= w_);
        if (r1 == r2 || c1 == c2) return;
        difference_[r1][c1] += value;
        difference_[r2][c1] -= value;
        difference_[r1][c2] -= value;
        difference_[r2][c2] += value;
    }

    friend void kuma_finite_imos_add(Imos2D& imos, int r1, int c1, int r2, int c2, T value)
        requires (std::same_as<T, double> || std::same_as<T, long double>) {
        if (r1 == r2 || c1 == c2) return;
        if (!std::isfinite(value)) throw domain_error("imos2d: update must be finite");
        const auto& diff = imos.difference_;
        if (!std::isfinite(diff[r1][c1] + value) || !std::isfinite(diff[r2][c1] - value)
                || !std::isfinite(diff[r1][c2] - value) || !std::isfinite(diff[r2][c2] + value))
            throw overflow_error("imos2d: difference must be finite");
        imos.add(r1, c1, r2, c2, value);
    }

    /// 登録した全矩形を反映した2次元配列を返す。
    vector<vector<T>> build() const {
        auto result = difference_;
        for (int r = 0; r < h_; ++r)
            for (int c = 0; c < w_; ++c) {
                if (r > 0) result[r][c] += result[r - 1][c];
                if (c > 0) result[r][c] += result[r][c - 1];
                if (r > 0 && c > 0) result[r][c] -= result[r - 1][c - 1];
            }
        result.resize(h_);
        for (auto& row : result) row.resize(w_);
        return result;
    }
};

namespace ac_detail::algorithm {
inline int checked_imos_dimension(ll size) {
    if (size < 0 || size >= numeric_limits<int>::max())
        throw out_of_range("imos: dimensions must be in [0, INT_MAX)");
    return static_cast<int>(size);
}

inline void check_imos_interval(ll left, ll right, int size) {
    if (left < 0 || left > right || right > size)
        throw out_of_range("imos: interval must satisfy 0 <= left <= right <= size");
}

template<class T>
void require_finite_imos_result(const vector<T>& row) {
    for (T value : row)
        if (!std::isfinite(value)) throw overflow_error("imos: result must be finite");
}

template<class T>
class ModularImos {
    Imos<T> difference_;

public:
    explicit ModularImos(ll size = 0) : difference_(checked_imos_dimension(size)) {}
    int size() const { return difference_.size(); }
    vector<T> build() const {
        auto result = difference_.build();
        if constexpr (std::same_as<T, double> || std::same_as<T, long double>)
            require_finite_imos_result(result);
        return result;
    }

    void add(ll left, ll right, const T& value) {
        check_imos_interval(left, right, size());
        if constexpr (std::same_as<T, double> || std::same_as<T, long double>)
            kuma_finite_imos_add(difference_, static_cast<int>(left), static_cast<int>(right), value);
        else
            difference_.add(static_cast<int>(left), static_cast<int>(right), value);
    }
};

template<class T>
class ModularImos2D {
    int height_, width_;
    Imos2D<T> difference_;

public:
    ModularImos2D() : ModularImos2D(0, 0) {}
    ModularImos2D(ll height, ll width)
        : height_(checked_imos_dimension(height)), width_(checked_imos_dimension(width)) {
        if (height_ != 0 && width_ != 0) difference_ = Imos2D<T>(height_, width_);
    }

    pair<int, int> size() const { return {height_, width_}; }
    vector<vector<T>> build() const {
        if (height_ == 0 || width_ == 0) return vector<vector<T>>(height_);
        auto result = difference_.build();
        if constexpr (std::same_as<T, double> || std::same_as<T, long double>)
            for (const auto& row : result) require_finite_imos_result(row);
        return result;
    }

    void add(ll top, ll left, ll bottom, ll right, const T& value) {
        check_imos_interval(top, bottom, height_);
        check_imos_interval(left, right, width_);
        if (top == bottom || left == right) return;
        if constexpr (std::same_as<T, double> || std::same_as<T, long double>)
            kuma_finite_imos_add(difference_, static_cast<int>(top), static_cast<int>(left),
                                static_cast<int>(bottom), static_cast<int>(right), value);
        else
            difference_.add(static_cast<int>(top), static_cast<int>(left),
                            static_cast<int>(bottom), static_cast<int>(right), value);
    }
};

template<class T>
constexpr bool wide_imos_integer = std::same_as<T, i128> || std::same_as<T, u128>;

template<class T>
void count_imos_update(uint64_t& updates) {
    // Each update contributes at most one signed value to any intermediate sum.
    constexpr uint64_t limit = wide_imos_integer<T> ? numeric_limits<int64_t>::max()
                                                     : numeric_limits<uint64_t>::max();
    if (updates == limit)
        throw overflow_error("imos: too many updates");
    ++updates;
}

// For u32/u64, store negative differences modulo 2^128. Each output sums
// at most UINT64_MAX updates of size <= UINT64_MAX, so its residue is exact.
template<class T>
using ImosAccumulator = std::conditional_t<
    wide_imos_integer<T>, ExactInt128Sum<T>,
    std::conditional_t<std::same_as<T, unsigned int> || std::same_as<T, unsigned long long>, u128, i128>>;

template<class T>
T narrow_imos_value(const ImosAccumulator<T>& value) {
    if constexpr (wide_imos_integer<T>) {
        return value.value(std::same_as<T, i128> ? "imos: result does not fit in i128" :
                                                   "imos: result does not fit in u128");
    } else {
        if (value < numeric_limits<T>::min() || value > numeric_limits<T>::max()) {
            if constexpr (std::same_as<T, unsigned int>)
                throw overflow_error("imos: result does not fit in u32");
            if constexpr (std::same_as<T, unsigned long long>)
                throw overflow_error("imos: result does not fit in u64");
            throw overflow_error(std::same_as<T, int> ? "imos: result does not fit in i32" :
                                                       "imos: result does not fit in i64");
        }
        return static_cast<T>(value);
    }
}

template<class T>
class CheckedIntegralImos {
    int size_;
    vector<ImosAccumulator<T>> differences_;
    uint64_t updates_ = 0;

public:
    explicit CheckedIntegralImos(ll size = 0)
        : size_(ac_detail::algorithm::checked_imos_dimension(size)), differences_(size_ + 1) {}

    int size() const { return size_; }

    void add(ll left, ll right, T value) {
        ac_detail::algorithm::check_imos_interval(left, right, size_);
        if (left == right) return;
        ac_detail::algorithm::count_imos_update<T>(updates_);
        differences_[left] += value;
        differences_[right] -= value;
    }

    vector<T> build() const {
        vector<T> result(size_);
        ImosAccumulator<T> total{};
        for (int index = 0; index < size_; ++index) {
            total += differences_[index];
            result[index] = narrow_imos_value<T>(total);
        }
        return result;
    }
};

template<class T>
class CheckedIntegralImos2D {
    int height_, width_;
    vector<vector<ImosAccumulator<T>>> differences_;
    uint64_t updates_ = 0;

public:
    CheckedIntegralImos2D() : CheckedIntegralImos2D(0, 0) {}
    CheckedIntegralImos2D(ll height, ll width)
        : height_(ac_detail::algorithm::checked_imos_dimension(height)),
          width_(ac_detail::algorithm::checked_imos_dimension(width)) {
        if (height_ != 0 && width_ != 0)
            differences_.assign(height_ + 1, vector<ImosAccumulator<T>>(width_ + 1));
    }

    pair<int, int> size() const { return {height_, width_}; }

    void add(ll top, ll left, ll bottom, ll right, T value) {
        ac_detail::algorithm::check_imos_interval(top, bottom, height_);
        ac_detail::algorithm::check_imos_interval(left, right, width_);
        if (top == bottom || left == right) return;
        ac_detail::algorithm::count_imos_update<T>(updates_);
        differences_[top][left] += value;
        differences_[bottom][left] -= value;
        differences_[top][right] -= value;
        differences_[bottom][right] += value;
    }

    vector<vector<T>> build() const {
        vector<vector<T>> result(height_);
        if (height_ == 0 || width_ == 0) return result;
        vector<ImosAccumulator<T>> totals(width_);
        for (int row = 0; row < height_; ++row) {
            auto& output = result[row];
            output.resize(width_);
            ImosAccumulator<T> row_delta{};
            for (int column = 0; column < width_; ++column) {
                row_delta += differences_[row][column];
                totals[column] += row_delta;
                output[column] = narrow_imos_value<T>(totals[column]);
            }
        }
        return result;
    }
};
}  // namespace ac_detail::algorithm

using CheckedImos = ac_detail::algorithm::CheckedIntegralImos<ll>;
using CheckedImos2D = ac_detail::algorithm::CheckedIntegralImos2D<ll>;
#endif // kuma_gen_ordered_subsequences_only

#ifndef kuma_gen_ordered_subsequences_only
namespace ac_detail::algorithm {
template <class R, class Compare>
vector<range_value_t<R>> sliding_window_extreme_impl(
    const R& values, int width, Compare compare) {
    using T = range_value_t<R>;
    vector<T> a(std::begin(values), std::end(values));
    if (width <= 0 || width > static_cast<int>(a.size())) return {};

    deque<int> candidates;
    vector<T> result;
    result.reserve(a.size() - width + 1);
    for (int i = 0; i < static_cast<int>(a.size()); ++i) {
        while (!candidates.empty() && candidates.front() <= i - width)
            candidates.pop_front();
        while (!candidates.empty() &&
               !compare(a[candidates.back()], a[i]))
            candidates.pop_back();
        candidates.push_back(i);
        if (i + 1 >= width) result.push_back(a[candidates.front()]);
    }
    return result;
}
}  // namespace ac_detail::algorithm

// @acf fn sliding_window_min — (range, width) -> vector<T> — スライド区間の最小値

/// 固定幅の連続区間ごとの最小値を返す。
///
/// 引数 `values`: コピー可能で比較できる要素列。要素数はintに収まること。
///
/// 引数 `width`: 窓の幅。
///
/// 戻り値: `vector<T>`のN-width+1個。width<=0またはwidth>Nは空。左端0からの順。
///
/// 注意: 入力を変更せずコピーと単調deque。時間O(N)、追加メモリO(N)（コピーと結果を含む）。
///
/// 呼び分け: sliding_window_minは上の引数順で呼び出します。
///
/// 例: `print(sliding_window_min(vi{3,1,2,4},2));`
template <class R>
vector<ac_detail::algorithm::range_value_t<R>> sliding_window_min(
    const R& values, int width) {
    using T = ac_detail::algorithm::range_value_t<R>;
    return ac_detail::algorithm::sliding_window_extreme_impl(
        values, width, less<T>{});
}

// @acf fn sliding_window_max — (range, width) -> vector<T> — スライド区間の最大値

/// 固定幅の連続区間ごとの最大値を返す。
///
/// 引数 `values`: コピー可能で比較できる要素列。要素数はintに収まること。
///
/// 引数 `width`: 窓の幅。
///
/// 戻り値: `vector<T>`のN-width+1個。width<=0またはwidth>Nは空。左端0からの順。
///
/// 注意: 入力を変更せずコピーと単調deque。時間O(N)、追加メモリO(N)（コピーと結果を含む）。
///
/// 呼び分け: sliding_window_maxは上の引数順で呼び出します。
///
/// 例: `print(sliding_window_max(vi{3,1,2,4},2));`
template <class R>
vector<ac_detail::algorithm::range_value_t<R>> sliding_window_max(
    const R& values, int width) {
    using T = ac_detail::algorithm::range_value_t<R>;
    return ac_detail::algorithm::sliding_window_extreme_impl(
        values, width, greater<T>{});
}

// @acf fn next_greater_indices — (range) -> vi — 右側の次のより大きい要素の添字

/// 各位置の右で、最初のより大きい値の位置を求める。
///
/// 引数 `values`: コピー可能で比較できる要素列。要素数はintに収まること。
///
/// 戻り値: viの長さN。該当位置は0-index、不在はN（-1ではありません）。同値は対象外。空は空列。
///
/// 注意: 入力を変更せずコピーと単調stack。時間/追加メモリO(N)。
///
/// 呼び分け: next_greater_indicesは上の引数順で呼び出します。
///
/// 例: `print(next_greater_indices(vi{2,2,3,2}));`
template <class R>
vi next_greater_indices(const R& values) {
    using T = ac_detail::algorithm::range_value_t<R>;
    vector<T> a(std::begin(values), std::end(values));
    vi result(sz(a), sz(a)), stack;
    for (int i = 0; i < sz(a); ++i) {
        while (!stack.empty() && a[stack.back()] < a[i]) {
            result[stack.back()] = i;
            stack.pop_back();
        }
        stack.push_back(i);
    }
    return result;
}

// @acf fn next_smaller_indices — (range) -> vi — 右側の次のより小さい要素の添字

/// 各位置の右で、最初のより小さい値の位置を求める。
///
/// 引数 `values`: コピー可能で比較できる要素列。要素数はintに収まること。
///
/// 戻り値: viの長さN。該当位置は0-index、不在はN（-1ではありません）。同値は対象外。空は空列。
///
/// 注意: 入力を変更せずコピーと単調stack。時間/追加メモリO(N)。
///
/// 呼び分け: next_smaller_indicesは上の引数順で呼び出します。
///
/// 例: `print(next_smaller_indices(vi{2,2,3,2}));`
template <class R>
vi next_smaller_indices(const R& values) {
    using T = ac_detail::algorithm::range_value_t<R>;
    vector<T> a(std::begin(values), std::end(values));
    vi result(sz(a), sz(a)), stack;
    for (int i = 0; i < sz(a); ++i) {
        while (!stack.empty() && a[stack.back()] > a[i]) {
            result[stack.back()] = i;
            stack.pop_back();
        }
        stack.push_back(i);
    }
    return result;
}

namespace ac_detail::algorithm {

template<class R>
ll count_subarrays_with_sum_wide(const R& values, ll target) {
    const auto hash_prefix = [](i128 value) {
        const auto bits = static_cast<u128>(value);
        return ac_detail::memo_tuple_hash{}(tuple{static_cast<ull>(bits >> 64), static_cast<ull>(bits)});
    };
    unordered_map<i128, ll, decltype(hash_prefix)> frequencies;
    frequencies.emplace(0, 1);
    i128 prefix = 0;
    ll count = 0;
    for (const auto value : values) {
        prefix += value;
        const auto found = frequencies.find(prefix - target);
        if (found != frequencies.end()) count += found->second;
        ++frequencies[prefix];
    }
    return count;
}

template <class Key, class Hash, class R>
ll count_equal_pairs_with_key(const R& values) {
    using T = ac_detail::algorithm::range_value_t<R>;
    unordered_map<Key, ll, Hash> frequency;
    ll result = 0;
    for (const T& value : values) {
        auto& count = frequency[static_cast<Key>(value)];
        result += count++;
    }
    return result;
}

template <class R>
ll count_equal_pairs(const R& values) {
    using T = ac_detail::algorithm::range_value_t<R>;
    static_assert(is_integral_v<T>, "count_equal_pairs requires an integral range");
    return count_equal_pairs_with_key<ll, std::hash<ll>>(values);
}

template <class R>
ll count_pairs_with_sum(const R& values, ll target) {
    using T = ac_detail::algorithm::range_value_t<R>;
    static_assert(is_integral_v<T>, "count_pairs_with_sum requires an integral range");
    unordered_map<ll, ll> frequency;
    ll result = 0;
    for (const T& value : values) {
        const ll x = static_cast<ll>(value);
        const i128 complement = static_cast<i128>(target) - static_cast<i128>(x);
        if (complement >= static_cast<i128>(numeric_limits<ll>::min()) &&
            complement <= static_cast<i128>(numeric_limits<ll>::max())) {
            auto it = frequency.find(static_cast<ll>(complement));
            if (it != frequency.end()) result += it->second;
        }
        ++frequency[x];
    }
    return result;
}

template <class R>
optional<ll> min_k_span(const R& values, int k) {
    using T = ac_detail::algorithm::range_value_t<R>;
    static_assert(numeric_limits<T>::is_integer, "min_k_span requires an integral range");
    static_assert(!is_same_v<remove_cv_t<T>, bool>,
                  "min_k_span does not accept bool ranges");

    vector<T> sorted(begin(values), end(values));
    if (k <= 0 || k > static_cast<int>(sorted.size())) return nullopt;
    sort(sorted.begin(), sorted.end());

    // With the high endpoint first, unsigned subtraction gives the exact nonnegative width.
    u128 answer = static_cast<u128>(sorted[k - 1]) - static_cast<u128>(sorted[0]);
    for (int right = k; right < static_cast<int>(sorted.size()); ++right) {
        const u128 width = static_cast<u128>(sorted[right])
                         - static_cast<u128>(sorted[right - k + 1]);
        if (width < answer) answer = width;
    }
    if (answer > static_cast<u128>(numeric_limits<ll>::max()))
        throw overflow_error("min_k_span: result does not fit in long long");
    return static_cast<ll>(answer);
}

}  // namespace ac_detail::algorithm

#endif // kuma_gen_ordered_subsequences_only
#endif // kuma_gen_coordinate_compressor_only
