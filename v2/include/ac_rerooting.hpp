#pragma once
// Library: https://github.com/facedolid/atcoder-headers

#include "ac_graph_path.hpp"

namespace ac_graph_detail {
// An owning bridge from Kuma's 0-based, reciprocal integer adjacency lists.
// Reject malformed input before narrowing any endpoint. Keep the native Graph
// constructor's behavior unchanged and avoid to_graph's assertion-only checks.
template<class Vertex, class Cost = ll>
Graph<Cost> checked_adjacency_tree(const std::vector<std::vector<Vertex>>& adjacency,
                               long long root, const char* operation, bool preserve_order) {
    if (adjacency.empty() || std::cmp_greater(adjacency.size(), std::numeric_limits<int>::max()))
        throw std::length_error(std::string(operation) + ": invalid vertex count");
    const int n = static_cast<int>(adjacency.size());
    if (root < 0 || root >= n)
        throw std::out_of_range(std::string(operation) + ": root out of range");

    std::size_t entries = 0;
    const auto expected = 2 * static_cast<std::size_t>(n - 1);
    for (const auto& row : adjacency) {
        if (row.size() > expected - entries)
            throw std::invalid_argument(std::string(operation) + ": expected a tree");
        entries += row.size();
    }
    if (entries != expected)
        throw std::invalid_argument(std::string(operation) + ": expected a tree");

    Graph<Cost> tree(n);
    std::vector<int> seen(n, -1);
    for (int from = 0; from < n; ++from) {
        for (const auto endpoint : adjacency[from]) {
            if (endpoint < 0 || endpoint >= n)
                throw std::out_of_range(std::string(operation) + ": invalid neighbor");
            const int to = static_cast<int>(endpoint);
            if (to == from || seen[to] == from)
                throw std::invalid_argument(std::string(operation) + ": self-loop or repeated neighbor");
            seen[to] = from;
            if (from < to) {
                if (std::cmp_greater_equal(tree.edges.size(), n - 1))
                    throw std::invalid_argument(std::string(operation) + ": adjacency must be reciprocal");
                tree.add_edge(from, to);
            }
        }
    }
    std::fill(seen.begin(), seen.end(), -1);
    std::vector<std::size_t> slot(preserve_order ? n : 0);
    for (int from = 0; from < n; ++from) {
        if (tree[from].size() != adjacency[from].size())
            throw std::invalid_argument(std::string(operation) + ": adjacency must be reciprocal");
        for (const auto endpoint : adjacency[from])
            seen[static_cast<int>(endpoint)] = from;
        auto& row = tree[from];
        for (std::size_t i = 0; i < row.size(); ++i) {
            const int to = row[i].to;
            if (seen[to] != from)
                throw std::invalid_argument(std::string(operation) + ": adjacency must be reciprocal");
            if (preserve_order) slot[to] = i;
        }
        // add_edge inserts both directions, which may order these differently
        // from the input row. Reorder without changing the reciprocal edge IDs.
        if (preserve_order) {
            for (std::size_t i = 0; i < row.size(); ++i) {
                const int to = static_cast<int>(adjacency[from][i]);
                const int previous = row[i].to;
                const auto j = slot[to];
                std::swap(row[i], row[j]);
                slot[previous] = j;
            }
        }
    }
    return tree;
}

inline const auto& checked_native_tree(const auto& tree, ll root, const char* operation) {
    if (tree.empty()) throw length_error(string(operation) + ": invalid vertex count");
    if (root < 0 || root >= tree.size()) throw out_of_range(string(operation) + ": root out of range");
    if (!::is_tree(tree.native())) throw invalid_argument(string(operation) + ": expected a connected undirected tree");
    return tree.native();
}
}  // namespace ac_graph_detail

