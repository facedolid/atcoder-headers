#pragma once
// Library: https://github.com/facedolid/atcoder-headers

#include "ac_graph_value.hpp"

// 既存の vvi 隣接リストとの相互変換。
// 無向グラフのvviは、read_graphと同じく各辺が両端の隣接リストに入った形式を受け取る。
// @acf fn to_graph — (vvi[, directed]) -> Graph — 旧 vvi 隣接リストから Graph を作る

/// 旧vvi隣接リストを、辺ID付きのGraphへ変換する。
///
/// 引数 `adjacency`: 各隣接先は0..N-1。無向版は両方向を同数ずつ含め、自己ループ1本は2要素で表す。
///
/// 引数 `directed`: trueは各要素を有向辺として追加。省略時は `false`。
///
/// 戻り値: `Graph<ll>`。重みは1、辺IDは新たな連番。無向版は端点対順に再構築するので元の隣接順は保持しません。空は0頂点。
///
/// 注意: 元のvviは変更せず出力を確保。無向版は端点対をmapで数えます。非対称な無向表現はassert。
///
/// 呼び分け: 重み付きの辺リストを変換する場合はgraph_from_edges。to_graphは行き先だけの旧形式を受け取ります。
inline Graph<> to_graph(const vvi& adjacency, bool directed = false) {
    const int n = static_cast<int>(adjacency.size());
    Graph<> graph(n, directed);
    if (directed) {
        for (int from = 0; from < n; ++from) {
            for (int to : adjacency[from]) {
                assert(0 <= to && to < n);
                graph.add_edge(from, to);
            }
        }
        return graph;
    }

    map<pair<int, int>, pair<int, int>> counts;
    for (int from = 0; from < n; ++from) {
        for (int to : adjacency[from]) {
            assert(0 <= to && to < n);
            if (from < to) ++counts[{from, to}].first;
            else if (to < from) ++counts[{to, from}].second;
            else ++counts[{from, from}].first;
        }
    }
    for (const auto& [ends, count] : counts) {
        auto [from, to] = ends;
        if (from == to) {
            assert(count.first % 2 == 0 &&
                   "undirected self-loop must appear twice in adjacency");
            for (int i = 0; i < count.first / 2; ++i) graph.add_edge(from, to);
        } else {
            assert(count.first == count.second &&
                   "undirected adjacency must be symmetric");
            for (int i = 0; i < count.first; ++i) graph.add_edge(from, to);
        }
    }
    return graph;
}

// @acf fn to_adjacency_list — (Graph) -> vvi — Graph を行き先だけの隣接リストへ

/// Graphから行き先だけの旧vvi隣接リストを取り出す。
///
/// 引数 `graph`: 内部頂点番号が0..N-1のグラフ。
///
/// 戻り値: vvi。各頂点の隣接順を保持。重みと辺IDは捨てます。無向辺は両方向に現れ、自己ループは2要素。空は空のvvi。
///
/// 注意: 入力を変更せず隣接先をコピー。時間/出力メモリO(N+M)。
///
/// 呼び分け: 重みを保持したい場合はto_edge_list。
template <class Cost>
vvi to_adjacency_list(const Graph<Cost>& graph) {
    vvi adjacency(graph.n);
    for (int v = 0; v < graph.n; ++v) {
        adjacency[v].reserve(graph[v].size());
        for (const auto& e : graph[v]) adjacency[v].push_back(e.to);
    }
    return adjacency;
}

// @acf fn graph_from_edges — (n, edges[, directed, index_base]) -> Graph — 辺リストから Graph

/// 端点と重みのtuple列からGraphを構築する。
///
/// 引数 `n`: 非負の頂点数。
///
/// 引数 `edges`: (from,to,cost)を1辺につき1要素。index_baseを引いた端点が0..n-1。
///
/// 引数 `directed`: 有向ならtrue。省略時は `false`。
///
/// 引数 `index_base`: 入力端点の添字の起点。省略時は `0`。
///
/// 戻り値: `Graph<Cost>`。重みと入力の辺順を保持し、辺IDは0から連番。無向の逆向き隣接辺は同じID。空辺列も可。
///
/// 注意: 入力を変更せず隣接リストと辺リストを構築。時間/メモリO(N+M)。不正端点はassert。
///
/// 呼び分け: graph_from_edgesは上の引数順で呼び出します。
template <class Cost>
Graph<Cost> graph_from_edges(
    int n, const vector<tuple<int, int, Cost>>& edges,
    bool directed = false, int index_base = 0) {
    Graph<Cost> graph(n, directed);
    graph.edges.reserve(edges.size());
    for (const auto& [input_from, input_to, cost] : edges)
        graph.add_edge(input_from - index_base, input_to - index_base, cost);
    return graph;
}

// @acf fn to_edge_list — (Graph[, index_base]) -> vector<tuple> — Graph を辺リストへ

/// Graphを端点・重みのtuple列へ変換する。
///
/// 引数 `graph`: 内部頂点番号が0..N-1のグラフ。
///
/// 引数 `index_base`: 出力端点に加える添字の起点。加算がintに収まること。省略時は `0`。
///
/// 戻り値: `vector<tuple<int,int,Cost>>`。graph.edgesの順で1辺につき1要素。無向辺も1回だけ。重みを保持し辺IDは捨てます。辺なしは空。
///
/// 注意: 入力を変更せず辺をコピー。時間/出力メモリO(M)。
///
/// 呼び分け: to_edge_listは上の引数順で呼び出します。
template <class Cost>
vector<tuple<int, int, Cost>> to_edge_list(
    const Graph<Cost>& graph, int index_base = 0) {
    vector<tuple<int, int, Cost>> result;
    result.reserve(graph.edges.size());
    for (const auto& e : graph.edges)
        result.emplace_back(e.from + index_base, e.to + index_base, e.cost);
    return result;
}

// @acf fn is_tree — (Graph) -> bool — 無向・連結・辺数 N-1 か

/// Graphが非空の無向木か判定する。
///
/// 引数 `graph`: 内部頂点番号が0..N-1のグラフ。
///
/// 戻り値: bool。無向・連結・辺数N-1ならtrue。有向グラフ、0頂点、非連結、自己ループや多重辺による閉路はfalse。1頂点0辺はtrue。
///
/// 注意: 入力を変更せず接続を探索。時間O(N+M)、追加メモリO(N)。
///
/// 呼び分け: is_treeは上の引数順で呼び出します。
template <class Cost>
bool is_tree(const Graph<Cost>& graph) {
    if (graph.directed || graph.n == 0 ||
        static_cast<int>(graph.edges.size()) != graph.n - 1) return false;
    vi seen(graph.n);
    vector<int> stack{0};
    seen[0] = 1;
    int visited = 0;
    while (!stack.empty()) {
        int v = stack.back();
        stack.pop_back();
        ++visited;
        for (const auto& e : graph[v]) {
            if (seen[e.to]) continue;
            seen[e.to] = 1;
            stack.push_back(e.to);
        }
    }
    return visited == graph.n;
}

// a b を m 行読む。index_base=1 がAtCoder標準、0 なら変換しない。
// @acf fn read_unweighted_graph — (n,m[,directed,index_base]) -> Graph — a b を m 行読む

