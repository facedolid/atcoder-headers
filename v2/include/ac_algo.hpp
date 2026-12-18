#pragma once
// Library: https://github.com/facedolid/atcoder-headers

#include "ac_math.hpp"
#include "ac_dp.hpp"
#include "ac_range.hpp"
#include "ac_set.hpp"
#include "ac_text.hpp"
#include "ac_union_find.hpp"
#include "ac_enumeration.hpp"
#include <bit>

// 定石データ構造・DP・文字列。包除等の計算で数論補助も使用する。

namespace ac_detail::algorithm {

template <size_t N>
vector<ll> bitset_indices(const bitset<N>& values) {
    vector<ll> result;
    for (size_t i = 0; i < N; ++i)
        if (values[i]) result.push_back(static_cast<ll>(i));
    return result;
}

}  // namespace ac_detail::algorithm

// @acf fn set_union_of — (same set pair) -> Set / (range pair) -> set<T> / (bitset<N> pair) -> bitset<N> / (bitset<N>, integral range) -> set<T> — 集合の和集合

/// 集合の和集合を求める。
///
/// 引数 `a / b`: 同じset型2つ、一般range2つ、同じ幅のbitset2つ、またはbitsetと整数range。
///
/// 戻り値: 同型set系は同じ型を返し、多重集合の各値の個数はmax(a個数,b個数)。一般rangeは重複を除く`set<common_type_t<...>>`。bitset同士は同幅bitset、混在は立ちbitの位置をllの値として集合化。
///
/// 注意: 入力を変更せず結果を確保。同型setは第1入力の比較器/hash/等価判定を保持し、双方の順序/等価関係が一致すること。一般rangeは共通型への変換が値を保つこと。
///
/// 呼び分け: 同じmultiset型は多重度を保持しますが、異種rangeの形式は多重度を捨てます。rangeにはconstで走査できるものを使います。比較・挿入/hash費用に応じた時間、結果と作業集合分のメモリ。
///
/// 例: `print(set_union_of(vi{1,2,2},vi{2,3}));`
template <class Set>
requires ac_detail::algorithm::is_set_container_v<Set>
Set set_union_of(const Set& a, const Set& b) {
    return ::ac_detail::set_algebra::set_union_of(a, b);
}

// @acf fn set_intersection_of — (same set pair) -> Set / (range pair) -> set<T> / (bitset<N> pair) -> bitset<N> / (bitset<N>, integral range) -> set<T> — 集合の積集合

/// 集合の積集合を求める。
///
/// 引数 `a / b`: 同じset型2つ、一般range2つ、同じ幅のbitset2つ、またはbitsetと整数range。
///
/// 戻り値: 同型set系は同じ型を返し、多重集合の各値の個数はmin(a個数,b個数)。一般rangeは重複を除く`set<common_type_t<...>>`。bitset同士は同幅bitset、混在は立ちbitの位置をllの値として集合化。
///
/// 注意: 入力を変更せず結果を確保。同型setは第1入力の比較器/hash/等価判定を保持し、双方の順序/等価関係が一致すること。一般rangeは共通型への変換が値を保つこと。
///
/// 呼び分け: 同じmultiset型は多重度を保持しますが、異種rangeの形式は多重度を捨てます。rangeにはconstで走査できるものを使います。比較・挿入/hash費用に応じた時間、結果と作業集合分のメモリ。
///
/// 例: `print(set_intersection_of(vi{1,2,2},vi{2,3}));`
template <class Set>
requires ac_detail::algorithm::is_set_container_v<Set>
Set set_intersection_of(const Set& a, const Set& b) {
    return ::ac_detail::set_algebra::set_intersection_of(a, b);
}

// @acf fn set_difference_of — (same set pair) -> Set / (range pair) -> set<T> / (bitset<N> pair) -> bitset<N> / (bitset<N>, integral range) -> set<T> — 集合の差集合

/// 第1集合から第2集合の要素を除く。
///
/// 引数 `a / b`: 同じset型2つ、一般range2つ、同じ幅のbitset2つ、またはbitsetと整数range。
///
/// 戻り値: 同型set系は同じ型を返し、多重集合の各値の個数はmax(a個数-b個数,0)。一般rangeは重複を除く`set<common_type_t<...>>`。bitset同士は同幅bitset、混在は立ちbitの位置をllの値として集合化。
///
/// 注意: 入力を変更せず結果を確保。同型setは第1入力の比較器/hash/等価判定を保持し、双方の順序/等価関係が一致すること。一般rangeは共通型への変換が値を保つこと。
///
/// 呼び分け: 同じmultiset型は多重度を保持しますが、異種rangeの形式は多重度を捨てます。rangeにはconstで走査できるものを使います。比較・挿入/hash費用に応じた時間、結果と作業集合分のメモリ。
///
/// 例: `print(set_difference_of(vi{1,2,2},vi{2,3}));`
template <class Set>
requires ac_detail::algorithm::is_set_container_v<Set>
Set set_difference_of(const Set& a, const Set& b) {
    return ::ac_detail::set_algebra::set_difference_of(a, b);
}

// @acf fn set_symmetric_difference_of — (same set pair) -> Set / (range pair) -> set<T> / (bitset<N> pair) -> bitset<N> / (bitset<N>, integral range) -> set<T> — 集合の対称差

/// 片方だけに含まれる要素の集合を求める。
///
/// 引数 `a / b`: 同じset型2つ、一般range2つ、同じ幅のbitset2つ、またはbitsetと整数range。
///
/// 戻り値: 同型set系は同じ型を返し、多重集合の各値の個数はabs(a個数-b個数)。一般rangeは重複を除く`set<common_type_t<...>>`。bitset同士は同幅bitset、混在は立ちbitの位置をllの値として集合化。
///
/// 注意: 入力を変更せず結果を確保。同型setは第1入力の比較器/hash/等価判定を保持し、双方の順序/等価関係が一致すること。一般rangeは共通型への変換が値を保つこと。
///
/// 呼び分け: 同じmultiset型は多重度を保持しますが、異種rangeの形式は多重度を捨てます。rangeにはconstで走査できるものを使います。比較・挿入/hash費用に応じた時間、結果と作業集合分のメモリ。
///
/// 例: `print(set_symmetric_difference_of(vi{1,2,2},vi{2,3}));`
template <class Set>
requires ac_detail::algorithm::is_set_container_v<Set>
Set set_symmetric_difference_of(const Set& a, const Set& b) {
    return ::ac_detail::set_algebra::set_symmetric_difference_of(a, b);
}

// @acf fn set_is_subset — (set pair) / (range pair) / (bitset<N> pair) / (bitset<N>, integral range) -> bool — 集合の包含判定

/// 第1集合が第2集合に含まれるか判定する。
///
/// 引数 `subset / superset`: 部分集合、全体集合の順。同型set、range、bitset、bitsetと整数rangeの混在。
///
/// 戻り値: bool。同じ多重集合型は個数も比較、一般rangeは重複を無視。空のsubsetはtrue。bitsetは立ちbitの位置を要素として扱います。
///
/// 注意: 入力を変更しません。同型setの比較/等価関係は双方で一致が必要。異種rangeは共通型の集合にして比較するため変換が値を保つこと。
///
/// 呼び分け: set_is_subsetは上の引数順で呼び出します。
///
/// 例: `print(set_is_subset(vi{1,1},vi{1,2}));`
template <class Set>
requires ac_detail::algorithm::is_set_container_v<Set>
bool set_is_subset(const Set& subset, const Set& superset) {
    return ::ac_detail::set_algebra::set_is_subset(subset, superset);
}

// General ranges use mathematical set semantics and return an ordered set.
/// 集合の和集合を求める。
///
/// 引数 `a / b`: 同じset型2つ、一般range2つ、同じ幅のbitset2つ、またはbitsetと整数range。
///
/// 戻り値: 同型set系は同じ型を返し、多重集合の各値の個数はmax(a個数,b個数)。一般rangeは重複を除く`set<common_type_t<...>>`。bitset同士は同幅bitset、混在は立ちbitの位置をllの値として集合化。
///
/// 注意: 入力を変更せず結果を確保。同型setは第1入力の比較器/hash/等価判定を保持し、双方の順序/等価関係が一致すること。一般rangeは共通型への変換が値を保つこと。
///
/// 呼び分け: 同じmultiset型は多重度を保持しますが、異種rangeの形式は多重度を捨てます。rangeにはconstで走査できるものを使います。比較・挿入/hash費用に応じた時間、結果と作業集合分のメモリ。
///
/// 例: `print(set_union_of(vi{1,2,2},vi{2,3}));`
template <ranges::input_range A, ranges::input_range B>
requires ranges::input_range<const A> && ranges::input_range<const B> &&
         (!ac_detail::algorithm::is_same_set_container_pair_v<A, B>)
auto set_union_of(const A& a, const B& b) {
    return ::ac_detail::set_algebra::set_union_of(a, b);
}

/// 集合の積集合を求める。
///
/// 引数 `a / b`: 同じset型2つ、一般range2つ、同じ幅のbitset2つ、またはbitsetと整数range。
///
/// 戻り値: 同型set系は同じ型を返し、多重集合の各値の個数はmin(a個数,b個数)。一般rangeは重複を除く`set<common_type_t<...>>`。bitset同士は同幅bitset、混在は立ちbitの位置をllの値として集合化。
///
/// 注意: 入力を変更せず結果を確保。同型setは第1入力の比較器/hash/等価判定を保持し、双方の順序/等価関係が一致すること。一般rangeは共通型への変換が値を保つこと。
///
/// 呼び分け: 同じmultiset型は多重度を保持しますが、異種rangeの形式は多重度を捨てます。rangeにはconstで走査できるものを使います。比較・挿入/hash費用に応じた時間、結果と作業集合分のメモリ。
///
/// 例: `print(set_intersection_of(vi{1,2,2},vi{2,3}));`
template <ranges::input_range A, ranges::input_range B>
requires ranges::input_range<const A> && ranges::input_range<const B> &&
         (!ac_detail::algorithm::is_same_set_container_pair_v<A, B>)
auto set_intersection_of(const A& a, const B& b) {
    return ::ac_detail::set_algebra::set_intersection_of(a, b);
}

/// 第1集合から第2集合の要素を除く。
///
/// 引数 `a / b`: 同じset型2つ、一般range2つ、同じ幅のbitset2つ、またはbitsetと整数range。
///
/// 戻り値: 同型set系は同じ型を返し、多重集合の各値の個数はmax(a個数-b個数,0)。一般rangeは重複を除く`set<common_type_t<...>>`。bitset同士は同幅bitset、混在は立ちbitの位置をllの値として集合化。
///
/// 注意: 入力を変更せず結果を確保。同型setは第1入力の比較器/hash/等価判定を保持し、双方の順序/等価関係が一致すること。一般rangeは共通型への変換が値を保つこと。
///
/// 呼び分け: 同じmultiset型は多重度を保持しますが、異種rangeの形式は多重度を捨てます。rangeにはconstで走査できるものを使います。比較・挿入/hash費用に応じた時間、結果と作業集合分のメモリ。
///
/// 例: `print(set_difference_of(vi{1,2,2},vi{2,3}));`
template <ranges::input_range A, ranges::input_range B>
requires ranges::input_range<const A> && ranges::input_range<const B> &&
         (!ac_detail::algorithm::is_same_set_container_pair_v<A, B>)
auto set_difference_of(const A& a, const B& b) {
    return ::ac_detail::set_algebra::set_difference_of(a, b);
}