#ifndef kuma_gen_without_rerooting
/// Compute one state for every root of a nonempty undirected tree, without recursion.
/// merge(left, right) is associative with the supplied identity. finish(merged, v)
/// adds vertex v. lift(state, edge) sends a finished state from edge.from to edge.to.
/// Neighbor states are always merged in original adjacency order. O(N) callback
/// calls and O(N) states, excluding the cost of storing or operating on each state.
template<class Cost, class State, class Merge, class Lift, class Finish>
std::vector<State> rerooting(const Graph<Cost>& tree, State identity, Merge merge,
                             Lift lift, Finish finish, int root = 0) {
    const int n = tree.n;
    if (n < 1 || tree.directed || std::cmp_not_equal(tree.adj.size(), n)
            || std::cmp_not_equal(tree.edges.size(), n - 1))
        throw std::invalid_argument("rerooting: expected a nonempty undirected tree");
    if (root < 0 || root >= n) throw std::out_of_range("rerooting: root out of range");

    const std::size_t no_slot = std::numeric_limits<std::size_t>::max();
    std::vector<int> parent(n, -1), edge_id(n);
    std::vector<std::size_t> parent_slot(n, no_slot);
    std::vector<int> order{root};
    order.reserve(n);
    parent[root] = root;
    for (std::size_t i = 0; i < order.size(); ++i) {
        const int v = order[i];
        for (std::size_t j = 0; j < tree[v].size(); ++j) {
            const auto& edge = tree[v][j];
            const int u = edge.to;
            if (edge.from != v || u < 0 || u >= n)
                throw std::invalid_argument("rerooting: invalid edge endpoint");
            if (v != root && u == parent[v] && parent_slot[v] == no_slot && edge.id == edge_id[v]) {
                parent_slot[v] = j;
                continue;
            }
            if (parent[u] != -1) throw std::invalid_argument("rerooting: repeated tree edge");
            parent[u] = v;
            edge_id[u] = edge.id;
            order.push_back(u);
        }
        if (v != root && parent_slot[v] == no_slot)
            throw std::invalid_argument("rerooting: missing reverse edge");
    }
    if (std::cmp_not_equal(order.size(), n))
        throw std::invalid_argument("rerooting: disconnected tree");

    std::vector<State> up(n, identity), down(n, identity), result(n, identity);
    for (auto it = order.rbegin(); it != order.rend(); ++it) {
        const int v = *it;
        if (v == root) continue;
        State merged = identity;
        for (const auto& edge : tree[v])
            if (edge.to != parent[v])
                merged = std::invoke(merge, std::as_const(merged), std::as_const(up)[edge.to]);
        State vertex = std::invoke(finish, std::as_const(merged), v);
        up[v] = std::invoke(lift, std::as_const(vertex), tree[v][parent_slot[v]]);
    }

    std::vector<State> suffix;
    for (int v : order) {
        const std::size_t degree = tree[v].size();
        auto incoming = [&](std::size_t i) -> decltype(auto) {
            return i == parent_slot[v] ? std::as_const(down)[v] : std::as_const(up)[tree[v][i].to];
        };
        suffix.resize(degree + 1, identity);
        suffix[degree] = identity;
        for (std::size_t i = degree; i-- > 0;)
            suffix[i] = std::invoke(merge, incoming(i), std::as_const(suffix)[i + 1]);
        result[v] = std::invoke(finish, std::as_const(suffix)[0], v);
        State prefix = identity;
        for (std::size_t i = 0; i < degree; ++i) {
            if (i != parent_slot[v]) {
                const auto& edge = tree[v][i];
                State merged = std::invoke(merge, std::as_const(prefix), std::as_const(suffix)[i + 1]);
                State vertex = std::invoke(finish, std::as_const(merged), v);
                down[edge.to] = std::invoke(lift, std::as_const(vertex), edge);
            }
            prefix = std::invoke(merge, std::as_const(prefix), incoming(i));
        }
    }
    return result;
}

namespace ac_graph_detail {
template<class Vertex, class State, class Merge, class Lift, class Finish>
std::vector<State> checked_rerooting(const std::vector<std::vector<Vertex>>& adjacency,
                                    State identity, Merge merge, Lift lift, Finish finish,
                                    long long root) {
    auto tree = checked_adjacency_tree(adjacency, root, "rerooting", true);
    return ::rerooting(tree, std::move(identity), std::move(merge),
                       [&](const State& state, const Graph<>::edge_type& edge) {
                           return std::invoke(lift, state, edge.from, edge.to);
                       },
                       std::move(finish), static_cast<int>(root));
}

template<class State, class Merge, class Lift, class Finish>
std::vector<State> checked_rerooting(const auto& tree, State identity, Merge merge,
                                    Lift lift, Finish finish, ll root) {
    const auto& native = checked_native_tree(tree, root, "rerooting");
    auto send = [&](const State& state, const auto& edge) {
        if constexpr (is_invocable_v<Lift&, const State&, int, int, decltype(edge.cost), int>)
            return std::invoke(lift, state, edge.from, edge.to, edge.cost, edge.id);
        else
            return std::invoke(lift, state, edge.from, edge.to);
    };
    return ::rerooting(native, std::move(identity), std::move(merge), send,
                       std::move(finish), static_cast<int>(root));
}
}  // namespace ac_graph_detail
#endif
