#pragma once
// Library: https://github.com/facedolid/atcoder-headers

#include "ac.hpp"

// @acf using Point — Point<T,N> — 固定次元の点・ベクトル型

/// 固定個数の座標を持つ点、または移動量・方向を表すベクトルです。点の座標アクセス、加減算、スカラー倍と、2次元の90度回転に使います。
///
/// 注意: `Point<T,N>` の N は正の次元数、coordinates は N 個の T。添字は0からN-1で x/y/z は0/1/2番目。operator[] は範囲検査なし、at は範囲外で out_of_range。既定構築は全座標 T{}。Point は点が1個なので empty() は false。回転は2次元限定で、x右・y上の座標系です。整数 T の演算・型変換は整数の精度に従います。
// 固定次元の点・ベクトル。解答側では make_point(...) の型推論を基本にする。
// Point と Vector は競プロでは同じ座標表現を共有し、意味は変数名とAPIで区別する。
template <class T, size_t N>
struct Point {
    static_assert(N > 0, "Point dimension must be positive");

    using value_type = T;
    static constexpr size_t dimension = N;

    /// 座標配列。
    array<T, N> coordinates{};

    /// 全座標を値初期化した点を構築する。
    constexpr Point() = default;

    /// 指定したN個の座標から点を構築する。
    template <class... U,
              enable_if_t<sizeof...(U) == N && (is_convertible_v<U, T> && ...), int> = 0>
    constexpr Point(U&&... values)
        : coordinates{static_cast<T>(std::forward<U>(values))...} {}

    /// 同じ次元の別型の点を座標変換して構築する。
    template <class U>
    constexpr explicit Point(const Point<U, N>& other) {
        for (size_t i = 0; i < N; ++i)
            coordinates[i] = static_cast<T>(other[i]);
    }

    /// `array` の各要素を座標変換して点を構築する。
    template <class U>
    constexpr explicit Point(const array<U, N>& values) {
        for (size_t i = 0; i < N; ++i)
            coordinates[i] = static_cast<T>(values[i]);
    }

    /// N要素の `vector` から点を構築する。
    template <class U>
    explicit Point(const vector<U>& values) {
        assert(values.size() == N);
        for (size_t i = 0; i < N; ++i)
            coordinates[i] = static_cast<T>(values[i]);
    }

    /// i番目の座標へ範囲チェックなしでアクセスする。
    constexpr T& operator[](size_t i) { return coordinates[i]; }

    /// i番目の座標へ範囲チェックなしでconstアクセスする。
    constexpr const T& operator[](size_t i) const { return coordinates[i]; }

    /// i番目の座標へ範囲チェック付きでアクセスする。
    constexpr T& at(size_t i) { return coordinates.at(i); }

    /// i番目の座標へ範囲チェック付きでconstアクセスする。
    constexpr const T& at(size_t i) const { return coordinates.at(i); }

    /// 座標配列の先頭ポインタを返す。
    constexpr T* data() { return coordinates.data(); }

    /// 座標配列の先頭constポインタを返す。
    constexpr const T* data() const { return coordinates.data(); }

    /// 次元数Nを返す。
    constexpr size_t size() const { return N; }

    /// Pointは常に1個以上の座標を持つためfalseを返す。
    constexpr bool empty() const { return false; }

    /// 先頭座標へのmutable iteratorを返す。
    constexpr auto begin() { return coordinates.begin(); }

    /// 先頭座標へのconst iteratorを返す。
    constexpr auto begin() const { return coordinates.begin(); }

    /// 末尾の次を指すmutable iteratorを返す。
    constexpr auto end() { return coordinates.end(); }

    /// 末尾の次を指すconst iteratorを返す。
    constexpr auto end() const { return coordinates.end(); }

    /// x座標（0番目の座標）へアクセスする。
    constexpr T& x() {
        static_assert(N >= 1, "x() requires at least one dimension");
        return coordinates[0];
    }
    /// x座標へconstアクセスする。
    constexpr const T& x() const {
        static_assert(N >= 1, "x() requires at least one dimension");
        return coordinates[0];
    }
    /// y座標（1番目の座標）へアクセスする。
    constexpr T& y() {
        static_assert(N >= 2, "y() requires at least two dimensions");
        return coordinates[1];
    }
    /// y座標へconstアクセスする。
    constexpr const T& y() const {
        static_assert(N >= 2, "y() requires at least two dimensions");
        return coordinates[1];
    }
    /// z座標（2番目の座標）へアクセスする。
    constexpr T& z() {
        static_assert(N >= 3, "z() requires at least three dimensions");
        return coordinates[2];
    }
    /// z座標へconstアクセスする。
    constexpr const T& z() const {
        static_assert(N >= 3, "z() requires at least three dimensions");
        return coordinates[2];
    }

