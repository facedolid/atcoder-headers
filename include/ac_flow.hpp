#pragma once
// Library: https://github.com/facedolid/atcoder-headers

#include "ac.hpp"

#ifdef AC_HAS_ACL
// Checked directed flow using ACL's residual graph.
template<class Cap>
class CheckedMaxFlowAs {
    int vertices_;
    int edges_ = 0;
    bool manually_changed_flow_ = false;
    std::optional<std::pair<int, int>> checked_terminals_;
    // ACL exposes get_edge and min_cut as non-const, though both only read this graph.
    mutable atcoder::mf_graph<Cap> graph_;

    static int checked_vertices(long long n) {
        if (n < 0 || n > std::numeric_limits<int>::max())
            throw std::length_error("max_flow: invalid vertex count");
        return static_cast<int>(n);
    }

    int vertex(long long v) const {
        if (v < 0 || v >= vertices_) throw std::out_of_range("max_flow: invalid vertex");
        return static_cast<int>(v);
    }

    auto checked_edge(long long id) const {
        if (id < 0 || id >= edges_) throw std::out_of_range("max_flow: invalid edge ID");
        return graph_.get_edge(static_cast<int>(id));
    }

    void validate_flow(int source, int sink) const {
        // An int-sized number of edge flows needs at most 31 extra bits.
        using Balance = std::conditional_t<(sizeof(Cap) < sizeof(i128)), i128,
                                             ::ac_detail::algorithm::ExactInt128Sum<Cap>>;
        std::vector<Balance> balance(vertices_);
        for (int id = 0; id < edges_; ++id) {
            const auto edge = graph_.get_edge(id);
            balance[edge.from] += edge.flow;
            balance[edge.to] -= edge.flow;
        }
        for (int v = 0; v < vertices_; ++v) {
            const bool zero = balance[v] == Balance{};
            const bool negative = [&] {
                if constexpr (std::same_as<Balance, i128>) return balance[v] < 0;
                else return balance[v].is_negative();
            }();
            if ((v == source && negative) || (v == sink && !zero && !negative)
                    || (v != source && v != sink && !zero))
                throw std::invalid_argument("max_flow: edited flow violates conservation for these terminals");
        }
    }

public:
    explicit CheckedMaxFlowAs(long long n) : vertices_(checked_vertices(n)), graph_(vertices_) {}

    int add_edge(long long from, long long to, Cap capacity) {
        const int u = vertex(from), v = vertex(to);
        if (capacity < 0) throw std::invalid_argument("max_flow: negative capacity");
        // ACL stores indexes into its adjacency vectors in int; a self-loop
        // contributes two entries to one vector.
        if (edges_ == std::numeric_limits<int>::max() / 2)
            throw std::length_error("max_flow: too many edges");
        const int id = graph_.add_edge(u, v, capacity);
        ++edges_;
        return id;
    }

    void change_edge(long long id, Cap capacity, Cap sent) {
        const auto previous = checked_edge(id);
        if (capacity < 0 || sent < 0 || sent > capacity)
            throw std::invalid_argument("max_flow: change_edge requires 0 <= flow <= capacity");
        graph_.change_edge(static_cast<int>(id), capacity, sent);
        if (sent != previous.flow && previous.from != previous.to) {
            manually_changed_flow_ = true;
            checked_terminals_.reset();
        }
    }

    Cap flow(long long source, long long sink, Cap limit = std::numeric_limits<Cap>::max()) {
        const int s = vertex(source), t = vertex(sink);
        if (s == t) throw std::invalid_argument("max_flow: source and sink must differ");
        if (limit < 0) throw std::invalid_argument("max_flow: negative flow limit");
        const std::pair terminals{s, t};
        if (manually_changed_flow_ && checked_terminals_ != terminals) {
            validate_flow(s, t);
            checked_terminals_ = terminals;
        }
        return limit == 0 ? 0 : graph_.flow(s, t, limit);
    }

    Cap edge_flow(long long id) const {
        return checked_edge(id).flow;
    }

    std::tuple<int, int, Cap, Cap> get_edge(long long id) const {
        const auto edge = checked_edge(id);
        return {edge.from, edge.to, edge.cap, edge.flow};
    }

    std::vector<std::tuple<int, int, Cap, Cap>> edges() const {
        std::vector<std::tuple<int, int, Cap, Cap>> result;
        result.reserve(edges_);
        for (int id = 0; id < edges_; ++id) result.push_back(get_edge(id));
        return result;
    }

    std::vector<bool> min_cut(long long source) const {
        return graph_.min_cut(vertex(source));
    }
};
using CheckedMaxFlow = CheckedMaxFlowAs<long long>;
#endif // AC_HAS_ACL

#ifdef AC_HAS_ACL
// Checked, single-use min-cost maximum flow with explicit capacity limit.
template<class Cap, class Cost>
class CheckedMinCostFlowAs {
    using Graph = atcoder::mcf_graph<Cap, Cost>;
    using EdgeSnapshot = std::tuple<int, int, Cap, Cap, Cost>;

    int vertices_;
    int edges_ = 0;
    Cost max_cost_ = 0;
    bool solved_ = false;
    mutable Graph graph_;

    static int checked_vertices(long long n) {
        // Honor ACL's vertex bound; its CSR also needs n + 1 to fit in int.
        if (n < 0 || n > 100'000'000LL)
            throw std::length_error("min_cost_flow: invalid vertex count");
        return static_cast<int>(n);
    }

    int vertex(long long v) const {
        if (v < 0 || v >= vertices_) throw std::out_of_range("min_cost_flow: invalid vertex");
        return static_cast<int>(v);
    }

