#pragma once
// Library: https://github.com/facedolid/atcoder-headers

#include "ac_matrix_value.hpp"

namespace ac_detail::matrix {
template <class T>
bool is_zero(const T& value, ld eps) {
    if constexpr (is_floating_point_v<remove_cv_t<T>>) {
        return fabsl(static_cast<ld>(value)) <= eps;
    } else {
        return value == T{};
    }
}

template <class T>
int pivot_row(const Matrix<T>& matrix, int first_row, int column, ld eps) {
    int pivot = -1;
    if constexpr (is_floating_point_v<remove_cv_t<T>>) {
        ld best = eps;
        for (int row = first_row; row < matrix.rows; ++row) {
            const ld magnitude = fabsl(static_cast<ld>(matrix[row][column]));
            if (magnitude > best) best = magnitude, pivot = row;
        }
    } else {
        for (int row = first_row; row < matrix.rows; ++row) {
            if (!is_zero(matrix[row][column], eps)) return row;
        }
    }
    return pivot;
}

template<bool Checked, class T>
auto difference_of_products(T a, T b, T c, T d) {
    if constexpr (Checked) {
        using Integer = KumaCheckedInteger<T>;
        const auto left = Integer::template arithmetic<'*'>(a, b);
        const auto right = Integer::template arithmetic<'*'>(c, d);
        return Integer::template arithmetic<'-'>(left, right);
    } else {
        return a * b - c * d;
    }
}

template<bool Checked, class T>
int integer_rank(Matrix<T>& matrix) {
    int rank = 0;
    for (int col = 0; col < matrix.cols && rank < matrix.rows; ++col) {
        int pivot = rank;
        while (pivot < matrix.rows && matrix[pivot][col] == T{}) ++pivot;
        if (pivot == matrix.rows) continue;
        swap(matrix[pivot], matrix[rank]);
        for (int row = rank + 1; row < matrix.rows; ++row) {
            if (matrix[row][col] == T{}) continue;
            const T left = matrix[rank][col];
            const T right = matrix[row][col];
            for (int j = col + 1; j < matrix.cols; ++j)
                matrix[row][j] = difference_of_products<Checked>(left, matrix[row][j], right, matrix[rank][j]);
            matrix[row][col] = T{};
        }
        ++rank;
    }
    return rank;
}

template<bool Checked, class T>
T integer_determinant(Matrix<T>& matrix) {
    const int n = matrix.rows;
    T previous = T{1};
    int sign = 1;
    for (int col = 0; col + 1 < n; ++col) {
        int pivot = col;
        while (pivot < n && matrix[pivot][col] == T{}) ++pivot;
        if (pivot == n) return T{};
        if (pivot != col) swap(matrix[pivot], matrix[col]), sign = -sign;
        const T value = matrix[col][col];
        for (int row = col + 1; row < n; ++row) {
            for (int j = col + 1; j < n; ++j) {
                const auto difference = difference_of_products<Checked>(matrix[row][j], value,
                                                                       matrix[row][col], matrix[col][j]);
                if constexpr (Checked)
                    matrix[row][j] = KumaCheckedInteger<T>::template arithmetic<'/'>(difference, previous);
                else
                    matrix[row][j] = difference / previous;
            }
            matrix[row][col] = T{};
        }
        previous = value;
    }
    const T last = matrix[n - 1][n - 1];
    if (sign == 1) return last;
    if constexpr (Checked) return KumaCheckedInteger<T>::template arithmetic<'-'>(T{}, last);
    else return -last;
}
}  // namespace ac_detail::matrix

/// 行列を行簡約階段形へ変形した結果と、独立な列の数・位置を保持する型です。階数や、拡大係数行列から解の情報を取り出すときに使います。
template <class T>
struct GaussJordanResult {
    /// 行簡約階段形へ変形した行列。
    Matrix<T> reduced;
    /// pivot の個数。
    int rank = 0;
    /// pivot 列を行順に並べたもの。
    vi pivot_columns;
};