/// 未重みグラフのm辺を標準入力から読む。
///
/// 引数 `n`: 非負の頂点数。
///
/// 引数 `m`: 非負の読み取る辺数。
///
/// 引数 `directed`: trueは有向、falseは無向。省略時は `false`。
///
/// 引数 `index_base`: 入力の端点の起点。引いた端点は0..n-1。省略時は `1`。
///
/// 戻り値: `Graph<ll>`。内部は0-index、IDは入力順の連番。0辺なら辺なしのn頂点。 全辺の重みは1。
///
/// 注意: cinからm個の端点2個を消費。全項を正しく読み取れる入力が前提で、失敗を表す戻り値はありません。端点の有効範囲はassert。時間/メモリO(N+M)。
///
/// 呼び分け: 旧vvi形式はread_graph。こちらはGraphで重みと辺IDを利用できます。
inline Graph<> read_unweighted_graph(
    int n, int m, bool directed = false, int index_base = 1) {
    assert(n >= 0 && m >= 0);
    Graph<> graph(n, directed);
    graph.edges.reserve(m);
    for (int id = 0; id < m; ++id) {
        int from, to;
        cin >> from >> to;
        from -= index_base;
        to -= index_base;
        graph.add_edge(from, to, 1, id);
    }
    return graph;
}

// a b cost を m 行読む。Cost は ll 以外（double 等）にもできる。
// @acf fn read_weighted_graph — (n,m[,directed,index_base]) -> Graph — a b cost を m 行読む

/// 重み付きグラフのm辺を標準入力から読む。
///
/// 引数 `n`: 非負の頂点数。
///
/// 引数 `m`: 非負の読み取る辺数。
///
/// 引数 `directed`: trueは有向、falseは無向。省略時は `false`。
///
/// 引数 `index_base`: 入力の端点の起点。引いた端点は0..n-1。省略時は `1`。
///
/// 戻り値: `Graph<Cost>`（Costの既定はll）。内部は0-index、IDは入力順の連番。0辺なら辺なしのn頂点。 重みを入力から保持します。
///
/// 注意: cinからm個の端点2個と重みを消費。全項を正しく読み取れる入力が前提で、失敗を表す戻り値はありません。端点の有効範囲はassert。時間/メモリO(N+M)。
///
/// 呼び分け: 旧vvi形式はread_graph。こちらはGraphで重みと辺IDを利用できます。
template <class Cost = ll>
Graph<Cost> read_weighted_graph(
    int n, int m, bool directed = false, int index_base = 1) {
    assert(n >= 0 && m >= 0);
    Graph<Cost> graph(n, directed);
    graph.edges.reserve(m);
    for (int id = 0; id < m; ++id) {
        int from, to;
        Cost cost;
        cin >> from >> to >> cost;
        from -= index_base;
        to -= index_base;
        graph.add_edge(from, to, cost, id);
    }
    return graph;
}

// @acf fn read_unweighted_tree — (n[,index_base]) -> Graph — 木（n-1 辺）を読む

/// 未重み木のn-1辺を標準入力から読む。
///
/// 引数 `n`: 非負の頂点数。
///
/// 引数 `index_base`: 入力の端点の起点。引いた端点は0..n-1。省略時は `1`。
///
/// 戻り値: `Graph<ll>`。内部は0-index、IDは入力順の連番。0/1頂点では0辺。木であるかは検査しないため必要ならis_treeを使います。 全辺の重みは1。
///
/// 注意: cinからmax(0,n-1)個の端点2個を消費。全項を正しく読み取れる入力が前提で、失敗を表す戻り値はありません。端点の有効範囲はassert。時間/メモリO(N+M)。
///
/// 呼び分け: 旧vvi形式はread_tree。こちらはGraphで重みと辺IDを利用できます。
inline Graph<> read_unweighted_tree(int n, int index_base = 1) {
    return read_unweighted_graph(n, max(0, n - 1), false, index_base);
}

// @acf fn read_weighted_tree — (n[,index_base]) -> Graph — 重み付き木を読む

/// 重み付き木のn-1辺を標準入力から読む。
///
/// 引数 `n`: 非負の頂点数。
///
/// 引数 `index_base`: 入力の端点の起点。引いた端点は0..n-1。省略時は `1`。
///
/// 戻り値: `Graph<Cost>`（Costの既定はll）。内部は0-index、IDは入力順の連番。0/1頂点では0辺。木であるかは検査しないため必要ならis_treeを使います。 重みを入力から保持します。
///
/// 注意: cinからmax(0,n-1)個の端点2個と重みを消費。全項を正しく読み取れる入力が前提で、失敗を表す戻り値はありません。端点の有効範囲はassert。時間/メモリO(N+M)。
///
/// 呼び分け: 旧vvi形式はread_tree。こちらはGraphで重みと辺IDを利用できます。
template <class Cost = ll>
Graph<Cost> read_weighted_tree(int n, int index_base = 1) {
    return read_weighted_graph<Cost>(n, max(0, n - 1), false, index_base);
}

// 入力形式へ戻したいときの出力。無向辺は1回だけ出力する。
// @acf fn write_graph — (os, Graph[, index_base, with_cost]) — 辺リスト形式で出力

/// Graphの各辺を端点と重みの行として出力する。
///
/// 引数 `os`: 出力先ストリーム。
///
/// 引数 `graph`: 内部頂点番号が0..N-1のグラフ。
///
/// 引数 `index_base`: 出力端点に加える値。intに収まること。省略時は `1`。
///
/// 引数 `with_cost`: trueは重みも出力。省略時は `true`。
///
/// 戻り値: void。頂点数・辺数の見出しは出力しません。graph.edges順で1辺1行、無向辺も1回。辺なしは何も出力しません。
///
/// 注意: osに書き込み、Graphは変更しません。時間O(M)。
///
/// 呼び分け: print(graph)のデバッグ表現とは形式が異なります。入力の辺行形式にはwrite_graphを使います。
template <class Cost>
void write_graph(ostream& os, const Graph<Cost>& graph,
                 int index_base = 1, bool with_cost = true) {
    for (const auto& e : graph.edges) {
        os << e.from + index_base << ' ' << e.to + index_base;
        if (with_cost) os << ' ' << e.cost;
        os << '\n';
    }
}

#include "ac_graph_shortest_result.hpp"

#ifndef kuma_gen_grid_paths_only
namespace ac_graph_detail {
template<class D>
ShortestPathResult<D> bfs_distances(const auto& g, const vi& starts) {
    constexpr ll INF = numeric_limits<ll>::max() / 4;
    ShortestPathResult<D> r{
        vector<D>(g.n, INF), vi(g.n, -1), vi(g.n, -1), INF};
    queue<int> q;
    for (int s : starts) {
        assert(0 <= s && s < g.n);
        if (r.dist[s] == 0) continue;
        r.dist[s] = 0;
        q.push(s);
    }
    while (!q.empty()) {
        int v = q.front();
        q.pop();
        for (const auto& e : g[v]) {
            if (r.dist[e.to] != INF) continue;
            r.dist[e.to] = r.dist[v] + 1;
            r.parent[e.to] = v;
            r.parent_edge[e.to] = e.id;
            q.push(e.to);
        }
    }
    return r;
}
}

// @acf fn bfs — (Graph, s|sources) -> ShortestPathResult — 未重み最短手数（1辺=1）

/// 辺の重みを無視し、始点からの最小辺数を求める。
///
/// 引数 `graph`: 内部頂点番号が0..N-1のグラフ。
///
/// 引数 `sources / source`: 複数の0-index始点、または単一の始点。複数版は空・重複も可。
///
/// 戻り値: `ShortestPathResult<ll>`を返します。distは辺数、未到達はinf=ll最大値/4です。根のparent=-1です。path_toで頂点列、edge_path_toで辺ID列を復元します。始点列が空なら全頂点が未到達です。
///
/// 注意: 入力を変更せずqueueで探索。時間O(N+M)、追加メモリO(N)。
///
/// 呼び分け: bfs(graph,source) / bfs(graph,sources)。重みを使う最短路にはdijkstraなどを選びます。
template <class Cost>
ShortestPathResult<ll> bfs(const Graph<Cost>& graph, const vi& sources) {
    return ac_graph_detail::bfs_distances<ll>(graph, sources);
}

