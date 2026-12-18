#pragma once
// Library: https://github.com/facedolid/atcoder-headers

#include "ac.hpp"

// 競プロ向け動的行列。通常の環では演算子を使い、min-plus などは
// matrix_product / 4引数 matrix_power に演算を渡す。
/// 行と列に並んだ数値を保持し、線形変換・行列演算の入力を表す型です。行列積、累乗、連立方程式などへ、要素型を保ったまま渡せます。
template <class T>
struct Matrix {
    /// 行数。
    int rows = 0;
    /// 列数。
    int cols = 0;
    /// 行優先の要素列。
    vector<vector<T>> values;

    /// 0×0の空行列を構築する。
    Matrix() = default;

    /// `row_count`×`column_count` の行列を値 `value` で初期化する。
    Matrix(int row_count, int column_count, const T& value = T{})
        : rows(row_count), cols(column_count) {
        if (rows < 0 || cols < 0) {
            throw invalid_argument("Matrix: dimensions must be non-negative");
        }
        values.assign(static_cast<size_t>(rows),
                      vector<T>(static_cast<size_t>(cols), value));
    }

    /// 行列要素の2次元vectorから構築する。全行の長さは一致させる。
    explicit Matrix(vector<vector<T>> elements)
        : rows(static_cast<int>(elements.size())),
          cols(elements.empty() ? 0 : static_cast<int>(elements.front().size())),
          values(move(elements)) {
        if (!all_of(values.begin(), values.end(), [&](const auto& row) {
                return static_cast<int>(row.size()) == cols;
            })) {
            throw invalid_argument("Matrix: rows must have the same length");
        }
    }

    /// `{{...}, {...}}` 形式の初期化子から構築する。
    Matrix(initializer_list<initializer_list<T>> elements)
        : rows(static_cast<int>(elements.size())),
          cols(elements.size() == 0 ? 0
                                    : static_cast<int>(elements.begin()->size())) {
        values.reserve(static_cast<size_t>(rows));
        for (const auto& row : elements) {
            if (static_cast<int>(row.size()) != cols) {
                throw invalid_argument("Matrix: rows must have the same length");
            }
            values.emplace_back(row);
        }
    }

    /// `size`×`size` の単位行列を返す。
    static Matrix identity(int size) {
        if (size < 0) throw invalid_argument("Matrix::identity: size must be non-negative");
        Matrix result(size, size);
        for (int i = 0; i < size; ++i) result[i][i] = T{1};
        return result;
    }

    /// 行数を返す。
    int row_count() const { return rows; }

    /// 列数を返す。
    int column_count() const { return cols; }

    /// 行数または列数が0か判定する。
    bool empty() const { return rows == 0 || cols == 0; }

    /// 行数（外側vectorの要素数）を返す。
    size_t size() const { return values.size(); }

    /// 行 `row` を範囲チェックなしで返す。
    vector<T>& operator[](int row) { return values[static_cast<size_t>(row)]; }

    /// 行 `row` を範囲チェックなしでconst返却する。
    const vector<T>& operator[](int row) const {
        return values[static_cast<size_t>(row)];
    }

    /// 要素 `(row,col)` を範囲チェックなしで返す。
    decltype(auto) operator()(int row, int col) { return (*this)[row][col]; }

    /// 要素 `(row,col)` を範囲チェックなしでconst返却する。
    decltype(auto) operator()(int row, int col) const { return (*this)[row][col]; }

    /// 要素 `(row,col)` を範囲チェック付きで返す。
    decltype(auto) at(int row, int col) {
        return values.at(static_cast<size_t>(row)).at(static_cast<size_t>(col));
    }

    /// 要素 `(row,col)` を範囲チェック付きでconst返却する。
    decltype(auto) at(int row, int col) const {
        return values.at(static_cast<size_t>(row)).at(static_cast<size_t>(col));
    }

    /// 行を走査するmutable iteratorの先頭を返す。
    auto begin() { return values.begin(); }

    /// 行を走査するmutable iteratorの末尾を返す。
    auto end() { return values.end(); }

    /// 行を走査するconst iteratorの先頭を返す。
    auto begin() const { return values.begin(); }

    /// 行を走査するconst iteratorの末尾を返す。
    auto end() const { return values.end(); }

    /// 行と列を入れ替えた転置行列を返す。
    Matrix transposed() const {
        Matrix result(cols, rows);
        for (int row = 0; row < rows; ++row)
            for (int col = 0; col < cols; ++col) result[col][row] = (*this)[row][col];
        return result;
    }

