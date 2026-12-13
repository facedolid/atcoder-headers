#pragma once
// Library: https://github.com/facedolid/atcoder-headers

#include "ac_coordinate_compressor.hpp"
#include "ac_fenwick.hpp"
#include "ac_segment_tree.hpp"

// @acf fn inversion_count — (range) -> ll — 配列の転倒数を O(N log N) で数える

/// `i<j` かつ `a[i]>a[j]` の転倒数を求める。
///
/// 引数 `values`: コピー可能で比較できる要素列。要素数はintに収まること。
///
/// 戻り値: llの個数。同じ値は転倒に含めません。空列は0。個数はllに収まること。
///
/// 注意: 入力を変更せず座標圧縮とFenwick。時間O(n log n)、追加メモリO(n)。
///
/// 呼び分け: inversion_countは上の引数順で呼び出します。
///
/// 例: `print(inversion_count(vi{3,1,2}));`
template <class R>
ll inversion_count(const R& values) {
    using T = ac_detail::algorithm::range_value_t<R>;
    vector<T> a(std::begin(values), std::end(values));
    CoordinateCompressor<T> compressor(a);
    Fenwick<ll> bit(compressor.size());
    ll result = 0;
    for (auto it = a.rbegin(); it != a.rend(); ++it) {
        int index = compressor.index(*it);
        result += bit.sum(index);
        bit.add(index, 1);
    }
    return result;
}

namespace ac_detail::algorithm {
template<class Key>
struct PrefixLisQuery {
    int right;
    Key limit;
    size_t index;
};

template <class VR, class RR, class XR, class Normalize>
vi prefix_lis_query_with_key(const VR& values, const RR& rights, const XR& limits, Normalize normalize) {
    using V = range_value_t<VR>;
    using X = range_value_t<XR>;
    using Key = std::invoke_result_t<Normalize&, const V&>;
    vector<Key> a;
    for (const V& value : values) a.push_back(normalize(value));
    if (a.size() > static_cast<size_t>(numeric_limits<int>::max())) {
        throw invalid_argument("prefix_lis_query: values are too long");
    }
    const int n = static_cast<int>(a.size());

    vector<PrefixLisQuery<Key>> queries;
    auto right_it = begin(rights);
    auto limit_it = begin(limits);
    const auto right_end = end(rights);
    const auto limit_end = end(limits);
    while (right_it != right_end && limit_it != limit_end) {
        const i128 right = static_cast<i128>(*right_it);
        if (right < 0 || right > static_cast<i128>(n)) {
            throw invalid_argument("prefix_lis_query: prefix lengths must be in [0, N]");
        }
        queries.push_back({static_cast<int>(right), normalize(static_cast<X>(*limit_it)), queries.size()});
        ++right_it;
        ++limit_it;
    }
    if (right_it != right_end || limit_it != limit_end) {
        throw invalid_argument("prefix_lis_query: rights and limits must have the same length");
    }

    vector<Key> coordinates = a;
    sort(coordinates.begin(), coordinates.end());
    coordinates.erase(unique(coordinates.begin(), coordinates.end()), coordinates.end());
    auto max_op = [](int lhs, int rhs) { return max(lhs, rhs); };
    SegmentTree<int, decltype(max_op)> segment(
        static_cast<int>(coordinates.size()), 0, max_op);

    vector<size_t> order(queries.size());
    iota(order.begin(), order.end(), 0);
    sort(order.begin(), order.end(), [&](size_t lhs, size_t rhs) {
        return queries[lhs].right < queries[rhs].right;
    });

    vi result(queries.size(), 0);
    int processed = 0;
    for (const size_t query_index : order) {
        while (processed < queries[query_index].right) {
            const int position = static_cast<int>(
                lower_bound(coordinates.begin(), coordinates.end(), a[processed]) -
                coordinates.begin());
            const int candidate = segment.prod(0, position) + 1;
            segment.set(position, max(segment.get(position), candidate));
            ++processed;
        }
        const int last = static_cast<int>(
            upper_bound(coordinates.begin(), coordinates.end(), queries[query_index].limit) -
            coordinates.begin());
        result[queries[query_index].index] = segment.prod(0, last);
    }
    return result;
}
}  // namespace ac_detail::algorithm

// @acf fn prefix_lis_query — (values, rights, limits) -> vi — 接頭辞・上限制約つきLISクエリ

/// 接頭辞と値の上限を指定し、狭義LISの長さをまとめて求める。
///
/// 引数 `values`: 整数列。長さはintに収まり、値はi128で扱えること。
///
/// 引数 `rights`: 各問い合わせの先頭要素数0..N。
///
/// 引数 `limits`: rightsと同じ長さの整数列。各問い合わせで使える値の上限（以下）。
///
/// 戻り値: vi。元の問い合わせ順に最大長を返し、right=0は0。問い合わせ0個なら空。rights/limitsの長さ不一致・不正rightはinvalid_argument。
///
/// 注意: 入力を変更せずオフラインでright順に処理。時間O((N+Q)log N+Q log Q)、追加メモリO(N+Q)。
///
/// 呼び分け: rightsとlimitsの2列だけが同じ問い合わせ数であり、valuesの要素数と揃える必要はありません。
///
/// 例: `print(prefix_lis_query(vi{3,1,2},vi{0,2,3},vi{9,9,2}));`
template <class VR, class RR, class XR>
vi prefix_lis_query(const VR& values, const RR& rights, const XR& limits) {
    using V = ac_detail::algorithm::range_value_t<VR>;
    using R = ac_detail::algorithm::range_value_t<RR>;
    using X = ac_detail::algorithm::range_value_t<XR>;
    static_assert(is_integral_v<V>, "prefix_lis_query requires integral values");
    static_assert(is_integral_v<R>, "prefix_lis_query requires integral prefix lengths");
    static_assert(is_integral_v<X>, "prefix_lis_query requires integral limits");

    return ac_detail::algorithm::prefix_lis_query_with_key(
        values, rights, limits, [](auto value) { return static_cast<i128>(value); });
}

