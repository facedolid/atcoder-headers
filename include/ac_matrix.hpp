#pragma once
// Library: https://github.com/facedolid/atcoder-headers

#include "ac_matrix_value.hpp"

// @acf fn matrix_trace — (const Matrix<T>& matrix) -> T — 対角和（トレース）

/// 正方行列の対角成分の和を求める。
///
/// 引数 `matrix`: 正方行列。和がTの範囲に収まること。
///
/// 戻り値: T。0×0行列はT{}。非正方はinvalid_argument。
///
/// 注意: 入力を変更せず対角を走査。時間O(N)。
///
/// 呼び分け: traceはデバッグマクロ名なので、行列のトレースはmatrix_traceで呼びます。
template <class T>
T matrix_trace(const Matrix<T>& matrix) {
    return matrix.diagonal_sum();
}

// @acf fn matrix_product — (A,B[,zero,add,multiply]) -> Matrix<T> — 通常積または任意半環の行列積

/// 通常の積、または指定した半環の行列積を求める。
///
/// 引数 `lhs`: H×Kの左行列。
///
/// 引数 `rhs`: K×Wの右行列。
///
/// 引数 `zero`: 加算の単位元として初期化する値。省略時は `T{}`。
///
/// 引数 `add`: 部分積を足し合わせる操作。省略時は `{}（plus<T>）`。
///
/// 引数 `multiply`: 2要素の積の操作。省略時は `{}（multiplies<T>）`。
///
/// 戻り値: H×Wの`Matrix<T>`。lhs.cols!=rhs.rowsはinvalid_argument。K=0は全要素zero。操作と中間値がTで成立すること。
///
/// 注意: 入力を変更せず出力行列を確保。時間O(HKW)、出力メモリO(HW)（操作の費用は別）。callbackの副作用は利用者側の責任です。
///
/// 呼び分け: matrix_product(a,b) / matrix_product(a,b,zero,add,multiply)。min-plusなどではzeroと操作の整合性を呼び出し側が保証します。
template <class T, class Add = plus<T>, class Multiply = multiplies<T>>
Matrix<T> matrix_product(const Matrix<T>& lhs, const Matrix<T>& rhs,
                         T zero = T{}, Add add = {}, Multiply multiply = {}) {
    if (lhs.cols != rhs.rows) {
        throw invalid_argument("matrix_product: incompatible dimensions");
    }
    Matrix<T> result(lhs.rows, rhs.cols, zero);
    for (int row = 0; row < lhs.rows; ++row)
        for (int mid = 0; mid < lhs.cols; ++mid)
            for (int col = 0; col < rhs.cols; ++col)
                result[row][col] = add(result[row][col],
                                       multiply(lhs[row][mid], rhs[mid][col]));
    return result;
}

namespace ac_detail::matrix {
template<class T, class Multiply>
Matrix<T> matrix_power_kernel(Matrix<T> base, u128 exponent, Matrix<T> identity, Multiply multiply) {
    if (base.rows != base.cols || identity.rows != base.rows ||
        identity.cols != base.cols)
        throw invalid_argument("matrix_power: base and identity must be equally sized squares");
    while (exponent > 0) {
        if (exponent & 1) identity = multiply(identity, base);
        exponent >>= 1;
        if (exponent > 0) base = multiply(base, base);
    }
    return identity;
}

template<class T>
Matrix<T> matrix_power_sum_kernel(Matrix<T> base, u128 exponent) {
    if (base.rows != base.cols)
        throw invalid_argument("matrix_power_sum: matrix must be square");
    Matrix<T> result_power = Matrix<T>::identity(base.rows);
    Matrix<T> result_sum(base.rows, base.cols);
    Matrix<T> block_power = base;
    Matrix<T> block_sum = Matrix<T>::identity(base.rows);
    while (exponent > 0) {
        if (exponent & 1) {
            result_sum += result_power * block_sum;
            result_power *= block_power;
        }
        exponent >>= 1;
        if (exponent > 0) {
            block_sum += block_power * block_sum;
            block_power *= block_power;
        }
    }
    return result_sum;
}
}  // namespace ac_detail::matrix

