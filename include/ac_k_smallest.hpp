#pragma once
// Library: https://github.com/facedolid/atcoder-headers

#include "ac_exact_sum.hpp"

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