    void check_unsolved() const {
        if (solved_) throw std::logic_error("min_cost_flow: flow or slope already called");
    }

    auto checked_edge(long long id) const {
        if (id < 0 || id >= edges_) throw std::out_of_range("min_cost_flow: invalid edge ID");
        // ACL's non-const get_edge only reads and returns a copy.
        return graph_.get_edge(static_cast<int>(id));
    }

    static EdgeSnapshot snapshot(const typename Graph::edge& edge) {
        return {edge.from, edge.to, edge.cap, edge.flow, edge.cost};
    }

    Cap full_flow_bound(long long source, long long sink) const {
        check_unsolved();
        const int from = vertex(source), to = vertex(sink);
        if (from == to) throw std::invalid_argument("min_cost_flow: source and sink must differ");
        Cap leaving = 0, entering = 0;
        bool leaving_overflow = false, entering_overflow = false;
        const auto accumulate = [](Cap& total, bool& overflow, Cap capacity) {
            if (overflow) return;
            if (capacity > std::numeric_limits<Cap>::max() - total) overflow = true;
            else total += capacity;
        };
        for (int id = 0; id < edges_; ++id) {
            const auto edge = graph_.get_edge(id);
            if (edge.from == edge.to) continue;
            if (edge.from == from) accumulate(leaving, leaving_overflow, edge.cap);
            if (edge.to == to) accumulate(entering, entering_overflow, edge.cap);
        }
        if (leaving_overflow && entering_overflow)
            throw std::overflow_error(std::same_as<Cap, int> ? "min_cost_flow: inferred flow limit does not fit in i32" :
                                      std::same_as<Cap, ll> ? "min_cost_flow: inferred flow limit does not fit in i64" :
                                                            "min_cost_flow: inferred flow limit does not fit in capacity type");
        if (leaving_overflow) return entering;
        if (entering_overflow) return leaving;
        return std::min(leaving, entering);
    }

    std::pair<int, int> prepare_solve(long long source, long long sink, Cap limit) {
        check_unsolved();
        const int s = vertex(source), t = vertex(sink);
        if (s == t) throw std::invalid_argument("min_cost_flow: source and sink must differ");
        if (limit < 0) throw std::invalid_argument("min_cost_flow: negative flow limit");
        if (limit != 0) {
            // A conservative version of ACL's n*C bound protects distance arithmetic.
            // Each unit then costs at most (n-1)*C; bound the total before solving.
            constexpr i128 acl_bound = std::same_as<Cost, int> ? 2'000'000'000LL :
                                       std::same_as<Cost, ll> ? 8'000'000'000'000'000'000LL :
                                       std::numeric_limits<Cost>::max();
            if (max_cost_ > acl_bound / vertices_)
                throw std::overflow_error("min_cost_flow: vertex count times maximum cost exceeds ACL bound");
            const Cost path_cost = (vertices_ - 1) * max_cost_;
            if (path_cost != 0 && static_cast<u128>(limit) > static_cast<u128>(std::numeric_limits<Cost>::max() / path_cost))
                throw std::overflow_error(std::same_as<Cost, int> ? "min_cost_flow: total cost bound exceeds i32" :
                                          std::same_as<Cost, ll> ? "min_cost_flow: total cost bound exceeds i64" :
                                                                 "min_cost_flow: total cost bound exceeds i128");
        }
        solved_ = true;
        return {s, t};
    }

public:
    explicit CheckedMinCostFlowAs(long long n) : vertices_(checked_vertices(n)), graph_(vertices_) {}

    int add_edge(long long from, long long to, Cap capacity, Cost cost) {
        check_unsolved();
        const int u = vertex(from), v = vertex(to);
        if (capacity < 0) throw std::invalid_argument("min_cost_flow: negative capacity");
        if (cost < 0) throw std::invalid_argument("min_cost_flow: negative cost");
        // The CSR graph uses int offsets for both residual directions.
        if (edges_ == std::numeric_limits<int>::max() / 2)
            throw std::length_error("min_cost_flow: too many edges");
        const int id = graph_.add_edge(u, v, capacity, cost);
        ++edges_;
        max_cost_ = std::max(max_cost_, cost);
        return id;
    }

    std::pair<Cap, Cost> flow(long long source, long long sink, Cap limit) {
        const auto [s, t] = prepare_solve(source, sink, limit);
        return limit == 0 ? std::pair<Cap, Cost>{0, 0} : graph_.flow(s, t, limit);
    }

    std::vector<std::pair<Cap, Cost>> slope(long long source, long long sink, Cap limit) {
        const auto [s, t] = prepare_solve(source, sink, limit);
        if (limit == 0) return {{0, 0}};
        return graph_.slope(s, t, limit);
    }

    std::pair<Cap, Cost> flow_all(long long source, long long sink) {
        return flow(source, sink, full_flow_bound(source, sink));
    }

    std::vector<std::pair<Cap, Cost>> slope_all(long long source, long long sink) {
        return slope(source, sink, full_flow_bound(source, sink));
    }

    Cap edge_flow(long long id) const {
        return checked_edge(id).flow;
    }

    EdgeSnapshot get_edge(long long id) const {
        return snapshot(checked_edge(id));
    }

    std::vector<EdgeSnapshot> edges() const {
        std::vector<EdgeSnapshot> result;
        result.reserve(edges_);
        for (int id = 0; id < edges_; ++id)
            result.push_back(snapshot(graph_.get_edge(id)));
        return result;
    }
};
using CheckedMinCostFlow = CheckedMinCostFlowAs<long long, long long>;
#endif // AC_HAS_ACL