// @acf fn matrix_power — (Matrix<T> base, ull exponent) -> Matrix<T> — 行列累乗

/// 正方行列を非負整数乗する。
///
/// 引数 `base`: 累乗する正方行列のコピー。
///
/// 引数 `exponent`: 非負整数指数。負の値を渡すと符号なしへ変換されるので渡しません。
///
/// 引数 `identity`: baseと同じサイズの、multiplyに対する単位行列。
///
/// 引数 `multiply`: 行列2つを受け取り、その積の行列を返すcallable。
///
/// 戻り値: `Matrix<T>`。指数0は単位行列（4引数版は渡したidentity）。非正方やidentityのサイズ不一致はinvalid_argument。0×0にも対応。
///
/// 注意: 内部のbase/identityだけを更新。通常積は時間O(N^3 log exponent)、追加メモリO(N^2)。Tで中間積が表せること。
///
/// 呼び分け: matrix_power(base,exponent) / matrix_power(base,exponent,identity,multiply)。半環版は積に合うidentityを明示します。
template <class T>
Matrix<T> matrix_power(Matrix<T> base, ull exponent) {
    return base.pow(exponent);
}

// 任意半環向け。identity と積を渡せば、通常の +/* を持たない遷移にも使える。
/// 正方行列を非負整数乗する。
///
/// 引数 `base`: 累乗する正方行列のコピー。
///
/// 引数 `exponent`: 非負整数指数。負の値を渡すと符号なしへ変換されるので渡しません。
///
/// 引数 `identity`: baseと同じサイズの、multiplyに対する単位行列。
///
/// 引数 `multiply`: 行列2つを受け取り、その積の行列を返すcallable。
///
/// 戻り値: `Matrix<T>`。指数0は単位行列（4引数版は渡したidentity）。非正方やidentityのサイズ不一致はinvalid_argument。0×0にも対応。
///
/// 注意: 内部のbase/identityだけを更新。通常積は時間O(N^3 log exponent)、追加メモリO(N^2)。Tで中間積が表せること。
///
/// 呼び分け: matrix_power(base,exponent) / matrix_power(base,exponent,identity,multiply)。半環版は積に合うidentityを明示します。
template <class T, class Multiply>
Matrix<T> matrix_power(Matrix<T> base, ull exponent, Matrix<T> identity,
                       Multiply multiply) {
    return ac_detail::matrix::matrix_power_kernel(std::move(base), exponent, std::move(identity),
                                                  std::ref(multiply));
}

// @acf fn matrix_power_sum — (Matrix<T> base, ull exponent) -> Matrix<T> — I+A+...+A^(exponent-1)

/// IからA^(exponent-1)までの行列累乗和を求める。
///
/// 引数 `base`: 通常の加算/積が成立する正方行列のコピー。
///
/// 引数 `exponent`: 加える項数。指数exponent自身の項は含めません。
///
/// 戻り値: `Matrix<T>`。exponent=0は零行列、1は単位行列。非正方はinvalid_argument。
///
/// 注意: 入力を変更せず二倍化して計算。時間O(N^3 log exponent)、追加メモリO(N^2)。途中の和と積もTに収まること。
///
/// 呼び分け: 単一のA^nはmatrix_power。累乗和は項数を渡します。
template <class T>
Matrix<T> matrix_power_sum(Matrix<T> base, ull exponent) {
    return ac_detail::matrix::matrix_power_sum_kernel(std::move(base), exponent);
}