/// 辺の重みを無視し、始点からの最小辺数を求める。
///
/// 引数 `graph`: 内部頂点番号が0..N-1のグラフ。
///
/// 引数 `sources / source`: 複数の0-index始点、または単一の始点。複数版は空・重複も可。
///
/// 戻り値: `ShortestPathResult<ll>`を返します。distは辺数、未到達はinf=ll最大値/4です。根のparent=-1です。path_toで頂点列、edge_path_toで辺ID列を復元します。始点列が空なら全頂点が未到達です。
///
/// 注意: 入力を変更せずqueueで探索。時間O(N+M)、追加メモリO(N)。
///
/// 呼び分け: bfs(graph,source) / bfs(graph,sources)。重みを使う最短路にはdijkstraなどを選びます。
template <class Cost>
ShortestPathResult<ll> bfs(const Graph<Cost>& graph, int source) {
    return bfs(graph, vi{source});
}

// グリッド／迷路: 頂点は密番号 id = r * W + c（壁マスも番号は持つが辺を張らない／訪問しない）。

#include "ac_graph_dijkstra.hpp"

namespace ac_graph_detail {
template<class Distance, class Cost>
ShortestPathResult<Distance> zero_one_bfs_with_distance(
    const Graph<Cost>& graph, int source, Distance inf) {
    assert(0 <= source && source < graph.n);
    ShortestPathResult<Distance> result{
        vector<Distance>(graph.n, inf), vi(graph.n, -1), vi(graph.n, -1), inf};
    deque<int> que;
    result.dist[source] = Distance{};
    que.push_back(source);
    while (!que.empty()) {
        int v = que.front();
        que.pop_front();
        for (const auto& e : graph[v]) {
            assert((e.cost == Cost{} || e.cost == Cost{1}) &&
                   "zero_one_bfs requires costs 0 or 1");
            Distance next = result.dist[v] + e.cost;
            if (next >= result.dist[e.to]) continue;
            result.dist[e.to] = next;
            result.parent[e.to] = v;
            result.parent_edge[e.to] = e.id;
            if (e.cost == Cost{}) que.push_front(e.to);
            else que.push_back(e.to);
        }
    }
    return result;
}
}

// @acf fn zero_one_bfs — (Graph, s[, inf]) -> ShortestPathResult — 辺重み 0/1 の最短路

/// 0または1の辺重みを持つグラフの最短距離を求める。
///
/// 引数 `graph`: 内部頂点番号が0..N-1のグラフ。
///
/// 引数 `source`: 0..N-1の始点。N>=1。
///
/// 引数 `inf`: 到達不能を表す正の値。全ての有限距離の絶対値より十分大きく取る。省略時は `numeric_limits<Cost>::max() / Cost{4}`。
///
/// 戻り値: `ShortestPathResult<Cost>`。未到達はinf、path_to/edge_path_toで経路復元。全ての辺重みが0/1で、距離を表せるinfを選ぶこと。
///
/// 注意: 入力を変更せずdequeで0辺を先頭、1辺を末尾へ追加。時間O(N+M)、追加メモリO(N+M)。到達辺の0/1以外はassert。
///
/// 呼び分け: 単一始点の形式。一般の非負重みはdijkstra。
template<class Cost>
ShortestPathResult<Cost> zero_one_bfs(const Graph<Cost>& graph, int source,
                                    Cost inf = numeric_limits<Cost>::max() / Cost{4}) {
    return ac_graph_detail::zero_one_bfs_with_distance(graph, source, inf);
}
#endif // kuma_gen_grid_paths_only

namespace ac_graph_detail {
inline constexpr i128 kuma_distance_inf = i128{1} << 120;

template<std::integral Cost>
Graph<i128> widen_graph_costs(const Graph<Cost>& input) {
    Graph<i128> graph(input.n, input.directed);
    graph.edges.reserve(input.edges.size());
    for (const auto& edge : input.edges)
        graph.add_edge(edge.from, edge.to, edge.cost, edge.id);
    return graph;
}

template<class Vertex, class Cost>
Graph<i128> checked_signed_adjacency(const vector<vector<pair<Vertex, Cost>>>& adjacency) {
    if (adjacency.size() > static_cast<size_t>(numeric_limits<int>::max()))
        throw length_error("shortest_path: too many vertices");
    const int size = static_cast<int>(adjacency.size());
    Graph<i128> graph(size, true);
    for (int from = 0; from < size; ++from)
        for (const auto& [to, weight] : adjacency[from]) {
            if (to < 0 || to >= size) throw out_of_range("shortest_path: invalid neighbor");
            graph.add_edge(from, static_cast<int>(to), static_cast<i128>(weight));
        }
    return graph;
}

inline int checked_distance_vertex(ll vertex, int size, const char* error = "shortest_path: invalid vertex") {
    if (vertex < 0 || vertex >= size) throw out_of_range(error);
    return static_cast<int>(vertex);
}

template<class Vertex>
requires (numeric_limits<Vertex>::is_integer && numeric_limits<Vertex>::digits > numeric_limits<ll>::digits)
inline int checked_distance_vertex(Vertex vertex, int size, const char* error = "shortest_path: invalid vertex") {
    if (vertex < 0 || size <= 0 || static_cast<u128>(vertex) >= static_cast<u128>(size))
        throw out_of_range(error);
    return static_cast<int>(vertex);
}

template<class Distance, class Stored = conditional_t<is_same_v<Distance, ll>, i128, Distance>>
class CheckedShortestPathAs {

#ifdef kuma_gen_struct_format
    template<class F>
    friend void kuma_describe(const CheckedShortestPathAs& v, F&& visit) {
        if constexpr (std::same_as<Stored, Distance> || std::same_as<Stored, i128>) {
            kuma_describe(v.result_, visit);
        } else {
            // Some distance types use a wider private accumulator. An
            // unrepresentable public distance must not crash diagnostics.
            auto distances = std::views::iota(0, v.size()) | std::views::transform([&](int i) {
                using Entry = std::variant<std::optional<Distance>, std::string_view>;
                try {
                    auto [ok, d] = v.distance(i);
                    return Entry(ok ? std::optional<Distance>{d} : std::optional<Distance>{});
                } catch (const std::overflow_error&) {
                    return Entry(std::string_view("distance overflow"));
                }
            });
            visit("ShortestPathResult", [&](auto field) {
                field("dist", distances);
                field("parent", v.result_.parent);
                field("parent_edge", v.result_.parent_edge);
            });
        }
    }
#endif
    ShortestPathResult<Stored> result_;

    int vertex(ll v) const { return checked_distance_vertex(v, size()); }

public:
    explicit CheckedShortestPathAs(ShortestPathResult<Stored> result) : result_(std::move(result)) {}

    template<std::integral Cost>
    explicit CheckedShortestPathAs(ShortestPathResult<Cost> result) requires is_same_v<Distance, ll>
        : result_{vector<i128>(result.dist.begin(), result.dist.end()),
                  std::move(result.parent), std::move(result.parent_edge), result.inf} {}

    int size() const { return static_cast<int>(result_.dist.size()); }
    bool reachable(ll v) const { return result_.reachable(vertex(v)); }
    vi path_to(ll v) const { return result_.path_to(vertex(v)); }
    vi edge_path_to(ll v) const { return result_.edge_path_to(vertex(v)); }
    int parent(ll v) const { return result_.parent[vertex(v)]; }
    int parent_edge(ll v) const { return result_.parent_edge[vertex(v)]; }