// @acf fn gauss_jordan — (Matrix<T> matrix[,coefficient_columns,eps]) -> GaussJordanResult<T> — 掃き出し法

/// 体上の行列を掃き出し、階数とpivot列を求める。
///
/// 引数 `matrix`: 実数・modintなど除算が成立する体上の行列のコピー。整数型は拒否。
///
/// 引数 `coefficient_columns`: pivotを探す先頭の係数列数。0..matrix.cols。省略時は `-1（全列）`。
///
/// 引数 `eps`: 有限で非負の絶対ゼロ判定誤差。非実数の体では厳密な0判定。省略時は `EPS`。
///
/// 戻り値: `GaussJordanResult<T>`。reducedは簡約化した行列、rankはpivot数、pivot_columnsは0-indexのpivot列。0行/係数0列ならrank=0。負epsや範囲外の列数はinvalid_argument。
///
/// 注意: 元の行列は変更せずコピーを操作。全列へ行操作を適用し、coefficient_columnsはpivot探索だけを制限。実数は大きい絶対値のpivotを選びます。
///
/// 呼び分け: 拡大係数行列はcoefficient_columnsに変数数を指定。結果の意味・不変条件はGaussJordanResult。
template <class T>
GaussJordanResult<T> gauss_jordan(Matrix<T> matrix,
                                  int coefficient_columns = -1, ld eps = EPS) {
    static_assert(!is_integral_v<remove_cv_t<T>>,
                  "gauss_jordan requires floating point, modint, or another field type");
    if (eps < 0) throw invalid_argument("gauss_jordan: eps must be non-negative");
    if (coefficient_columns == -1) coefficient_columns = matrix.cols;
    if (coefficient_columns < 0 || coefficient_columns > matrix.cols) {
        throw invalid_argument("gauss_jordan: coefficient_columns is out of range");
    }

    GaussJordanResult<T> result{move(matrix), 0, {}};
    for (int col = 0;
         col < coefficient_columns && (result.rank) < result.reduced.rows;
         ++col) {
        const int pivot = ac_detail::matrix::pivot_row(
            result.reduced, result.rank, col, eps);
        if (pivot < 0) continue;
        swap(result.reduced[pivot], result.reduced[result.rank]);

        const T divisor = result.reduced[result.rank][col];
        for (int j = 0; j < result.reduced.cols; ++j)
            result.reduced[result.rank][j] /= divisor;

        for (int row = 0; row < result.reduced.rows; ++row) {
            if (row == result.rank) continue;
            const T factor = result.reduced[row][col];
            if (ac_detail::matrix::is_zero(factor, eps)) continue;
            for (int j = 0; j < result.reduced.cols; ++j) {
                result.reduced[row][j] -= factor * result.reduced[result.rank][j];
                if constexpr (is_floating_point_v<remove_cv_t<T>>) {
                    if (ac_detail::matrix::is_zero(result.reduced[row][j], eps))
                        result.reduced[row][j] = T{};
                }
            }
        }
        result.pivot_columns.push_back(col);
        ++result.rank;
    }
    return result;
}

// @acf fn matrix_rank — (Matrix<T> matrix[,eps]) -> int — 行列の階数

/// 行列を体上で見たときの階数を求める。
///
/// 引数 `matrix`: 行列のコピー。実数/体型、または符号付き整数。
///
/// 引数 `eps`: 有限で非負の絶対ゼロ判定誤差。非実数の体では厳密な0判定。省略時は `EPS`。
///
/// 戻り値: intのrank。空行/列は0。非整数版は負epsをinvalid_argumentで拒否。整数版ではepsを使用せず、無符号整数行列はコンパイル時に拒否。
///
/// 注意: 元の行列は変更せずコピーを操作。整数版は分数なしの消去で、途中の積と差がTの範囲に収まることが必要です。
///
/// 呼び分け: 非整数版はgauss_jordanのrank。整数版は有理数体上の階数を求めます。
template <class T>
int matrix_rank(Matrix<T> matrix, ld eps = EPS) {
    if constexpr (!is_integral_v<remove_cv_t<T>>) {
        return gauss_jordan(move(matrix), matrix.cols, eps).rank;
    } else {
        static_assert(is_signed_v<remove_cv_t<T>>,
                      "matrix_rank does not support unsigned integer matrices");
        return ac_detail::matrix::integer_rank<false>(matrix);
    }
}