    /// x右・y上の座標系で右へ90度回転した `(y,-x)` を返す。
    constexpr Point rot90_right() const requires(N == 2) {
        return {coordinates[1], -coordinates[0]};
    }

    /// x右・y上の座標系で左へ90度回転した `(-y,x)` を返す。
    constexpr Point rot90_left() const requires(N == 2) {
        return {-coordinates[1], coordinates[0]};
    }

    /// 対応する座標を加算して自身を更新する。
    template <class U>
    constexpr Point& operator+=(const Point<U, N>& other) {
        for (size_t i = 0; i < N; ++i)
            coordinates[i] += static_cast<T>(other[i]);
        return *this;
    }

    /// 対応する座標を減算して自身を更新する。
    template <class U>
    constexpr Point& operator-=(const Point<U, N>& other) {
        for (size_t i = 0; i < N; ++i)
            coordinates[i] -= static_cast<T>(other[i]);
        return *this;
    }

    /// 全座標をスカラー倍して自身を更新する。
    template <class S, enable_if_t<is_arithmetic_v<S>, int> = 0>
    constexpr Point& operator*=(S scalar) {
        for (auto& value : coordinates)
            value = static_cast<T>(value * scalar);
        return *this;
    }

    /// 全座標をスカラーで割って自身を更新する。
    template <class S, enable_if_t<is_arithmetic_v<S>, int> = 0>
    constexpr Point& operator/=(S scalar) {
        assert(scalar != 0);
        for (auto& value : coordinates)
            value = static_cast<T>(value / scalar);
        return *this;
    }
};

template <class First, class... Rest>
Point(First, Rest...)
    -> Point<common_type_t<First, Rest...>, 1 + sizeof...(Rest)>;

template <class T>
using Point2 = Point<T, 2>;
template <class T>
using Point3 = Point<T, 3>;

// 短いエイリアスはコアの vi / pll / stdb と同じく小文字。
// @acf using p2i — Point2<int>

/// Point2<int>
using p2i = Point2<int>;
// @acf using p2ll — Point2<ll>

/// Point2<ll>
using p2ll = Point2<ll>;
// @acf using p2db — Point2<db>

/// Point2<db>
using p2db = Point2<db>;
// @acf using p2ld — Point2<ld>

/// Point2<ld>
using p2ld = Point2<ld>;
// @acf using p3i — Point3<int>

/// Point3<int>
using p3i = Point3<int>;
// @acf using p3ll — Point3<ll>

/// Point3<ll>
using p3ll = Point3<ll>;
// @acf using p3ld — Point3<ld>

/// Point3<ld>
using p3ld = Point3<ld>;
// @acf using vp2i — vector<p2i>

/// vector<p2i>
using vp2i = vector<p2i>;
// @acf using vp2ll — vector<p2ll>

/// vector<p2ll>
using vp2ll = vector<p2ll>;
// @acf using vp2ld — vector<p2ld>

/// vector<p2ld>
using vp2ld = vector<p2ld>;

/// PointのI番目の座標を参照で返す。Iは0始まりで、次元数未満の定数を指定する。
template <size_t I, class T, size_t N>
constexpr T& get(Point<T, N>& point) {
    static_assert(I < N);
    return point[I];
}
/// PointのI番目の座標を読み取り専用の参照で返す。Iは0始まり。
template <size_t I, class T, size_t N>
constexpr const T& get(const Point<T, N>& point) {
    static_assert(I < N);
    return point[I];
}
/// 一時オブジェクトのPointからI番目の座標を右辺値参照で取り出す。参照先の寿命に注意。
template <size_t I, class T, size_t N>
constexpr T&& get(Point<T, N>&& point) {
    static_assert(I < N);
    return std::move(point[I]);
}