    pair<bool, Distance> distance(ll v) const {
        const int id = vertex(v);
        if (!result_.reachable(id)) return {false, 0};
        if constexpr (is_same_v<Distance, ll>)
            return {true, ac_detail::checked_ll(result_.dist[id], "shortest_path")};
        else if constexpr (!is_same_v<Stored, Distance>)
            return {true, result_.dist[id].template value<Distance>("dijkstra: distance exceeds the result type")};
        else
            return {true, result_.dist[id]};
    }
    vector<pair<bool, Distance>> distances() const {
        vector<pair<bool, Distance>> result;
        result.reserve(size());
        for (int v = 0; v < size(); ++v) result.push_back(distance(v));
        return result;
    }
    vi parents() const { return result_.parent; }
    vi parent_edges() const { return result_.parent_edge; }
};
using CheckedShortestPath = CheckedShortestPathAs<ll>;
}

template <class Cost>
ostream& operator<<(ostream& os, const Graph<Cost>& graph) {
    os << "Graph{n=" << graph.n
       << ", directed=" << (graph.directed ? "true" : "false") << ", adjacency=[";
    if (graph.n > 0) os << '\n';
    for (int v = 0; v < graph.n; ++v) {
        os << "  " << v << ": [";
        for (int i = 0; i < static_cast<int>(graph[v].size()); ++i) {
            if (i > 0) os << ", ";
            const auto& edge = graph[v][i];
            os << "{to=" << edge.to << ", cost=" << edge.cost
               << ", id=" << edge.id << '}';
        }
        os << ']';
        if (v + 1 < graph.n) os << ',';
        os << '\n';
    }
    return os << "]}";
}

namespace ac_graph_detail {
template <class Dist>
void write_dist_value(ostream& os, Dist value, Dist inf) {
    if (value == inf) os << "inf";
    else os << value;
}

template <class Dist>
void write_dist_vector(ostream& os, const vector<Dist>& dist, Dist inf) {
    for (size_t i = 0; i < dist.size(); ++i) {
        if (i) os << ' ';
        write_dist_value(os, dist[i], inf);
    }
}

template <class Dist>
void write_dist_matrix(ostream& os, const vector<vector<Dist>>& dist, Dist inf) {
    os << '[';
    for (size_t i = 0; i < dist.size(); ++i) {
        if (i) os << "; ";
        write_dist_vector(os, dist[i], inf);
    }
    os << ']';
}
}  // namespace ac_graph_detail

template <class Dist>
ostream& operator<<(ostream& os, const ShortestPathResult<Dist>& result) {
    os << "ShortestPathResult{dist=";
    ac_graph_detail::write_dist_vector(os, result.dist, result.inf);
    return os << ", parent=" << result.parent
              << ", parent_edge=" << result.parent_edge
              << ", inf=" << result.inf << '}';
}

namespace ac_graph_detail {
inline int checked_walk_size(ll size, const char* operation) {
    if (size < 0 || size > numeric_limits<int>::max())
        throw out_of_range(string(operation) + ": invalid vertex count");
    return static_cast<int>(size);
}

template<class Size>
requires (numeric_limits<Size>::is_integer && numeric_limits<Size>::digits > numeric_limits<ll>::digits)
inline int checked_walk_size(Size size, const char* operation) {
    if (size < 0 || size > numeric_limits<int>::max())
        throw out_of_range(string(operation) + ": invalid vertex count");
    return static_cast<int>(size);
}

template<class Cost>
class CheckedGraphAs {
    using Snapshot = tuple<int, int, Cost, int>;
    Graph<Cost> graph_;

#ifdef kuma_gen_struct_format
    template<class F>
    friend void kuma_describe(const CheckedGraphAs& graph, F&& visit) {
        visit("Graph", [&](auto field) {
            field("n", graph.graph_.n);
            field("directed", graph.graph_.directed);
            field("edges", graph.graph_.edges);
        });
    }
#endif

    static constexpr auto limit_ = static_cast<size_t>(numeric_limits<int>::max());

    static vector<Snapshot> snapshots(const vector<Edge<Cost>>& edges) {
        vector<Snapshot> result;
        result.reserve(edges.size());
        for (const auto& edge : edges) result.emplace_back(edge.from, edge.to, edge.cost, edge.id);
        return result;
    }

    static void reserve_edges(vector<Edge<Cost>>& row, size_t extra) {
        if (extra > limit_ - row.size()) throw length_error("graph: too many edges");
        const auto required = row.size() + extra;
        if (required > row.capacity())
            row.reserve(std::max(required, std::min(limit_, row.capacity() * 2)));
    }

    int vertex(auto value) const {
        return checked_distance_vertex(value, size(), "graph: invalid vertex");
    }

public:
    template<class Size = ll>
    explicit CheckedGraphAs(Size n = 0, bool directed = false)
        : graph_(checked_walk_size(n, "graph"), directed) {}

    const Graph<Cost>& native() const { return graph_; }
    int size() const { return graph_.n; }
    bool empty() const { return graph_.empty(); }
    bool directed() const { return graph_.directed; }
    CheckedGraphAs reversed() const {
        CheckedGraphAs result;
        result.graph_ = graph_.reversed();
        return result;
    }
    template<class Keep>
    CheckedGraphAs filtered_edges(Keep&& keep) const {
        CheckedGraphAs result;
        result.graph_ = graph_.filtered_edges(std::forward<Keep>(keep));
        return result;
    }
    vector<Snapshot> edges() const { return snapshots(graph_.edges); }
    template<class Vertex = ll>
    vector<Snapshot> adjacent(Vertex v) const { return snapshots(graph_[vertex(v)]); }
    vector<vector<Snapshot>> adj() const {
        vector<vector<Snapshot>> result;
        result.reserve(graph_.adj.size());
        for (const auto& row : graph_.adj) result.push_back(snapshots(row));
        return result;
    }

    template<class From = ll, class To = ll, class Id = ll>
    int add_edge(From from, To to, Cost cost = Cost{1}, Id id = -1) {
        const int u = vertex(from), v = vertex(to);
        if constexpr (is_floating_point_v<Cost>) {
            if (!std::isfinite(cost)) throw invalid_argument("graph: expected finite edge weight");
        }
        if (id > numeric_limits<int>::max()) throw out_of_range("graph: invalid edge ID");
        reserve_edges(graph_.edges, 1);
        reserve_edges(graph_[u], !directed() && u == v ? 2 : 1);
        if (!directed() && u != v) reserve_edges(graph_[v], 1);
        const auto next = graph_.next_id;
        try {
            return graph_.add_edge(u, v, cost, id < 0 ? -1 : static_cast<int>(id));
        } catch (...) {
            graph_.next_id = next;
            throw;
        }
    }
};
}