// @acf fn matrix_determinant — (Matrix<T> matrix[,eps]) -> T — 正方行列の行列式

/// 正方行列の行列式を求める。
///
/// 引数 `matrix`: 正方行列のコピー。実数/体型、または符号付き整数。
///
/// 引数 `eps`: 有限で非負の絶対ゼロ判定誤差。非実数の体では厳密な0判定。省略時は `EPS`。
///
/// 戻り値: T。特異行列は0、0×0は1。非正方/負epsはinvalid_argument。無符号整数型は拒否。
///
/// 注意: コピーを消去。整数はBareiss法、体はGaussian elimination。時間O(N^3)。整数の中間積・差はTで表せる必要があり、超過検出は行いません。
///
/// 呼び分け: 整数版はepsを計算に使いませんが、負epsの引数検査は共通です。
template <class T>
T matrix_determinant(Matrix<T> matrix, ld eps = EPS) {
    if (matrix.rows != matrix.cols) {
        throw invalid_argument("matrix_determinant: matrix must be square");
    }
    if (eps < 0) throw invalid_argument("matrix_determinant: eps must be non-negative");
    const int n = matrix.rows;
    if (n == 0) return T{1};

    if constexpr (is_integral_v<remove_cv_t<T>>) {
        static_assert(is_signed_v<remove_cv_t<T>>,
                      "matrix_determinant does not support unsigned integer matrices");
        return ac_detail::matrix::integer_determinant<false>(matrix);
    } else {
        T determinant{1};
        for (int col = 0; col < n; ++col) {
            const int pivot = ac_detail::matrix::pivot_row(matrix, col, col, eps);
            if (pivot < 0) return T{};
            if (pivot != col) swap(matrix[pivot], matrix[col]), determinant = -determinant;
            const T pivot_value = matrix[col][col];
            determinant *= pivot_value;
            for (int row = col + 1; row < n; ++row) {
                const T factor = matrix[row][col] / pivot_value;
                for (int j = col + 1; j < n; ++j)
                    matrix[row][j] -= factor * matrix[col][j];
            }
        }
        return determinant;
    }
}

// @acf fn matrix_inverse — (Matrix<T> matrix[,eps]) -> optional<Matrix<T>> — 逆行列

/// 正則な体上の正方行列の逆行列を求める。
///
/// 引数 `matrix`: 実数・modintなど体の正方行列。整数型は拒否。
///
/// 引数 `eps`: 有限で非負の絶対ゼロ判定誤差。非実数の体では厳密な0判定。省略時は `EPS`。
///
/// 戻り値: `optional<Matrix<T>>`。正則なら逆行列、特異ならnullopt。0×0は0×0逆行列。非正方/負epsはinvalid_argument。
///
/// 注意: 入力を変更せず[I]との拡大係数行列を作って掃き出します。時間O(N^3)、追加メモリO(N^2)。
///
/// 呼び分け: 実数の正則性はepsによるpivot判定に依存します。体の型では必要な非零pivotが可逆であること。
template <class T>
optional<Matrix<T>> matrix_inverse(const Matrix<T>& matrix, ld eps = EPS) {
    static_assert(!is_integral_v<remove_cv_t<T>>,
                  "matrix_inverse requires floating point, modint, or another field type");
    if (matrix.rows != matrix.cols) {
        throw invalid_argument("matrix_inverse: matrix must be square");
    }
    const int n = matrix.rows;
    Matrix<T> augmented(n, n * 2);
    for (int row = 0; row < n; ++row) {
        for (int col = 0; col < n; ++col) augmented[row][col] = matrix[row][col];
        augmented[row][n + row] = T{1};
    }
    auto reduced = gauss_jordan(move(augmented), n, eps);
    if (reduced.rank != n) return nullopt;
    Matrix<T> inverse(n, n);
    for (int row = 0; row < n; ++row)
        for (int col = 0; col < n; ++col)
            inverse[row][col] = reduced.reduced[row][n + col];
    return inverse;
}

