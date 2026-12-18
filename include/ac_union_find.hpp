#pragma once
// Library: https://github.com/facedolid/atcoder-headers

#include "ac.hpp"

// @acf fn UnionFind — (int n) -> UnionFind — 経路圧縮とサイズ併合の素集合データ構造

/// 要素を互いに重ならないグループへ分け、併合と「同じグループか」の判定を管理する型です。辺を足した後の連結性や成分サイズを求めるときに使います。
///
/// 引数 `n`: 要素数 n>=0。構築時は各要素が別々のグループに属する。
///
/// 戻り値: 構築される UnionFind。unite(a,b) は新しく併合したとき true、既に同じなら false。same(a,b) は同じグループか、component_size(v) は所属グループの要素数、count() はグループ数。
///
/// 注意: unite は所属関係と成分数を更新します。find / same / component_size など非 const 操作は経路圧縮で内部表現も変えます。要素添字は 0<=v<n。併合の取り消しや成分分割はできません。空構築は count()==0。
///
/// 呼び分け: UnionFind() は要素0、UnionFind(n) は n 個の単独成分。構築してから unite / same を呼びます。
class UnionFind {
    vector<int> parent_or_size_;
    int components_ = 0;

    /// 経路圧縮を伴わずに代表元を探す内部処理。
    int root_const(int x) const {
        assert(0 <= x && x < sz(parent_or_size_));
        while (parent_or_size_[x] >= 0) x = parent_or_size_[x];
        return x;
    }

public:
    /// 要素数0のUnion-Findを作る。
    UnionFind() = default;

    /// `n` 個の互いに異なる要素からUnion-Findを構築する。
    explicit UnionFind(int n)
        : parent_or_size_(n >= 0 ? n : 0, -1), components_(n >= 0 ? n : 0) {
        assert(n >= 0);
    }

    /// 要素数を返す。
    int size() const { return sz(parent_or_size_); }

    /// 要素 `x` の属する集合の代表元を返す。
    int find(int x) {
        assert(0 <= x && x < size());
        if (parent_or_size_[x] < 0) return x;
        return parent_or_size_[x] = find(parent_or_size_[x]);
    }

    /// `a` と `b` の集合を併合し、併合できたらtrueを返す。
    bool unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return false;
        if (parent_or_size_[a] > parent_or_size_[b]) swap(a, b);
        parent_or_size_[a] += parent_or_size_[b];
        parent_or_size_[b] = a;
        --components_;
        return true;
    }

    /// `a` と `b` が同じ集合に属するか判定する。
    bool same(int a, int b) { return find(a) == find(b); }

    /// `x` の属する集合の要素数を返す。
    int component_size(int x) { return -parent_or_size_[find(x)]; }

    /// 現在の集合数を返す。
    int count() const { return components_; }

    /// 各集合を頂点一覧として返す。
    vector<vi> groups() const {
        vector<vi> result(size());
        for (int v = 0; v < size(); ++v) result[root_const(v)].push_back(v);
        result.erase(remove_if(ALL(result), [](const vi& group) {
                          return group.empty();
                      }),
                     result.end());
        return result;
    }
};

// @acf fn WeightedUnionFind — (int n) -> WeightedUnionFind<T> — 差分制約付きの素集合データ構造

/// value[y]-value[x]の差分制約を集合間で管理する。
///
/// 引数 `n`: 非負の要素数。頂点は0..n-1。
///
/// 戻り値: `WeightedUnionFind<T>`。unite(x,y,d)は制約が整合すればtrue（既に同じ集合でもtrue）、矛盾ならfalse。diff(x,y)は同じ集合のvalue[y]-value[x]。空はcount=0。
///
/// 注意: unite/find/potential等は経路圧縮で内部を変更。サイズ併合で償却ほぼO(1)、メモリO(n)。Tの差分と途中の和を表せること。diffは同一集合、各頂点の範囲をassert。
///
/// 呼び分け: 通常のUnionFind.uniteの「新規併合ならtrue」とは戻り値の意味が異なります。
template <class T>
class WeightedUnionFind {
    vector<int> parent_or_size_;
    vector<T> weight_;
    int components_ = 0;

    /// 経路圧縮しながら代表元を探す内部処理。
    int root(int x) {
        assert(0 <= x && x < size());
        if (parent_or_size_[x] < 0) return x;
        int parent = parent_or_size_[x];
        int result = root(parent);
        weight_[x] += weight_[parent];
        parent_or_size_[x] = result;
        return result;
    }

public:
    /// 要素数0の重み付きUnion-Findを作る。
    WeightedUnionFind() = default;

    /// `n` 個の要素から重み付きUnion-Findを構築する。
    explicit WeightedUnionFind(int n)
        : parent_or_size_(n >= 0 ? n : 0, -1),
          weight_(n >= 0 ? n : 0, T{}),
          components_(n >= 0 ? n : 0) {
        assert(n >= 0);
    }

    /// 要素数を返す。
    int size() const { return sz(parent_or_size_); }