namespace ac_graph_detail {
template<class Vertex, class Base>
int checked_graph_endpoint(Vertex endpoint, Base base, int size, const char* operation) {
    const auto low = static_cast<u128>(endpoint);
    const auto base_low = static_cast<u128>(base);
    const auto offset = low - base_low;
    // Subtract the sign-extended values, including the borrow across bit 128.
    const int high = static_cast<int>(base < 0) - static_cast<int>(endpoint < 0) - static_cast<int>(low < base_low);
    if (high != 0 || offset >= static_cast<u128>(size))
        throw out_of_range(string(operation) + ": invalid endpoint after subtracting index_base");
    return static_cast<int>(offset);
}

template<class Cost, class From, class To, class Id, class Base>
void checked_add_edge_with_base(CheckedGraphAs<Cost>& graph, From source, To target, type_identity_t<Cost> cost,
                                Id id, Base index_base, const char* operation) {
    const int from = checked_graph_endpoint(source, index_base, graph.size(), operation);
    const int to = checked_graph_endpoint(target, index_base, graph.size(), operation);
    graph.add_edge(from, to, cost, id);
}

template<class Cost = ll, class Range, class Size, class Base, class Convert = std::identity>
CheckedGraphAs<Cost> checked_graph_from_edges(Size size, const Range& edges, bool directed, Base index_base,
                                            Convert convert = {}) {
    CheckedGraphAs<Cost> graph(size, directed);
    for (const auto& item : edges) {
        using Item = std::remove_cvref_t<decltype(item)>;
        Cost cost = Cost{1};
        if constexpr (std::tuple_size_v<Item> >= 3) cost = convert(std::get<2>(item));
        const auto id = [&] {
            if constexpr (std::tuple_size_v<Item> == 4) return std::get<3>(item);
            else return -1;
        }();
        checked_add_edge_with_base(graph, std::get<0>(item), std::get<1>(item), cost, id,
                                   index_base, "graph_from_edges");
    }
    return graph;
}

template<class Cost = ll, class Sequence>
CheckedGraphAs<Cost> checked_successor_graph(const Sequence& next, bool directed) {
    if (!directed) throw invalid_argument("to_graph: successor list must be directed");
    CheckedGraphAs<Cost> graph(next.size(), true);
    int from = 0;
    for (const auto& to : next) graph.add_edge(from++, to);
    return graph;
}

template<class Cost = ll, class Rows, class Convert = std::identity>
CheckedGraphAs<Cost> checked_to_graph(const Rows& input, bool directed, Convert convert = {}) {
    if (input.size() > static_cast<size_t>(numeric_limits<int>::max()))
        throw length_error("to_graph: too many vertices");
    const int n = static_cast<int>(input.size());
    CheckedGraphAs<Cost> graph(n, directed);
    map<tuple<int, int, Cost>, pair<size_t, size_t>> counts;
    int from = 0;
    for (const auto& row : input) {
        for (const auto& item : row) {
            using Item = std::remove_cvref_t<decltype(item)>;
            Cost cost{1};
            const auto target = [&] {
                if constexpr (numeric_limits<Item>::is_integer) return item;
                else {
                    cost = convert(std::get<1>(item));
                    return std::get<0>(item);
                }
            }();
            const int to = checked_distance_vertex(target, n, "to_graph: invalid neighbor");
            if constexpr (is_floating_point_v<Cost>) {
                if (!std::isfinite(cost)) throw invalid_argument("to_graph: expected finite edge weight");
            }
            if (directed) {
                graph.add_edge(from, to, cost);
            } else {
                auto& count = counts[{std::min(from, to), std::max(from, to), cost}];
                if (from <= to) ++count.first;
                else ++count.second;
            }
        }
        ++from;
    }
    for (const auto& [edge, count] : counts) {
        const auto [u, v, cost] = edge;
        if (u == v ? count.first % 2 != 0 : count.first != count.second)
            throw invalid_argument("to_graph: undirected adjacency must be reciprocal");
        const auto copies = u == v ? count.first / 2 : count.first;
        for (size_t index = 0; index < copies; ++index) graph.add_edge(u, v, cost);
    }
    return graph;
}

#ifndef kuma_gen_without_graph_output
template<class Endpoint = ll, class Base>
Endpoint checked_graph_output_vertex(int vertex, Base base, const char* operation) {
    const auto bits = static_cast<u128>(base);
    const auto sum = bits + static_cast<u128>(vertex);
    // Include sign extension and the carry out of the low 128 bits.
    const int high = static_cast<int>(sum < bits) - static_cast<int>(base < 0);
    if constexpr (numeric_limits<Endpoint>::is_signed) {
        const auto value = static_cast<i128>(sum);
        if (high == -(value < 0) && value >= numeric_limits<Endpoint>::min()
                && value <= numeric_limits<Endpoint>::max())
            return static_cast<Endpoint>(value);
    } else if (high == 0 && sum <= numeric_limits<Endpoint>::max()) {
        return static_cast<Endpoint>(sum);
    }
    throw overflow_error(string(operation) + (std::same_as<Endpoint, ll>
        ? ": endpoint does not fit i64" : ": endpoint does not fit the output integer type"));
}

template<class Cost, class Base = ll, class Endpoint = ll, bool WithId = false>
auto checked_to_edge_list(const CheckedGraphAs<Cost>& graph, Base index_base = 0) {
    using Row = conditional_t<WithId, tuple<Endpoint, Endpoint, Cost, int>, tuple<Endpoint, Endpoint, Cost>>;
    vector<Row> result;
    result.reserve(graph.native().edges.size());
    for (const auto& edge : graph.native().edges) {
        const auto from = checked_graph_output_vertex<Endpoint>(edge.from, index_base, "to_edge_list");
        const auto to = checked_graph_output_vertex<Endpoint>(edge.to, index_base, "to_edge_list");
        if constexpr (WithId) result.emplace_back(from, to, edge.cost, edge.id);
        else result.emplace_back(from, to, edge.cost);
    }
    return result;
}
#endif // kuma_gen_without_graph_output

template<class Cost>
vvi checked_to_adjacency_list(const CheckedGraphAs<Cost>& graph) {
    return ::to_adjacency_list(graph.native());
}

#ifndef kuma_gen_without_graph_output
template<class Cost, class Base = ll, class Endpoint = ll>
void checked_write_graph(ostream& output, const CheckedGraphAs<Cost>& graph, Base index_base,
                         bool with_cost, bool with_id = false) {
    if (graph.native().edges.empty()) return;
    int smallest = numeric_limits<int>::max();
    int largest = 0;
    for (const auto& edge : graph.native().edges) {
        smallest = std::min({smallest, edge.from, edge.to});
        largest = std::max({largest, edge.from, edge.to});
    }
    (void)checked_graph_output_vertex<Endpoint>(smallest, index_base, "write_graph");
    (void)checked_graph_output_vertex<Endpoint>(largest, index_base, "write_graph");
    const auto base = static_cast<u128>(index_base);
    // The two bounds prove that every endpoint's sum fits the output type.
    const auto endpoint = [base](int vertex) { return static_cast<Endpoint>(base + static_cast<u128>(vertex)); };
    for (const auto& edge : graph.native().edges) {
        output << endpoint(edge.from) << ' ' << endpoint(edge.to);
        if (with_cost) output << ' ' << edge.cost;
        if (with_id) output << ' ' << edge.id;
        output << '\n';
    }
}
#endif // kuma_gen_without_graph_output
}

#ifndef kuma_gen_grid_paths_only
namespace ac_graph_detail {
inline vi checked_path_sources(ll source, int size, const char* error = "shortest_path: invalid vertex") {
    return {checked_distance_vertex(source, size, error)};
}

template<class Vertex>
requires (numeric_limits<Vertex>::is_integer && numeric_limits<Vertex>::digits > numeric_limits<ll>::digits)
vi checked_path_sources(Vertex source, int size, const char* error = "shortest_path: invalid vertex") {
    return {checked_distance_vertex(source, size, error)};
}

template<class Sources>
requires (requires (const Sources& s) { s.begin(); s.end(); } || requires (const Sources& s) { s.values_view(); })
vi checked_path_sources(const Sources& sources, int size, const char* error = "shortest_path: invalid vertex") {
    if constexpr (requires { sources.values_view(); })
        return checked_path_sources(sources.values_view(), size, error);
    else {
        vi result;
        if constexpr (requires { sources.size(); }) result.reserve(sources.size());
        for (const auto source : sources) result.push_back(checked_distance_vertex(source, size, error));
        return result;
    }
}
}