/// 連立一次方程式 Ax=b が解を持つかと、そのすべての解を表すための特殊解・零空間基底を保持する結果です。解なし・一意解・自由変数のある解を区別できます。
template <class T>
struct LinearSystemResult {
    /// Ax=b が少なくとも1つ解を持つか。
    bool consistent = false;
    /// 係数行列 A の階数（pivot数）。
    int rank = 0;
    /// 変数添字順の特殊解。自由変数は0。解なしなら空。
    vector<T> particular;
    /// 各`vector`が`Ax=0`の基底ベクトル。内側の添字は変数番号。
    vector<vector<T>> nullspace_basis;

    /// 連立方程式に少なくとも1つ解があるか判定する。
    bool has_solution() const { return consistent; }

    /// 解が一意か判定する。
    bool unique() const { return consistent && nullspace_basis.empty(); }
};

// @acf fn solve_linear_system — (Matrix<T> coefficients, vector<T> rhs[,eps]) -> LinearSystemResult<T> — 連立一次方程式

/// Ax=bの解の有無と、特解・斉次解の基底を求める。
///
/// 引数 `coefficients`: m行n列の係数行列。実数/体型、整数型は拒否。
///
/// 引数 `rhs`: m個の右辺。
///
/// 引数 `eps`: 有限で非負の絶対ゼロ判定誤差。非実数の体では厳密な0判定。省略時は `EPS`。
///
/// 戻り値: `LinearSystemResult<T>`。consistent=falseなら解なし。解ありは自由変数0のparticularとnullspace_basis。rhs長不一致/負epsはinvalid_argument。0式なら全変数が自由。
///
/// 注意: 係数と右辺を変更せず拡大係数行列を作って掃き出します。各解はparticularに基底の任意線形結合を足したもの。
///
/// 呼び分け: 結果の各メンバの意味・無効状態はLinearSystemResult。particularはconsistentを確認してから使用します。
template <class T>
LinearSystemResult<T> solve_linear_system(const Matrix<T>& coefficients,
                                          const vector<T>& rhs, ld eps = EPS) {
    static_assert(!is_integral_v<remove_cv_t<T>>,
                  "solve_linear_system requires floating point, modint, or another field type");
    if (coefficients.rows != static_cast<int>(rhs.size())) {
        throw invalid_argument("solve_linear_system: rhs size must equal row count");
    }
    const int variable_count = coefficients.cols;
    Matrix<T> augmented(coefficients.rows, variable_count + 1);
    for (int row = 0; row < coefficients.rows; ++row) {
        for (int col = 0; col < variable_count; ++col)
            augmented[row][col] = coefficients[row][col];
        augmented[row][variable_count] = rhs[static_cast<size_t>(row)];
    }

    auto reduced = gauss_jordan(move(augmented), variable_count, eps);
    for (int row = reduced.rank; row < reduced.reduced.rows; ++row) {
        if (!ac_detail::matrix::is_zero(reduced.reduced[row][variable_count], eps)) {
            return {false, reduced.rank, {}, {}};
        }
    }

    vector<T> particular(static_cast<size_t>(variable_count), T{});
    vector<char> is_pivot(static_cast<size_t>(variable_count), false);
    for (int row = 0; row < reduced.rank; ++row) {
        const int col = reduced.pivot_columns[static_cast<size_t>(row)];
        is_pivot[static_cast<size_t>(col)] = true;
        particular[static_cast<size_t>(col)] = reduced.reduced[row][variable_count];
    }

    vector<vector<T>> basis;
    for (int free_col = 0; free_col < variable_count; ++free_col) {
        if (is_pivot[static_cast<size_t>(free_col)]) continue;
        vector<T> direction(static_cast<size_t>(variable_count), T{});
        direction[static_cast<size_t>(free_col)] = T{1};
        for (int row = 0; row < reduced.rank; ++row) {
            const int pivot_col = reduced.pivot_columns[static_cast<size_t>(row)];
            direction[static_cast<size_t>(pivot_col)] = -reduced.reduced[row][free_col];
        }
        basis.push_back(move(direction));
    }
    return {true, reduced.rank, move(particular), move(basis)};
}

