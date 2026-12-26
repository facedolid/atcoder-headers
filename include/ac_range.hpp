#pragma once
// Library: https://github.com/facedolid/atcoder-headers

#include "ac.hpp"
#include "ac_coordinate_compressor.hpp"

#ifndef kuma_gen_coordinate_compressor_only
#include "ac_segment_tree.hpp"
#include "ac_fenwick.hpp"
#include "ac_ordered_subsequences.hpp"

#ifndef kuma_gen_ordered_subsequences_only
// @ac-acl-begin
#ifdef AC_HAS_ACL
#include "ac_range_add_sum.hpp"
namespace ac_detail {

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

// Immutable snapshot for zero-based order statistics in a half-open range.
template<class T, bool Weighted = false>
requires (std::same_as<T, int> || std::same_as<T, long long>
          || std::same_as<T, unsigned int> || std::same_as<T, unsigned long long>
          || std::same_as<T, i128> || std::same_as<T, u128>)
class WaveletMatrix {
    static constexpr bool wide_element = std::same_as<T, i128> || std::same_as<T, u128>;
    using Wide = std::conditional_t<wide_element, ac_detail::algorithm::ExactInt128Sum<T>, i128>;
    struct NoSums {};
    int size_;
    std::vector<T> values_;
    std::vector<std::vector<int>> zero_prefix_;
    [[no_unique_address]] std::conditional_t<Weighted, std::vector<std::vector<Wide>>, NoSums> zero_sums_;

    template<class I>
    static constexpr bool is_index = std::same_as<I, int> || std::same_as<I, long long>;

    template<class X>
    static bool below(X bound, T value) {
        if constexpr (std::numeric_limits<X>::is_signed == std::numeric_limits<T>::is_signed)
            return bound < value;
        else if constexpr (std::numeric_limits<X>::is_signed)
            return bound < 0 || static_cast<u128>(bound) < static_cast<u128>(value);
        else
            return value >= 0 && static_cast<u128>(bound) < static_cast<u128>(value);
    }

    static int checked_size(std::size_t size) {
        if (size >= (std::size_t{1} << 30))
            throw std::length_error(Weighted ? "weighted_wavelet_matrix: too many elements"
                                             : "wavelet_matrix: too many elements");
        return static_cast<int>(size);
    }

public:
    explicit WaveletMatrix(const std::vector<T>& values)
        : size_(checked_size(values.size())), values_(values) {
        std::sort(values_.begin(), values_.end());
        values_.erase(std::unique(values_.begin(), values_.end()), values_.end());
        if (values_.size() < 2) return;

        const int levels = std::bit_width(static_cast<unsigned>(values_.size() - 1));
        zero_prefix_.reserve(levels);
        if constexpr (Weighted) zero_sums_.reserve(levels);
        std::vector<int> ranks(size_), next(size_);
        for (int i = 0; i < size_; ++i)
            ranks[i] = static_cast<int>(std::lower_bound(values_.begin(), values_.end(), values[i]) - values_.begin());

        for (int bit = levels - 1; bit >= 0; --bit) {
            const int mask = 1 << bit;
            auto& prefix = zero_prefix_.emplace_back(size_ + 1, 0);
            for (int i = 0; i < size_; ++i)
                prefix[i + 1] = prefix[i] + ((ranks[i] & mask) == 0);
            if constexpr (Weighted) {
                auto& sums = zero_sums_.emplace_back(size_ + 1);
                for (int i = 0; i < size_; ++i) {
                    sums[i + 1] = sums[i];
                    if ((ranks[i] & mask) == 0) sums[i + 1] += values_[ranks[i]];
                }
            }
            int zero = 0, one = prefix.back();
            for (int rank : ranks)
                next[(rank & mask) ? one++ : zero++] = rank;
            ranks.swap(next);
        }
    }

    int size() const { return size_; }

    template<class L, class R, class K>
    requires (is_index<L> && is_index<R> && is_index<K>)
    T kth(L l, R r, K k) const {
        if (l < 0 || l > r || r > size_)
            throw std::out_of_range(Weighted ? "weighted_wavelet_matrix: invalid interval"
                                             : "wavelet_matrix: invalid interval");
        if (k < 0 || k >= r - l)
            throw std::out_of_range(Weighted ? "weighted_wavelet_matrix: invalid rank"
                                             : "wavelet_matrix: invalid rank");

        int left = static_cast<int>(l), right = static_cast<int>(r);
        int remaining = static_cast<int>(k), rank = 0;
        for (const auto& prefix : zero_prefix_) {
            const int zl = prefix[left], zr = prefix[right];
            rank <<= 1;
            if (remaining < zr - zl) {
                left = zl;
                right = zr;
            } else {
                remaining -= zr - zl;
                rank |= 1;
                left = prefix.back() + (left - zl);
                right = prefix.back() + (right - zr);
            }
        }
        return values_[rank];
    }

