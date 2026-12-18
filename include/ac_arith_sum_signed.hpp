#pragma once
// Library: https://github.com/facedolid/atcoder-headers
#include "ac.hpp"

inline ll arith_sum(ll a, ll d, ll n) {
    if (n < 0) throw invalid_argument("arith_sum: n must be non-negative");
    if (n == 0) return 0;
    i128 count = n;
    i128 edge_sum = i128(2) * a + i128(n - 1) * d;
    if (count % 2 == 0) count /= 2;
    else edge_sum /= 2;
    return ac_detail::checked_ll(
        ac_detail::checked_mul_i128(count, edge_sum, "arith_sum"), "arith_sum");
}
