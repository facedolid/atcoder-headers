#pragma once
// Library: https://github.com/facedolid/atcoder-headers

#include "ac_graph_core.hpp"
#include "ac_flow.hpp"

// @acf fn bfs_if — (Graph, 始点[, 複数始点], 通行条件) -> ShortestPathResult — 辺を選んで幅優先探索する
/// `keep(u, v, cost, id)` が真を返す辺だけを使う。元のグラフと辺IDは変えない。
template<class Cost, class Sources, class Keep>
auto bfs_if(const Graph<Cost>& graph, const Sources& sources, Keep&& keep) {
    const auto starts = ac_graph_detail::checked_path_sources(sources, graph.size(), "bfs_if: invalid source");
    return bfs(graph.filtered_edges(std::forward<Keep>(keep)), starts);
}

// @acf fn dfs_if — (Graph, 始点[, 複数始点], 通行条件) -> DfsResult — 辺を選んで深さ優先探索する
/// 通行条件の形式は `bfs_if` と同じ。戻り値は `dfs` と同じ。
template<class Cost, class Sources, class Keep>
auto dfs_if(const Graph<Cost>& graph, const Sources& sources, Keep&& keep) {
    const auto starts = ac_graph_detail::checked_path_sources(sources, graph.size(), "dfs_if: invalid source");
    return dfs(graph.filtered_edges(std::forward<Keep>(keep)), starts);
}

// @acf fn dfs_forest_if — (Graph, 通行条件) -> DfsResult — 辺を選んでDFS森を作る
/// 通行条件の形式は `bfs_if` と同じ。戻り値は `dfs_forest` と同じ。
template<class Cost, class Keep>
auto dfs_forest_if(const Graph<Cost>& graph, Keep&& keep) {
    return dfs_forest(graph.filtered_edges(std::forward<Keep>(keep)));
}

// @acf fn zero_one_bfs_if — (Graph, 始点, 通行条件[, inf]) -> ShortestPathResult — 辺を選んで0-1 BFSを行う
/// 通過を許す辺の重みは0または1。通行条件の形式は `bfs_if` と同じ。
template<class Cost, class Source, class Keep>
auto zero_one_bfs_if(const Graph<Cost>& graph, Source source, Keep&& keep,
                     std::type_identity_t<Cost> inf = std::numeric_limits<Cost>::max() / Cost{4}) {
    const int start = ac_graph_detail::checked_distance_vertex(source, graph.size(), "zero_one_bfs_if: invalid source");
    return zero_one_bfs(graph.filtered_edges(std::forward<Keep>(keep)), start, inf);
}

// @acf fn dijkstra_if — (Graph, 始点または始点列, 通行条件[, inf]) -> ShortestPathResult — 辺を選んでダイクストラ法を行う
/// 通過を許す辺の重みは非負。通行条件の形式は `bfs_if` と同じ。
template<class Cost, class Sources, class Keep>
auto dijkstra_if(const Graph<Cost>& graph, const Sources& sources, Keep&& keep,
                 std::type_identity_t<Cost> inf = std::numeric_limits<Cost>::max() / Cost{4}) {
    const auto starts = ac_graph_detail::checked_path_sources(sources, graph.size(), "dijkstra_if: invalid source");
    return dijkstra(graph.filtered_edges(std::forward<Keep>(keep)), starts, inf);
}

// @acf fn bellman_ford_if — (Graph, 始点, 通行条件[, inf]) -> BellmanFordResult — 選んだ辺で負辺を含む最短路を求める
/// 除外した辺は負閉路判定にも使わない。通行条件の形式は `bfs_if` と同じ。
template<class Cost, class Source, class Keep>
auto bellman_ford_if(const Graph<Cost>& graph, Source source, Keep&& keep,
                     std::type_identity_t<Cost> inf = std::numeric_limits<Cost>::max() / Cost{4}) {
    const int start = ac_graph_detail::checked_distance_vertex(source, graph.size(), "bellman_ford_if: invalid source");
    return bellman_ford(graph.filtered_edges(std::forward<Keep>(keep)), start, inf);
}

// @acf fn floyd_warshall_if — (Graph, 通行条件[, inf]) -> AllPairsShortestPath — 選んだ辺で全点対最短路を求める
/// 通行条件の形式は `bfs_if` と同じ。戻り値は `floyd_warshall` と同じ。
template<class Cost, class Keep>
auto floyd_warshall_if(const Graph<Cost>& graph, Keep&& keep,
                       std::type_identity_t<Cost> inf = std::numeric_limits<Cost>::max() / Cost{4}) {
    return floyd_warshall(graph.filtered_edges(std::forward<Keep>(keep)), inf);
}