/// 片方だけに含まれる要素の集合を求める。
///
/// 引数 `a / b`: 同じset型2つ、一般range2つ、同じ幅のbitset2つ、またはbitsetと整数range。
///
/// 戻り値: 同型set系は同じ型を返し、多重集合の各値の個数はabs(a個数-b個数)。一般rangeは重複を除く`set<common_type_t<...>>`。bitset同士は同幅bitset、混在は立ちbitの位置をllの値として集合化。
///
/// 注意: 入力を変更せず結果を確保。同型setは第1入力の比較器/hash/等価判定を保持し、双方の順序/等価関係が一致すること。一般rangeは共通型への変換が値を保つこと。
///
/// 呼び分け: 同じmultiset型は多重度を保持しますが、異種rangeの形式は多重度を捨てます。rangeにはconstで走査できるものを使います。比較・挿入/hash費用に応じた時間、結果と作業集合分のメモリ。
///
/// 例: `print(set_symmetric_difference_of(vi{1,2,2},vi{2,3}));`
template <ranges::input_range A, ranges::input_range B>
requires ranges::input_range<const A> && ranges::input_range<const B> &&
         (!ac_detail::algorithm::is_same_set_container_pair_v<A, B>)
auto set_symmetric_difference_of(const A& a, const B& b) {
    return ::ac_detail::set_algebra::set_symmetric_difference_of(a, b);
}

/// 第1集合が第2集合に含まれるか判定する。
///
/// 引数 `subset / superset`: 部分集合、全体集合の順。同型set、range、bitset、bitsetと整数rangeの混在。
///
/// 戻り値: bool。同じ多重集合型は個数も比較、一般rangeは重複を無視。空のsubsetはtrue。bitsetは立ちbitの位置を要素として扱います。
///
/// 注意: 入力を変更しません。同型setの比較/等価関係は双方で一致が必要。異種rangeは共通型の集合にして比較するため変換が値を保つこと。
///
/// 呼び分け: set_is_subsetは上の引数順で呼び出します。
///
/// 例: `print(set_is_subset(vi{1,1},vi{1,2}));`
template <ranges::input_range A, ranges::input_range B>
requires ranges::input_range<const A> && ranges::input_range<const B> &&
         (!ac_detail::algorithm::is_same_set_container_pair_v<A, B>)
bool set_is_subset(const A& subset, const B& superset) {
    return ::ac_detail::set_algebra::set_is_subset(subset, superset);
}

// A finite complement needs its universe; bitset<N> uses all N positions by default.
// @acf fn set_complement_of — (universe, subset) -> set<T> / same set container / (bitset<N>) -> bitset<N> / (bitset<N>, integral range) -> set<T> — 補集合

/// 指定した全体集合に対する補集合を求める。
///
/// 引数 `universe / subset`: 全体集合、除く集合の順。
///
/// 引数 `values（1引数版）`: N個のbit位置を全体集合として反転する。
///
/// 戻り値: 2引数版はset_difference_of(universe,subset)と同じ型・多重度。1引数bitset版だけN bit全体を反転。subsetの全体集合外の値は影響しません。
///
/// 注意: 入力を変更せず結果を確保。一般range/同型setは差集合の制約と費用に従います。
///
/// 呼び分け: 有限の補集合にはuniverseを明示。bitsetと整数rangeを混ぜる場合は立ちbit位置が値になります。
///
/// 例: `print(set_complement_of(vi{0,1,2},vi{1,9}));`
template <ranges::input_range Universe, ranges::input_range Subset>
requires ranges::input_range<const Universe> && ranges::input_range<const Subset>
auto set_complement_of(const Universe& universe, const Subset& subset) {
    return set_difference_of(universe, subset);
}

/// 指定した全体集合に対する補集合を求める。
///
/// 引数 `universe / subset`: 全体集合、除く集合の順。
///
/// 引数 `values（1引数版）`: N個のbit位置を全体集合として反転する。
///
/// 戻り値: 2引数版はset_difference_of(universe,subset)と同じ型・多重度。1引数bitset版だけN bit全体を反転。subsetの全体集合外の値は影響しません。
///
/// 注意: 入力を変更せず結果を確保。一般range/同型setは差集合の制約と費用に従います。
///
/// 呼び分け: 有限の補集合にはuniverseを明示。bitsetと整数rangeを混ぜる場合は立ちbit位置が値になります。
///
/// 例: `print(set_complement_of(vi{0,1,2},vi{1,9}));`
template <size_t N>
bitset<N> set_complement_of(const bitset<N>& values) {
    return ~values;
}

/// 指定した全体集合に対する補集合を求める。
///
/// 引数 `universe / subset`: 全体集合、除く集合の順。
///
/// 引数 `values（1引数版）`: N個のbit位置を全体集合として反転する。
///
/// 戻り値: 2引数版はset_difference_of(universe,subset)と同じ型・多重度。1引数bitset版だけN bit全体を反転。subsetの全体集合外の値は影響しません。
///
/// 注意: 入力を変更せず結果を確保。一般range/同型setは差集合の制約と費用に従います。
///
/// 呼び分け: 有限の補集合にはuniverseを明示。bitsetと整数rangeを混ぜる場合は立ちbit位置が値になります。
///
/// 例: `print(set_complement_of(vi{0,1,2},vi{1,9}));`
template <size_t N>
bitset<N> set_complement_of(const bitset<N>& universe,
                            const bitset<N>& subset) {
    return universe & ~subset;
}

// @acf fn set_cartesian_product_of — (range, range) / (bitset, range) / (range, bitset) -> set<pair<T,U>> — 直積集合

/// 2集合の直積を重複のないpair集合として作る。
///
/// 引数 `a / b`: constで走査できるrangeまたはbitset。pairが辞書順で比較可能なこと。
///
/// 戻り値: `set<pair<X,Y>>`。一般rangeは要素の型を保持、bitsetとの混在では位置の型はll、bitset同士はsize_t。片方が空なら空。重複pairは1個。
///
/// 注意: 入力を変更せず組を挿入。重複を含む入力の組数分走査しsetへの挿入費用が掛かります。結果メモリは異なるpair数に比例。
///
/// 呼び分け: 順序付きpairで、第1入力と第2入力の順を保持します。
template <ranges::input_range A, ranges::input_range B>
requires ranges::input_range<const A> && ranges::input_range<const B>
auto set_cartesian_product_of(const A& a, const B& b) {
    return ::ac_detail::set_algebra::set_cartesian_product_of(a, b);
}

/// 2集合の直積を重複のないpair集合として作る。
///
/// 引数 `a / b`: constで走査できるrangeまたはbitset。pairが辞書順で比較可能なこと。
///
/// 戻り値: `set<pair<X,Y>>`。一般rangeは要素の型を保持、bitsetとの混在では位置の型はll、bitset同士はsize_t。片方が空なら空。重複pairは1個。
///
/// 注意: 入力を変更せず組を挿入。重複を含む入力の組数分走査しsetへの挿入費用が掛かります。結果メモリは異なるpair数に比例。
///
/// 呼び分け: 順序付きpairで、第1入力と第2入力の順を保持します。
template <size_t N, size_t M>
set<pair<size_t, size_t>> set_cartesian_product_of(const bitset<N>& a,
                                                    const bitset<M>& b) {
    set<pair<size_t, size_t>> result;
    for (size_t i = 0; i < N; ++i) {
        if (!a[i]) continue;
        for (size_t j = 0; j < M; ++j)
            if (b[j]) result.emplace(i, j);
    }
    return result;
}

/// 集合の和集合を求める。
///
/// 引数 `a / b`: 同じset型2つ、一般range2つ、同じ幅のbitset2つ、またはbitsetと整数range。
///
/// 戻り値: 同型set系は同じ型を返し、多重集合の各値の個数はmax(a個数,b個数)。一般rangeは重複を除く`set<common_type_t<...>>`。bitset同士は同幅bitset、混在は立ちbitの位置をllの値として集合化。
///
/// 注意: 入力を変更せず結果を確保。同型setは第1入力の比較器/hash/等価判定を保持し、双方の順序/等価関係が一致すること。一般rangeは共通型への変換が値を保つこと。
///
/// 呼び分け: 同じmultiset型は多重度を保持しますが、異種rangeの形式は多重度を捨てます。rangeにはconstで走査できるものを使います。比較・挿入/hash費用に応じた時間、結果と作業集合分のメモリ。
///
/// 例: `print(set_union_of(vi{1,2,2},vi{2,3}));`
template <size_t N>
bitset<N> set_union_of(const bitset<N>& a, const bitset<N>& b) {
    return a | b;
}

/// 集合の積集合を求める。
///
/// 引数 `a / b`: 同じset型2つ、一般range2つ、同じ幅のbitset2つ、またはbitsetと整数range。
///
/// 戻り値: 同型set系は同じ型を返し、多重集合の各値の個数はmin(a個数,b個数)。一般rangeは重複を除く`set<common_type_t<...>>`。bitset同士は同幅bitset、混在は立ちbitの位置をllの値として集合化。
///
/// 注意: 入力を変更せず結果を確保。同型setは第1入力の比較器/hash/等価判定を保持し、双方の順序/等価関係が一致すること。一般rangeは共通型への変換が値を保つこと。
///
/// 呼び分け: 同じmultiset型は多重度を保持しますが、異種rangeの形式は多重度を捨てます。rangeにはconstで走査できるものを使います。比較・挿入/hash費用に応じた時間、結果と作業集合分のメモリ。
///
/// 例: `print(set_intersection_of(vi{1,2,2},vi{2,3}));`
template <size_t N>
bitset<N> set_intersection_of(const bitset<N>& a, const bitset<N>& b) {
    return a & b;
}

/// 第1集合から第2集合の要素を除く。
///
/// 引数 `a / b`: 同じset型2つ、一般range2つ、同じ幅のbitset2つ、またはbitsetと整数range。
///
/// 戻り値: 同型set系は同じ型を返し、多重集合の各値の個数はmax(a個数-b個数,0)。一般rangeは重複を除く`set<common_type_t<...>>`。bitset同士は同幅bitset、混在は立ちbitの位置をllの値として集合化。
///
/// 注意: 入力を変更せず結果を確保。同型setは第1入力の比較器/hash/等価判定を保持し、双方の順序/等価関係が一致すること。一般rangeは共通型への変換が値を保つこと。
///
/// 呼び分け: 同じmultiset型は多重度を保持しますが、異種rangeの形式は多重度を捨てます。rangeにはconstで走査できるものを使います。比較・挿入/hash費用に応じた時間、結果と作業集合分のメモリ。
///
/// 例: `print(set_difference_of(vi{1,2,2},vi{2,3}));`
template <size_t N>
bitset<N> set_difference_of(const bitset<N>& a, const bitset<N>& b) {
    return a & ~b;
}

/// 片方だけに含まれる要素の集合を求める。
///
/// 引数 `a / b`: 同じset型2つ、一般range2つ、同じ幅のbitset2つ、またはbitsetと整数range。
///
/// 戻り値: 同型set系は同じ型を返し、多重集合の各値の個数はabs(a個数-b個数)。一般rangeは重複を除く`set<common_type_t<...>>`。bitset同士は同幅bitset、混在は立ちbitの位置をllの値として集合化。
///
/// 注意: 入力を変更せず結果を確保。同型setは第1入力の比較器/hash/等価判定を保持し、双方の順序/等価関係が一致すること。一般rangeは共通型への変換が値を保つこと。
///
/// 呼び分け: 同じmultiset型は多重度を保持しますが、異種rangeの形式は多重度を捨てます。rangeにはconstで走査できるものを使います。比較・挿入/hash費用に応じた時間、結果と作業集合分のメモリ。
///
/// 例: `print(set_symmetric_difference_of(vi{1,2,2},vi{2,3}));`
template <size_t N>
bitset<N> set_symmetric_difference_of(const bitset<N>& a,
                                      const bitset<N>& b) {
    return a ^ b;
}