    /// 要素 `x` の属する集合の代表元を返す。
    int find(int x) { return root(x); }

    /// 要素 `x` の基準元からの相対ポテンシャルを返す。
    T potential(int x) {
        root(x);
        return weight_[x];
    }

    /// `x` と `y` が同じ集合に属するか判定する。
    bool same(int x, int y) { return root(x) == root(y); }

    // Enforce value[y] - value[x] == difference.
    // Returns false only when the new constraint contradicts an existing one.
    /// `value[y] - value[x] == difference` の制約を追加する。
    bool unite(int x, int y, T difference) {
        int rx = root(x);
        int ry = root(y);
        difference += weight_[x];
        difference -= weight_[y];
        if (rx == ry) return difference == T{};

        if (parent_or_size_[rx] > parent_or_size_[ry]) {
            swap(rx, ry);
            difference = T{} - difference;
        }
        parent_or_size_[rx] += parent_or_size_[ry];
        parent_or_size_[ry] = rx;
        weight_[ry] = difference;
        --components_;
        return true;
    }

    /// 同じ集合に属する `x`,`y` の `value[y] - value[x]` を返す。
    T diff(int x, int y) {
        assert(same(x, y));
        return potential(y) - potential(x);
    }

    /// `x` の属する集合の要素数を返す。
    int component_size(int x) {
        return -parent_or_size_[root(x)];
    }

    /// 現在の集合数を返す。
    int count() const { return components_; }
};

// Checked Kuma adapter; preserve the native WeightedUnionFind<T> API.
namespace ac_detail::algorithm {
template<class T>
class CheckedWeightedUnionFindAs {
    static constexpr bool exact_real = std::same_as<T, double> || std::same_as<T, long double>;
    static constexpr bool wide = std::same_as<T, i128> || std::same_as<T, u128>;
    // A forest path has at most INT_MAX - 1 constraint edges. Even two
    // such paths and another 64-bit weight fit in a signed 128-bit value.
    using Weight = std::conditional_t<wide, ExactInt128Sum<T>,
                   std::conditional_t<std::is_integral_v<T>, i128,
                   std::conditional_t<exact_real, ExactBinaryFloatSum<T>, T>>>;
    WeightedUnionFind<Weight> groups_;

    static int checked_size(long long n) {
        if (n < 0 || n > std::numeric_limits<int>::max())
            throw std::length_error("weighted_union_find: invalid element count");
        return static_cast<int>(n);
    }

    int index(long long x) const {
        if (x < 0 || x >= groups_.size())
            throw std::out_of_range("weighted_union_find: invalid index");
        return static_cast<int>(x);
    }

    static T checked_weight(const Weight& weight, const char* quantity) {
        if constexpr (exact_real) {
            return weight.value(std::same_as<T, double> ? "weighted_union_find: result does not fit in f64" :
                                                         "weighted_union_find: result does not fit in ld");
        } else if constexpr (wide) {
            return weight.value(std::same_as<T, i128> ? "weighted_union_find: result does not fit in i128" :
                                                        "weighted_union_find: result does not fit in u128");
        } else {
            if constexpr (std::is_integral_v<T>) {
                if (weight < std::numeric_limits<T>::min() || weight > std::numeric_limits<T>::max()) {
                    const char* type = std::same_as<T, int> ? "i32" : "i64";
                    if constexpr (std::same_as<T, unsigned int>) type = "u32";
                    if constexpr (std::same_as<T, unsigned long long>) type = "u64";
                    throw std::overflow_error(std::string("weighted_union_find: ") + quantity
                                              + " does not fit " + type);
                }
            }
            return static_cast<T>(weight);
        }
    }

public:
    CheckedWeightedUnionFindAs() = default;
    explicit CheckedWeightedUnionFindAs(long long n) : groups_(checked_size(n)) {}

    bool unite(long long x, long long y, T difference) {
        const int a = index(x), b = index(y);
        if constexpr (exact_real) {
            if (!std::isfinite(difference))
                throw domain_error("weighted_union_find: difference must be finite");
        }
        return groups_.unite(a, b, static_cast<Weight>(difference));
    }

    T diff(long long x, long long y) {
        const int a = index(x), b = index(y);
        if (!groups_.same(a, b))
            throw std::invalid_argument("weighted_union_find: elements are not connected");
        return checked_weight(groups_.diff(a, b), "difference");
    }

    T potential(long long x) {
        return checked_weight(groups_.potential(index(x)), "potential");
    }

    bool same(long long x, long long y) {
        const int a = index(x), b = index(y);
        return groups_.same(a, b);
    }

    int find(long long x) { return groups_.find(index(x)); }
    int component_size(long long x) { return groups_.component_size(index(x)); }
    int count() const { return groups_.count(); }
    int size() const { return groups_.size(); }
};
}  // namespace ac_detail::algorithm

using CheckedWeightedUnionFind = ac_detail::algorithm::CheckedWeightedUnionFindAs<long long>;
