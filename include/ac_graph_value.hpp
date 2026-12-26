#pragma once
// Library: https://github.com/facedolid/atcoder-headers

#include "ac.hpp"

// LOCALで可視化ヘッダーが未読込の場合、ここでac_visual.hppを読み込む。
// ac_visual.hppはac.hppを再度includeするが、pragma onceにより重複読み込みを防ぐ。
#if defined(LOCAL) && !defined(AC_VISUAL_HPP)
#include "ac_visual.hpp"
#endif

// Graph/Edge は「入力された1本の辺」と「隣接リスト上の向き」を同時に扱う。
// 頂点番号はライブラリ内部では常に 0-indexed。
// @acf using Edge — Edge<Cost> — グラフ辺（from/to/cost/id）。内部は 0-indexed

/// グラフの1本の辺を、始点・終点・重み・識別番号で表す値です。隣接する頂点や、復元した経路に使われた辺を調べるときに使います。
///
/// 注意: `from`と`to`は0-indexedの頂点番号です。`cost`は問題で定める辺重みの単位です。`id`は頂点番号ではなく辺の識別番号です。`Graph::add_edge`が作る無向辺は`adj`に両向きで入り、両方の`id`が同じです。辺だけを書き換えても`Graph`全体の対応は更新されません。
template <class Cost = ll>
struct Edge {
    /// 始点（0-indexed）。
    int from = -1;
    /// 終点（0-indexed）。
    int to = -1;
    /// 辺重み。未重みでは `1`。
    Cost cost = Cost{1};
    /// 入力辺番号。無向の両向きで共有。
    int id = -1;

    /// 辺の端点・重み・IDがすべて一致するか比較する。
    friend bool operator==(const Edge&, const Edge&) = default;

#ifdef kuma_gen_struct_format
    template<class F>
    friend void kuma_describe(const Edge& edge, F&& visit) {
        visit("Edge", [&](auto field) {
            field("from", edge.from);
            field("to", edge.to);
            field("cost", edge.cost);
            field("id", edge.id);
        });
    }
#endif
};

namespace ac_graph_detail {
template<class Cost> class CheckedGraphAs;
using CheckedGraph = CheckedGraphAs<ll>;
}

// @acf using Graph — Graph<Cost> — 隣接リストと辺リストを持つグラフ型

/// 頂点と辺のつながりを表すグラフです。各頂点から出る辺を`adj`、入力した辺を`edges`に保持し、BFS・最短路などの探索へ渡します。
///
/// 注意: 頂点番号は0から`n-1`です。`Graph(n)`は無向、`Graph(n,true)`は有向です。`add_edge`は`adj`と`edges`を両方更新し、無向辺は`adj`に両向き、`edges`に1本だけ入ります。未指定の重みは1です。自動の辺IDは使用済みを避け、明示IDの重複は`invalid_argument`になります。両配列を直接書き換えると対応やID管理が崩れるため、辺の追加には`add_edge`を使います。
template <class Cost = ll>
struct Graph {
    using cost_type = Cost;
    using edge_type = Edge<Cost>;

    /// 頂点数。
    int n = 0;
    /// 有向グラフか。
    bool directed = false;
    /// 隣接リスト。
    vector<vector<edge_type>> adj;
    /// 入力辺（無向も1入力につき1要素）。
    vector<edge_type> edges;
private:
    friend class ac_graph_detail::CheckedGraphAs<Cost>;
    // Registered ids are [0, dense) and the sparse exceptions. Both counters
    // can reach INT_MAX + 1, since nonnegative int ids are unique.
    unordered_set<int> sparse;
    unsigned dense = 0, next_id = 0;

public:

    /// 頂点数0の空グラフを構築する。
    Graph() = default;

    /// `vertex_count` 頂点のグラフを構築する。頂点番号は0-indexed。
    explicit Graph(int vertex_count, bool is_directed = false)
        : n(vertex_count), directed(is_directed), adj(vertex_count) {
        assert(vertex_count >= 0);
    }

    /// 頂点数を返す。
    int size() const { return n; }

    /// 頂点数が0か判定する。
    bool empty() const { return n == 0; }

    /// 頂点 `v` から出る隣接辺の一覧を返す（const版）。
    const vector<edge_type>& operator[](int v) const { return adj[v]; }

    /// 頂点 `v` から出る隣接辺の一覧を返す。
    vector<edge_type>& operator[](int v) { return adj[v]; }

    /// 辺を追加し、辺IDを返す。自動IDは使用済みを避け、明示IDの重複はinvalid_argument。辺はadd_edgeで追加し、edgesとadjを直接変更しない。無向辺は逆向きの隣接辺も追加する。
    int add_edge(int from, int to, Cost cost = Cost{1}, int id = -1) {
        assert(0 <= from && from < n && 0 <= to && to < n);
        if (id < 0) {
            constexpr unsigned limit = numeric_limits<int>::max();
            next_id = std::max({next_id, dense, unsigned(edges.size())});
            while (next_id <= limit && sparse.contains(int(next_id))) ++next_id;
            if (next_id > limit) throw overflow_error("no automatic edge id available");
            id = int(next_id++);
        }
        const unsigned key = id;
        if (key < dense || (key == dense ? sparse.contains(id) : !sparse.insert(id).second))
            throw invalid_argument("edge ids must be unique");
        if (key == dense) ++dense;
        edge_type edge{from, to, cost, id};
        edges.push_back(edge);
        adj[from].push_back(edge);
        if (!directed) adj[to].push_back(edge_type{to, from, cost, id});
        return id;
    }

    /// 登録順に辺を選ぶ。無向辺は両方向をまとめて選び、元の辺IDを保つ。
    template<class Keep>
    requires requires(Keep& keep, const edge_type& e) {
        { keep(e.from, e.to, e.cost, e.id) } -> same_as<bool>;
    }
    Graph filtered_edges(Keep&& keep) const {
        Graph result(n, directed);
        for (const auto& e : edges)
            if (keep(e.from, e.to, e.cost, e.id))
                result.add_edge(e.from, e.to, e.cost, e.id);
        return result;
    }

    /// 有向グラフの全辺を逆向きにしたグラフを返す。無向グラフはコピーを返す。
    Graph reversed() const {
        if (!directed) return *this;
        Graph result(n, true);
        result.edges.reserve(edges.size());
        for (const auto& e : edges) result.add_edge(e.to, e.from, e.cost, e.id);
        return result;
    }
};

namespace ac_graph_detail {
template <class Cost>
Cost add_clamped(Cost a, Cost b, Cost inf) {
    if constexpr (is_integral_v<Cost> && sizeof(Cost) <= sizeof(ll)) {
        i128 sum = static_cast<i128>(a) + static_cast<i128>(b);
        if (sum > static_cast<i128>(inf)) return inf;
        if constexpr (is_signed_v<Cost>) {
            if (sum < -static_cast<i128>(inf)) return static_cast<Cost>(-inf);
        }
        return static_cast<Cost>(sum);
    } else {
        return a + b;
    }
}
}  // namespace ac_graph_detail