/// 第1集合が第2集合に含まれるか判定する。
///
/// 引数 `subset / superset`: 部分集合、全体集合の順。同型set、range、bitset、bitsetと整数rangeの混在。
///
/// 戻り値: bool。同じ多重集合型は個数も比較、一般rangeは重複を無視。空のsubsetはtrue。bitsetは立ちbitの位置を要素として扱います。
///
/// 注意: 入力を変更しません。同型setの比較/等価関係は双方で一致が必要。異種rangeは共通型の集合にして比較するため変換が値を保つこと。
///
/// 呼び分け: set_is_subsetは上の引数順で呼び出します。
///
/// 例: `print(set_is_subset(vi{1,1},vi{1,2}));`
template <size_t N>
bool set_is_subset(const bitset<N>& subset, const bitset<N>& superset) {
    return (subset & superset) == subset;
}

// A bitset is interpreted as the set of its zero-based bit positions when mixed with a range.
/// 集合の和集合を求める。
///
/// 引数 `a / b`: 同じset型2つ、一般range2つ、同じ幅のbitset2つ、またはbitsetと整数range。
///
/// 戻り値: 同型set系は同じ型を返し、多重集合の各値の個数はmax(a個数,b個数)。一般rangeは重複を除く`set<common_type_t<...>>`。bitset同士は同幅bitset、混在は立ちbitの位置をllの値として集合化。
///
/// 注意: 入力を変更せず結果を確保。同型setは第1入力の比較器/hash/等価判定を保持し、双方の順序/等価関係が一致すること。一般rangeは共通型への変換が値を保つこと。
///
/// 呼び分け: 同じmultiset型は多重度を保持しますが、異種rangeの形式は多重度を捨てます。rangeにはconstで走査できるものを使います。比較・挿入/hash費用に応じた時間、結果と作業集合分のメモリ。
///
/// 例: `print(set_union_of(vi{1,2,2},vi{2,3}));`
template <size_t N, ranges::input_range R>
requires ranges::input_range<const R> && is_integral_v<ranges::range_value_t<R>>
auto set_union_of(const bitset<N>& a, const R& b) {
    return set_union_of(ac_detail::algorithm::bitset_indices(a), b);
}

/// 集合の和集合を求める。
///
/// 引数 `a / b`: 同じset型2つ、一般range2つ、同じ幅のbitset2つ、またはbitsetと整数range。
///
/// 戻り値: 同型set系は同じ型を返し、多重集合の各値の個数はmax(a個数,b個数)。一般rangeは重複を除く`set<common_type_t<...>>`。bitset同士は同幅bitset、混在は立ちbitの位置をllの値として集合化。
///
/// 注意: 入力を変更せず結果を確保。同型setは第1入力の比較器/hash/等価判定を保持し、双方の順序/等価関係が一致すること。一般rangeは共通型への変換が値を保つこと。
///
/// 呼び分け: 同じmultiset型は多重度を保持しますが、異種rangeの形式は多重度を捨てます。rangeにはconstで走査できるものを使います。比較・挿入/hash費用に応じた時間、結果と作業集合分のメモリ。
///
/// 例: `print(set_union_of(vi{1,2,2},vi{2,3}));`
template <ranges::input_range R, size_t N>
requires ranges::input_range<const R> && is_integral_v<ranges::range_value_t<R>>
auto set_union_of(const R& a, const bitset<N>& b) {
    return set_union_of(a, ac_detail::algorithm::bitset_indices(b));
}

/// 集合の積集合を求める。
///
/// 引数 `a / b`: 同じset型2つ、一般range2つ、同じ幅のbitset2つ、またはbitsetと整数range。
///
/// 戻り値: 同型set系は同じ型を返し、多重集合の各値の個数はmin(a個数,b個数)。一般rangeは重複を除く`set<common_type_t<...>>`。bitset同士は同幅bitset、混在は立ちbitの位置をllの値として集合化。
///
/// 注意: 入力を変更せず結果を確保。同型setは第1入力の比較器/hash/等価判定を保持し、双方の順序/等価関係が一致すること。一般rangeは共通型への変換が値を保つこと。
///
/// 呼び分け: 同じmultiset型は多重度を保持しますが、異種rangeの形式は多重度を捨てます。rangeにはconstで走査できるものを使います。比較・挿入/hash費用に応じた時間、結果と作業集合分のメモリ。
///
/// 例: `print(set_intersection_of(vi{1,2,2},vi{2,3}));`
template <size_t N, ranges::input_range R>
requires ranges::input_range<const R> && is_integral_v<ranges::range_value_t<R>>
auto set_intersection_of(const bitset<N>& a, const R& b) {
    return set_intersection_of(ac_detail::algorithm::bitset_indices(a), b);
}

/// 集合の積集合を求める。
///
/// 引数 `a / b`: 同じset型2つ、一般range2つ、同じ幅のbitset2つ、またはbitsetと整数range。
///
/// 戻り値: 同型set系は同じ型を返し、多重集合の各値の個数はmin(a個数,b個数)。一般rangeは重複を除く`set<common_type_t<...>>`。bitset同士は同幅bitset、混在は立ちbitの位置をllの値として集合化。
///
/// 注意: 入力を変更せず結果を確保。同型setは第1入力の比較器/hash/等価判定を保持し、双方の順序/等価関係が一致すること。一般rangeは共通型への変換が値を保つこと。
///
/// 呼び分け: 同じmultiset型は多重度を保持しますが、異種rangeの形式は多重度を捨てます。rangeにはconstで走査できるものを使います。比較・挿入/hash費用に応じた時間、結果と作業集合分のメモリ。
///
/// 例: `print(set_intersection_of(vi{1,2,2},vi{2,3}));`
template <ranges::input_range R, size_t N>
requires ranges::input_range<const R> && is_integral_v<ranges::range_value_t<R>>
auto set_intersection_of(const R& a, const bitset<N>& b) {
    return set_intersection_of(a, ac_detail::algorithm::bitset_indices(b));
}

/// 第1集合から第2集合の要素を除く。
///
/// 引数 `a / b`: 同じset型2つ、一般range2つ、同じ幅のbitset2つ、またはbitsetと整数range。
///
/// 戻り値: 同型set系は同じ型を返し、多重集合の各値の個数はmax(a個数-b個数,0)。一般rangeは重複を除く`set<common_type_t<...>>`。bitset同士は同幅bitset、混在は立ちbitの位置をllの値として集合化。
///
/// 注意: 入力を変更せず結果を確保。同型setは第1入力の比較器/hash/等価判定を保持し、双方の順序/等価関係が一致すること。一般rangeは共通型への変換が値を保つこと。
///
/// 呼び分け: 同じmultiset型は多重度を保持しますが、異種rangeの形式は多重度を捨てます。rangeにはconstで走査できるものを使います。比較・挿入/hash費用に応じた時間、結果と作業集合分のメモリ。
///
/// 例: `print(set_difference_of(vi{1,2,2},vi{2,3}));`
template <size_t N, ranges::input_range R>
requires ranges::input_range<const R> && is_integral_v<ranges::range_value_t<R>>
auto set_difference_of(const bitset<N>& a, const R& b) {
    return set_difference_of(ac_detail::algorithm::bitset_indices(a), b);
}

/// 第1集合から第2集合の要素を除く。
///
/// 引数 `a / b`: 同じset型2つ、一般range2つ、同じ幅のbitset2つ、またはbitsetと整数range。
///
/// 戻り値: 同型set系は同じ型を返し、多重集合の各値の個数はmax(a個数-b個数,0)。一般rangeは重複を除く`set<common_type_t<...>>`。bitset同士は同幅bitset、混在は立ちbitの位置をllの値として集合化。
///
/// 注意: 入力を変更せず結果を確保。同型setは第1入力の比較器/hash/等価判定を保持し、双方の順序/等価関係が一致すること。一般rangeは共通型への変換が値を保つこと。
///
/// 呼び分け: 同じmultiset型は多重度を保持しますが、異種rangeの形式は多重度を捨てます。rangeにはconstで走査できるものを使います。比較・挿入/hash費用に応じた時間、結果と作業集合分のメモリ。
///
/// 例: `print(set_difference_of(vi{1,2,2},vi{2,3}));`
template <ranges::input_range R, size_t N>
requires ranges::input_range<const R> && is_integral_v<ranges::range_value_t<R>>
auto set_difference_of(const R& a, const bitset<N>& b) {
    return set_difference_of(a, ac_detail::algorithm::bitset_indices(b));
}

/// 片方だけに含まれる要素の集合を求める。
///
/// 引数 `a / b`: 同じset型2つ、一般range2つ、同じ幅のbitset2つ、またはbitsetと整数range。
///
/// 戻り値: 同型set系は同じ型を返し、多重集合の各値の個数はabs(a個数-b個数)。一般rangeは重複を除く`set<common_type_t<...>>`。bitset同士は同幅bitset、混在は立ちbitの位置をllの値として集合化。
///
/// 注意: 入力を変更せず結果を確保。同型setは第1入力の比較器/hash/等価判定を保持し、双方の順序/等価関係が一致すること。一般rangeは共通型への変換が値を保つこと。
///
/// 呼び分け: 同じmultiset型は多重度を保持しますが、異種rangeの形式は多重度を捨てます。rangeにはconstで走査できるものを使います。比較・挿入/hash費用に応じた時間、結果と作業集合分のメモリ。
///
/// 例: `print(set_symmetric_difference_of(vi{1,2,2},vi{2,3}));`
template <size_t N, ranges::input_range R>
requires ranges::input_range<const R> && is_integral_v<ranges::range_value_t<R>>
auto set_symmetric_difference_of(const bitset<N>& a, const R& b) {
    return set_symmetric_difference_of(ac_detail::algorithm::bitset_indices(a), b);
}

/// 片方だけに含まれる要素の集合を求める。
///
/// 引数 `a / b`: 同じset型2つ、一般range2つ、同じ幅のbitset2つ、またはbitsetと整数range。
///
/// 戻り値: 同型set系は同じ型を返し、多重集合の各値の個数はabs(a個数-b個数)。一般rangeは重複を除く`set<common_type_t<...>>`。bitset同士は同幅bitset、混在は立ちbitの位置をllの値として集合化。
///
/// 注意: 入力を変更せず結果を確保。同型setは第1入力の比較器/hash/等価判定を保持し、双方の順序/等価関係が一致すること。一般rangeは共通型への変換が値を保つこと。
///
/// 呼び分け: 同じmultiset型は多重度を保持しますが、異種rangeの形式は多重度を捨てます。rangeにはconstで走査できるものを使います。比較・挿入/hash費用に応じた時間、結果と作業集合分のメモリ。
///
/// 例: `print(set_symmetric_difference_of(vi{1,2,2},vi{2,3}));`
template <ranges::input_range R, size_t N>
requires ranges::input_range<const R> && is_integral_v<ranges::range_value_t<R>>
auto set_symmetric_difference_of(const R& a, const bitset<N>& b) {
    return set_symmetric_difference_of(a, ac_detail::algorithm::bitset_indices(b));
}