template <class A, class B, size_t N>
constexpr bool operator==(const Point<A, N>& a, const Point<B, N>& b) {
    for (size_t i = 0; i < N; ++i)
        if (a[i] != b[i]) return false;
    return true;
}
template <class A, class B, size_t N>
constexpr bool operator!=(const Point<A, N>& a, const Point<B, N>& b) {
    return !(a == b);
}
template <class A, class B, size_t N>
constexpr bool operator<(const Point<A, N>& a, const Point<B, N>& b) {
    using R = common_type_t<A, B>;
    for (size_t i = 0; i < N; ++i) {
        const R x = static_cast<R>(a[i]);
        const R y = static_cast<R>(b[i]);
        if (x != y) return x < y;
    }
    return false;
}
template <class A, class B, size_t N>
constexpr bool operator>(const Point<A, N>& a, const Point<B, N>& b) {
    return b < a;
}
template <class A, class B, size_t N>
constexpr bool operator<=(const Point<A, N>& a, const Point<B, N>& b) {
    return !(b < a);
}
template <class A, class B, size_t N>
constexpr bool operator>=(const Point<A, N>& a, const Point<B, N>& b) {
    return !(a < b);
}

template <class A, class B, size_t N>
constexpr auto operator+(const Point<A, N>& a, const Point<B, N>& b) {
    using R = common_type_t<A, B>;
    Point<R, N> result;
    for (size_t i = 0; i < N; ++i)
        result[i] = static_cast<R>(a[i]) + static_cast<R>(b[i]);
    return result;
}
template <class A, class B, size_t N>
constexpr auto operator-(const Point<A, N>& a, const Point<B, N>& b) {
    using R = common_type_t<A, B>;
    Point<R, N> result;
    for (size_t i = 0; i < N; ++i)
        result[i] = static_cast<R>(a[i]) - static_cast<R>(b[i]);
    return result;
}
template <class T, size_t N>
constexpr auto operator-(const Point<T, N>& point) {
    Point<T, N> result;
    for (size_t i = 0; i < N; ++i) result[i] = -point[i];
    return result;
}
template <class T, size_t N>
constexpr auto operator+(const Point<T, N>& point) {
    return point;
}
template <class T, size_t N, class S, enable_if_t<is_arithmetic_v<S>, int> = 0>
constexpr auto operator*(const Point<T, N>& point, S scalar) {
    using R = common_type_t<T, S>;
    Point<R, N> result;
    for (size_t i = 0; i < N; ++i)
        result[i] = static_cast<R>(point[i]) * static_cast<R>(scalar);
    return result;
}
template <class S, class T, size_t N, enable_if_t<is_arithmetic_v<S>, int> = 0>
constexpr auto operator*(S scalar, const Point<T, N>& point) {
    return point * scalar;
}
template <class T, size_t N, class S, enable_if_t<is_arithmetic_v<S>, int> = 0>
constexpr auto operator/(const Point<T, N>& point, S scalar) {
    assert(scalar != 0);
    using R = common_type_t<T, S>;
    Point<R, N> result;
    for (size_t i = 0; i < N; ++i)
        result[i] = static_cast<R>(point[i]) / static_cast<R>(scalar);
    return result;
}

// Reuse Kuma's fixed-shape, token-checked record reader. Only mutable
// fields are exposed here so const Point rendering keeps its range format.
template<class T, size_t N>
constexpr auto kuma_fields(Point<T, N>& point) {
    return [&]<size_t... I>(index_sequence<I...>) {
        return std::tie(point[I]...);
    }(make_index_sequence<N>{});
}

namespace std {
template <class T, size_t N>
struct tuple_size<::Point<T, N>> : integral_constant<size_t, N> {};
template <size_t I, class T, size_t N>
struct tuple_element<I, ::Point<T, N>> {
    static_assert(I < N);
    using type = T;
};
template <class T, size_t N>
struct hash<::Point<T, N>> {
    /// 点の全座標からハッシュ値を計算する。
    size_t operator()(const ::Point<T, N>& point) const {
        size_t seed = 0;
        for (const auto& value : point) {
            const size_t h = hash<T>{}(value);
            seed ^= h + 0x9e3779b97f4a7c15ULL + (seed << 6) + (seed >> 2);
        }
        return seed;
    }
};
}  // namespace std