    /// 正方行列の対角成分の和を返す。
    T diagonal_sum() const {
        if (rows != cols) {
            throw invalid_argument("Matrix::diagonal_sum: matrix must be square");
        }
        T result{};
        for (int i = 0; i < rows; ++i) result += (*this)[i][i];
        return result;
    }

    /// 同じ形の行列を加算して自身を更新する。
    Matrix& operator+=(const Matrix& rhs) {
        require_same_shape(rhs, "operator+=");
        for (int row = 0; row < rows; ++row)
            for (int col = 0; col < cols; ++col) (*this)[row][col] += rhs[row][col];
        return *this;
    }

    /// 同じ形の行列を減算して自身を更新する。
    Matrix& operator-=(const Matrix& rhs) {
        require_same_shape(rhs, "operator-=");
        for (int row = 0; row < rows; ++row)
            for (int col = 0; col < cols; ++col) (*this)[row][col] -= rhs[row][col];
        return *this;
    }

    /// 行列積で自身を更新する。
    Matrix& operator*=(const Matrix& rhs) {
        *this = *this * rhs;
        return *this;
    }

    /// 全要素をスカラー倍して自身を更新する。
    Matrix& operator*=(const T& scalar) {
        for (auto& row : values)
            for (auto& value : row) value *= scalar;
        return *this;
    }

    /// 全要素をスカラーで割って自身を更新する。
    Matrix& operator/=(const T& scalar) {
        for (auto& row : values)
            for (auto& value : row) value /= scalar;
        return *this;
    }

    /// 全要素の符号を反転した行列を返す。
    Matrix operator-() const {
        Matrix result(*this);
        for (auto& row : result.values)
            for (auto& value : row) value = -value;
        return result;
    }

    /// 行列を非負整数 `exponent` 乗した結果を返す。
    Matrix pow(ull exponent) const {
        if (rows != cols) throw invalid_argument("Matrix::pow: matrix must be square");
        Matrix base(*this);
        Matrix result = identity(rows);
        while (exponent > 0) {
            if (exponent & 1ULL) result *= base;
            exponent >>= 1;
            if (exponent > 0) base *= base;
        }
        return result;
    }

    /// 2つの行列の和を返す。
    friend Matrix operator+(Matrix lhs, const Matrix& rhs) { return lhs += rhs; }

    /// 2つの行列の差を返す。
    friend Matrix operator-(Matrix lhs, const Matrix& rhs) { return lhs -= rhs; }

    /// 2つの行列の積を返す。
    friend Matrix operator*(const Matrix& lhs, const Matrix& rhs) {
        if (lhs.cols != rhs.rows) {
            throw invalid_argument("Matrix::operator*: incompatible dimensions");
        }
        Matrix result(lhs.rows, rhs.cols);
        for (int row = 0; row < lhs.rows; ++row) {
            for (int mid = 0; mid < lhs.cols; ++mid) {
                const T left = lhs[row][mid];
                for (int col = 0; col < rhs.cols; ++col) {
                    result[row][col] += left * rhs[mid][col];
                }
            }
        }
        return result;
    }

    /// 行列とvectorの積を返す。
    friend vector<T> operator*(const Matrix& lhs, const vector<T>& rhs) {
        if (lhs.cols != static_cast<int>(rhs.size())) {
            throw invalid_argument("Matrix::operator*: incompatible vector size");
        }
        vector<T> result(static_cast<size_t>(lhs.rows), T{});
        for (int row = 0; row < lhs.rows; ++row)
            for (int col = 0; col < lhs.cols; ++col)
                result[static_cast<size_t>(row)] += lhs[row][col] * rhs[static_cast<size_t>(col)];
        return result;
    }

    /// 行列をスカラー倍した結果を返す。
    friend Matrix operator*(Matrix matrix, const T& scalar) { return matrix *= scalar; }

    /// スカラー倍の左右を入れ替えた結果を返す。
    friend Matrix operator*(const T& scalar, Matrix matrix) { return matrix *= scalar; }

    /// 行列をスカラーで割った結果を返す。
    friend Matrix operator/(Matrix matrix, const T& scalar) { return matrix /= scalar; }

    /// 形と全要素が一致するか判定する。
    friend bool operator==(const Matrix& lhs, const Matrix& rhs) {
        return lhs.rows == rhs.rows && lhs.cols == rhs.cols && lhs.values == rhs.values;
    }

   private:
    /// 二項演算の前提となる行列形状の一致を検査する。
    void require_same_shape(const Matrix& rhs, const char* operation) const {
        if (rows != rhs.rows || cols != rhs.cols) {
            throw invalid_argument(string("Matrix::") + operation +
                                   ": matrix shapes must match");
        }
    }
};