/// 第1集合が第2集合に含まれるか判定する。
///
/// 引数 `subset / superset`: 部分集合、全体集合の順。同型set、range、bitset、bitsetと整数rangeの混在。
///
/// 戻り値: bool。同じ多重集合型は個数も比較、一般rangeは重複を無視。空のsubsetはtrue。bitsetは立ちbitの位置を要素として扱います。
///
/// 注意: 入力を変更しません。同型setの比較/等価関係は双方で一致が必要。異種rangeは共通型の集合にして比較するため変換が値を保つこと。
///
/// 呼び分け: set_is_subsetは上の引数順で呼び出します。
///
/// 例: `print(set_is_subset(vi{1,1},vi{1,2}));`
template <size_t N, ranges::input_range R>
requires ranges::input_range<const R> && is_integral_v<ranges::range_value_t<R>>
bool set_is_subset(const bitset<N>& subset, const R& superset) {
    return set_is_subset(ac_detail::algorithm::bitset_indices(subset), superset);
}

/// 第1集合が第2集合に含まれるか判定する。
///
/// 引数 `subset / superset`: 部分集合、全体集合の順。同型set、range、bitset、bitsetと整数rangeの混在。
///
/// 戻り値: bool。同じ多重集合型は個数も比較、一般rangeは重複を無視。空のsubsetはtrue。bitsetは立ちbitの位置を要素として扱います。
///
/// 注意: 入力を変更しません。同型setの比較/等価関係は双方で一致が必要。異種rangeは共通型の集合にして比較するため変換が値を保つこと。
///
/// 呼び分け: set_is_subsetは上の引数順で呼び出します。
///
/// 例: `print(set_is_subset(vi{1,1},vi{1,2}));`
template <ranges::input_range R, size_t N>
requires ranges::input_range<const R> && is_integral_v<ranges::range_value_t<R>>
bool set_is_subset(const R& subset, const bitset<N>& superset) {
    return set_is_subset(subset, ac_detail::algorithm::bitset_indices(superset));
}

/// 指定した全体集合に対する補集合を求める。
///
/// 引数 `universe / subset`: 全体集合、除く集合の順。
///
/// 引数 `values（1引数版）`: N個のbit位置を全体集合として反転する。
///
/// 戻り値: 2引数版はset_difference_of(universe,subset)と同じ型・多重度。1引数bitset版だけN bit全体を反転。subsetの全体集合外の値は影響しません。
///
/// 注意: 入力を変更せず結果を確保。一般range/同型setは差集合の制約と費用に従います。
///
/// 呼び分け: 有限の補集合にはuniverseを明示。bitsetと整数rangeを混ぜる場合は立ちbit位置が値になります。
///
/// 例: `print(set_complement_of(vi{0,1,2},vi{1,9}));`
template <size_t N, ranges::input_range R>
requires ranges::input_range<const R> && is_integral_v<ranges::range_value_t<R>>
auto set_complement_of(const bitset<N>& universe, const R& subset) {
    return set_difference_of(ac_detail::algorithm::bitset_indices(universe), subset);
}

/// 指定した全体集合に対する補集合を求める。
///
/// 引数 `universe / subset`: 全体集合、除く集合の順。
///
/// 引数 `values（1引数版）`: N個のbit位置を全体集合として反転する。
///
/// 戻り値: 2引数版はset_difference_of(universe,subset)と同じ型・多重度。1引数bitset版だけN bit全体を反転。subsetの全体集合外の値は影響しません。
///
/// 注意: 入力を変更せず結果を確保。一般range/同型setは差集合の制約と費用に従います。
///
/// 呼び分け: 有限の補集合にはuniverseを明示。bitsetと整数rangeを混ぜる場合は立ちbit位置が値になります。
///
/// 例: `print(set_complement_of(vi{0,1,2},vi{1,9}));`
template <ranges::input_range R, size_t N>
requires ranges::input_range<const R> && is_integral_v<ranges::range_value_t<R>>
auto set_complement_of(const R& universe, const bitset<N>& subset) {
    return set_difference_of(universe, ac_detail::algorithm::bitset_indices(subset));
}

/// 2集合の直積を重複のないpair集合として作る。
///
/// 引数 `a / b`: constで走査できるrangeまたはbitset。pairが辞書順で比較可能なこと。
///
/// 戻り値: `set<pair<X,Y>>`。一般rangeは要素の型を保持、bitsetとの混在では位置の型はll、bitset同士はsize_t。片方が空なら空。重複pairは1個。
///
/// 注意: 入力を変更せず組を挿入。重複を含む入力の組数分走査しsetへの挿入費用が掛かります。結果メモリは異なるpair数に比例。
///
/// 呼び分け: 順序付きpairで、第1入力と第2入力の順を保持します。
template <size_t N, ranges::input_range R>
requires ranges::input_range<const R>
auto set_cartesian_product_of(const bitset<N>& a, const R& b) {
    return set_cartesian_product_of(ac_detail::algorithm::bitset_indices(a), b);
}

/// 2集合の直積を重複のないpair集合として作る。
///
/// 引数 `a / b`: constで走査できるrangeまたはbitset。pairが辞書順で比較可能なこと。
///
/// 戻り値: `set<pair<X,Y>>`。一般rangeは要素の型を保持、bitsetとの混在では位置の型はll、bitset同士はsize_t。片方が空なら空。重複pairは1個。
///
/// 注意: 入力を変更せず組を挿入。重複を含む入力の組数分走査しsetへの挿入費用が掛かります。結果メモリは異なるpair数に比例。
///
/// 呼び分け: 順序付きpairで、第1入力と第2入力の順を保持します。
template <ranges::input_range R, size_t N>
requires ranges::input_range<const R>
auto set_cartesian_product_of(const R& a, const bitset<N>& b) {
    return set_cartesian_product_of(a, ac_detail::algorithm::bitset_indices(b));
}

// @acf fn each_pair — (int n, F function) -> void — 0 <= i < j < n の各ペアを走査

/// 添字の組i<jを順にcallbackで処理する。
///
/// 引数 `n`: 非負の要素数。添字は0..n-1。
///
/// 引数 `function`: function(i,j)として呼ぶcallable。
///
/// 戻り値: void。i昇順、同じiではj昇順。n=0は呼び出しなし。
///
/// 注意: callbackを実行。時間O(n^2)（callback除く）、追加メモリO(1)。
///
/// 呼び分け: each_pairは上の引数順で呼び出します。
template <class F>
constexpr void each_pair(int n, F&& function) {
    ::ac_detail::algorithm::each_pair(n, std::forward<F>(function));
}

// @acf fn each_pair_eq — (int n, F function) -> void — 0 <= i <= j < n の各ペアを走査

/// 添字の組i<=jを順にcallbackで処理する。
///
/// 引数 `n`: 非負の要素数。添字は0..n-1。
///
/// 引数 `function`: function(i,j)として呼ぶcallable。
///
/// 戻り値: void。i昇順、同じiではj昇順。n=0は呼び出しなし。
///
/// 注意: callbackを実行。時間O(n^2)（callback除く）、追加メモリO(1)。
///
/// 呼び分け: each_pair_eqは上の引数順で呼び出します。
template <class F>
constexpr void each_pair_eq(int n, F&& function) {
    ::ac_detail::algorithm::each_pair_eq(n, std::forward<F>(function));
}

// @acf fn each_ordered_pair — (int n, F function) -> void — 相異なる順序付き添字ペアを走査

/// 添字の組i!=jを順にcallbackで処理する。
///
/// 引数 `n`: 非負の要素数。添字は0..n-1。
///
/// 引数 `function`: function(i,j)として呼ぶcallable。
///
/// 戻り値: void。i昇順、同じiではj昇順。n=0は呼び出しなし。
///
/// 注意: callbackを実行。時間O(n^2)（callback除く）、追加メモリO(1)。
///
/// 呼び分け: each_ordered_pairは上の引数順で呼び出します。
template <class F>
constexpr void each_ordered_pair(int n, F&& function) {
    ::ac_detail::algorithm::each_ordered_pair(n, std::forward<F>(function));
}

// @acf fn all_pairs — (int n, Predicate predicate) -> bool — すべての i < j が条件を満たすか判定

/// 0<=i<j<nの組について条件が全て真か判定する。
///
/// 引数 `n`: 非負の要素数。
///
/// 引数 `predicate`: predicate(i,j)で真偽を返すcallable。
///
/// 戻り値: bool。n<=1は組がなくtrue。
///
/// 注意: i,j昇順で最初の偽で終了。時間O(n^2)、追加メモリO(1)、callback副作用は別。
///
/// 呼び分け: all_pairsは上の引数順で呼び出します。
///
/// 例: `print(all_pairs(3,[](int i,int j){return j-i==2;}));`
template <class Predicate>
constexpr bool all_pairs(int n, Predicate&& predicate) {
    return ::ac_detail::algorithm::all_pairs(n, std::forward<Predicate>(predicate));
}

// @acf fn any_pair — (int n, Predicate predicate) -> bool — 条件を満たす i < j があるか判定

/// 0<=i<j<nの組について条件が少なくとも1つ真か判定する。
///
/// 引数 `n`: 非負の要素数。
///
/// 引数 `predicate`: predicate(i,j)で真偽を返すcallable。
///
/// 戻り値: bool。n<=1は組がなくfalse。
///
/// 注意: i,j昇順で最初の真で終了。時間O(n^2)、追加メモリO(1)、callback副作用は別。
///
/// 呼び分け: any_pairは上の引数順で呼び出します。
///
/// 例: `print(any_pair(3,[](int i,int j){return j-i==2;}));`
template <class Predicate>
constexpr bool any_pair(int n, Predicate&& predicate) {
    return ::ac_detail::algorithm::any_pair(n, std::forward<Predicate>(predicate));
}

// @acf fn map_char — (char c, string_view from, string_view to) -> char — 対応表に従い1文字を変換

/// 対応表の最初の一致位置を使い、1文字を別の文字へ変換する。
///
/// 引数 `c`: 変換する1バイト。
///
/// 引数 `from`: 変換元の文字列。
///
/// 引数 `to`: fromと同じ長さの変換先。
///
/// 戻り値: char。fromの最初のcに対応するtoの文字。長さ不一致・c不在はinvalid_argument。
///
/// 注意: 入力を変更せず探索。時間O(from長)、文字列コピーなし。
///
/// 呼び分け: map_charは上の引数順で呼び出します。
///
/// 例: `print(map_char('a',"abc","XYZ"));`
constexpr char map_char(char c, std::string_view from, std::string_view to) {
    return ::ac_detail::text::map_char(c, from, to);
}

// @acf fn subset_zeta_transform — (vector<T>& values) -> bool — 部分集合の包含和変換をin-placeで行う

/// 部分集合の包含和へ変換する。
///
/// 引数 `values`: 長さが正の2冪2^Kの配列。加算が成立し中間値を表せること。
///
/// 戻り値: boolで常にtrue。値をin-placeで上書き。長さ0/非2冪はinvalid_argument。長さ1はそのまま。
///
/// 注意: 入力を変更。時間O(K*2^K)、追加メモリO(1)。
///
/// 呼び分け: zetaとmobiusは同じ方向の対で逆操作になります。
template <class T>
bool subset_zeta_transform(vector<T>& values) {
    return ::ac_detail::algorithm::subset_zeta_transform(values);
}

// @acf fn subset_mobius_transform — (vector<T>& values) -> bool — 部分集合のメビウス逆変換をin-placeで行う