namespace ac_graph_detail {
template<class Sources>
CheckedShortestPath checked_bfs(const auto& value, const Sources& sources) {
    return CheckedShortestPath(ac_graph_detail::bfs_distances<i128>(value.native(), checked_path_sources(sources, value.size())));
}

template<class Distance, class Rows, class Message>
Graph<Distance> checked_nonnegative_adjacency(const Rows& input, Message message) {
    const int n = static_cast<int>(input.size());
    Graph<Distance> graph(n, true);
    int v = 0;
    for (const auto& row : input) {
        for (const auto& [to, cost] : row) {
            if (to < 0 || to >= n) throw out_of_range(message("invalid neighbor"));
            if constexpr (is_floating_point_v<std::remove_cvref_t<decltype(cost)>>) {
                if (!std::isfinite(cost))
                    throw invalid_argument(message("expected finite edge weight"));
            }
            if (cost < 0) throw invalid_argument(message("negative edge weight"));
            graph.add_edge(v, static_cast<int>(to), cost);
        }
        ++v;
    }
    return graph;
}

template<class Distance, class Message>
void checked_dijkstra_overflow(const Graph<Distance>& graph, const ShortestPathResult<Distance>& result,
                               Message message) {
    // A reachable overflowing distance crosses from a finite vertex to the sentinel.
    for (int v = 0; v < graph.n; ++v) {
        if (result.dist[v] == result.inf) continue;
        for (const auto& edge : graph[v]) {
            if (result.dist[edge.to] == result.inf)
                throw overflow_error(message("shortest distance exceeds supported range"));
        }
    }
}

template<bool WithPath, class Rows, class Source, class Target = int>
auto checked_dijkstra_adjacency(const Rows& input, Source source, Target target = 0) {
    using Cost = std::remove_cvref_t<decltype(std::get<1>(*std::begin(*std::begin(input))))>;
    using Distance = conditional_t<is_floating_point_v<Cost>, Cost, ll>;
    const auto message = [](const char* reason) {
        return string(WithPath ? "dijkstra_path: " : "dijkstra_dist: ") + reason;
    };
    if (input.size() > static_cast<size_t>(numeric_limits<int>::max()))
        throw out_of_range(message("too many vertices"));
    const int n = static_cast<int>(input.size());
    const int start = checked_distance_vertex(source, n,
        WithPath ? "dijkstra_path: invalid source" : "dijkstra_dist: invalid source");
    if constexpr (WithPath) {
        target = checked_distance_vertex(target, n, "dijkstra_path: invalid target");
    }
    const auto graph = checked_nonnegative_adjacency<Distance>(input, message);
    constexpr Distance inf = numeric_limits<Distance>::has_infinity
        ? numeric_limits<Distance>::infinity() : numeric_limits<Distance>::max();
    auto result = ::dijkstra(graph, start, inf);
    checked_dijkstra_overflow(graph, result, message);
    if constexpr (WithPath) {
        return result.path_to(static_cast<int>(target));
    } else {
        for (auto& distance : result.dist)
            if (distance == inf) distance = -1;
        return std::move(result.dist);
    }
}

template<class Rows, class Source>
auto checked_dijkstra_dist(const Rows& input, Source source) {
    return checked_dijkstra_adjacency<false>(input, source);
}

template<class Vertex, std::floating_point Cost, class Sources>
CheckedShortestPathAs<Cost> checked_real_dijkstra(const vector<vector<pair<Vertex, Cost>>>& input,
                                                  const Sources& sources) {
    const auto message = [](const char* reason) { return string("dijkstra: ") + reason; };
    if (input.size() > static_cast<size_t>(numeric_limits<int>::max()))
        throw out_of_range(message("too many vertices"));
    const auto starts = checked_path_sources(sources, static_cast<int>(input.size()), "dijkstra: invalid source");
    const auto graph = checked_nonnegative_adjacency<Cost>(input, message);
    auto result = ::dijkstra(graph, starts, numeric_limits<Cost>::infinity());
    checked_dijkstra_overflow(graph, result, message);
    return CheckedShortestPathAs<Cost>(std::move(result));
}

template<std::floating_point Cost, class Sources>
CheckedShortestPathAs<Cost> checked_real_dijkstra(const CheckedGraphAs<Cost>& value, const Sources& sources) {
    const auto message = [](const char* reason) { return string("dijkstra: ") + reason; };
    const auto& graph = value.native();
    const auto starts = checked_path_sources(sources, graph.n, "dijkstra: invalid source");
    for (const auto& edge : graph.edges)
        if (edge.cost < 0) throw invalid_argument(message("negative edge weight"));
    auto result = ::dijkstra(graph, starts, numeric_limits<Cost>::infinity());
    checked_dijkstra_overflow(graph, result, message);
    return CheckedShortestPathAs<Cost>(std::move(result));
}

template<class Sources>
CheckedShortestPath checked_dijkstra(const auto& value, const Sources& sources) {
    for (const auto& edge : value.native().edges)
        if (edge.cost < 0) throw invalid_argument("dijkstra: expected non-negative weights");
    return CheckedShortestPath(dijkstra_with_distance(
        value.native(), checked_path_sources(sources, value.size()), kuma_distance_inf));
}

inline auto checked_zero_one_bfs(const auto& value, auto source) {
    using Cost = decltype(value.native().edges[0].cost);
    for (const auto& edge : value.native().edges)
        if (edge.cost != 0 && edge.cost != 1)
            throw invalid_argument("zero_one_bfs: expected weights 0 or 1");
    const int start = checked_distance_vertex(source, value.size());
    if constexpr (std::floating_point<Cost>)
        return CheckedShortestPathAs<Cost>(::zero_one_bfs(value.native(), start));
    else
        return CheckedShortestPath(zero_one_bfs_with_distance(value.native(), start, kuma_distance_inf));
}
}

#endif // kuma_gen_grid_paths_only

/// 負の辺を含むグラフの、単一始点からの最短路計算結果です。到達不能と、到達できても負閉路の影響で最短距離が定まらない頂点を区別します。
#ifndef kuma_gen_without_negative_paths
template <class Cost>
struct BellmanFordResult {

#ifdef kuma_gen_struct_format
    template<class F>
    friend void kuma_describe(const BellmanFordResult& v, F&& visit) {
        auto distances = std::views::iota(std::size_t{}, v.dist.size()) | std::views::transform([&](std::size_t i) {
            return v.dist[i] == v.inf || v.negative[i] ? std::optional<Cost>{} : std::optional<Cost>{v.dist[i]};
        });
        visit("BellmanFordResult", [&](auto field) {
            field("dist", distances);
            field("parent", v.parent);
            field("parent_edge", v.parent_edge);
            field("negative", v.negative);
        });
    }
#endif
    /// 各頂点への距離。到達不能は inf、negative[v] なら確定距離として使わない。
    vector<Cost> dist;
    /// 最短路の親頂点（0-indexed）。到達不能は -1。
    vi parent;
    /// 親から来た辺の ID。到達不能は -1。
    vi parent_edge;
    /// 始点から到達できる負閉路の影響で距離が定まらない頂点の印。
    vb negative;  // 始点から到達でき、負閉路の影響を受ける
    /// 到達不能の距離番兵。計算に渡した`inf`と同じ。
    Cost inf{};

    /// 頂点 `v` が始点から到達可能か判定する。
    bool reachable(int v) const { return dist[v] != inf; }