namespace ac_detail::matrix {
template<class T>
inline constexpr bool kuma_matrix_integer = numeric_limits<T>::is_integer && !std::same_as<T, bool>;

template<class T>
struct KumaCheckedInteger {
    T value{};

    template<char Operation>
    static T arithmetic(T left, T right) {
        if constexpr (Operation == '/') {
            if constexpr (numeric_limits<T>::is_signed)
                if (left == numeric_limits<T>::min() && right == T(-1))
                    throw overflow_error("matrix: intermediate value does not fit the element type");
            return left / right;
        } else {
            T result;
            bool overflow;
            if constexpr (Operation == '+') overflow = __builtin_add_overflow(left, right, &result);
            else if constexpr (Operation == '-') overflow = __builtin_sub_overflow(left, right, &result);
            else overflow = __builtin_mul_overflow(left, right, &result);
            if (overflow) throw overflow_error("matrix: intermediate value does not fit the element type");
            return result;
        }
    }

    KumaCheckedInteger& operator+=(KumaCheckedInteger other) {
        value = arithmetic<'+'>(value, other.value);
        return *this;
    }

    friend KumaCheckedInteger operator+(KumaCheckedInteger left, KumaCheckedInteger right) {
        return left += right;
    }

    friend KumaCheckedInteger operator*(KumaCheckedInteger left, KumaCheckedInteger right) {
        return {arithmetic<'*'>(left.value, right.value)};
    }
};

template<class T>
void require_kuma_matrix_shape(const vector<vector<T>>& rows) {
    const auto height = rows.size();
    const auto width = rows.empty() ? 0 : rows.front().size();
    constexpr auto limit = static_cast<size_t>(numeric_limits<int>::max());
    if (height > limit || width > limit) throw length_error("matrix: dimensions exceed INT_MAX");
    for (const auto& row : rows)
        if (row.size() != width) throw invalid_argument("matrix: rows must have the same length");
}

template<class Integer>
int kuma_matrix_extent(Integer size, const char* message) {
    if constexpr (numeric_limits<Integer>::is_signed)
        if (size < 0) throw out_of_range(message);
    if (size > numeric_limits<int>::max()) throw out_of_range(message);
    return static_cast<int>(size);
}

template<class T, class Height, class Width>
Matrix<T> make_kuma_matrix(Height height, Width width, const T& value = T{}) {
    constexpr auto message = "matrix: dimensions must be in [0, INT_MAX]";
    Matrix<T> result;
    result.rows = kuma_matrix_extent(height, message);
    result.cols = kuma_matrix_extent(width, message);
    if (result.rows != 0)
        result.values.assign(static_cast<size_t>(result.rows), vector<T>(static_cast<size_t>(result.cols), value));
    return result;
}

template<class T>
Matrix<T> make_kuma_matrix(const vector<vector<T>>& values) {
    require_kuma_matrix_shape(values);
    return Matrix<T>(values);
}

template<class T, class Integer>
Matrix<T> kuma_matrix_identity(Integer size) {
    return Matrix<T>::identity(kuma_matrix_extent(size, "matrix_identity: size must be in [0, INT_MAX]"));
}

template<class T>
Matrix<T> kuma_shaped_transpose(const Matrix<T>& source) {
    auto result = make_kuma_matrix<T>(source.cols, source.rows);
    if (source.empty()) return result;
    for (int r = 0; r < source.rows; ++r)
        for (int c = 0; c < source.cols; ++c)
            result[c][r] = source[r][c];
    return result;
}

template<size_t Axis, bool Maximum, class T, class Validate>
vector<T> kuma_shaped_axis_extreme(const Matrix<T>& source, Validate validate) {
    static_assert(Axis < 2);
    const int retained = Axis == 0 ? source.cols : source.rows;
    const int reduced = Axis == 0 ? source.rows : source.cols;
    if (retained == 0) return {};
    if (reduced == 0)
        throw invalid_argument("axis_min/axis_max: reduced axis must be non-empty");
    if constexpr (!std::same_as<Validate, std::nullptr_t>) {
        for (const auto& row : source.values)
            for (const auto& value : row) validate(value);
    }
    const auto cell = [&](int output, int index) -> decltype(auto) {
        if constexpr (Axis == 0) return source[index][output];
        else return source[output][index];
    };
    vector<T> result;
    result.reserve(retained);
    for (int output = 0; output < retained; ++output) {
        int best = 0;
        for (int index = 1; index < reduced; ++index) {
            if (Maximum ? cell(output, best) < cell(output, index) : cell(output, index) < cell(output, best))
                best = index;
        }
        result.push_back(cell(output, best));
    }
    return result;
}
}  // namespace ac_detail::matrix