/// 部分集合の包含和を逆変換する。
///
/// 引数 `values`: 長さが正の2冪2^Kの配列。減算が成立し中間値を表せること。
///
/// 戻り値: boolで常にtrue。値をin-placeで上書き。長さ0/非2冪はinvalid_argument。長さ1はそのまま。
///
/// 注意: 入力を変更。時間O(K*2^K)、追加メモリO(1)。
///
/// 呼び分け: zetaとmobiusは同じ方向の対で逆操作になります。
template <class T>
bool subset_mobius_transform(vector<T>& values) {
    return ::ac_detail::algorithm::subset_mobius_transform(values);
}

// @acf fn superset_zeta_transform — (vector<T>& values) -> bool — 上位集合の包含和変換をin-placeで行う

/// 上位集合の包含和へ変換する。
///
/// 引数 `values`: 長さが正の2冪2^Kの配列。加算が成立し中間値を表せること。
///
/// 戻り値: boolで常にtrue。値をin-placeで上書き。長さ0/非2冪はinvalid_argument。長さ1はそのまま。
///
/// 注意: 入力を変更。時間O(K*2^K)、追加メモリO(1)。
///
/// 呼び分け: zetaとmobiusは同じ方向の対で逆操作になります。
template <class T>
bool superset_zeta_transform(vector<T>& values) {
    return ::ac_detail::algorithm::superset_zeta_transform(values);
}

// @acf fn superset_mobius_transform — (vector<T>& values) -> bool — 上位集合のメビウス逆変換をin-placeで行う

/// 上位集合の包含和を逆変換する。
///
/// 引数 `values`: 長さが正の2冪2^Kの配列。減算が成立し中間値を表せること。
///
/// 戻り値: boolで常にtrue。値をin-placeで上書き。長さ0/非2冪はinvalid_argument。長さ1はそのまま。
///
/// 注意: 入力を変更。時間O(K*2^K)、追加メモリO(1)。
///
/// 呼び分け: zetaとmobiusは同じ方向の対で逆操作になります。
template <class T>
bool superset_mobius_transform(vector<T>& values) {
    return ::ac_detail::algorithm::superset_mobius_transform(values);
}

// @acf fn merge_intervals — (const pair range) -> vector<pair<T,T>> — 重なる区間を左端順に統合

/// 端点のpair列をコピーしてソートし、重なる区間を統合します。
///
/// 引数 `intervals`: 同じ端点型`T`の`pair`を持つ、constで走査できるrange。`vector<pair<T,T>>`、`set<pair<T,T>>`、`map<T,T>`など。mapはキーが左端、値が右端で、同じ左端の区間を複数保持できません。各区間は`l <= r`。浮動小数点数にNaNを含めません。
///
/// 戻り値: 左端順の`vector<pair<T,T>>`。mapのconstキーもコピー先では通常の`T`になります。空入力には空vectorを返します。`l > r`なら`invalid_argument`を送出します。
///
/// 注意: 入力を変更しません。M区間の比較回数はO(M log M)、追加メモリはO(M)です。端点への加減算はしないため、整数型の最小値・最大値も扱えます。
///
/// 呼び分け: `merge_intervals(intervals)`は閉区間`[l,r]`で、`[a,a]`も残します。`merge_intervals<false>(intervals)`は半開区間`[l,r)`で、`[a,a)`を除きます。どちらも同じ端点で接する区間を統合します。整数隣接の`[1,2]`と`[3,4]`は統合しません。X→区間一覧のmapは、Xごとに中の区間一覧を渡します。
template <bool Closed = true, class R>
requires(ranges::input_range<const R> && pair_like<ranges::range_value_t<const R>>)
auto merge_intervals(const R& intervals) {
    using Pair = ranges::range_value_t<const R>;
    using T = decay_t<decltype(declval<Pair>().first)>;
    static_assert(is_same_v<T, decay_t<decltype(declval<Pair>().second)>>,
                  "merge_intervals requires the same endpoint type");
    return ac_detail::algorithm::merge_interval_pairs<Closed, false, T>(intervals);
}

// @acf fn KSmallestSum — (int k) -> KSmallestSum<T=ll> — 追加・1個削除つきの小さい方からK個の和

/// 重複を含む集合の、小さい方からk個の和を更新する。
///
/// 引数 `k`: 非負の選択個数。負はinvalid_argument。
///
/// 戻り値: `KSmallestSum<T=ll>`。sumはmin(k,size())個の和（空/k=0は0）。kthは1始まりk番目、k=0/要素不足はnullopt。erase_oneは1個だけ削除し、不在ならfalse。
///
/// 注意: insert/erase_oneは内部の2多重集合を更新しO(log n)、sum/kthはO(1)。Tで和・更新途中の加減算を表せること。
///
/// 呼び分け: KSmallestSumは上の引数順で呼び出します。
template <class T = ll>
class KSmallestSum {
    ac_detail::algorithm::KSmallestSumStorage<T> values_;

public:
    /// 小さい方から選ぶ個数を `k>=0` に固定して空の集合を作る。
    explicit KSmallestSum(int k) : values_(k) {}

    /// 重複を含めた全要素数を返す。
    size_t size() const { return values_.size(); }

    /// 小さい方から `min(k,size())` 個の和を返す。空集合と `k=0` は0。
    auto sum() const { return values_.sum(); }

    /// 小さい方から `k` 番目の値。`k=0` または要素数不足なら nullopt。
    optional<T> kth() const { return values_.kth(); }

    /// 値を1個追加する。重複・負数も扱う。
    void insert(const T& value) { values_.insert(value); }

    /// 等しい値を1個だけ削除して true。不在なら変更せず false。
    bool erase_one(const T& value) { return values_.erase_one(value); }
};

template<class T>
using CheckedKSmallestSumAs = ac_detail::algorithm::CheckedKSmallestSumAs<T>;
using CheckedKSmallestSum = CheckedKSmallestSumAs<ll>;

// @acf fn SparseTable — (vector<T>[, op]) -> SparseTable<T> — 更新なしの静的区間畳み込み

/// 更新しない配列を前処理して半開区間を集約する。
///
/// 引数 `values`: 初期配列。サイズはintに収まること。
///
/// 引数 `op`: 結合則を満たす演算。省略時は `Op{}（既定min）`。
///
/// 戻り値: `SparseTable<T,Op>`。query(l,r)は一般の結合演算、idempotent_queryは冪等演算専用。どちらも0<=l<r<=sizeで空区間は不可。空の構築は可、問い合わせ不可。
///
/// 注意: 構築/buildが内部表を更新してO(n log n)時間/メモリ。queryはO(log n)、冪等queryはO(1)（演算費用別）。入力配列は変更しません。
///
/// 呼び分け: 加算は冪等ではないのでqueryを使います。範囲はassert、冪等性は自動検証しません。
template <class T, class Op = ac_detail::algorithm::min_op<T>>
class SparseTable {
    ac_detail::algorithm::SparseTableStorage<T, Op> table_;

public:
    /// 空のSparseTableを作る。
    SparseTable() = default;

    /// 初期配列 `values` からSparseTableを構築する。
    explicit SparseTable(const vector<T>& values, Op op = Op{})
        : table_(values, std::move(op)) {}

    /// 初期配列から区間畳み込み表を再構築する。
    void build(const vector<T>& values) { table_.build(values); }

    /// 元配列の要素数を返す。
    int size() const { return table_.size(); }

    /// 半開区間 `[left,right)` を一般の演算で畳み込む。
    T query(int left, int right) const { return table_.query(left, right); }

    /// 冪等演算の半開区間 `[left,right)` をO(1)で畳み込む。
    T idempotent_query(int left, int right) const { return table_.idempotent_query(left, right); }
};

// @acf fn count_subarrays_with_sum — (range, ll target) -> ll — 和がtargetになる非空部分配列の個数

/// 和がtargetになる非空の連続部分配列を数える。
///
/// 引数 `values`: 整数列。要素数・添字はintに収まり、各関数の数値制約を満たすこと。
///
/// 引数 `target`: 目標和。
///
/// 戻り値: llの個数。空列は0。要素と個数はllに収まること。途中の累積値とprefix-targetもllに収まること。
///
/// 注意: 入力を変更せず過去の頻度をunordered_mapで保持。期待時間/メモリO(n)。同じ位置を2回使う組は数えません。
///
/// 呼び分け: count_subarrays_with_sumは上の引数順で呼び出します。
///
/// 例: `print(count_subarrays_with_sum(vi{1,-1,1},1));`
template <class R>
ll count_subarrays_with_sum(const R& values, ll target) {
    using T = ac_detail::algorithm::range_value_t<R>;
    static_assert(is_integral_v<T>, "count_subarrays_with_sum requires an integral range");
    unordered_map<ll, ll> frequency;
    frequency.emplace(0, 1);
    ll prefix = 0;
    ll result = 0;
    for (const T& value : values) {
        prefix += static_cast<ll>(value);
        const i128 complement = static_cast<i128>(prefix) - static_cast<i128>(target);
        if (complement >= static_cast<i128>(numeric_limits<ll>::min()) &&
            complement <= static_cast<i128>(numeric_limits<ll>::max())) {
            auto it = frequency.find(static_cast<ll>(complement));
            if (it != frequency.end()) result += it->second;
        }
        ++frequency[prefix];
    }
    return result;
}

// @acf fn count_equal_pairs — (range) -> ll — 同じ値の非空ペアの個数を期待O(N)で数える

/// i<jで値が等しい添字の組を数える。
///
/// 引数 `values`: 整数列。要素数・添字はintに収まり、各関数の数値制約を満たすこと。
///
/// 戻り値: llの個数。空列は0。要素と個数はllに収まること。
///
/// 注意: 入力を変更せず過去の頻度をunordered_mapで保持。期待時間/メモリO(n)。同じ位置を2回使う組は数えません。
///
/// 呼び分け: count_equal_pairsは上の引数順で呼び出します。
///
/// 例: `print(count_equal_pairs(vi{2,2,2}));`
template <class R>
ll count_equal_pairs(const R& values) {
    return ac_detail::algorithm::count_equal_pairs(values);
}

// @acf fn count_pairs_with_sum — (range, ll target) -> ll — 和がtargetになる非空ペアの個数を期待O(N)で数える

/// i<jで値の和がtargetになる組を数える。
///
/// 引数 `values`: 整数列。要素数・添字はintに収まり、各関数の数値制約を満たすこと。
///
/// 引数 `target`: 目標和。
///
/// 戻り値: llの個数。空列は0。要素と個数はllに収まること。
///
/// 注意: 入力を変更せず過去の頻度をunordered_mapで保持。期待時間/メモリO(n)。同じ位置を2回使う組は数えません。
///
/// 呼び分け: count_pairs_with_sumは上の引数順で呼び出します。
///
/// 例: `print(count_pairs_with_sum(vi{1,2,2,3},4));`
template <class R>
ll count_pairs_with_sum(const R& values, ll target) {
    return ac_detail::algorithm::count_pairs_with_sum(values, target);
}

// @acf fn subset_sum_max_leq — (range, ll limit, DpOptions options={}) -> ll — 上限以下の部分和の最大値