    /// 到達可能で、負閉路の影響を受けない距離か判定する。
    bool well_defined(int v) const { return reachable(v) && !negative[v]; }

    /// `target` までの経路を復元する。不定または到達不能なら空を返す。
    vi path_to(int target) const {
        if (target < 0 || target >= static_cast<int>(dist.size()) ||
            !well_defined(target)) return {};
        vi path;
        for (int v = target; v != -1; v = parent[v]) path.push_back(v);
        reverse(path.begin(), path.end());
        return path;
    }
};

// 負辺を許す単一始点最短路。negative[v] は距離を -∞ にできる頂点。
// @acf fn bellman_ford — (Graph, s[, inf]) -> BellmanFordResult — 負辺可の単一始点最短路

/// 負の辺重みを許し、始点からの距離と負閉路の影響を求める。
///
/// 引数 `graph`: 内部頂点番号が0..N-1のグラフ。
///
/// 引数 `source`: 0..N-1の始点。N>=1。
///
/// 引数 `inf`: 到達不能を表す正の値。全ての有限距離の絶対値より十分大きく取る。省略時は `numeric_limits<Cost>::max() / Cost{4}`。
///
/// 戻り値: `BellmanFordResult<Cost>`。未到達はdist=inf。到達可能な負閉路から辿れる頂点はnegative=true、符号付きCostではdist=-inf。経路はwell_definedを確認して使います。
///
/// 注意: 入力を変更せず辺の緩和と負閉路影響の伝播。時間O(NM)、追加メモリO(N)。64bit以下の整数はi128で計算して±infへ丸めるため、有限距離を十分表せるinfが必要です。
///
/// 呼び分け: 非負辺だけならdijkstra。負閉路の影響がある頂点は有限の最短路を持ちません。
template <class Cost>
BellmanFordResult<Cost> bellman_ford(
    const Graph<Cost>& graph, int source,
    Cost inf = numeric_limits<Cost>::max() / Cost{4}) {
    assert(0 <= source && source < graph.n);
    BellmanFordResult<Cost> result{
        vector<Cost>(graph.n, inf), vi(graph.n, -1), vi(graph.n, -1),
        vb(graph.n, false), inf};
    // 判定中に -inf へ丸めると負閉路の更新を見失う。64bit 以下の整数は
    // i128 で保持し、各反復を前回の距離から更新して経路長を高々 n 辺に保つ。
    constexpr bool widen = is_integral_v<Cost> && sizeof(Cost) <= sizeof(ll);
    using Distance = conditional_t<widen, i128, Cost>;
    const Distance distance_inf = widen ? numeric_limits<Distance>::max()
                                       : static_cast<Distance>(inf);
    vector<Distance> dist(graph.n, distance_inf);
    dist[source] = Distance{};

    for (int iteration = 0; iteration < graph.n - 1; ++iteration) {
        const auto previous = dist;
        bool changed = false;
        for (int v = 0; v < graph.n; ++v) {
            if (previous[v] == distance_inf) continue;
            for (const auto& e : graph[v]) {
                const Distance next = ac_graph_detail::add_clamped(
                    previous[v], static_cast<Distance>(e.cost), distance_inf);
                if (next >= dist[e.to]) continue;
                dist[e.to] = next;
                result.parent[e.to] = v;
                result.parent_edge[e.to] = e.id;
                changed = true;
            }
        }
        if (!changed) break;
    }

    queue<int> que;
    for (int v = 0; v < graph.n; ++v) {
        if (dist[v] == distance_inf) continue;
        for (const auto& e : graph[v]) {
            if (ac_graph_detail::add_clamped(
                    dist[v], static_cast<Distance>(e.cost), distance_inf) >=
                dist[e.to]) continue;
            if (!result.negative[e.to]) {
                result.negative[e.to] = true;
                que.push(e.to);
            }
        }
    }
    while (!que.empty()) {
        int v = que.front();
        que.pop();
        for (const auto& e : graph[v]) {
            if (result.negative[e.to]) continue;
            result.negative[e.to] = true;
            que.push(e.to);
        }
    }
    // 負閉路の判定後にだけ公開距離型へ戻す。有限距離の丸め範囲は従来どおり。
    for (int v = 0; v < graph.n; ++v) {
        if (dist[v] == distance_inf) continue;
        if constexpr (widen) {
            Distance value = min(dist[v], static_cast<Distance>(inf));
            if constexpr (is_signed_v<Cost>)
                value = max(value, -static_cast<Distance>(inf));
            result.dist[v] = static_cast<Cost>(value);
        } else {
            result.dist[v] = dist[v];
        }
        // 大きな正辺の先でも、負閉路の影響を受ける頂点を未到達扱いしない。
        if constexpr (is_signed_v<Cost>) {
            if (result.negative[v]) result.dist[v] = -inf;
        }
    }
    return result;
}

class CheckedBellmanFord {

#ifdef kuma_gen_struct_format
    template<class F>
    friend void kuma_describe(const CheckedBellmanFord& v, F&& visit) {
        kuma_describe(v.result_, visit);
    }
#endif
    BellmanFordResult<i128> result_;

    int vertex(ll value) const { return ac_graph_detail::checked_distance_vertex(value, size()); }

    template<class Source>
    CheckedBellmanFord(const Graph<i128>& graph, Source source)
        : result_(::bellman_ford(graph,
              ac_graph_detail::checked_distance_vertex(source, graph.n),
              ac_graph_detail::kuma_distance_inf)) {}

public:
    explicit CheckedBellmanFord(BellmanFordResult<i128>&& r) : result_(move(r)) {}

    template<class Vertex, class Cost, class Source = ll>
    explicit CheckedBellmanFord(const vector<vector<pair<Vertex, Cost>>>& adjacency, Source source)
        : CheckedBellmanFord(ac_graph_detail::checked_signed_adjacency(adjacency), source) {}

    template<std::integral Cost, class Source = ll>
    explicit CheckedBellmanFord(const Graph<Cost>& graph, Source source)
        : CheckedBellmanFord(ac_graph_detail::widen_graph_costs(graph), source) {}

    int size() const { return static_cast<int>(result_.dist.size()); }
    bool negative(ll v) const { return result_.negative[vertex(v)]; }
    bool reachable(ll v) const { return result_.reachable(vertex(v)); }
    bool well_defined(ll v) const { return result_.well_defined(vertex(v)); }
    vi path_to(ll v) const { return result_.path_to(vertex(v)); }

    vi edge_path_to(ll v) const {
        vi path = path_to(v);
        if (path.empty()) return path;
        path.erase(path.begin());
        for (int& item : path) item = result_.parent_edge[item];
        return path;
    }

    int parent(ll v) const {
        const int id = vertex(v);
        return result_.well_defined(id) ? result_.parent[id] : -1;
    }

    int parent_edge(ll v) const {
        const int id = vertex(v);
        return result_.well_defined(id) ? result_.parent_edge[id] : -1;
    }

    pair<bool, ll> distance(ll v) const {
        const int id = vertex(v);
        if (!result_.well_defined(id)) return {false, 0};
        return {true, ac_detail::checked_ll(result_.dist[id], "bellman_ford")};
    }
    vector<pair<bool, ll>> distances() const {
        vector<pair<bool, ll>> result;
        result.reserve(size());
        for (int v = 0; v < size(); ++v) result.push_back(distance(v));
        return result;
    }
    vi parents() const {
        vi result(size());
        for (int v = 0; v < size(); ++v) result[v] = parent(v);
        return result;
    }
    vi parent_edges() const {
        vi result(size());
        for (int v = 0; v < size(); ++v) result[v] = parent_edge(v);
        return result;
    }
    vb negative_vertices() const { return result_.negative; }
};