namespace ac_detail::matrix {
inline void require_kuma_epsilon(ld eps) {
    if (!std::isfinite(eps) || eps < 0) throw invalid_argument("matrix: eps must be finite and non-negative");
}

template<class T>
void require_kuma_finite_entries(const vector<vector<T>>& rows) {
    if constexpr (std::floating_point<T>)
        for (const auto& row : rows)
            for (const auto& value : row)
                if (!std::isfinite(value)) throw invalid_argument("matrix: entries must be finite");
}

template<class T>
Matrix<T> kuma_elimination_matrix(const vector<vector<T>>& rows) {
    require_kuma_matrix_shape(rows);
    require_kuma_finite_entries(rows);
    return Matrix<T>(rows);
}

template<class T>
const Matrix<T>& kuma_elimination_matrix(const Matrix<T>& matrix) {
    require_kuma_finite_entries(matrix.values);
    return matrix;
}

template<class T>
struct KumaGaussJordanResult {
    vector<vector<T>> reduced;
    int rank;
    vi pivot_columns;
};

template<class T, class Rows, class Columns>
requires std::numeric_limits<Columns>::is_integer
auto kuma_gauss_jordan(const Rows& rows, Columns columns, ld eps) {
    require_kuma_epsilon(eps);
    auto matrix = kuma_elimination_matrix(rows);
    bool below_sentinel = false;
    if constexpr (std::numeric_limits<Columns>::is_signed) below_sentinel = columns < -1;
    if (below_sentinel || columns > matrix.cols)
        throw out_of_range("gauss_jordan: coefficient_columns is out of range");
    auto result = ::gauss_jordan(std::move(matrix), static_cast<int>(columns), eps);
    if constexpr (std::same_as<Rows, Matrix<T>>) return result;
    else return KumaGaussJordanResult<T>{std::move(result.reduced.values), result.rank, std::move(result.pivot_columns)};
}

template<class T, class Rows>
int kuma_matrix_rank(const Rows& rows, ld eps) {
    require_kuma_epsilon(eps);
    auto matrix = kuma_elimination_matrix(rows);
    if constexpr (std::integral<T> || std::same_as<T, i128>) return integer_rank<true>(matrix);
    else return ::matrix_rank(std::move(matrix), eps);
}

template<class T, class Rows>
T kuma_matrix_determinant(const Rows& rows, ld eps) {
    require_kuma_epsilon(eps);
    auto matrix = kuma_elimination_matrix(rows);
    if constexpr (std::integral<T> || std::same_as<T, i128>) {
        if (matrix.rows != matrix.cols)
            throw invalid_argument("matrix_determinant: matrix must be square");
        return matrix.rows == 0 ? T{1} : integer_determinant<true>(matrix);
    } else {
        return ::matrix_determinant(std::move(matrix), eps);
    }
}

#ifndef kuma_gen_without_unsigned_elimination
// Unsigned inputs can still produce negative entries during integer elimination.
template<class T>
class KumaSignedMagnitude {
    using Checked = KumaCheckedInteger<T>;
    T magnitude_ = 0;
    bool negative_ = false;