/// 各項を1回まで選び、limit以下の最大の部分和を求める。
///
/// 引数 `values`: 非負整数列。各値はllに収まること。要素数の固定上限はなく、選択方式の予算で判定します。
///
/// 引数 `limit`: 非負の上限。
///
/// 引数 `options`: 方式、追加メモリ見積り上限、処理量見積り上限。既定はAuto・128 MiB・2億。DpMethodだけでも指定できます。
///
/// 戻り値: ll。空列・limit=0は0。負値・負limitはinvalid_argument、要素がllに収まらないとoverflow_error。
///
/// 注意: 入力は変更せず、使う項目を内部へコピーします。Autoは予算内の厳密解法から処理量の見積りが最小の方式を選びます。手動指定も予算を検査し、適用範囲外はlength_error、非対応方式はinvalid_argument。見積りは実行時間・プロセス全体のメモリを保証しません。方式別の計算量と選択条件は[DPテンプレート](../../../guides/dp-template.md#dp-auto)に記載しています。
///
/// 呼び分け: 既定はAuto。最後の引数にDpMethod::Denseなどを指定できます。対応する手動方式はDense・Enumerate・MeetInMiddleです。
///
/// 例: `print(subset_sum_max_leq(vi{3,5,8},10));`
template <class R>
ll subset_sum_max_leq(const R& values, ll limit, DpOptions options = {}) {
    return ac_detail::dp::subset_sum_max_leq(values, limit, options);
}

// @acf fn subset_sum_possible — (range, ll target, DpOptions options={}) -> bool — 非負整数の0-1部分和判定

/// 非負整数を各1回まで選び、ちょうどtargetを作れるか判定する。
///
/// 引数 `values`: 非負整数列。各値はllに収まること。
///
/// 引数 `target`: 非負の目標値・容量。部分和判定2関数では負なら直ちにfalse。
///
/// 引数 `options`: 方式、追加メモリ見積り上限、処理量見積り上限。既定はAuto・128 MiB・2億。DpMethodだけでも指定できます。
///
/// 戻り値: bool。空列はtarget=0だけtrue。非負の各値はllに収まること。target>=0で負要素はinvalid_argument。
///
/// 注意: 入力は変更せず、使う項目を内部へコピーします。Autoは予算内の厳密解法から処理量の見積りが最小の方式を選びます。手動指定も予算を検査し、適用範囲外はlength_error、非対応方式はinvalid_argument。見積りは実行時間・プロセス全体のメモリを保証しません。方式別の計算量と選択条件は[DPテンプレート](../../../guides/dp-template.md#dp-auto)に記載しています。
///
/// 呼び分け: 既定はAuto。最後の引数にDpMethod::Denseなどを指定できます。対応する手動方式はDense・Enumerate・MeetInMiddleです。
///
/// 例: `print(subset_sum_possible(vi{2,3},5));`
template <class R>
bool subset_sum_possible(const R& values, ll target, DpOptions options = {}) {
    return ac_detail::dp::subset_sum_possible(values, target, options);
}

// @acf fn bounded_subset_sum_possible — (values, counts, ll target, DpOptions options={}) -> bool — 個数制限付き部分和判定

/// 各値を指定個数以内使い、targetを作れるか判定する。
///
/// 引数 `values / counts`: 同じ長さの非負整数列。値と使用上限の順。
///
/// 引数 `target`: 非負の目標値・容量。部分和判定2関数では負なら直ちにfalse。
///
/// 引数 `options`: 方式、追加メモリ見積り上限、処理量見積り上限。既定はAuto・128 MiB・2億。DpMethodだけでも指定できます。
///
/// 戻り値: bool。空列はtarget=0だけtrue。target>=0で負値/負個数/長さ不一致はinvalid_argument。値0は可否を変えません。
///
/// 注意: 入力は変更せず、使う項目を内部へコピーします。Autoは予算内の厳密解法から処理量の見積りが最小の方式を選びます。手動指定も予算を検査し、適用範囲外はlength_error、非対応方式はinvalid_argument。見積りは実行時間・プロセス全体のメモリを保証しません。方式別の計算量と選択条件は[DPテンプレート](../../../guides/dp-template.md#dp-auto)に記載しています。 個数はtarget/valueで打ち切り、二進分割して0-1部分和へ変換します。
///
/// 呼び分け: 既定はAuto。最後の引数にDpMethod::Denseなどを指定できます。対応する手動方式はDense・Enumerate・MeetInMiddleです。
///
/// 例: `print(bounded_subset_sum_possible(vi{2,3},vi{1,2},8));`
template <class VR, class CR>
bool bounded_subset_sum_possible(const VR& values, const CR& counts, ll target, DpOptions options = {}) {
    return ac_detail::dp::bounded_subset_sum_possible(values, counts, target, options);
}

// @acf fn knapsack01_max_value — (weights, values, ll capacity, DpOptions options={}) -> ll — 0-1ナップサックの最大価値

/// 容量以内で各品物を1回まで選ぶ最大価値を求める。
///
/// 引数 `weights / values`: 同じ長さの整数列。重さは非負。中間和はi128で検査します。容量超過の品物と正でない価値を除き、ゼロ重みの正の価値は各1回使います。
///
/// 引数 `capacity`: 非負の目標値・容量。部分和判定2関数では負なら直ちにfalse。
///
/// 引数 `options`: 方式、追加メモリ見積り上限、処理量見積り上限。既定はAuto・128 MiB・2億。DpMethodだけでも指定できます。
///
/// 戻り値: ll。何も選ばない0を許し、負価値を選ぶ必要はありません。空品物は0。負容量/重さ・長さ不一致はinvalid_argument、答えがll範囲外はoverflow_error。
///
/// 注意: 入力は変更せず、使う項目を内部へコピーします。Autoは予算内の厳密解法から処理量の見積りが最小の方式を選びます。手動指定も予算を検査し、適用範囲外はlength_error、非対応方式はinvalid_argument。見積りは実行時間・プロセス全体のメモリを保証しません。方式別の計算量と選択条件は[DPテンプレート](../../../guides/dp-template.md#dp-auto)に記載しています。
///
/// 呼び分け: 既定はAuto。最後の引数にDpMethod::MeetInMiddleなどを指定できます。対応する手動方式はDense・Enumerate・MeetInMiddle・Valueです。
template <class WR, class VR>
ll knapsack01_max_value(const WR& weights, const VR& values, ll capacity, DpOptions options = {}) {
    return ac_detail::dp::knapsack01_max_value(weights, values, capacity, options);
}

// @acf fn min_cost_to_reach — (gains, costs, ll target, DpOptions options={}) -> optional<ll> — 0-1最小コスト閾値到達

/// 各項を1回まで選び、利益target以上を達成する最小費用を求める。
///
/// 引数 `gains / costs`: 同じ長さの非負整数列。利益と費用の順、i128で扱えること。
///
/// 引数 `target`: 非負の目標値・容量。部分和判定2関数では負なら直ちにfalse。
///
/// 引数 `options`: 方式、追加メモリ見積り上限、処理量見積り上限。既定はAuto・128 MiB・2億。DpMethodだけでも指定できます。
///
/// 戻り値: `optional<ll>`。達成可能なら費用、不能はnullopt。target=0は0。負値/負target/長さ不一致はinvalid_argument、費用の表現超過はoverflow_error。
///
/// 注意: 入力は変更せず、使う項目を内部へコピーします。Autoは予算内の厳密解法から処理量の見積りが最小の方式を選びます。手動指定も予算を検査し、適用範囲外はlength_error、非対応方式はinvalid_argument。見積りは実行時間・プロセス全体のメモリを保証しません。方式別の計算量と選択条件は[DPテンプレート](../../../guides/dp-template.md#dp-auto)に記載しています。
///
/// 呼び分け: 既定はAuto。最後の引数にDpMethod::MeetInMiddleなどを指定できます。対応する手動方式はDense・Enumerate・MeetInMiddle・Valueです。
template <class GR, class CR>
optional<ll> min_cost_to_reach(const GR& gains, const CR& costs, ll target, DpOptions options = {}) {
    return ac_detail::dp::min_cost_to_reach(gains, costs, target, options);
}

// @acf fn min_partition_max_sum — (range, DpOptions options={}) -> ll — 2群分割の大きい和の最小値

/// 全要素を2群に分け、大きい方の和を最小化する。
///
/// 引数 `values`: 非負整数列。各値と答えはllに収まること。合計はi128で扱い、intを超えても使えます。
///
/// 引数 `options`: 方式、追加メモリ見積り上限、処理量見積り上限。既定はAuto・128 MiB・2億。DpMethodだけでも指定できます。
///
/// 戻り値: llの最小値。片方の群を空にしてよく、空列は0。負値はinvalid_argument、各値・答え・中間和の表現超過はoverflow_error。
///
/// 注意: 入力は変更せず、使う項目を内部へコピーします。Autoは予算内の厳密解法から処理量の見積りが最小の方式を選びます。手動指定も予算を検査し、適用範囲外はlength_error、非対応方式はinvalid_argument。見積りは実行時間・プロセス全体のメモリを保証しません。方式別の計算量と選択条件は[DPテンプレート](../../../guides/dp-template.md#dp-auto)に記載しています。
///
/// 呼び分け: 既定はAuto。最後の引数にDpMethod::Denseなどを指定できます。対応する手動方式はDense・Enumerate・MeetInMiddleです。
///
/// 例: `print(min_partition_max_sum(vi{2,3,4}));`
template <class R>
ll min_partition_max_sum(const R& values, DpOptions options = {}) {
    return ac_detail::dp::min_partition_max_sum(values, options);
}

// @acf fn min_k_span — (range, int k) -> optional<ll> — K個を含む最小1次元区間の幅

/// k個の要素を含む最小区間の幅を求める。
///
/// 引数 `values`: bool以外の整数列。添字がint、値と差の計算がi128に収まること。
///
/// 引数 `k`: 選ぶ個数。
///
/// 戻り値: `optional<ll>`。最小max-min、k<=0/要素不足はnullopt、k=1は0。幅がllに収まらなければoverflow_error。
///
/// 注意: 入力を変更せずコピーをsort。時間O(n log n)、メモリO(n)。
///
/// 呼び分け: min_k_spanは上の引数順で呼び出します。
template <class R>
optional<ll> min_k_span(const R& values, int k) {
    return ac_detail::algorithm::min_k_span(values, k);
}

// @acf fn SubsetSumCounter — (int target, size_t memory_limit_bytes=128MiB) -> SubsetSumCounter<Mint> — 追加削除つき部分和の通り数

/// 正の値の追加・削除に応じて部分和の通り数を管理する。
///
/// 引数 `target`: 非負の最大和。target+1がintに収まり配列確保可能なこと。
///
/// 引数 `memory_limit_bytes`: 通り数と多重度の配列の合計バイト数の上限。方式は切り替えません。
///
/// 戻り値: `SubsetSumCounter<Mint>`。count(s)は0..targetの和の通り数。空集合でcount(0)=1。他は0。重複の各項は別の選択肢。add/eraseの値は1..target。
///
/// 注意: addは降順、eraseは昇順に内部DPを更新。時間O(target)、メモリO(target)。Mintの加減算が必要で、個数と多重度が表せること。 配列確保前にメモリ上限を検査し、超過はlength_error。多重度のint超過はoverflow_error。
///
/// 呼び分け: 負target、不正値、不在の削除、範囲外countはinvalid_argument。整数型も使えますが通り数の超過を自動検出しません。
template <class Mint>
class SubsetSumCounter {
    ac_detail::dp::SubsetSumCounterStorage<Mint> counter_;

public:
    /// 目標和 `target` 以下の部分和カウンタを構築する。
    explicit SubsetSumCounter(int target, size_t memory_limit_bytes = 128ULL * 1024 * 1024)
        : counter_(target, memory_limit_bytes) {}

    /// 値 `value` を1個追加する。
    void add(int value) { counter_.add(value); }