namespace ac_detail::matrix {
template<class T>
auto kuma_matrix(const vector<vector<T>>& rows) {
    require_kuma_matrix_shape(rows);
    if constexpr (kuma_matrix_integer<T>) {
        const auto height = rows.size();
        const auto width = rows.empty() ? 0 : rows.front().size();
        Matrix<KumaCheckedInteger<T>> result(static_cast<int>(height), static_cast<int>(width));
        for (size_t row = 0; row < height; ++row)
            for (size_t column = 0; column < width; ++column)
                result.values[row][column].value = rows[row][column];
        return result;
    } else {
        return Matrix<T>(rows);
    }
}

template<class T, class Cell>
vector<vector<T>> kuma_matrix_values(Matrix<Cell> value) {
    if constexpr (std::same_as<T, Cell>) {
        return std::move(value.values);
    } else {
        vector<vector<T>> result(value.rows, vector<T>(value.cols));
        for (int row = 0; row < value.rows; ++row)
            for (int column = 0; column < value.cols; ++column)
                result[row][column] = value[row][column].value;
        return result;
    }
}

template<class T>
vector<vector<T>> kuma_matrix_product(const vector<vector<T>>& lhs, const vector<vector<T>>& rhs) {
    auto left = kuma_matrix(lhs);
    auto right = kuma_matrix(rhs);
    return kuma_matrix_values<T>(::matrix_product(left, right));
}

template<class T>
T kuma_matrix_trace(const vector<vector<T>>& rows) {
    T total{};
    for (size_t index = 0; index < rows.size(); ++index) {
        if (rows[index].size() != rows.size())
            throw invalid_argument("matrix_trace: matrix must be square");
        if constexpr (kuma_matrix_integer<T>)
            total = KumaCheckedInteger<T>::template arithmetic<'+'>(total, rows[index][index]);
        else
            total += rows[index][index];
    }
    return total;
}

template<class Integer>
u128 kuma_matrix_exponent(Integer exponent) {
    if constexpr (numeric_limits<Integer>::is_signed)
        if (exponent < 0) throw out_of_range("matrix: exponent must be non-negative");
    return static_cast<u128>(exponent);
}

template<bool Sum, class T>
Matrix<T> kuma_matrix_power_kernel(Matrix<T> base, u128 exponent) {
    if constexpr (Sum) return matrix_power_sum_kernel(std::move(base), exponent);
    else {
        if (base.rows != base.cols) throw invalid_argument("Matrix::pow: matrix must be square");
        auto identity = Matrix<T>::identity(base.rows);
        return matrix_power_kernel(std::move(base), exponent, std::move(identity), multiplies<Matrix<T>>{});
    }
}

template<bool Sum, class T, class Integer>
vector<vector<T>> kuma_matrix_power(const vector<vector<T>>& rows, Integer exponent) {
    const auto count = kuma_matrix_exponent(exponent);
    auto base = kuma_matrix(rows);
    return kuma_matrix_values<T>(kuma_matrix_power_kernel<Sum>(std::move(base), count));
}

template<class T>
decltype(auto) kuma_shaped_base(const Matrix<T>& source) {
    if constexpr (kuma_matrix_integer<T>) {
        auto result = make_kuma_matrix<KumaCheckedInteger<T>>(source.rows, source.cols);
        for (int r = 0; r < source.rows; ++r)
            for (int c = 0; c < source.cols; ++c)
                result[r][c].value = source[r][c];
        return result;
    } else {
        return (source);
    }
}

template<class T, class Cell>
Matrix<T> kuma_shaped_result(Matrix<Cell> result) {
    if constexpr (std::same_as<T, Cell>) {
        return result;
    } else {
        Matrix<T> converted;
        converted.rows = result.rows;
        converted.cols = result.cols;
        converted.values = kuma_matrix_values<T>(std::move(result));
        return converted;
    }
}

template<class T>
Matrix<T> kuma_shaped_matrix_product(const Matrix<T>& left, const Matrix<T>& right) {
    if (left.cols != right.rows)
        throw invalid_argument("matrix_product: incompatible dimensions");
    if (left.rows == 0 || right.cols == 0 || left.cols == 0)
        return make_kuma_matrix<T>(left.rows, right.cols);
    return kuma_shaped_result<T>(::matrix_product(kuma_shaped_base(left), kuma_shaped_base(right)));
}

template<bool Subtract, class T>
Matrix<T> kuma_shaped_matrix_add(const Matrix<T>& left, const Matrix<T>& right) {
    if (left.rows != right.rows || left.cols != right.cols)
        throw invalid_argument("matrix: shapes must match");
    auto result = make_kuma_matrix<T>(left.rows, left.cols);
    for (int row = 0; row < left.rows; ++row) {
        for (int col = 0; col < left.cols; ++col) {
            const auto& a = left[row][col];
            const auto& b = right[row][col];
            if constexpr (kuma_matrix_integer<T>) {
                result[row][col] = KumaCheckedInteger<T>::template arithmetic<Subtract ? '-' : '+'>(a, b);
            } else if constexpr (Subtract) {
                result[row][col] = a - b;
            } else {
                result[row][col] = a + b;
            }
        }
    }
    return result;
}

template<bool Divide, class T>
Matrix<T> kuma_shaped_matrix_scale(const Matrix<T>& matrix, T scalar) {
    constexpr bool has_inverse = requires(T x) { x.inv(); };
    if constexpr (Divide) {
        if constexpr (has_inverse) scalar = scalar.inv();
        else if (scalar == T{}) throw domain_error("matrix: division by zero");
    }
    auto result = make_kuma_matrix<T>(matrix.rows, matrix.cols);
    for (int row = 0; row < matrix.rows; ++row) {
        for (int col = 0; col < matrix.cols; ++col) {
            const auto& value = matrix[row][col];
            if constexpr (kuma_matrix_integer<T>) {
                result[row][col] = KumaCheckedInteger<T>::template arithmetic<Divide ? '/' : '*'>(value, scalar);
            } else if constexpr (Divide && !has_inverse) {
                result[row][col] = value / scalar;
            } else {
                result[row][col] = value * scalar;
            }
        }
    }
    return result;
}

template<class T>
vector<T> kuma_shaped_matrix_vector_product(const Matrix<T>& matrix, const vector<T>& column) {
    if (static_cast<size_t>(matrix.cols) != column.size())
        throw invalid_argument("matrix: incompatible vector size");
    if constexpr (kuma_matrix_integer<T>) {
        vector<T> result(static_cast<size_t>(matrix.rows));
        for (int row = 0; row < matrix.rows; ++row) {
            KumaCheckedInteger<T> sum;
            for (int col = 0; col < matrix.cols; ++col)
                sum += KumaCheckedInteger<T>{matrix[row][col]} * KumaCheckedInteger<T>{column[col]};
            result[row] = sum.value;
        }
        return result;
    } else {
        return matrix * column;
    }
}

template<bool Sum, class T, class Integer>
Matrix<T> kuma_shaped_matrix_power(const Matrix<T>& source, Integer exponent) {
    const auto count = kuma_matrix_exponent(exponent);
    return kuma_shaped_result<T>(kuma_matrix_power_kernel<Sum>(kuma_shaped_base(source), count));
}

template<class T>
T kuma_shaped_matrix_trace(const Matrix<T>& source) {
    if (source.rows != source.cols) throw invalid_argument("matrix_trace: matrix must be square");
    return kuma_matrix_trace(source.values);
}

template<class T, class Add, class Multiply>
Matrix<T> kuma_shaped_matrix_product(const Matrix<T>& left, const Matrix<T>& right,
                                     T zero, Add add, Multiply multiply) {
    if (left.cols != right.rows)
        throw invalid_argument("matrix_product: incompatible dimensions");
    if (left.rows == 0 || right.cols == 0 || left.cols == 0)
        return make_kuma_matrix<T>(left.rows, right.cols, zero);
    return ::matrix_product(left, right, zero, add, multiply);
}

template<class T, class Integer, class Multiply>
Matrix<T> kuma_shaped_matrix_power(const Matrix<T>& base, Integer exponent,
                                   const Matrix<T>& identity, Multiply multiply) {
    const auto count = kuma_matrix_exponent(exponent);
    auto checked_multiply = [&](const Matrix<T>& lhs, const Matrix<T>& rhs) {
        auto result = multiply(lhs, rhs);
        if (result.rows != base.rows || result.cols != base.cols)
            throw invalid_argument("matrix_power: multiply must preserve the matrix dimensions");
        return result;
    };
    return matrix_power_kernel(base, count, identity, checked_multiply);
}
}  // namespace ac_detail::matrix