// @acf fn lis_length — (range[, strict]) -> int — 最長増加部分列の長さ

/// 最長増加部分列の長さを求める。
///
/// 引数 `values`: コピー可能で比較できる要素列。要素数はintに収まること。
///
/// 引数 `strict`: trueは狭義増加、falseは同値を許す非減少。省略時は `true`。
///
/// 戻り値: intの最大長。空は0。
///
/// 注意: 入力を変更せずlower_bound/upper_boundで処理。時間O(n log n)、追加メモリO(n)。
///
/// 呼び分け: lis_lengthは上の引数順で呼び出します。
///
/// 例: `print(lis_length(vi{1,1,2}));`
template <class R>
int lis_length(const R& values, bool strict = true) {
    using T = ac_detail::algorithm::range_value_t<R>;
    vector<T> tails;
    for (const T& value : values) {
        auto it = strict ? lower_bound(tails.begin(), tails.end(), value)
                         : upper_bound(tails.begin(), tails.end(), value);
        if (it == tails.end()) tails.push_back(value);
        else *it = value;
    }
    return sz(tails);
}

// @acf fn lis_indices — (range[, strict]) -> vi — LISの添字を1つ復元

/// 最長増加部分列の添字列を復元する。
///
/// 引数 `values`: コピー可能で比較できる要素列。要素数はintに収まること。
///
/// 引数 `strict`: trueは狭義増加、falseは同値を許す非減少。省略時は `true`。
///
/// 戻り値: viの元列の0-index添字列を1つ。空は空列。複数解で特定の辞書順は保証しません。
///
/// 注意: 入力を変更せずlower_bound/upper_boundで処理。時間O(n log n)、追加メモリO(n)。
///
/// 呼び分け: lis_indicesは上の引数順で呼び出します。
///
/// 例: `print(lis_indices(vi{3,1,2}));`
template <class R>
vi lis_indices(const R& values, bool strict = true) {
    using T = ac_detail::algorithm::range_value_t<R>;
    vector<T> a(std::begin(values), std::end(values));
    vector<T> tails;
    vi tail_indices, previous(a.size(), -1);
    for (int i = 0; i < sz(a); ++i) {
        auto it = strict ? lower_bound(tails.begin(), tails.end(), a[i])
                         : upper_bound(tails.begin(), tails.end(), a[i]);
        int pos = static_cast<int>(it - tails.begin());
        if (pos > 0) previous[i] = tail_indices[pos - 1];
        if (it == tails.end()) {
            tails.push_back(a[i]);
            tail_indices.push_back(i);
        } else {
            *it = a[i];
            tail_indices[pos] = i;
        }
    }
    vi result;
    if (tail_indices.empty()) return result;
    for (int i = tail_indices.back(); i != -1; i = previous[i])
        result.push_back(i);
    reverse(ALL(result));
    return result;
}

// @acf fn lis_member_indices — (range[, strict]) -> vi — いずれかのLISに属する添字

/// 最長増加部分列の候補の添字を求める。
///
/// 引数 `values`: コピー可能で比較できる要素列。要素数はintに収まること。
///
/// 引数 `strict`: trueは狭義増加、falseは同値を許す非減少。省略時は `true`。
///
/// 戻り値: viの昇順の0-index添字。少なくとも1つの最長列に属せる位置を全て返し、1本のLISの復元とは異なります。空は空列。
///
/// 注意: 入力を変更せずlower_bound/upper_boundで処理。時間O(n log n)、追加メモリO(n)。
///
/// 呼び分け: lis_member_indicesは上の引数順で呼び出します。
///
/// 例: `print(lis_member_indices(vi{1,2,2,3}));`
template <class R>
vi lis_member_indices(const R& values, bool strict = true) {
    using T = ac_detail::algorithm::range_value_t<R>;
    vector<T> a(std::begin(values), std::end(values));
    vector<int> left(a.size()), right(a.size());
    vector<T> increasing_tails, decreasing_tails;
    const auto descending = [](const T& lhs, const T& rhs) { return rhs < lhs; };

    for (int i = 0; i < sz(a); ++i) {
        auto it = strict ? lower_bound(increasing_tails.begin(), increasing_tails.end(), a[i])
                         : upper_bound(increasing_tails.begin(), increasing_tails.end(), a[i]);
        left[i] = static_cast<int>(it - increasing_tails.begin()) + 1;
        if (it == increasing_tails.end()) increasing_tails.push_back(a[i]);
        else *it = a[i];
    }
    for (int i = sz(a) - 1; i >= 0; --i) {
        auto it = strict
                      ? lower_bound(decreasing_tails.begin(), decreasing_tails.end(), a[i], descending)
                      : upper_bound(decreasing_tails.begin(), decreasing_tails.end(), a[i], descending);
        right[i] = static_cast<int>(it - decreasing_tails.begin()) + 1;
        if (it == decreasing_tails.end()) decreasing_tails.push_back(a[i]);
        else *it = a[i];
    }

    const int length = sz(increasing_tails);
    vi result;
    for (int i = 0; i < sz(a); ++i) {
        if (left[i] - 1 + right[i] == length) result.push_back(i);
    }
    return result;
}