    friend void kuma_checked_subset_sum_add(SubsetSumCounter& counter, int value)
        requires (std::same_as<Mint, int> || std::same_as<Mint, long long>) {
        kuma_checked_subset_sum_add(counter.counter_, value);
    }

    /// 値 `value` を1個削除する。
    void erase(int value) { counter_.erase(value); }

    /// 和 `sum` を作る部分集合の通り数を返す。
    Mint count(int sum) const { return counter_.count(sum); }

    /// 扱える最大の和を返す。
    int target() const { return counter_.target(); }
};

// @acf fn prefix_function — (string_view) -> vi — KMPの接頭辞関数

/// 各接頭辞について、自分自身より短い共通の接頭辞・接尾辞の最大長を求める。
///
/// 引数 `s`: バイト単位で扱う文字列。長さはintに収まること。
///
/// 戻り値: viの長さN。result[i]はs[0..i]の真の接頭辞でもある接尾辞の最大長。空は空列。
///
/// 注意: 文字列を変更せず結果を確保。時間/追加メモリO(N)。
///
/// 呼び分け: 文字の比較はchar単位。UTF-8の文字数や正規化を扱う形式ではありません。
///
/// 例: `print(prefix_function("ababa"));`
inline vi prefix_function(string_view s) {
    return ::ac_detail::text::prefix_function(s);
}

// @acf fn z_function — (string_view) -> vi — 文字列の各位置からのLCP長

/// 文字列の各位置から、先頭との最長共通接頭辞長を求める。
///
/// 引数 `s`: バイト単位で扱う文字列。長さはintに収まること。
///
/// 戻り値: viの長さN。result[0]=N、result[i]はsとs[i..]のLCP長。空は空列。
///
/// 注意: 文字列を変更せず結果を確保。時間/追加メモリO(N)。
///
/// 呼び分け: 文字の比較はchar単位。UTF-8の文字数や正規化を扱う形式ではありません。
///
/// 例: `print(z_function("ababa"));`
inline vi z_function(string_view s) {
    return ::ac_detail::text::z_function(s);
}

// @acf fn kmp_search — (text, pattern) -> vi — KMPでパターンの出現位置を列挙

/// 文字列からパターンの全出現位置を求める。
///
/// 引数 `text`: 検索対象。長さはintに収まること。
///
/// 引数 `pattern`: 完全一致させるバイト列。長さはintに収まること。
///
/// 戻り値: viの昇順の0-index開始位置。重なった出現も含めます。見つからない、textが空、patternが空なら空列。
///
/// 注意: 入力を変更せずKMP。時間O(text長+pattern長)、追加メモリはpatternと結果に比例。
///
/// 呼び分け: kmp_searchは上の引数順で呼び出します。
///
/// 例: `print(kmp_search("ababa","aba"));`
inline vi kmp_search(string_view text, string_view pattern) {
    return ::ac_detail::text::kmp_search(text, pattern);
}

// @acf fn lcs_length — (string_view s, string_view t, DpOptions options={}) -> int — 2文字列の最長共通部分列長

/// 2文字列の最長共通部分列の長さを求める。
///
/// 引数 `s`: 第1文字列。バイト単位、長さはintに収まること。
///
/// 引数 `t`: 第2文字列。バイト単位、長さはintに収まること。
///
/// 引数 `options`: AutoとDenseのみ。従来の1次元DPを使い、追加メモリ見積り128 MiB・処理量見積り2億を既定の上限とします。
///
/// 戻り値: int。連続でなくてよい共通部分列の最大長。片方が空なら0。
///
/// 注意: 文字列を変更せず1次元DP。時間O(|s||t|)、追加メモリO(min(|s|,|t|))。 上限超過はlength_error、非対応方式はinvalid_argument。intの添字・結果で扱えない長さはoverflow_error。
///
/// 呼び分け: 共通の連続部分文字列長を求める形式ではありません。
///
/// 例: `print(lcs_length("abc","ac"));`
inline int lcs_length(string_view s, string_view t, DpOptions options = {}) {
    return ac_detail::dp::lcs_length(s, t, options);
}

// @acf fn edit_distance — (string_view s, string_view t, DpOptions options={}) -> int — 2文字列の編集距離

/// 挿入・削除・置換を各1回として2文字列の編集距離を求める。
///
/// 引数 `s`: 第1文字列。バイト単位、長さはintに収まること。
///
/// 引数 `t`: 第2文字列。バイト単位、長さはintに収まること。
///
/// 引数 `options`: AutoとDenseのみ。従来の1次元DPを使い、追加メモリ見積り128 MiB・処理量見積り2億を既定の上限とします。
///
/// 戻り値: intのLevenshtein距離。同じ列なら0、片方が空なら他方のバイト長。隣接文字の交換は1操作ではありません。
///
/// 注意: 文字列を変更せず1次元DP。時間O(|s||t|)、追加メモリO(min(|s|,|t|))。 上限超過はlength_error、非対応方式はinvalid_argument。intの添字・結果で扱えない長さはoverflow_error。
///
/// 呼び分け: edit_distanceは上の引数順で呼び出します。
///
/// 例: `print(edit_distance("kitten","sitting"));`
inline int edit_distance(string_view s, string_view t, DpOptions options = {}) {
    return ac_detail::dp::edit_distance(s, t, options);
}

// @acf fn RollingHash — (string_view[, ull base]) -> RollingHash — 文字列の半開区間を61bitハッシュで比較

/// 文字列を前処理し、半開区間のハッシュを取得・比較する。
///
/// 引数 `value`: 前処理するバイト列。長さはintに収まること。
///
/// 引数 `base`: 2以上、modulus=(2^61)-1未満。省略時は `default_base = 1000000007ULL`。
///
/// 戻り値: RollingHashオブジェクト。get(l,r)は0<=l<=r<=size()の半開区間ハッシュ、whole()は全体、equalは長さ・base・ハッシュを比較。空区間のハッシュは0。衝突があり得るため一致は確率的な判定です。
///
/// 注意: 入力文字列を変更せずprefixと累乗を保存。前処理時間/メモリO(N)、get/equalはO(1)。baseと範囲はassert。
///
/// 呼び分け: 比較対象は同じbaseを使います。元文字列そのものの厳密比較は行いません。
class RollingHash {
    using Storage = ac_detail::algorithm::RollingHashStorage;
    Storage hash_;

public:
    static constexpr ull modulus = Storage::modulus;
    static constexpr ull default_base = Storage::default_base;

    /// `value` を前処理し、区間ハッシュを取得できるようにする。
    explicit RollingHash(string_view value, ull base = default_base)
        : hash_(value, base) {}

    /// 前処理した文字列の長さを返す。
    int size() const { return hash_.size(); }

    /// 半開区間 `[left,right)` のハッシュ値を返す。
    ull get(int left, int right) const { return hash_.get(left, right); }

    /// 文字列全体のハッシュ値を返す。
    ull whole() const { return hash_.whole(); }

    /// 2つの半開区間が同じ文字列かハッシュで比較する。
    bool equal(int left, int right, const RollingHash& other,
               int other_left, int other_right) const {
        return hash_.equal(left, right, other.hash_, other_left, other_right);
    }
};

using CheckedRollingHash = ac_detail::algorithm::CheckedRollingHash;

// @acf fn make_segtree — (vector<T>, identity, combine) -> SegmentTree — 演算を指定してセグメント木を作る
/// 配列・単位元・集約関数から作る。ac_algo.hppが必要。decltypeの記述は不要。
/// 例: `make_segtree(vector<string>{"a","b"}, string{}, [](auto a, auto b){ return a+b; })`。
/// prod(0,2)は"ab"。空区間・空配列の全体結果はidentity。入力配列は変更しない。
/// combine(a,b)はTの集約値を返す。結合則とcombine(e,x)=combine(x,e)=xが必要。
/// 交換則は不要。左からの順序を保つ。Tはコピー構築・代入可能であること。
/// combineはconst呼出し可能で、副作用なく同じ入力に同じ結果を返すこと。
/// 値captureも使える。参照capture先の寿命・値の変更には注意。関数の型消去はしない。
/// 構築O(n)、set/prod/端点探索O(log n)、get/all_prod O(1)。演算費用は別。
/// set/getは0<=i<size()、prodは0<=l<=r<=size()の半開区間。範囲はassert。
template <class T, class Op>
auto make_segtree(const vector<T>& values, type_identity_t<T> identity, Op combine) {
    return SegmentTree<T, Op>(values, std::move(identity), std::move(combine));
}

// @acf fn make_min_segtree — (vector<T>, identity[, less]) -> SegmentTree — pairや自作型の最小値
/// pairや自作型の最小値を求める。ac_algo.hppが必要。単位元は明示する。
/// 例: `make_min_segtree(vector<pair<int,int>>{{-3,2},{-3,1}}, pair{INT_MAX,INT_MAX})`。
/// all_prod()は{-3,1}。既定のless<>はpairを辞書順で比較する。
/// less(a,b)は「aがbより小さい」ならtrue。厳密弱順序で、途中で規則を変えないこと。
/// 同順位は左側を採用。identityは全実値より厳密に大きいか、同順位なら値も同一であること。
/// 空区間・空配列はidentity。入力をコピーし変更しない。構築O(n)、set/prod O(log n)。
/// 数値だけなら単位元を省略できる。整数は型の端値、浮動小数点は±無限大（なければ端値）。
/// 浮動小数点のNaNは不可。独自集約にはmake_segtreeを使う。
template <class T, class Compare = less<>>
auto make_min_segtree(const vector<T>& values, type_identity_t<T> identity, Compare less_than = {}) {
    auto combine = [less_than = std::move(less_than)](const T& a, const T& b) -> T {
        return less_than(b, a) ? b : a;
    };
    return make_segtree(values, std::move(identity), std::move(combine));
}

// @acf fn make_max_segtree — (vector<T>, identity[, less]) -> SegmentTree — pairや自作型の最大値
/// pairや自作型の最大値を求める。ac_algo.hppが必要。単位元は明示する。
/// 例: `make_max_segtree(vector<pair<int,int>>{{3,-2},{3,-1}}, pair{INT_MIN,INT_MIN})`。
/// all_prod()は{3,-1}。less(a,b)は「aがbより小さい」ならtrueで、既定は辞書順。
/// lessは厳密弱順序。同順位は左側を採用。比較規則は途中で変えないこと。
/// identityは全実値より厳密に小さいか、同順位なら値も同一であること。
/// 空区間・空配列はidentity。入力をコピーし変更しない。構築O(n)、set/prod O(log n)。
/// 数値だけなら単位元を省略できる。整数は型の端値、浮動小数点は±無限大（なければ端値）。
/// 浮動小数点のNaNは不可。独自集約にはmake_segtreeを使う。
template <class T, class Compare = less<>>
auto make_max_segtree(const vector<T>& values, type_identity_t<T> identity, Compare less_than = {}) {
    auto combine = [less_than = std::move(less_than)](const T& a, const T& b) -> T {
        return less_than(a, b) ? b : a;
    };
    return make_segtree(values, std::move(identity), std::move(combine));
}

