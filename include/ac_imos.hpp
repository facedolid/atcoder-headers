#pragma once
// Library: https://github.com/facedolid/atcoder-headers

#include "ac.hpp"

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