/// すべての始点・終点の組について、辺重みの和で測った距離を保持する結果です。何組もの距離問い合わせと、グラフ内の負閉路の検出に使います。
template <class Cost>
struct AllPairsShortestPath {
#ifdef kuma_gen_struct_format
    template<class F>
    friend void kuma_describe(const AllPairsShortestPath& v, F&& visit) {
        auto rows = v.dist | std::views::transform([&](const auto& row) {
            return row | std::views::transform([&](const Cost& d) {
                return d == v.inf ? std::optional<Cost>{} : std::optional<Cost>{d};
            });
        });
        visit("FloydWarshallResult", [&](auto field) { field("dist", rows); });
    }
#endif
    /// `dist[from][to]`は始点`from`から終点`to`の辺重み和。到達不能は`inf`。
    vector<vector<Cost>> dist;
    /// 到達不能の距離番兵。
    Cost inf{};

    /// `from` から `to` へ到達可能か判定する。
    bool reachable(int from, int to) const { return dist[from][to] != inf; }

    /// 距離行列が負閉路を含むか判定する。
    bool has_negative_cycle() const {
        for (int v = 0; v < static_cast<int>(dist.size()); ++v)
            if (dist[v][v] < Cost{}) return true;
        return false;
    }
};

// @acf fn floyd_warshall — (Graph[, inf]) -> AllPairsShortestPath — 全点対最短路

/// 全ての頂点対の最短距離を求める。
///
/// 引数 `graph`: 内部頂点番号が0..N-1のグラフ。
///
/// 引数 `inf`: 到達不能を表す正の値。全ての有限距離の絶対値より十分大きく取る。省略時は `numeric_limits<Cost>::max() / Cost{4}`。
///
/// 戻り値: `AllPairsShortestPath<Cost>`。dist[u][v]の未到達はinf、対角の初期値は0。平行辺は最小重み。負閉路はhas_negative_cycle()で検出し、その影響を受ける距離を有限最短距離として使いません。空は空行列。
///
/// 注意: 入力を変更せず距離行列を更新。時間O(N^3)、追加メモリO(N^2)。64bit以下整数の加算は±infで飽和。有限距離を表せるinfを選びます。
///
/// 呼び分け: 負閉路の影響を頂点ごとに識別したい単一始点はbellman_ford。
template <class Cost>
AllPairsShortestPath<Cost> floyd_warshall(
    const Graph<Cost>& graph,
    Cost inf = numeric_limits<Cost>::max() / Cost{4}) {
    vector<vector<Cost>> dist(graph.n, vector<Cost>(graph.n, inf));
    for (int v = 0; v < graph.n; ++v) dist[v][v] = Cost{};
    for (int v = 0; v < graph.n; ++v)
        for (const auto& e : graph[v]) chmin(dist[v][e.to], e.cost);
    for (int via = 0; via < graph.n; ++via) {
        for (int from = 0; from < graph.n; ++from) {
            if (dist[from][via] == inf) continue;
            for (int to = 0; to < graph.n; ++to) {
                if (dist[via][to] == inf) continue;
                chmin(dist[from][to], ac_graph_detail::add_clamped(
                                           dist[from][via], dist[via][to], inf));
            }
        }
    }
    return {std::move(dist), inf};
}

class CheckedFloydWarshall {

#ifdef kuma_gen_struct_format
    template<class F>
    friend void kuma_describe(const CheckedFloydWarshall& v, F&& visit) {
        auto rows = v.dist_ | std::views::transform([](const auto& row) {
            return row | std::views::transform([](i128 d) {
                using Entry = std::variant<std::optional<i128>, std::string_view>;
                if (d == -missing_) return Entry(std::string_view("negative cycle"));
                return Entry(d == missing_ ? std::optional<i128>{} : std::optional<i128>{d});
            });
        });
        visit("FloydWarshallResult", [&](auto field) {
            field("dist", rows);
            field("has_negative_cycle", v.has_negative_);
        });
    }
#endif
    static constexpr i128 missing_ = ac_graph_detail::kuma_distance_inf;
    vector<vector<i128>> dist_;
    bool has_negative_ = false;

    i128 lookup(ll from, ll to) const {
        return dist_[ac_graph_detail::checked_distance_vertex(from, size())]
                    [ac_graph_detail::checked_distance_vertex(to, size())];
    }

    template<class Cost>
    void build(const Graph<Cost>& graph) {
        const int size = graph.n;
        dist_.assign(size, vector<i128>(size, missing_));
        for (int from = 0; from < size; ++from) {
            dist_[from][from] = 0;
            for (const auto& edge : graph[from])
                chmin(dist_[from][edge.to], static_cast<i128>(edge.cost));
        }
        for (int via = 0; via < size; ++via)
            for (int from = 0; from < size; ++from) {
                if (dist_[from][via] == missing_) continue;
                for (int to = 0; to < size; ++to) {
                    if (dist_[via][to] == missing_) continue;
                    const auto candidate = dist_[from][via] + dist_[via][to];
                    chmin(dist_[from][to], std::clamp(candidate, -missing_, missing_ - 1));
                }
            }
        for (int via = 0; via < size; ++via) {
            if (dist_[via][via] >= 0) continue;
            has_negative_ = true;
            for (int from = 0; from < size; ++from) {
                if (dist_[from][via] == missing_) continue;
                for (int to = 0; to < size; ++to)
                    if (dist_[via][to] != missing_) dist_[from][to] = -missing_;
            }
        }
    }

public:
    template<class Vertex, class Cost>
    explicit CheckedFloydWarshall(const vector<vector<pair<Vertex, Cost>>>& adjacency) {
        build(ac_graph_detail::checked_signed_adjacency(adjacency));
    }

    template<std::integral Cost>
    explicit CheckedFloydWarshall(const Graph<Cost>& graph) { build(graph); }

    int size() const { return static_cast<int>(dist_.size()); }
    bool has_negative_cycle() const { return has_negative_; }
    bool reachable(ll from, ll to) const { return lookup(from, to) != missing_; }
    bool negative(ll from, ll to) const { return lookup(from, to) == -missing_; }
    bool well_defined(ll from, ll to) const {
        const auto result = lookup(from, to);
        return result != missing_ && result != -missing_;
    }

    pair<bool, ll> distance(ll from, ll to) const {
        const auto result = lookup(from, to);
        if (result == missing_ || result == -missing_) return {false, 0};
        return {true, ac_detail::checked_ll(result, "floyd_warshall")};
    }
    vector<vector<pair<bool, ll>>> distances() const {
        vector<vector<pair<bool, ll>>> result(size());
        for (int u = 0; u < size(); ++u) {
            result[u].reserve(size());
            for (int v = 0; v < size(); ++v) result[u].push_back(distance(u, v));
        }
        return result;
    }
};

template <class Cost>
ostream& operator<<(ostream& os, const BellmanFordResult<Cost>& result) {
    os << "BellmanFordResult{dist=";
    ac_graph_detail::write_dist_vector(os, result.dist, result.inf);
    return os << ", parent=" << result.parent
              << ", parent_edge=" << result.parent_edge
              << ", negative=" << result.negative
              << ", inf=" << result.inf << '}';
}

template <class Cost>
ostream& operator<<(ostream& os, const AllPairsShortestPath<Cost>& result) {
    os << "AllPairsShortestPath{dist=";
    ac_graph_detail::write_dist_matrix(os, result.dist, result.inf);
    return os << ", inf=" << result.inf << '}';
}
#endif // kuma_gen_without_negative_paths