// @acf fn make_sum_segtree — (vector<T>) -> SegmentTree<T> — 区間和のセグメント木を作る
/// 配列から区間和のセグメント木を作る。演算関数・単位元の指定は不要。
/// `values` はコピーして保持する。要素型Tの加算とT{}（ゼロ）を使う。
/// `seg.prod(l,r)` は半開区間[l,r)の和、`seg.set(i,x)` は代入。
/// 空区間・空配列の全体和はT{}。合計・中間値がTに収まること。
/// 整数の大きな和はvector<ll>を渡す。浮動小数点は加算順で丸め誤差が変わる。
/// 構築O(n)、更新・区間取得O(log n)。入力配列は変更しない。
/// 例: `auto seg = make_sum_segtree(vector<ll>{2,3,4});` → `seg.prod(0,2)` は5。
/// 既存の`SegmentTree<T> seg(values)`と同じ。要素数だけなら`SegmentTree<ll> seg(n)`。
template <class T>
requires (!is_same_v<T, bool>)
auto make_sum_segtree(const vector<T>& values) {
    return SegmentTree<T>(values);
}

/// 数値配列から区間最小値のセグメント木を作る。ラムダ・decltypeは不要。
/// `seg.prod(l,r)`は半開区間[l,r)の最小値、`seg.set(i,x)`は代入。
/// 空区間・空配列は整数なら型の最大値、浮動小数点なら正の無限大を返す。
/// 無限大のない浮動小数点型では型の最大値を使う。NaNは渡さない。
/// 要素型はbool以外の算術型。入力配列は変更しない。
/// 構築O(n)、更新・区間取得O(log n)。
/// 例: `auto seg = make_min_segtree(vector<ll>{5,2,7});` → `seg.prod(0,2)` は2。
template <class T>
requires (is_arithmetic_v<T> && !is_same_v<T, bool>)
auto make_min_segtree(const vector<T>& values) {
    constexpr T identity = numeric_limits<T>::has_infinity
                               ? numeric_limits<T>::infinity()
                               : numeric_limits<T>::max();
    return SegmentTree<T, ac_detail::algorithm::min_op<T>>(values, identity);
}

/// 数値配列から区間最大値のセグメント木を作る。ラムダ・decltypeは不要。
/// `seg.prod(l,r)`は半開区間[l,r)の最大値、`seg.set(i,x)`は代入。
/// 空区間・空配列は整数なら型の最小値、浮動小数点なら負の無限大を返す。
/// 無限大のない浮動小数点型では型の最小値を使う。NaNは渡さない。
/// 要素型はbool以外の算術型。入力配列は変更しない。
/// 構築O(n)、更新・区間取得O(log n)。
/// 例: `auto seg = make_max_segtree(vector<ll>{-5,-2,-7});` → `seg.prod(0,3)` は-2。
template <class T>
requires (is_arithmetic_v<T> && !is_same_v<T, bool>)
auto make_max_segtree(const vector<T>& values) {
    constexpr T identity = numeric_limits<T>::has_infinity
                               ? -numeric_limits<T>::infinity()
                               : numeric_limits<T>::lowest();
    auto op = [](const T& a, const T& b) -> T { return std::max(a, b); };
    return SegmentTree<T, decltype(op)>(values, identity, op);
}

// @acf fn make_gcd_segtree — (vector<T>) -> SegmentTree — 区間GCDのセグメント木を作る
/// 非負整数の配列から、区間の最大公約数を求めるセグメント木を作る。
/// `seg.prod(l,r)`は半開区間[l,r)のGCD、`seg.set(i,x)`は代入。
/// 初期値と更新値はすべて非負にする。空区間・空配列の全体GCDは0。
/// 要素型はbool以外の整数型。入力配列は変更しない。
/// 構築O(n)回、更新・区間取得O(log n)回のGCD計算を行う。
/// 例: `auto seg = make_gcd_segtree(vector<ll>{12,18,9});` → `seg.prod(0,2)` は6。
template <class T>
requires (is_integral_v<T> && !is_same_v<T, bool>)
auto make_gcd_segtree(const vector<T>& values) {
    auto op = [](T a, T b) -> T { return std::gcd(a, b); };
    return SegmentTree<T, decltype(op)>(values, T{}, op);
}

// @acf fn make_and_segtree — (vector<T>) -> SegmentTree — 区間bit ANDのセグメント木を作る
/// 整数配列からbit AND（共通して立つbit）のセグメント木を作る。
/// `seg.prod(l,r)`は半開区間[l,r)のAND、`seg.set(i,x)`は代入。
/// 空区間・空配列は全bitが1の値（符号付きなら-1）を返す。論理ANDではない。
/// 要素型はbool以外の整数型。入力配列は変更しない。
/// 構築O(n)、更新・区間取得O(log n)。
/// 例: `auto seg = make_and_segtree(vector<unsigned>{6,3});` → `seg.all_prod()` は2。
template <class T>
requires (is_integral_v<T> && !is_same_v<T, bool>)
auto make_and_segtree(const vector<T>& values) {
    return SegmentTree<T, bit_and<T>>(values, static_cast<T>(~T{}));
}

// @acf fn make_or_segtree — (vector<T>) -> SegmentTree — 区間bit ORのセグメント木を作る
/// 整数配列からbit OR（どれかで立つbit）のセグメント木を作る。
/// `seg.prod(l,r)`は半開区間[l,r)のOR、`seg.set(i,x)`は代入。
/// 空区間・空配列は0を返す。論理ORではない。
/// 要素型はbool以外の整数型。入力配列は変更しない。
/// 構築O(n)、更新・区間取得O(log n)。
/// 例: `auto seg = make_or_segtree(vector<unsigned>{6,3});` → `seg.all_prod()` は7。
template <class T>
requires (is_integral_v<T> && !is_same_v<T, bool>)
auto make_or_segtree(const vector<T>& values) {
    return SegmentTree<T, bit_or<T>>(values, T{});
}

// @acf fn make_xor_segtree — (vector<T>) -> SegmentTree — 区間bit XORのセグメント木を作る
/// 整数配列からbit XOR（奇数回立つbit）のセグメント木を作る。
/// `seg.prod(l,r)`は半開区間[l,r)のXOR、`seg.set(i,x)`は代入。
/// 空区間・空配列は0を返す。要素型はbool以外の整数型。
/// 構築O(n)、更新・区間取得O(log n)。入力配列は変更しない。
/// 例: `auto seg = make_xor_segtree(vector<unsigned>{6,3});` → `seg.all_prod()` は5。
template <class T>
requires (is_integral_v<T> && !is_same_v<T, bool>)
auto make_xor_segtree(const vector<T>& values) {
    return SegmentTree<T, bit_xor<T>>(values, T{});
}

#ifdef AC_HAS_ACL
// @acf fn make_range_add_sum_segtree — (vector<T>) -> 遅延セグメント木 — 区間加算・区間和
/// 配列から区間加算・区間和の遅延セグメント木を作る。ACL有効時のみ使用可。
/// includeはac_algo.hpp。例: `auto seg = make_range_add_sum_segtree(vector<ll>{1,2,3});`
/// `seg.apply(0,2,5)`で{6,7,3}、`seg.prod(0,3)`は16。添字0始まり、区間[l,r)。
/// prod/get/all_prodは数値を返す。set(i,x)は1点代入。空区間の和は0。
/// Tはint以上の幅の符号付き整数。値・区間和・加算量の累積・delta*長さはT内に収める。
/// オーバーフロー検出や型の自動拡張はしない。通常はvector<ll>を渡す。
/// 入力配列は変更しない。構築O(n)、更新・区間取得O(log n)、全体取得O(1)。
template <class T>
requires (is_integral_v<T> && is_signed_v<T> && sizeof(T) >= sizeof(int))
auto make_range_add_sum_segtree(const vector<T>& values) {
    return ac_detail::algorithm::range_add_tree<T, 0>(values);
}

// @acf fn make_range_add_min_segtree — (vector<T>) -> 遅延セグメント木 — 区間加算・区間最小値
/// 配列から区間加算・区間最小値の遅延セグメント木を作る。ACL有効時のみ使用可。
/// includeはac_algo.hpp。例: `auto seg = make_range_add_min_segtree(vector<ll>{1,2,3});`
/// `seg.apply(0,2,5)`で{6,7,3}、`seg.prod(0,3)`は3。添字0始まり、区間[l,r)。
/// prod/get/all_prodは数値を返す。set(i,x)は1点代入。空区間はTの最大値。
/// Tはint以上の幅の符号付き整数。各要素と加算量の累積をT内に収める。
/// 空ノードには加算しない。オーバーフロー検出や型の自動拡張はしない。
/// 入力配列は変更しない。構築O(n)、更新・区間取得O(log n)、全体取得O(1)。
template <class T>
requires (is_integral_v<T> && is_signed_v<T> && sizeof(T) >= sizeof(int))
auto make_range_add_min_segtree(const vector<T>& values) {
    return ac_detail::algorithm::range_add_tree<T, 1>(values);
}

// @acf fn make_range_add_max_segtree — (vector<T>) -> 遅延セグメント木 — 区間加算・区間最大値
/// 配列から区間加算・区間最大値の遅延セグメント木を作る。ACL有効時のみ使用可。
/// includeはac_algo.hpp。例: `auto seg = make_range_add_max_segtree(vector<ll>{1,2,3});`
/// `seg.apply(0,2,5)`で{6,7,3}、`seg.prod(0,3)`は7。添字0始まり、区間[l,r)。
/// prod/get/all_prodは数値を返す。set(i,x)は1点代入。空区間はTの最小値。
/// Tはint以上の幅の符号付き整数。各要素と加算量の累積をT内に収める。
/// 空ノードには加算しない。オーバーフロー検出や型の自動拡張はしない。
/// 入力配列は変更しない。構築O(n)、更新・区間取得O(log n)、全体取得O(1)。
template <class T>
requires (is_integral_v<T> && is_signed_v<T> && sizeof(T) >= sizeof(int))
auto make_range_add_max_segtree(const vector<T>& values) {
    return ac_detail::algorithm::range_add_tree<T, 2>(values);
}
class RangeAddRangeSum {
    ac_detail::RangeAddRangeSum tree_;

public:
    explicit RangeAddRangeSum(long long n) : tree_(n) {}
    template<class T>
    requires (std::same_as<T, int> || std::same_as<T, long long>)
    explicit RangeAddRangeSum(const vector<T>& values) : tree_(values) {}

    int size() const { return tree_.size(); }
    long long get(long long i) const { return tree_.get(i); }
    void set(long long i, long long value) { tree_.set(i, value); }
    long long all_prod() const { return tree_.all_prod(); }
    void add(long long l, long long r, long long delta) { tree_.add(l, r, delta); }
    long long sum(long long l, long long r) const { return tree_.sum(l, r); }
};

#endif // AC_HAS_ACL

#ifdef AC_HAS_ACL
// ACL callbacks keep their original order: composition(new_tag, old_tag).
// Indices must be non-bool integers no wider than long long.
// Only assign to or destroy a moved-from tree.
template <auto op, auto e, auto mapping, auto composition, auto id, class S>
requires requires(S value, std::invoke_result_t<decltype(id)> tag) {
    requires std::is_object_v<decltype(tag)>;
    requires std::same_as<decltype(tag), std::remove_cvref_t<decltype(tag)>>;
    { op(std::move(value), std::move(value)) } -> std::same_as<S>;
    { e() } -> std::same_as<S>;
    { mapping(std::move(tag), std::move(value)) } -> std::same_as<S>;
    { composition(std::move(tag), std::move(tag)) } -> std::same_as<decltype(tag)>;
}
auto lazy_segment_tree(const std::vector<S>& values) {
    using F = std::invoke_result_t<decltype(id)>;
    return ac_detail::algorithm::checked_lazy_segment_tree<S, F, op, e, mapping, composition, id>(values);
}
#endif // AC_HAS_ACL
