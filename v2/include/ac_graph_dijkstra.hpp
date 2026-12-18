#pragma once
// Library: https://github.com/facedolid/atcoder-headers

#include "ac_graph_value.hpp"
#include "ac_graph_shortest_result.hpp"

namespace ac_graph_detail {
template <class Distance, class Cost>
ShortestPathResult<Distance> dijkstra_with_distance(
    const Graph<Cost>& graph, const vi& sources, Distance inf) {
    ShortestPathResult<Distance> result{
        vector<Distance>(graph.n, inf), vi(graph.n, -1), vi(graph.n, -1), inf};
    using State = pair<Distance, int>;
    priority_queue<State, vector<State>, greater<State>> que;
    for (int source : sources) {
        assert(0 <= source && source < graph.n);
        if (result.dist[source] == Distance{}) continue;
        result.dist[source] = Distance{};
        que.emplace(Distance{}, source);
    }
    while (!que.empty()) {
        auto [distance, v] = que.top();
        que.pop();
        if (distance != result.dist[v]) continue;
        for (const auto& e : graph[v]) {
            assert(!(e.cost < Cost{}) && "dijkstra requires non-negative costs");
            Distance next = ac_graph_detail::add_clamped(
                result.dist[v], static_cast<Distance>(e.cost), inf);
            if (next >= result.dist[e.to]) continue;
            result.dist[e.to] = next;
            result.parent[e.to] = v;
            result.parent_edge[e.to] = e.id;
            que.emplace(next, e.to);
        }
    }
    return result;
}
}

// @acf fn dijkstra — (Graph, sources[, inf]) -> ShortestPathResult — 非負重みの単一/複数始点最短路

/// 非負重みのグラフで、単一または複数始点からの最短距離を求める。
///
/// 引数 `graph`: 内部頂点番号が0..N-1のグラフ。
///
/// 引数 `sources / source`: 複数の0-index始点、または単一の始点。複数版は空・重複も可。
///
/// 引数 `inf`: 到達不能を表す正の値。全ての有限距離の絶対値より十分大きく取る。省略時は `numeric_limits<Cost>::max() / Cost{4}`。
///
/// 戻り値: `ShortestPathResult<Cost>`を返します。dist/parent/parent_edgeを持ち、未到達のdistはinfです。始点列が空なら全頂点が未到達です。inf以上に丸められた距離も未到達として扱うため、infを適切に選びます。
///
/// 注意: 入力を変更せずpriority_queueで探索。時間O((N+M)log N)、追加状態は頂点とqueueに比例。64bit以下の整数の和は±infで飽和。到達辺の負重みはassert。
///
/// 呼び分け: dijkstra(graph,source[,inf]) / dijkstra(graph,sources[,inf])。負辺はbellman_ford、0/1辺はzero_one_bfs。
template <class Cost>
ShortestPathResult<Cost> dijkstra(
    const Graph<Cost>& graph, const vi& sources,
    Cost inf = numeric_limits<Cost>::max() / Cost{4}) {
    return ac_graph_detail::dijkstra_with_distance(graph, sources, inf);
}


/// 非負重みのグラフで、単一または複数始点からの最短距離を求める。
///
/// 引数 `graph`: 内部頂点番号が0..N-1のグラフ。
///
/// 引数 `sources / source`: 複数の0-index始点、または単一の始点。複数版は空・重複も可。
///
/// 引数 `inf`: 到達不能を表す正の値。全ての有限距離の絶対値より十分大きく取る。省略時は `numeric_limits<Cost>::max() / Cost{4}`。
///
/// 戻り値: `ShortestPathResult<Cost>`を返します。dist/parent/parent_edgeを持ち、未到達のdistはinfです。始点列が空なら全頂点が未到達です。inf以上に丸められた距離も未到達として扱うため、infを適切に選びます。
///
/// 注意: 入力を変更せずpriority_queueで探索。時間O((N+M)log N)、追加状態は頂点とqueueに比例。64bit以下の整数の和は±infで飽和。到達辺の負重みはassert。
///
/// 呼び分け: dijkstra(graph,source[,inf]) / dijkstra(graph,sources[,inf])。負辺はbellman_ford、0/1辺はzero_one_bfs。
template <class Cost>
ShortestPathResult<Cost> dijkstra(
    const Graph<Cost>& graph, int source,
    Cost inf = numeric_limits<Cost>::max() / Cost{4}) {
    return dijkstra(graph, vi{source}, inf);
}