    template<class L, class R, class X>
    requires (Weighted && is_index<L> && is_index<R> && (is_index<X> || std::same_as<X, unsigned int>
              || std::same_as<X, unsigned long long> || std::same_as<X, i128> || std::same_as<X, u128>))
    long long sum_le(L l, R r, X x) const {
        if (l < 0 || l > r || r > size_)
            throw std::out_of_range("weighted_wavelet_matrix: invalid interval");
        if (l == r) return 0;

        const auto upper = std::upper_bound(values_.begin(), values_.end(), x, below<X>);
        if (upper == values_.begin()) return 0;
        const int rank = static_cast<int>(upper - values_.begin() - 1);

        int left = static_cast<int>(l), right = static_cast<int>(r);
        Wide sum{};
        const int levels = static_cast<int>(zero_prefix_.size());
        for (int level = 0; level < levels; ++level) {
            const auto& prefix = zero_prefix_[level];
            const int zl = prefix[left], zr = prefix[right];
            if (rank & (1 << (levels - level - 1))) {
                sum += zero_sums_[level][right] - zero_sums_[level][left];
                left = prefix.back() + (left - zl);
                right = prefix.back() + (right - zr);
            } else {
                left = zl;
                right = zr;
            }
        }
        if constexpr (wide_element) sum += Wide::repeated(values_[rank], static_cast<uint32_t>(right - left));
        else sum += static_cast<Wide>(values_[rank]) * (right - left);
        constexpr auto overflow = "weighted_wavelet_matrix: sum does not fit i64";
        const auto total = [&] {
            if constexpr (wide_element) return sum.value(overflow);
            else return sum;
        }();
        if constexpr (std::same_as<T, u128>) {
            if (total > static_cast<u128>(std::numeric_limits<long long>::max())) throw std::overflow_error(overflow);
        } else if (total < std::numeric_limits<long long>::min() || total > std::numeric_limits<long long>::max()) {
            throw std::overflow_error(overflow);
        }
        return static_cast<long long>(total);
    }
};

template<class T>
using WeightedWaveletMatrix = WaveletMatrix<T, true>;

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
#include "ac_imos.hpp"
#endif // kuma_gen_ordered_subsequences_only

#ifndef kuma_gen_ordered_subsequences_only
namespace ac_detail::algorithm {
template <class R, class Compare>
vector<range_value_t<R>> sliding_window_extreme_impl(
    const R& v, int k, Compare cmp) {
    using T = range_value_t<R>;
    auto&& a = [&]() -> decltype(auto) {
        if constexpr (is_arithmetic_v<T> && same_as<R, vector<T>> &&
                      (same_as<Compare, less<T>> || same_as<Compare, greater<T>>)) return v;
        else return vector<T>(std::begin(v), std::end(v));
    }();
    int n = int(a.size());
    if (k < 1 || k > n) return {};

    deque<int> q;
    vector<T> out;
    out.reserve(n - k + 1);
    for (int i = 0; i < n; ++i) {
        if (!q.empty() && q.front() <= i - k) q.pop_front();
        while (!q.empty() && !cmp(a[q.back()], a[i])) q.pop_back();
        q.push_back(i);
        if (i + 1 >= k) out.push_back(a[q.front()]);
    }
    return out;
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
/// 注意: 数値の標準vectorは入力を参照し、他はコピーします。時間O(N)、結果を含む追加メモリO(N)。
///
/// 呼び分け: sliding_window_minは上の引数順で呼び出します。
///
/// 例: `print(sliding_window_min(vi{3,1,2,4},2));`
template <class R>
vector<ac_detail::algorithm::range_value_t<R>> sliding_window_min(
    const R& a, int k) {
    using T = ac_detail::algorithm::range_value_t<R>;
    return ac_detail::algorithm::sliding_window_extreme_impl(
        a, k, less<T>{});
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
/// 注意: 数値の標準vectorは入力を参照し、他はコピーします。時間O(N)、結果を含む追加メモリO(N)。
///
/// 呼び分け: sliding_window_maxは上の引数順で呼び出します。
///
/// 例: `print(sliding_window_max(vi{3,1,2,4},2));`
template <class R>
vector<ac_detail::algorithm::range_value_t<R>> sliding_window_max(
    const R& a, int k) {
    using T = ac_detail::algorithm::range_value_t<R>;
    return ac_detail::algorithm::sliding_window_extreme_impl(
        a, k, greater<T>{});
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
    int n = sz(a), top = n;
    vi result(n);
    // Unresolved entries link to the previous stack top until they are popped.
    for (int i = 0; i < n; ++i) {
        while (top < n && a[top] < a[i]) top = std::exchange(result[top], i);
        result[i] = std::exchange(top, i);
    }
    while (top < n) top = std::exchange(result[top], n);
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
    int n = sz(a), top = n;
    vi result(n);
    // Unresolved entries link to the previous stack top until they are popped.
    for (int i = 0; i < n; ++i) {
        while (top < n && a[top] > a[i]) top = std::exchange(result[top], i);
        result[i] = std::exchange(top, i);
    }
    while (top < n) top = std::exchange(result[top], n);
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
