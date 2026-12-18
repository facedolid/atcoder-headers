#pragma once
// Library: https://github.com/facedolid/atcoder-headers

#include "ac.hpp"

// @acf fn CoordinateCompressor — (vector<T>) -> CoordinateCompressor<T> — 座標圧縮の値と順位を保持

/// 大小関係を保って値を 0 からの順位へ置き換えるために、異なる値の昇順一覧を保持する型です。大きい座標を配列添字へ圧縮し、元の値にも戻したいときに使います。
///
/// 引数 `values`: 登録する値。大小比較と等値比較ができる T。値渡しで受け取り、内部でソート・重複削除する。空配列も可。
///
/// 戻り値: 構築される`CoordinateCompressor<T>`。`index(value)`は登録値の0始まりの順位。`lower_bound(value)`は未登録値にも使え、末尾なら`size()`。`operator[](i)`は元の値への`const T&`、`values()`は一覧への`const vector<T>&`。
///
/// 注意: 元の lvalue 配列は変更しません。std::move で渡した配列は通常の move 後の状態になります。index は登録済み値のみ、operator[] は 0<=i<size() のみで使います。空の構築は size()==0、lower_bound は0です。
///
/// 呼び分け: `CoordinateCompressor<T>`() は空、`CoordinateCompressor<T>`(values) は値一覧から構築。コンストラクタは値を返す関数呼び出しとは区別し、構築後のオブジェクトで index / values を使います。
template <class T>
class CoordinateCompressor {
    vector<T> values_;

public:
    /// 空の座標圧縮器を作る。
    CoordinateCompressor() = default;

    /// 値をソート・重複削除して座標圧縮器を構築する。
    explicit CoordinateCompressor(vector<T> values) : values_(std::move(values)) {
        sort(ALL(values_));
        values_.erase(unique(ALL(values_)), values_.end());
    }

    /// 圧縮後の異なる値の個数を返す。
    int size() const { return static_cast<int>(values_.size()); }

    /// `value` 以上の最初の圧縮順位を返す。値が存在しなくてもよい。
    int lower_bound(const T& value) const {
        return static_cast<int>(std::lower_bound(ALL(values_), value) -
                                values_.begin());
    }

    /// 登録済みの `value` の圧縮順位を返す。
    int index(const T& value) const {
        auto it = std::lower_bound(ALL(values_), value);
        assert(it != values_.end() && *it == value);
        return static_cast<int>(it - values_.begin());
    }

    /// 圧縮順位 `index` に対応する元の値を返す。
    const T& operator[](int index) const {
        assert(0 <= index && index < size());
        return values_[index];
    }

    /// 圧縮後の値を昇順で保持するvectorを返す。
    const vector<T>& values() const { return values_; }
};