    KumaSignedMagnitude(T magnitude, bool negative)
        : magnitude_(magnitude), negative_(magnitude != 0 && negative) {}

public:
    explicit KumaSignedMagnitude(T value = 0) : magnitude_(value) {}

    bool operator==(const KumaSignedMagnitude&) const = default;

    friend KumaSignedMagnitude operator*(KumaSignedMagnitude a, KumaSignedMagnitude b) {
        return {Checked::template arithmetic<'*'>(a.magnitude_, b.magnitude_), a.negative_ != b.negative_};
    }

    friend KumaSignedMagnitude operator-(KumaSignedMagnitude a, KumaSignedMagnitude b) {
        if (a.negative_ != b.negative_)
            return {Checked::template arithmetic<'+'>(a.magnitude_, b.magnitude_), a.negative_};
        if (a.magnitude_ >= b.magnitude_) return {a.magnitude_ - b.magnitude_, a.negative_};
        return {b.magnitude_ - a.magnitude_, !a.negative_};
    }

    friend KumaSignedMagnitude operator/(KumaSignedMagnitude a, KumaSignedMagnitude b) {
        return {Checked::template arithmetic<'/'>(a.magnitude_, b.magnitude_), a.negative_ != b.negative_};
    }

    KumaSignedMagnitude operator-() const { return {magnitude_, !negative_}; }

    T determinant_value() const {
        if (negative_) throw overflow_error("matrix_determinant: negative result does not fit the element type");
        return magnitude_;
    }
};

template<class T, class Rows>
auto kuma_unsigned_elimination_matrix(const Rows& rows, ld eps) {
    require_kuma_epsilon(eps);
    const auto& input = kuma_elimination_matrix(rows);
    Matrix<KumaSignedMagnitude<T>> matrix(input.rows, input.cols);
    for (int r = 0; r < input.rows; ++r)
        for (int c = 0; c < input.cols; ++c)
            matrix[r][c] = KumaSignedMagnitude<T>(input[r][c]);
    return matrix;
}

template<class T, class Rows>
int kuma_unsigned_matrix_rank(const Rows& rows, ld eps) {
    auto matrix = kuma_unsigned_elimination_matrix<T>(rows, eps);
    return integer_rank<false>(matrix);
}

template<class T, class Rows>
T kuma_unsigned_matrix_determinant(const Rows& rows, ld eps) {
    auto matrix = kuma_unsigned_elimination_matrix<T>(rows, eps);
    if (matrix.rows != matrix.cols) throw invalid_argument("matrix_determinant: matrix must be square");
    return matrix.rows == 0 ? T{1} : integer_determinant<false>(matrix).determinant_value();
}
#endif

template<class T, class Rows>
pair<bool, Rows> kuma_matrix_inverse(const Rows& rows, ld eps) {
    require_kuma_epsilon(eps);
    if (rows.size() > static_cast<size_t>(numeric_limits<int>::max() / 2))
        throw length_error("matrix_inverse: augmented matrix is too wide");
    auto result = ::matrix_inverse(kuma_elimination_matrix(rows), eps);
    if (!result) return {false, {}};
    if constexpr (std::same_as<Rows, Matrix<T>>) return {true, std::move(*result)};
    else return {true, std::move(result->values)};
}

template<class T, class Rows>
LinearSystemResult<T> kuma_solve_linear_system(const Rows& rows, const vector<T>& rhs, ld eps) {
    require_kuma_epsilon(eps);
    if (rows.size() != rhs.size()) throw invalid_argument("solve_linear_system: rhs size must equal row count");
    const auto& matrix = kuma_elimination_matrix(rows);
    if (matrix.cols == numeric_limits<int>::max())
        throw length_error("solve_linear_system: augmented matrix is too wide");
    if constexpr (std::floating_point<T>)
        for (const auto& value : rhs)
            if (!std::isfinite(value)) throw invalid_argument("solve_linear_system: rhs must be finite");
    return ::solve_linear_system(matrix, rhs, eps);
}
}  // namespace ac_detail::matrix
