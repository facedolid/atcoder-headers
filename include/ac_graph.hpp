#pragma once
// Library: https://github.com/facedolid/atcoder-headers

#include "ac.hpp"
#include <charconv>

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
    vector<edge_type> edges;  // 無向辺も入力1本につき1要素
private:
    friend class ac_graph_detail::CheckedGraphAs<Cost>;
    unordered_set<int> used_edge_ids;
    long long next_auto_edge_id = 0;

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
            next_auto_edge_id = max(next_auto_edge_id, static_cast<long long>(edges.size()));
            while (next_auto_edge_id <= numeric_limits<int>::max() &&
                   used_edge_ids.contains(static_cast<int>(next_auto_edge_id)))
                ++next_auto_edge_id;
            if (next_auto_edge_id > numeric_limits<int>::max())
                throw overflow_error("no automatic edge id available");
            id = static_cast<int>(next_auto_edge_id++);
        }
        if (!used_edge_ids.insert(id).second)
            throw invalid_argument("edge ids must be unique");
        edge_type edge{from, to, cost, id};
        edges.push_back(edge);
        adj[from].push_back(edge);
        if (!directed) adj[to].push_back(edge_type{to, from, cost, id});
        return id;
    }
    template<class Keep> Graph filtered_edges(Keep&& keep) const;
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

/// ある始点、または始点集合から各頂点までの最短距離と、選ばれた経路の復元情報を表す結果です。reachable(v) で到達を判定してから dist[v] を使い、path_to(v) で始点からの頂点列を取り出します。
template <class Dist>
struct ShortestPathResult {
    /// 始点からの最短距離。添字は頂点番号（届かない頂点もスロットがあり `inf`）。
    vector<Dist> dist;
    /// 最短路上の親。始点・到達不能は `-1`。
    vi parent;
    /// 親へ向かう辺の `id`。始点・到達不能は `-1`。
    vi parent_edge;
    /// 到達不能の番兵。既定は `numeric_limits<T>::max()/4`。`print(r)` の dist 表示では `inf` と出る。
    Dist inf{};

    /// 頂点 `v` が始点のいずれかから到達可能か判定する。
    bool reachable(int v) const { return dist[v] != inf; }

    /// `target` までの頂点列を始点から復元する。到達不能なら空を返す。
    vi path_to(int target) const {
        if (target < 0 || target >= static_cast<int>(dist.size()) ||
            !reachable(target)) return {};
        vi path;
        for (int v = target; v != -1; v = parent[v]) path.push_back(v);
        reverse(path.begin(), path.end());
        return path;
    }

    // @acf fn edge_path_to — (target) -> vi — 最短路上の辺ID列を復元

    /// `target` までの最短路に使う辺ID列を復元する。到達不能なら空を返す。
    vi edge_path_to(int target) const {
        if (target < 0 || target >= static_cast<int>(dist.size()) ||
            !reachable(target)) return {};
        vi path;
        for (int v = target; parent[v] != -1; v = parent[v]) {
            path.push_back(parent_edge[v]);
        }
        reverse(path.begin(), path.end());
        return path;
    }
};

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
    constexpr ll INF = numeric_limits<ll>::max() / 4;
    ShortestPathResult<ll> result{
        vll(graph.n, INF), vi(graph.n, -1), vi(graph.n, -1), INF};
    queue<int> que;
    for (int source : sources) {
        assert(0 <= source && source < graph.n);
        if (result.dist[source] == 0) continue;
        result.dist[source] = 0;
        que.push(source);
    }
    while (!que.empty()) {
        int v = que.front();
        que.pop();
        for (const auto& e : graph[v]) {
            if (result.dist[e.to] != INF) continue;
            result.dist[e.to] = result.dist[v] + 1;
            result.parent[e.to] = v;
            result.parent_edge[e.to] = e.id;
            que.push(e.to);
        }
    }
    return result;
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
// @acf fn grid_id — (r,c,w) -> int — グリッド座標を密頂点番号へ

/// 0-indexのグリッド座標を密な頂点番号へ変換する。
///
/// 引数 `r`: 非負の行番号。
///
/// 引数 `c`: 0..w-1の列番号。
///
/// 引数 `w`: 正の盤面幅。
///
/// 戻り値: intのr*w+c。盤面の高さや範囲は検査しません。計算結果がintに収まること。
///
/// 注意: 副作用なし。時間O(1)。
///
/// 呼び分け: 逆変換はgrid_rc。
///
/// 例: `print(grid_id(1,2,4));`
constexpr int grid_id(int r, int c, int w) {
    return r * w + c;
}

// @acf fn grid_rc — (id,w) -> pair<int,int> — 密頂点番号を (r,c) へ

/// 密な頂点番号を0-indexの行・列へ戻す。
///
/// 引数 `id`: 非負の密な頂点番号。
///
/// 引数 `w`: 正の盤面幅。0を渡してはいけません。
///
/// 戻り値: `pair<int,int>`の(id/w,id%w)。高さや上限は検査しません。
///
/// 注意: 副作用なし。時間O(1)。
///
/// 呼び分け: 順変換はgrid_id。
constexpr pair<int, int> grid_rc(int id, int w) {
    return {id / w, id % w};
}

// @acf const kGrid4 — 4近傍 (dr,dc)（上下左右）

/// 4近傍 (dr,dc)（上下左右）
inline constexpr array<pair<int, int>, 4> kGrid4 = {{
    {-1, 0},
    {1, 0},
    {0, -1},
    {0, 1},
}};

// @acf const kGrid8 — 8近傍 (dr,dc)

/// 8近傍 (dr,dc)
inline constexpr array<pair<int, int>, 8> kGrid8 = {{
    {-1, -1},
    {-1, 0},
    {-1, 1},
    {0, -1},
    {0, 1},
    {1, -1},
    {1, 0},
    {1, 1},
}};

namespace ac_graph_detail {
template <class Grid>
int grid_h(const Grid& grid) {
    assert(!grid.empty());
    return static_cast<int>(grid.size());
}

template <class Grid>
int grid_w(const Grid& grid) {
    assert(!grid.empty());
    return static_cast<int>(grid[0].size());
}

template <bool WideOffsets = false, class Result = Graph<>, class Grid, class Passable, class Dirs>
Result graph_from_grid_impl(const Grid& grid, Passable&& passable, const Dirs& dirs) {
    const int h = grid_h(grid);
    const int w = grid_w(grid);
    assert(w > 0);
    Result graph(h * w);
    using Coordinate = conditional_t<WideOffsets, ll, int>;
    for (int r = 0; r < h; ++r) {
        assert(static_cast<int>(grid[r].size()) == w);
        for (int c = 0; c < w; ++c) {
            if (!passable(grid[r][c])) continue;
            const int u = grid_id(r, c, w);
            for (const auto& [dr, dc] : dirs) {
                const Coordinate nr = r + dr;
                const Coordinate nc = c + dc;
                if (out_grid(nr, nc, h, w) || !passable(grid[nr][nc])) continue;
                const int v = grid_id(nr, nc, w);
                if (u < v) graph.add_edge(u, v);
            }
        }
    }
    return graph;
}

template <bool WideOffsets = false, class Grid, class Passable, class Dirs>
ShortestPathResult<ll> grid_bfs_impl(const Grid& grid, const vi& sources,
                                     Passable&& passable, const Dirs& dirs) {
    const int h = grid_h(grid);
    const int w = grid_w(grid);
    assert(w > 0);
    const int n = h * w;
    constexpr ll INF = numeric_limits<ll>::max() / 4;
    ShortestPathResult<ll> result{vll(n, INF), vi(n, -1), vi(n, -1), INF};
    queue<int> que;
    for (int source : sources) {
        assert(0 <= source && source < n);
        const auto [sr, sc] = grid_rc(source, w);
        assert(static_cast<int>(grid[sr].size()) == w);
        if (!passable(grid[sr][sc])) continue;
        if (result.dist[source] == 0) continue;
        result.dist[source] = 0;
        que.push(source);
    }
    while (!que.empty()) {
        const int u = que.front();
        que.pop();
        const auto [r, c] = grid_rc(u, w);
        for (const auto& [dr, dc] : dirs) {
            using Coordinate = conditional_t<WideOffsets, ll, int>;
            const Coordinate nr = r + dr;
            const Coordinate nc = c + dc;
            if (out_grid(nr, nc, h, w) || !passable(grid[nr][nc])) continue;
            const int v = grid_id(nr, nc, w);
            if (result.dist[v] != INF) continue;
            result.dist[v] = result.dist[u] + 1;
            result.parent[v] = u;
            que.push(v);
        }
    }
    return result;
}
}  // namespace ac_graph_detail

// @acf fn graph_from_grid — (盤面[, passable|wall][, dirs]) -> Graph — グリッドを密 Graph 化

/// 通行可能な隣接マスを、密な頂点番号の無向Graphへ変換する。
///
/// 引数 `grid`: 高さH>=1、幅W>=1の長方形の盤面。H*Wがintに収まること。
///
/// 引数 `passable / wall`: callableはセルを受け取り通行可否を返す。文字盤面は指定した壁文字以外が通行可。省略時は `wall = '#'（文字盤面）`。
///
/// 引数 `dirs`: (dr,dc)の移動方向列。省略時は `kGrid4（上下左右）`。
///
/// 戻り値: `Graph<ll>`。全H*Wマスが頂点となり、壁は孤立頂点。通行マス間の辺の重みは1。頂点番号はr*W+c。
///
/// 注意: 盤面を変更せずGraphを構築。passableは同じセルに複数回呼ばれ得るので安定した判定を使います。時間O(HW*方向数)、出力は頂点と辺に比例。
///
/// 呼び分け: 文字盤面はwallを省略可。一般のセル型はcallableが必要。常に無向グラフでu<vだけを追加するため、独自dirsは対称な方向列を使います。片方向移動はgrid_bfsで扱います。
template <class Passable, class Dirs = decltype(kGrid4)>
    requires invocable<Passable&, char>
Graph<> graph_from_grid(const vector<string>& grid, Passable passable,
                        const Dirs& dirs = kGrid4) {
    return ac_graph_detail::graph_from_grid_impl(grid, passable, dirs);
}

/// 通行可能な隣接マスを、密な頂点番号の無向Graphへ変換する。
///
/// 引数 `grid`: 高さH>=1、幅W>=1の長方形の盤面。H*Wがintに収まること。
///
/// 引数 `passable / wall`: callableはセルを受け取り通行可否を返す。文字盤面は指定した壁文字以外が通行可。省略時は `wall = '#'（文字盤面）`。
///
/// 引数 `dirs`: (dr,dc)の移動方向列。省略時は `kGrid4（上下左右）`。
///
/// 戻り値: `Graph<ll>`。全H*Wマスが頂点となり、壁は孤立頂点。通行マス間の辺の重みは1。頂点番号はr*W+c。
///
/// 注意: 盤面を変更せずGraphを構築。passableは同じセルに複数回呼ばれ得るので安定した判定を使います。時間O(HW*方向数)、出力は頂点と辺に比例。
///
/// 呼び分け: 文字盤面はwallを省略可。一般のセル型はcallableが必要。常に無向グラフでu<vだけを追加するため、独自dirsは対称な方向列を使います。片方向移動はgrid_bfsで扱います。
template <class Cell, class Passable, class Dirs = decltype(kGrid4)>
    requires invocable<Passable&, const Cell&>
Graph<> graph_from_grid(const vector<vector<Cell>>& grid, Passable passable,
                        const Dirs& dirs = kGrid4) {
    return ac_graph_detail::graph_from_grid_impl(grid, passable, dirs);
}

/// 通行可能な隣接マスを、密な頂点番号の無向Graphへ変換する。
///
/// 引数 `grid`: 高さH>=1、幅W>=1の長方形の盤面。H*Wがintに収まること。
///
/// 引数 `passable / wall`: callableはセルを受け取り通行可否を返す。文字盤面は指定した壁文字以外が通行可。省略時は `wall = '#'（文字盤面）`。
///
/// 引数 `dirs`: (dr,dc)の移動方向列。省略時は `kGrid4（上下左右）`。
///
/// 戻り値: `Graph<ll>`。全H*Wマスが頂点となり、壁は孤立頂点。通行マス間の辺の重みは1。頂点番号はr*W+c。
///
/// 注意: 盤面を変更せずGraphを構築。passableは同じセルに複数回呼ばれ得るので安定した判定を使います。時間O(HW*方向数)、出力は頂点と辺に比例。
///
/// 呼び分け: 文字盤面はwallを省略可。一般のセル型はcallableが必要。常に無向グラフでu<vだけを追加するため、独自dirsは対称な方向列を使います。片方向移動はgrid_bfsで扱います。
template <class Dirs = decltype(kGrid4)>
Graph<> graph_from_grid(const vector<string>& grid, char wall = '#',
                        const Dirs& dirs = kGrid4) {
    return graph_from_grid(
        grid, [wall](char cell) { return cell != wall; }, dirs);
}

// @acf fn grid_passable — (盤面[, passable|wall]) -> vb — 通行マスの密マスク（長さ H*W）

/// 盤面の通行可否を密な頂点番号のマスクにする。
///
/// 引数 `grid`: 高さH>=1、幅W>=1の長方形の盤面。H*Wがintに収まること。
///
/// 引数 `passable / wall`: callableはセルを受け取り通行可否を返す。文字盤面は指定した壁文字以外が通行可。省略時は `wall = '#'（文字盤面）`。
///
/// 戻り値: vbの長さH*W。r*W+cが通行可能ならtrue。孤立した通行マスもtrueになるので、盤面復元時に保持できます。
///
/// 注意: 盤面を変更せず各セルを1回判定。時間/出力メモリO(HW)。callbackの副作用は利用者側の責任です。
///
/// 呼び分け: 文字盤面はwallを省略可。一般のセル型はcallableを渡します。
template <class Passable>
    requires invocable<Passable&, char>
vb grid_passable(const vector<string>& grid, Passable passable) {
    const int h = ac_graph_detail::grid_h(grid);
    const int w = ac_graph_detail::grid_w(grid);
    vb ok(h * w, false);
    for (int r = 0; r < h; ++r) {
        assert(static_cast<int>(grid[r].size()) == w);
        for (int c = 0; c < w; ++c) {
            ok[grid_id(r, c, w)] = static_cast<bool>(passable(grid[r][c]));
        }
    }
    return ok;
}

/// 盤面の通行可否を密な頂点番号のマスクにする。
///
/// 引数 `grid`: 高さH>=1、幅W>=1の長方形の盤面。H*Wがintに収まること。
///
/// 引数 `passable / wall`: callableはセルを受け取り通行可否を返す。文字盤面は指定した壁文字以外が通行可。省略時は `wall = '#'（文字盤面）`。
///
/// 戻り値: vbの長さH*W。r*W+cが通行可能ならtrue。孤立した通行マスもtrueになるので、盤面復元時に保持できます。
///
/// 注意: 盤面を変更せず各セルを1回判定。時間/出力メモリO(HW)。callbackの副作用は利用者側の責任です。
///
/// 呼び分け: 文字盤面はwallを省略可。一般のセル型はcallableを渡します。
template <class Cell, class Passable>
    requires invocable<Passable&, const Cell&>
vb grid_passable(const vector<vector<Cell>>& grid, Passable passable) {
    const int h = ac_graph_detail::grid_h(grid);
    const int w = ac_graph_detail::grid_w(grid);
    vb ok(h * w, false);
    for (int r = 0; r < h; ++r) {
        assert(static_cast<int>(grid[r].size()) == w);
        for (int c = 0; c < w; ++c) {
            ok[grid_id(r, c, w)] = static_cast<bool>(passable(grid[r][c]));
        }
    }
    return ok;
}

/// 盤面の通行可否を密な頂点番号のマスクにする。
///
/// 引数 `grid`: 高さH>=1、幅W>=1の長方形の盤面。H*Wがintに収まること。
///
/// 引数 `passable / wall`: callableはセルを受け取り通行可否を返す。文字盤面は指定した壁文字以外が通行可。省略時は `wall = '#'（文字盤面）`。
///
/// 戻り値: vbの長さH*W。r*W+cが通行可能ならtrue。孤立した通行マスもtrueになるので、盤面復元時に保持できます。
///
/// 注意: 盤面を変更せず各セルを1回判定。時間/出力メモリO(HW)。callbackの副作用は利用者側の責任です。
///
/// 呼び分け: 文字盤面はwallを省略可。一般のセル型はcallableを渡します。
inline vb grid_passable(const vector<string>& grid, char wall = '#') {
    return grid_passable(grid, [wall](char cell) { return cell != wall; });
}

// @acf fn grid_from_graph — (Graph, h, w[, passable][, floor, wall]) -> vs — 密 Graph を盤面へ戻す

/// 密なグリッド頂点の通行可否を文字盤面へ戻す。
///
/// 引数 `graph`: 内部頂点番号が0..N-1のグラフ。
///
/// 引数 `h / w`: 正の高さ/幅。h*wがintに収まりgraph.nと一致。
///
/// 引数 `passable（マスク/関数版）`: 長さh*wのマスク、または頂点IDの通行可否。
///
/// 引数 `floor`: 通行マスへ書く文字。省略時は `'.'`。
///
/// 引数 `wall`: 壁マスへ書く文字。省略時は `'#'`。
///
/// 戻り値: vsのh行w列。辺そのものの配置を復元する関数ではありません。通行指定なし版は次数0を壁にするため、孤立した通行マスを失います。
///
/// 注意: Graphを変更せず文字盤面を確保。時間/出力メモリO(HW)。
///
/// 呼び分け: (graph,h,w[,mask|callable][,floor,wall])。元盤面版は(graph,board[,wall,floor])で文字引数の順序が異なり、元の非壁文字は全てfloorへ置き換えます。
template <class Cost, class Passable>
    requires invocable<Passable&, int>
vs grid_from_graph(const Graph<Cost>& graph, int h, int w, Passable passable,
                   char floor = '.', char wall = '#') {
    assert(h > 0 && w > 0);
    assert(graph.n == h * w);
    vs board(h, string(w, wall));
    for (int id = 0; id < graph.n; ++id) {
        if (!passable(id)) continue;
        const auto [r, c] = grid_rc(id, w);
        board[r][c] = floor;
    }
    return board;
}

/// 密なグリッド頂点の通行可否を文字盤面へ戻す。
///
/// 引数 `graph`: 内部頂点番号が0..N-1のグラフ。
///
/// 引数 `h / w`: 正の高さ/幅。h*wがintに収まりgraph.nと一致。
///
/// 引数 `passable（マスク/関数版）`: 長さh*wのマスク、または頂点IDの通行可否。
///
/// 引数 `floor`: 通行マスへ書く文字。省略時は `'.'`。
///
/// 引数 `wall`: 壁マスへ書く文字。省略時は `'#'`。
///
/// 戻り値: vsのh行w列。辺そのものの配置を復元する関数ではありません。通行指定なし版は次数0を壁にするため、孤立した通行マスを失います。
///
/// 注意: Graphを変更せず文字盤面を確保。時間/出力メモリO(HW)。
///
/// 呼び分け: (graph,h,w[,mask|callable][,floor,wall])。元盤面版は(graph,board[,wall,floor])で文字引数の順序が異なり、元の非壁文字は全てfloorへ置き換えます。
template <class Cost>
vs grid_from_graph(const Graph<Cost>& graph, int h, int w, const vb& passable,
                   char floor = '.', char wall = '#') {
    assert(static_cast<int>(passable.size()) == h * w);
    return grid_from_graph(
        graph, h, w, [&](int id) { return passable[id]; }, floor, wall);
}

/// 密なグリッド頂点の通行可否を文字盤面へ戻す。
///
/// 引数 `graph`: 内部頂点番号が0..N-1のグラフ。
///
/// 引数 `h / w`: 正の高さ/幅。h*wがintに収まりgraph.nと一致。
///
/// 引数 `passable（マスク/関数版）`: 長さh*wのマスク、または頂点IDの通行可否。
///
/// 引数 `floor`: 通行マスへ書く文字。省略時は `'.'`。
///
/// 引数 `wall`: 壁マスへ書く文字。省略時は `'#'`。
///
/// 戻り値: vsのh行w列。辺そのものの配置を復元する関数ではありません。通行指定なし版は次数0を壁にするため、孤立した通行マスを失います。
///
/// 注意: Graphを変更せず文字盤面を確保。時間/出力メモリO(HW)。
///
/// 呼び分け: (graph,h,w[,mask|callable][,floor,wall])。元盤面版は(graph,board[,wall,floor])で文字引数の順序が異なり、元の非壁文字は全てfloorへ置き換えます。
template <class Cost>
vs grid_from_graph(const Graph<Cost>& graph, int h, int w, char floor = '.',
                   char wall = '#') {
    // Graphだけから復元すると、次数0の通行マスは壁になる。孤立マスを含む場合はgrid_passableを渡す。
    return grid_from_graph(
        graph, h, w, [&](int id) { return !graph[id].empty(); }, floor, wall);
}

/// 密なグリッド頂点の通行可否を文字盤面へ戻す。
///
/// 引数 `graph`: 内部頂点番号が0..N-1のグラフ。
///
/// 引数 `h / w`: 正の高さ/幅。h*wがintに収まりgraph.nと一致。
///
/// 引数 `passable（マスク/関数版）`: 長さh*wのマスク、または頂点IDの通行可否。
///
/// 引数 `floor`: 通行マスへ書く文字。省略時は `'.'`。
///
/// 引数 `wall`: 壁マスへ書く文字。省略時は `'#'`。
///
/// 戻り値: vsのh行w列。辺そのものの配置を復元する関数ではありません。通行指定なし版は次数0を壁にするため、孤立した通行マスを失います。
///
/// 注意: Graphを変更せず文字盤面を確保。時間/出力メモリO(HW)。
///
/// 呼び分け: (graph,h,w[,mask|callable][,floor,wall])。元盤面版は(graph,board[,wall,floor])で文字引数の順序が異なり、元の非壁文字は全てfloorへ置き換えます。
template <class Cost>
vs grid_from_graph(const Graph<Cost>& graph, const vector<string>& board,
                   char wall = '#', char floor = '.') {
    const int h = ac_graph_detail::grid_h(board);
    const int w = ac_graph_detail::grid_w(board);
    return grid_from_graph(graph, h, w, grid_passable(board, wall), floor, wall);
}

// @acf fn grid_bfs — (盤面, 始点|sources[, passable|wall][, dirs]) -> ShortestPathResult — 盤面上の最短手数

/// 盤面上で、指定方向に通行できる最短手数を求める。
///
/// 引数 `grid`: 高さH>=1、幅W>=1の長方形の盤面。H*Wがintに収まること。
///
/// 引数 `sources / sr,sc`: 密な0-index始点ID列、または有効な0-index行・列。空/重複始点も可。
///
/// 引数 `passable / wall`: callableはセルを受け取り通行可否を返す。文字盤面は指定した壁文字以外が通行可。省略時は `wall = '#'（文字盤面）`。
///
/// 引数 `dirs`: (dr,dc)の移動方向列。省略時は `kGrid4（上下左右）`。
///
/// 戻り値: `ShortestPathResult<ll>`。distは手数、未到達はinf。path_toは密な頂点ID列。parent_edgeは全て-1で辺ID復元には使えません。壁上の始点は無視し、空始点は全マス未到達。
///
/// 注意: 盤面を変更せずqueueで探索。時間O(HW*方向数)、追加メモリO(HW)。passableは安定した判定を使います。
///
/// 呼び分け: 文字盤面はwallを省略可、一般のセル型はcallableを渡します。dirsは一方向も可。空の盤面を渡す形式はありません。
template <class Passable, class Dirs = decltype(kGrid4)>
    requires invocable<Passable&, char>
ShortestPathResult<ll> grid_bfs(const vector<string>& grid, const vi& sources,
                                Passable passable, const Dirs& dirs = kGrid4) {
    return ac_graph_detail::grid_bfs_impl(grid, sources, passable, dirs);
}

/// 盤面上で、指定方向に通行できる最短手数を求める。
///
/// 引数 `grid`: 高さH>=1、幅W>=1の長方形の盤面。H*Wがintに収まること。
///
/// 引数 `sources / sr,sc`: 密な0-index始点ID列、または有効な0-index行・列。空/重複始点も可。
///
/// 引数 `passable / wall`: callableはセルを受け取り通行可否を返す。文字盤面は指定した壁文字以外が通行可。省略時は `wall = '#'（文字盤面）`。
///
/// 引数 `dirs`: (dr,dc)の移動方向列。省略時は `kGrid4（上下左右）`。
///
/// 戻り値: `ShortestPathResult<ll>`。distは手数、未到達はinf。path_toは密な頂点ID列。parent_edgeは全て-1で辺ID復元には使えません。壁上の始点は無視し、空始点は全マス未到達。
///
/// 注意: 盤面を変更せずqueueで探索。時間O(HW*方向数)、追加メモリO(HW)。passableは安定した判定を使います。
///
/// 呼び分け: 文字盤面はwallを省略可、一般のセル型はcallableを渡します。dirsは一方向も可。空の盤面を渡す形式はありません。
template <class Passable, class Dirs = decltype(kGrid4)>
    requires invocable<Passable&, char>
ShortestPathResult<ll> grid_bfs(const vector<string>& grid, int sr, int sc,
                                Passable passable, const Dirs& dirs = kGrid4) {
    const int w = ac_graph_detail::grid_w(grid);
    return grid_bfs(grid, vi{grid_id(sr, sc, w)}, passable, dirs);
}

/// 盤面上で、指定方向に通行できる最短手数を求める。
///
/// 引数 `grid`: 高さH>=1、幅W>=1の長方形の盤面。H*Wがintに収まること。
///
/// 引数 `sources / sr,sc`: 密な0-index始点ID列、または有効な0-index行・列。空/重複始点も可。
///
/// 引数 `passable / wall`: callableはセルを受け取り通行可否を返す。文字盤面は指定した壁文字以外が通行可。省略時は `wall = '#'（文字盤面）`。
///
/// 引数 `dirs`: (dr,dc)の移動方向列。省略時は `kGrid4（上下左右）`。
///
/// 戻り値: `ShortestPathResult<ll>`。distは手数、未到達はinf。path_toは密な頂点ID列。parent_edgeは全て-1で辺ID復元には使えません。壁上の始点は無視し、空始点は全マス未到達。
///
/// 注意: 盤面を変更せずqueueで探索。時間O(HW*方向数)、追加メモリO(HW)。passableは安定した判定を使います。
///
/// 呼び分け: 文字盤面はwallを省略可、一般のセル型はcallableを渡します。dirsは一方向も可。空の盤面を渡す形式はありません。
template <class Cell, class Passable, class Dirs = decltype(kGrid4)>
    requires invocable<Passable&, const Cell&>
ShortestPathResult<ll> grid_bfs(const vector<vector<Cell>>& grid, const vi& sources,
                                Passable passable, const Dirs& dirs = kGrid4) {
    return ac_graph_detail::grid_bfs_impl(grid, sources, passable, dirs);
}

/// 盤面上で、指定方向に通行できる最短手数を求める。
///
/// 引数 `grid`: 高さH>=1、幅W>=1の長方形の盤面。H*Wがintに収まること。
///
/// 引数 `sources / sr,sc`: 密な0-index始点ID列、または有効な0-index行・列。空/重複始点も可。
///
/// 引数 `passable / wall`: callableはセルを受け取り通行可否を返す。文字盤面は指定した壁文字以外が通行可。省略時は `wall = '#'（文字盤面）`。
///
/// 引数 `dirs`: (dr,dc)の移動方向列。省略時は `kGrid4（上下左右）`。
///
/// 戻り値: `ShortestPathResult<ll>`。distは手数、未到達はinf。path_toは密な頂点ID列。parent_edgeは全て-1で辺ID復元には使えません。壁上の始点は無視し、空始点は全マス未到達。
///
/// 注意: 盤面を変更せずqueueで探索。時間O(HW*方向数)、追加メモリO(HW)。passableは安定した判定を使います。
///
/// 呼び分け: 文字盤面はwallを省略可、一般のセル型はcallableを渡します。dirsは一方向も可。空の盤面を渡す形式はありません。
template <class Cell, class Passable, class Dirs = decltype(kGrid4)>
    requires invocable<Passable&, const Cell&>
ShortestPathResult<ll> grid_bfs(const vector<vector<Cell>>& grid, int sr, int sc,
                                Passable passable, const Dirs& dirs = kGrid4) {
    const int w = ac_graph_detail::grid_w(grid);
    return grid_bfs(grid, vi{grid_id(sr, sc, w)}, passable, dirs);
}

/// 盤面上で、指定方向に通行できる最短手数を求める。
///
/// 引数 `grid`: 高さH>=1、幅W>=1の長方形の盤面。H*Wがintに収まること。
///
/// 引数 `sources / sr,sc`: 密な0-index始点ID列、または有効な0-index行・列。空/重複始点も可。
///
/// 引数 `passable / wall`: callableはセルを受け取り通行可否を返す。文字盤面は指定した壁文字以外が通行可。省略時は `wall = '#'（文字盤面）`。
///
/// 引数 `dirs`: (dr,dc)の移動方向列。省略時は `kGrid4（上下左右）`。
///
/// 戻り値: `ShortestPathResult<ll>`。distは手数、未到達はinf。path_toは密な頂点ID列。parent_edgeは全て-1で辺ID復元には使えません。壁上の始点は無視し、空始点は全マス未到達。
///
/// 注意: 盤面を変更せずqueueで探索。時間O(HW*方向数)、追加メモリO(HW)。passableは安定した判定を使います。
///
/// 呼び分け: 文字盤面はwallを省略可、一般のセル型はcallableを渡します。dirsは一方向も可。空の盤面を渡す形式はありません。
template <class Dirs = decltype(kGrid4)>
ShortestPathResult<ll> grid_bfs(const vector<string>& grid, const vi& sources,
                                char wall = '#', const Dirs& dirs = kGrid4) {
    return grid_bfs(
        grid, sources, [wall](char cell) { return cell != wall; }, dirs);
}

/// 盤面上で、指定方向に通行できる最短手数を求める。
///
/// 引数 `grid`: 高さH>=1、幅W>=1の長方形の盤面。H*Wがintに収まること。
///
/// 引数 `sources / sr,sc`: 密な0-index始点ID列、または有効な0-index行・列。空/重複始点も可。
///
/// 引数 `passable / wall`: callableはセルを受け取り通行可否を返す。文字盤面は指定した壁文字以外が通行可。省略時は `wall = '#'（文字盤面）`。
///
/// 引数 `dirs`: (dr,dc)の移動方向列。省略時は `kGrid4（上下左右）`。
///
/// 戻り値: `ShortestPathResult<ll>`。distは手数、未到達はinf。path_toは密な頂点ID列。parent_edgeは全て-1で辺ID復元には使えません。壁上の始点は無視し、空始点は全マス未到達。
///
/// 注意: 盤面を変更せずqueueで探索。時間O(HW*方向数)、追加メモリO(HW)。passableは安定した判定を使います。
///
/// 呼び分け: 文字盤面はwallを省略可、一般のセル型はcallableを渡します。dirsは一方向も可。空の盤面を渡す形式はありません。
template <class Dirs = decltype(kGrid4)>
ShortestPathResult<ll> grid_bfs(const vector<string>& grid, int sr, int sc,
                                char wall = '#', const Dirs& dirs = kGrid4) {
    return grid_bfs(
        grid, sr, sc, [wall](char cell) { return cell != wall; }, dirs);
}

/// 深さ優先探索でできた木または森と、各頂点へ入る／出る順番を保持する結果です。DFS木上の親子関係、祖先判定、根からの経路を調べるときに使います。
struct DfsResult {
    /// DFSで頂点へ入った順の頂点列。
    vi preorder;     // 行きがけ順（頂点へ入った順）
    /// DFSで頂点から出た順の頂点列。
    vi postorder;    // 帰りがけ順（頂点を出た順）
    /// DFS木の親頂点。根・未訪問は -1。
    vi parent;
    /// DFS木で親から来た辺の ID。根・未訪問は -1。
    vi parent_edge;
    /// DFS木の根からの辺数。根0、未訪問 -1。
    vi depth;
    /// 所属するDFS木の根の頂点番号。未訪問 -1。
    vi root;         // 各頂点が属するDFS木の根
    /// DFS木の番号（0-indexed）。未訪問 -1。
    vi component;    // DFS木の番号。未訪問は -1
    /// 頂点へ入ったイベントの連番。未訪問 -1。
    vi entry_time;   // 入時刻
    /// 頂点から出たイベントの連番。未訪問 -1。
    vi exit_time;    // 出時刻
    /// 探索を開始した根の頂点列。添字はDFS木の番号。
    vi roots;        // 実際に探索を開始した根

    /// 頂点 `v` がDFSで訪問済みか判定する。
    bool reachable(int v) const { return component[v] != -1; }

    /// 同じDFS木で `ancestor` が `descendant` の祖先か判定する。
    bool is_ancestor(int ancestor, int descendant) const {
        if (!reachable(ancestor) || !reachable(descendant) ||
            component[ancestor] != component[descendant]) return false;
        return entry_time[ancestor] <= entry_time[descendant] &&
               exit_time[descendant] <= exit_time[ancestor];
    }

    /// DFS木の根から `target` までの頂点列を復元する。
    vi path_to(int target) const {
        if (target < 0 || target >= static_cast<int>(parent.size()) ||
            !reachable(target)) return {};
        vi path;
        for (int v = target; v != -1; v = parent[v]) path.push_back(v);
        reverse(path.begin(), path.end());
        return path;
    }
};

namespace ac_graph_detail {
template <class Cost>
DfsResult dfs_impl(const Graph<Cost>& graph, const vi& initial_roots,
                   bool cover_all) {
    DfsResult result;
    result.parent.assign(graph.n, -1);
    result.parent_edge.assign(graph.n, -1);
    result.depth.assign(graph.n, -1);
    result.root.assign(graph.n, -1);
    result.component.assign(graph.n, -1);
    result.entry_time.assign(graph.n, -1);
    result.exit_time.assign(graph.n, -1);
    result.preorder.reserve(graph.n);
    result.postorder.reserve(graph.n);

    vi state(graph.n);  // 0=未訪問, 1=探索中, 2=完了
    int timer = 0;
    auto run_from = [&](int start) {
        assert(0 <= start && start < graph.n);
        if (state[start] != 0) return;
        const int component = static_cast<int>(result.roots.size());
        result.roots.push_back(start);
        result.depth[start] = 0;
        result.root[start] = start;
        result.component[start] = component;
        result.entry_time[start] = timer++;
        result.preorder.push_back(start);
        state[start] = 1;

        vector<pair<int, int>> stack{{start, 0}};
        while (!stack.empty()) {
            int v = stack.back().first;
            int& edge_index = stack.back().second;
            if (edge_index == static_cast<int>(graph[v].size())) {
                state[v] = 2;
                result.exit_time[v] = timer++;
                result.postorder.push_back(v);
                stack.pop_back();
                continue;
            }
            const auto& edge = graph[v][edge_index++];
            if (state[edge.to] != 0) continue;
            result.parent[edge.to] = v;
            result.parent_edge[edge.to] = edge.id;
            result.depth[edge.to] = result.depth[v] + 1;
            result.root[edge.to] = start;
            result.component[edge.to] = component;
            result.entry_time[edge.to] = timer++;
            result.preorder.push_back(edge.to);
            state[edge.to] = 1;
            stack.emplace_back(edge.to, 0);
        }
    };

    for (int start : initial_roots) run_from(start);
    if (cover_all)
        for (int start = 0; start < graph.n; ++start) run_from(start);
    return result;
}
}  // namespace ac_graph_detail

// source から到達できる部分だけを深さ優先探索する。
// @acf fn dfs — (Graph, s|sources) -> DfsResult — 到達部分の DFS（行きがけ／帰りがけ）

/// 指定始点から到達できる部分のDFS順と探索木を求める。
///
/// 引数 `graph`: 内部頂点番号が0..N-1のグラフ。
///
/// 引数 `sources / source`: 複数の0-index始点、または単一の始点。複数版は空・重複も可。
///
/// 戻り値: DfsResult。preorder/postorderは訪問順。未訪問のcomponent/depth/parent等は-1。rootsは実際に探索を開始した根だけ。複数始点の空列は何も訪問しません。
///
/// 注意: 入力を変更せず反復DFS。時間O(N+M)、追加メモリO(N)。
///
/// 呼び分け: dfs(graph,source) / dfs(graph,sources)。有向グラフのcomponentはDFS木の番号であり強連結成分ではありません。全頂点はdfs_forest。
template <class Cost>
DfsResult dfs(const Graph<Cost>& graph, int source) {
    return ac_graph_detail::dfs_impl(graph, vi{source}, false);
}

// sources を順に根候補として探索する。先の根から訪問済みなら新しい木にしない。
/// 指定始点から到達できる部分のDFS順と探索木を求める。
///
/// 引数 `graph`: 内部頂点番号が0..N-1のグラフ。
///
/// 引数 `sources / source`: 複数の0-index始点、または単一の始点。複数版は空・重複も可。
///
/// 戻り値: DfsResult。preorder/postorderは訪問順。未訪問のcomponent/depth/parent等は-1。rootsは実際に探索を開始した根だけ。複数始点の空列は何も訪問しません。
///
/// 注意: 入力を変更せず反復DFS。時間O(N+M)、追加メモリO(N)。
///
/// 呼び分け: dfs(graph,source) / dfs(graph,sources)。有向グラフのcomponentはDFS木の番号であり強連結成分ではありません。全頂点はdfs_forest。
template <class Cost>
DfsResult dfs(const Graph<Cost>& graph, const vi& sources) {
    return ac_graph_detail::dfs_impl(graph, sources, false);
}

// 非連結部分も含め、全頂点のDFS森を作る。
// @acf fn dfs_forest — (Graph) -> DfsResult — 全頂点の DFS 森

/// 全頂点を覆うDFS森の順序と探索木を求める。
///
/// 引数 `graph`: 内部頂点番号が0..N-1のグラフ。
///
/// 戻り値: DfsResult。未訪問頂点を番号の小さい順に根にして全頂点を訪問。空グラフは全配列が空。componentはDFS木番号。
///
/// 注意: 入力を変更せず反復DFS。時間O(N+M)、追加メモリO(N)。
///
/// 呼び分け: 指定始点だけならdfs。有向グラフのDFS木はSCCではありません。
template <class Cost>
DfsResult dfs_forest(const Graph<Cost>& graph) {
    return ac_graph_detail::dfs_impl(graph, {}, true);
}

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
template <class Cost>
ShortestPathResult<Cost> zero_one_bfs(
    const Graph<Cost>& graph, int source,
    Cost inf = numeric_limits<Cost>::max() / Cost{4}) {
    assert(0 <= source && source < graph.n);
    ShortestPathResult<Cost> result{
        vector<Cost>(graph.n, inf), vi(graph.n, -1), vi(graph.n, -1), inf};
    deque<int> que;
    result.dist[source] = Cost{};
    que.push_back(source);
    while (!que.empty()) {
        int v = que.front();
        que.pop_front();
        for (const auto& e : graph[v]) {
            assert((e.cost == Cost{} || e.cost == Cost{1}) &&
                   "zero_one_bfs requires costs 0 or 1");
            Cost next = result.dist[v] + e.cost;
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

/// 無向グラフを「互いに道でつながっている頂点のまとまり」へ分けた結果です。各頂点の成分番号と、各成分に属する頂点一覧を相互に参照できます。
struct ConnectedComponents {
    /// `id[v]` = 成分番号。
    vi id;
    /// `groups[i]` = 成分 i の頂点列。
    vector<vi> groups;

    /// 連結成分の個数を返す。
    int count() const { return static_cast<int>(groups.size()); }

    /// 頂点 `a` と `b` が同じ連結成分か判定する。
    bool same(int a, int b) const { return id[a] == id[b]; }
};

// @acf fn connected_components — (Graph) -> ConnectedComponents — 無向の連結成分

/// 無向グラフの連結成分を列挙する。
///
/// 引数 `graph`: 無向グラフ。内部頂点番号は0..N-1。
///
/// 戻り値: ConnectedComponents。id[v]は0-index成分番号、groupsは成分内の頂点列。0頂点はcount()=0。
///
/// 注意: 入力を変更せず探索。時間O(N+M)、追加メモリO(N)。
///
/// 呼び分け: 無向であることは自動検査しません。有向グラフでは強連結成分にstrongly_connected_componentsを使います。
template <class Cost>
ConnectedComponents connected_components(const Graph<Cost>& graph) {
    ConnectedComponents result{vi(graph.n, -1), {}};
    for (int start = 0; start < graph.n; ++start) {
        if (result.id[start] != -1) continue;
        int component = result.count();
        result.groups.push_back({});
        vector<int> stack{start};
        result.id[start] = component;
        while (!stack.empty()) {
            int v = stack.back();
            stack.pop_back();
            result.groups.back().push_back(v);
            for (const auto& e : graph[v]) {
                if (result.id[e.to] != -1) continue;
                result.id[e.to] = component;
                stack.push_back(e.to);
            }
        }
    }
    return result;
}

// @acf fn bipartite_coloring — (Graph) -> optional<vi> — 2色塗り。不可なら nullopt

/// 無向グラフを二部グラフとして2色に塗る。
///
/// 引数 `graph`: 無向グラフ。内部頂点番号は0..N-1。
///
/// 戻り値: `optional<vi>`。可能なら長さNの0/1色列、各成分の探索根は色0。奇閉路/自己ループがあればnullopt。空グラフは値を持つ空列。
///
/// 注意: 入力を変更せずBFS。時間O(N+M)、追加メモリO(N)。
///
/// 呼び分け: 無向グラフを前提とし、有向性を自動で拒否する形式ではありません。
template <class Cost>
optional<vi> bipartite_coloring(const Graph<Cost>& graph) {
    vi color(graph.n, -1);
    for (int start = 0; start < graph.n; ++start) {
        if (color[start] != -1) continue;
        queue<int> que;
        color[start] = 0;
        que.push(start);
        while (!que.empty()) {
            int v = que.front();
            que.pop();
            for (const auto& e : graph[v]) {
                if (color[e.to] == -1) {
                    color[e.to] = color[v] ^ 1;
                    que.push(e.to);
                } else if (color[e.to] == color[v]) {
                    return nullopt;
                }
            }
        }
    }
    return color;
}

// DAGなら順序、閉路があれば nullopt。有向グラフ向け。
// @acf fn topological_sort — (Graph) -> optional<vi> — 有向のトポロジカル順。閉路なら nullopt

/// 有向DAGの頂点を、各辺の始点が終点より先になる順に並べる。
///
/// 引数 `graph`: 有向グラフ。内部頂点番号は0..N-1。
///
/// 戻り値: `optional<vi>`。DAGなら全N頂点の順序、閉路ありはnullopt。空の有向グラフは値を持つ空列。辞書順最小は保証しません。
///
/// 注意: 入力を変更せず入次数とFIFO queueでKahn法。時間O(N+M)、追加メモリO(N)。
///
/// 呼び分け: 有向グラフを渡します。有向性そのものを自動検査する形式ではありません。
template <class Cost>
optional<vi> topological_sort(const Graph<Cost>& graph) {
    vi indegree(graph.n);
    for (int v = 0; v < graph.n; ++v)
        for (const auto& e : graph[v]) ++indegree[e.to];
    queue<int> que;
    for (int v = 0; v < graph.n; ++v)
        if (indegree[v] == 0) que.push(v);
    vi order;
    order.reserve(graph.n);
    while (!que.empty()) {
        int v = que.front();
        que.pop();
        order.push_back(v);
        for (const auto& e : graph[v])
            if (--indegree[e.to] == 0) que.push(e.to);
    }
    if (static_cast<int>(order.size()) != graph.n) return nullopt;
    return order;
}

// 有向DAG上の通常形ゲーム。辺のコストは無視し、終端のGrundy値を0とする。
// @acf fn grundy_dag — (Graph) -> optional<vi> — 有向DAGの各頂点のGrundy数。閉路/無向ならnullopt

/// 有向DAGで、辺を移動として各頂点のGrundy数を求める。
///
/// 引数 `graph`: 有向グラフ。内部頂点番号は0..N-1。
///
/// 戻り値: `optional<vi>`。各頂点は後続のGrundy数のmex、終端は0。閉路あり、または無向グラフならnullopt。空DAGは値を持つ空列。
///
/// 注意: 入力を変更せず逆トポロジカル順で集合のmexを計算。辺の重みは使いません。
///
/// 呼び分け: 閉路のあるゲームのGrundy数を扱う形式ではありません。
template <class Cost>
optional<vi> grundy_dag(const Graph<Cost>& graph) {
    if (!graph.directed) return nullopt;
    auto order = topological_sort(graph);
    if (!order) return nullopt;

    vi result(graph.n, 0);
    for (auto it = order->rbegin(); it != order->rend(); ++it) {
        vi next_values;
        next_values.reserve(graph[*it].size());
        for (const auto& edge : graph[*it]) next_values.push_back(result[edge.to]);
        result[*it] = mex(next_values);
    }
    return result;
}

/// 根を決めた木の親・根からの深さ・部分木の大きさ・走査順を表す前計算結果です。order を親から子へ、逆順を子から親へ処理して木DPに使います。
struct TreeInfo {
    /// 親。根は `-1`。
    vi parent;
    /// 親辺ID。
    vi parent_edge;
    /// 根からの深さ。
    vi depth;
    /// 親が子より先の走査順。
    vi order;         // 親が子より先
    /// 部分木サイズ（自分含む）。
    vi subtree_size;
};

// @acf fn tree_info — (tree[, root]) -> TreeInfo — 親・深さ・部分木サイズ・順序

/// 根付き木の親・深さ・部分木サイズ・探索順を求める。
///
/// 引数 `tree`: N>=1の無向・連結・閉路なしの木。
///
/// 引数 `root`: 0..N-1の根。省略時は `0`。
///
/// 戻り値: TreeInfo。parent[root]=-1、depth[root]=0、subtree_size[root]=N。orderは親が子より先。木の重みは深さに使いません。
///
/// 注意: 入力を変更せず反復DFS。時間/追加メモリO(N)。根の範囲はassertしますが、木かどうかは検査しません。
///
/// 呼び分け: 一般グラフの探索木はdfs。tree_infoへ渡す木の条件は必要ならis_treeで確認します。
template <class Cost>
TreeInfo tree_info(const Graph<Cost>& tree, int root = 0) {
    assert(0 <= root && root < tree.n);
    TreeInfo result{vi(tree.n, -1), vi(tree.n, -1), vi(tree.n, -1), {},
                    vi(tree.n, 1)};
    result.order.reserve(tree.n);
    vector<int> stack{root};
    result.depth[root] = 0;
    while (!stack.empty()) {
        int v = stack.back();
        stack.pop_back();
        result.order.push_back(v);
        for (const auto& e : tree[v]) {
            if (e.to == result.parent[v] || result.depth[e.to] != -1) continue;
            result.parent[e.to] = v;
            result.parent_edge[e.to] = e.id;
            result.depth[e.to] = result.depth[v] + 1;
            stack.push_back(e.to);
        }
    }
    for (auto it = result.order.rbegin(); it != result.order.rend(); ++it) {
        int v = *it;
        if (result.parent[v] != -1)
            result.subtree_size[result.parent[v]] += result.subtree_size[v];
    }
    return result;
}

/// 負の辺を含むグラフの、単一始点からの最短路計算結果です。到達不能と、到達できても負閉路の影響で最短距離が定まらない頂点を区別します。
template <class Cost>
struct BellmanFordResult {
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

namespace ac_graph_detail {
inline constexpr i128 kuma_distance_inf = i128{1} << 120;

inline Graph<i128> widen_graph_costs(const Graph<ll>& input) {
    Graph<i128> graph(input.n, input.directed);
    graph.edges.reserve(input.edges.size());
    for (const auto& edge : input.edges)
        graph.add_edge(edge.from, edge.to, edge.cost, edge.id);
    return graph;
}

template<class Item>
requires requires { typename std::tuple_size<Item>::type; } && (std::tuple_size_v<Item> == 2)
Graph<i128> checked_signed_adjacency(const vector<vector<Item>>& adjacency) {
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

template<class Exact>
struct ExactSignedPaths {
    vector<optional<Exact>> dist;
    vi parent, parent_edge;
    vb negative;
};

template<class Exact>
ExactSignedPaths<Exact> exact_bellman_ford(const Graph<double>& graph, ll source) {
    const int start = checked_distance_vertex(source, graph.n);
    for (const auto& edge : graph.edges)
        if (!std::isfinite(edge.cost)) throw invalid_argument("bellman_ford: expected finite edge weight");
    ExactSignedPaths<Exact> result{vector<optional<Exact>>(graph.n), vi(graph.n, -1), vi(graph.n, -1),
                                   vb(graph.n, false)};
    result.dist[start].emplace();
    // Snapshots limit every candidate, including the final check, to n edges.
    for (int round = 1; round < graph.n; ++round) {
        const auto previous = result.dist;
        bool changed = false;
        for (int v = 0; v < graph.n; ++v) if (previous[v])
            for (const auto& edge : graph[v]) {
                auto next = *previous[v];
                next += edge.cost;
                auto& current = result.dist[edge.to];
                if (current && !(next < *current)) continue;
                current = next;
                result.parent[edge.to] = v;
                result.parent_edge[edge.to] = edge.id;
                changed = true;
            }
        if (!changed) return result;
    }
    queue<int> pending;
    auto mark = [&](int v) {
        if (!result.negative[v]) {
            result.negative[v] = true;
            pending.push(v);
        }
    };
    for (int v = 0; v < graph.n; ++v) if (result.dist[v])
        for (const auto& edge : graph[v]) {
            auto next = *result.dist[v];
            next += edge.cost;
            if (!result.dist[edge.to] || next < *result.dist[edge.to]) mark(edge.to);
        }
    while (!pending.empty()) {
        int v = pending.front();
        pending.pop();
        for (const auto& edge : graph[v]) mark(edge.to);
    }
    return result;
}

template<class Exact>
class CheckedRealBellmanFord {
    ExactSignedPaths<Exact> paths_;
    int vertex(ll v) const { return checked_distance_vertex(v, size()); }
    bool good(int v) const { return paths_.dist[v] && !paths_.negative[v]; }

    vi path(ll target, bool edges) const {
        int v = vertex(target);
        if (!good(v)) return {};
        vi result;
        for (; v != -1; v = paths_.parent[v])
            if (!edges || paths_.parent[v] != -1)
                result.push_back(edges ? paths_.parent_edge[v] : v);
        reverse(result.begin(), result.end());
        return result;
    }
    vi links(const vi& input) const {
        vi result(size(), -1);
        for (int v = 0; v < size(); ++v)
            if (good(v)) result[v] = input[v];
        return result;
    }
public:
    explicit CheckedRealBellmanFord(const Graph<double>& graph, ll source)
        : paths_(exact_bellman_ford<Exact>(graph, source)) {}
    int size() const { return static_cast<int>(paths_.dist.size()); }
    bool reachable(ll v) const { return paths_.dist[vertex(v)].has_value(); }
    bool negative(ll v) const { return paths_.negative[vertex(v)]; }
    bool well_defined(ll v) const { return good(vertex(v)); }
    int parent(ll v) const { const int i = vertex(v); return good(i) ? paths_.parent[i] : -1; }
    int parent_edge(ll v) const { const int i = vertex(v); return good(i) ? paths_.parent_edge[i] : -1; }
    vi path_to(ll v) const { return path(v, false); }
    vi edge_path_to(ll v) const { return path(v, true); }
    pair<bool, double> distance(ll v) const {
        const int i = vertex(v);
        if (!good(i)) return {false, 0};
        return {true, paths_.dist[i]->value("bellman_ford: distance does not fit in f64")};
    }
    vector<pair<bool, double>> distances() const {
        vector<pair<bool, double>> result;
        result.reserve(size());
        for (int v = 0; v < size(); ++v) result.push_back(distance(v));
        return result;
    }
    vi parents() const { return links(paths_.parent); }
    vi parent_edges() const { return links(paths_.parent_edge); }
    vb negative_vertices() const { return paths_.negative; }
};

template<class Cost>
class CheckedShortestPathAs {
    using Wide = conditional_t<is_floating_point_v<Cost>, Cost, i128>;
    ShortestPathResult<Wide> result_;

    int vertex(ll v) const { return checked_distance_vertex(v, size()); }

public:
    explicit CheckedShortestPathAs(ShortestPathResult<Wide> result) : result_(std::move(result)) {}

    explicit CheckedShortestPathAs(ShortestPathResult<ll> result) requires is_same_v<Cost, ll>
        : result_{vector<i128>(result.dist.begin(), result.dist.end()),
                  std::move(result.parent), std::move(result.parent_edge), result.inf} {}

    int size() const { return static_cast<int>(result_.dist.size()); }
    bool reachable(ll v) const { return result_.reachable(vertex(v)); }
    vi path_to(ll v) const { return result_.path_to(vertex(v)); }
    vi edge_path_to(ll v) const { return result_.edge_path_to(vertex(v)); }
    int parent(ll v) const { return result_.parent[vertex(v)]; }
    int parent_edge(ll v) const { return result_.parent_edge[vertex(v)]; }

    pair<bool, Cost> distance(ll v) const {
        const int id = vertex(v);
        if (!result_.reachable(id)) return {false, 0};
        if constexpr (is_floating_point_v<Cost>) return {true, result_.dist[id]};
        else return {true, ac_detail::checked_ll(result_.dist[id], "shortest_path")};
    }
    vector<pair<bool, Cost>> distances() const {
        vector<pair<bool, Cost>> result;
        result.reserve(size());
        for (int v = 0; v < size(); ++v) result.push_back(distance(v));
        return result;
    }
    vi parents() const { return result_.parent; }
    vi parent_edges() const { return result_.parent_edge; }
};
using CheckedShortestPath = CheckedShortestPathAs<ll>;
}

class CheckedBellmanFord {
    BellmanFordResult<i128> result_;

    int vertex(ll value) const { return ac_graph_detail::checked_distance_vertex(value, size()); }

    CheckedBellmanFord(const Graph<i128>& graph, ll source)
        : result_(::bellman_ford(graph,
              ac_graph_detail::checked_distance_vertex(source, graph.n),
              ac_graph_detail::kuma_distance_inf)) {}

public:
    template<class Item>
    requires requires { typename std::tuple_size<Item>::type; } && (std::tuple_size_v<Item> == 2)
    explicit CheckedBellmanFord(const vector<vector<Item>>& adjacency, ll source)
        : CheckedBellmanFord(ac_graph_detail::checked_signed_adjacency(adjacency), source) {}

    explicit CheckedBellmanFord(const Graph<ll>& graph, ll source)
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
    template<class Item>
    requires requires { typename std::tuple_size<Item>::type; } && (std::tuple_size_v<Item> == 2)
    explicit CheckedFloydWarshall(const vector<vector<Item>>& adjacency) {
        build(ac_graph_detail::checked_signed_adjacency(adjacency));
    }

    explicit CheckedFloydWarshall(const Graph<ll>& graph) { build(graph); }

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

/// 有向グラフを「どの2頂点の間も互いに到達できるまとまり」へ分けた結果です。閉路のまとまりを1頂点へ縮約してDAGとして扱うときに使います。
struct StronglyConnectedComponents {
    /// 成分番号。
    vi id;
    /// 成分ごとの頂点列（トポ順）。
    vector<vi> groups;  // トポロジカル順

    /// 強連結成分の個数を返す。
    int count() const { return static_cast<int>(groups.size()); }

    /// 頂点 `a` と `b` が同じ強連結成分か判定する。
    bool same(int a, int b) const { return id[a] == id[b]; }
};

// Kosaraju 法。再帰を使わず O(V+E)。
// @acf fn strongly_connected_components — (Graph) -> SCC — 有向の強連結成分

/// 有向グラフを互いに到達できる強連結成分に分ける。
///
/// 引数 `graph`: 有向グラフ。内部頂点番号は0..N-1。
///
/// 戻り値: StronglyConnectedComponents。id[v]は成分番号、groupsは縮約DAGのトポロジカル順。異なる成分へ向かう辺は小さいIDから大きいID。0頂点はcount()=0。
///
/// 注意: 入力を変更せず反復Kosaraju法と逆グラフ。時間/追加メモリO(N+M)。
///
/// 呼び分け: 無向の連結成分はconnected_components。縮約グラフはcondensation_graph。
template <class Cost>
StronglyConnectedComponents strongly_connected_components(
    const Graph<Cost>& graph) {
    vi used(graph.n), order;
    order.reserve(graph.n);
    for (int start = 0; start < graph.n; ++start) {
        if (used[start]) continue;
        vector<pair<int, int>> stack{{start, 0}};
        used[start] = 1;
        while (!stack.empty()) {
            int v = stack.back().first;
            int& index = stack.back().second;
            if (index < static_cast<int>(graph[v].size())) {
                int to = graph[v][index++].to;
                if (!used[to]) {
                    used[to] = 1;
                    stack.emplace_back(to, 0);
                }
            } else {
                order.push_back(v);
                stack.pop_back();
            }
        }
    }

    Graph<Cost> reversed = graph.reversed();
    StronglyConnectedComponents result{vi(graph.n, -1), {}};
    for (auto it = order.rbegin(); it != order.rend(); ++it) {
        int start = *it;
        if (result.id[start] != -1) continue;
        int component = result.count();
        result.groups.push_back({});
        vector<int> stack{start};
        result.id[start] = component;
        while (!stack.empty()) {
            int v = stack.back();
            stack.pop_back();
            result.groups.back().push_back(v);
            for (const auto& e : reversed[v]) {
                if (result.id[e.to] != -1) continue;
                result.id[e.to] = component;
                stack.push_back(e.to);
            }
        }
    }
    return result;
}

// @acf fn condensation_graph — (Graph, scc) -> Graph — SCC を頂点にした DAG

/// 強連結成分を頂点とした縮約DAGを作る。
///
/// 引数 `graph`: 有向グラフ。内部頂点番号は0..N-1。
///
/// 引数 `scc`: 同じgraphから得た整合するSCC分解。
///
/// 戻り値: 有向`Graph<ll>`。成分内辺を除き、成分間の同じ向きの辺を1本へ統合。重みは1、IDは新規連番。元の重み/IDは保持しません。0成分は0頂点DAG。
///
/// 注意: 入力を変更せず成分対をsetで重複除去。SCCを自動再計算せず、分解の整合性は呼び出し側が保証します。
///
/// 呼び分け: condensation_graphは上の引数順で呼び出します。
template <class Cost>
Graph<> condensation_graph(
    const Graph<Cost>& graph, const StronglyConnectedComponents& scc) {
    Graph<> dag(scc.count(), true);
    set<pair<int, int>> added;
    for (const auto& e : graph.edges) {
        int from = scc.id[e.from], to = scc.id[e.to];
        if (from != to && added.emplace(from, to).second)
            dag.add_edge(from, to);
    }
    return dag;
}

/// 無向グラフの、取り除くと連結性が変わる辺（橋）と頂点（関節点）を保持する結果です。どこを切るとグラフが分断されるかを調べるときに使います。
struct LowLinkResult {
    /// order[v] は頂点 v のDFS訪問順。
    vi order;
    /// low[v] はDFS木の子孫と後退辺から到達できる最小の訪問順。
    vi low;
    /// 取り除くと成分数が増える橋の辺 ID（昇順）。
    vi bridges;              // 橋の edge.id
    /// 取り除くと成分数が増える関節点の頂点番号（昇順）。
    vi articulation_points;  // 関節点の頂点番号
};

// 無向グラフの橋・関節点。辺IDで親辺だけを除外するため多重辺にも対応。
// @acf fn low_link — (Graph) -> LowLinkResult — 無向の橋・関節点

/// 無向グラフの橋と関節点を求める。
///
/// 引数 `graph`: 無向グラフ。内部頂点番号は0..N-1。
///
/// 戻り値: LowLinkResult。bridgesは昇順の辺ID、articulation_pointsは昇順の頂点番号。order/lowも保持。多重辺と自己ループに対応し、空は空配列。
///
/// 注意: 入力を変更せず反復DFS。探索O(N+M)、橋の整列O(B log B)。有向入力はassert。
///
/// 呼び分け: 各入力辺のIDが一意であることが必要です。Graph.add_edgeの既定連番なら満たします。
template <class Cost>
LowLinkResult low_link(const Graph<Cost>& graph) {
    assert(!graph.directed && "low_link requires an undirected graph");
    vi order(graph.n, -1), low(graph.n), parent(graph.n, -1),
       parent_edge(graph.n, -1), children(graph.n);
    vb articulation(graph.n, false);
    vi bridges;
    int timer = 0;
    for (int root = 0; root < graph.n; ++root) {
        if (order[root] != -1) continue;
        order[root] = low[root] = timer++;
        vector<pair<int, int>> stack{{root, 0}};
        while (!stack.empty()) {
            int v = stack.back().first;
            int& index = stack.back().second;
            if (index < static_cast<int>(graph[v].size())) {
                const auto& e = graph[v][index++];
                if (e.id == parent_edge[v]) continue;
                if (order[e.to] == -1) {
                    parent[e.to] = v;
                    parent_edge[e.to] = e.id;
                    ++children[v];
                    order[e.to] = low[e.to] = timer++;
                    stack.emplace_back(e.to, 0);
                } else {
                    chmin(low[v], order[e.to]);
                }
            } else {
                stack.pop_back();
                if (parent[v] == -1) {
                    articulation[v] = children[v] >= 2;
                    continue;
                }
                int p = parent[v];
                chmin(low[p], low[v]);
                if (low[v] > order[p]) bridges.push_back(parent_edge[v]);
                if (parent[p] != -1 && low[v] >= order[p]) articulation[p] = true;
            }
        }
    }
    sort(bridges.begin(), bridges.end());
    vi points;
    for (int v = 0; v < graph.n; ++v)
        if (articulation[v]) points.push_back(v);
    return {std::move(order), std::move(low), std::move(bridges),
            std::move(points)};
}

/// 無向グラフの各連結成分を最小コストでつなぐ森と、その重み和を保持する結果です。連結なグラフなら最小全域木になります。
template <class Cost>
struct MinimumSpanningForest {
    /// 採用辺のコスト和。
    Cost cost{};
    /// 採用した辺のID。
    vi edge_ids;
    /// 森の連結成分数。
    int components = 0;

    /// グラフ全体が1本の全域木になったか判定する。
    bool is_spanning_tree() const { return components == 1; }
};

namespace ac_graph_detail {
template <class Cost, class Sum, class Finish>
MinimumSpanningForest<Cost> kruskal_edges_with_sum(int vertices, const vector<Edge<Cost>>& edges, Sum total, Finish finish) {
    vi parent(vertices, -1);
    auto leader = [&](auto&& self, int v) -> int {
        return parent[v] < 0 ? v : parent[v] = self(self, parent[v]);
    };
    auto merge = [&](int a, int b) {
        a = leader(leader, a);
        b = leader(leader, b);
        if (a == b) return false;
        if (parent[a] > parent[b]) swap(a, b);
        parent[a] += parent[b];
        parent[b] = a;
        return true;
    };

    vector<int> indices(edges.size());
    iota(indices.begin(), indices.end(), 0);
    stable_sort(indices.begin(), indices.end(), [&](int a, int b) {
        return edges[a].cost < edges[b].cost;
    });
    MinimumSpanningForest<Cost> result;
    result.components = vertices;
    for (int index : indices) {
        const auto& e = edges[index];
        if (!merge(e.from, e.to)) continue;
        total += e.cost;
        result.edge_ids.push_back(e.id);
        --result.components;
    }
    result.cost = finish(total);
    return result;
}

template<class Cost>
MinimumSpanningForest<Cost> kruskal_edges(int vertices, const vector<Edge<Cost>>& edges) {
    constexpr bool wide_sum = is_integral_v<Cost> && sizeof(Cost) <= sizeof(ll);
    using Sum = conditional_t<wide_sum, i128, Cost>;
    return kruskal_edges_with_sum(vertices, edges, Sum{}, [](Sum& total) {
        if constexpr (wide_sum) {
            if (total < i128(numeric_limits<Cost>::lowest()) || total > i128(numeric_limits<Cost>::max()))
                throw overflow_error("kruskal cost does not fit Cost");
        }
        return static_cast<Cost>(total);
    });
}

template<class Cost = ll, class ExactSum = void, class Item>
MinimumSpanningForest<Cost> checked_kruskal(ll vertices, const vector<Item>& input) {
    if (vertices < 0 || vertices > numeric_limits<int>::max())
        throw out_of_range("kruskal: invalid vertex count");
    if (input.size() > static_cast<size_t>(numeric_limits<int>::max()))
        throw length_error("kruskal: too many edges");
    vector<Edge<Cost>> edges;
    edges.reserve(input.size());
    unordered_set<int> used_ids;
    ll next_auto_id = 0;
    for (const auto& item : input) {
        const ll from = std::get<0>(item), to = std::get<1>(item);
        if (from < 0 || from >= vertices || to < 0 || to >= vertices)
            throw out_of_range("kruskal: invalid endpoint");
        Cost cost = 1;
        if constexpr (std::tuple_size_v<Item> >= 3) {
            const auto weight = std::get<2>(item);
            if constexpr (std::integral<Cost>) {
                if (weight < numeric_limits<Cost>::min() || weight > numeric_limits<Cost>::max())
                    throw out_of_range("kruskal: edge weight does not fit the element type");
            }
            cost = static_cast<Cost>(weight);
            if constexpr (std::floating_point<Cost>) {
                if (!std::isfinite(cost))
                    throw domain_error("kruskal: edge weight must be finite");
            }
        }
        ll id = static_cast<ll>(edges.size());
        if constexpr (std::tuple_size_v<Item> == 4) {
            id = std::get<3>(item);
            if (id < 0) {
                next_auto_id = std::max(next_auto_id, static_cast<ll>(edges.size()));
                while (next_auto_id <= numeric_limits<int>::max()
                       && used_ids.contains(static_cast<int>(next_auto_id)))
                    ++next_auto_id;
                if (next_auto_id > numeric_limits<int>::max())
                    throw overflow_error("kruskal: no automatic edge ID available");
                id = next_auto_id++;
            }
            if (id > numeric_limits<int>::max()) throw out_of_range("kruskal: invalid edge ID");
            if (!used_ids.insert(static_cast<int>(id)).second)
                throw invalid_argument("kruskal: edge ids must be unique");
        }
        edges.push_back({static_cast<int>(from), static_cast<int>(to), cost, static_cast<int>(id)});
    }
    if constexpr (std::is_void_v<ExactSum>) return kruskal_edges(static_cast<int>(vertices), edges);
    else return kruskal_edges_with_sum(static_cast<int>(vertices), edges, ExactSum{}, [](const ExactSum& total) {
        return total.value("kruskal: total weight does not fit in f64");
    });
}

template<class Cost, class Item>
vector<tuple<int, int, Cost>> checked_undirected_edges(const vector<vector<Item>>& adjacency, const char* operation) {
    if (adjacency.size() > static_cast<size_t>(numeric_limits<int>::max()))
        throw length_error(string(operation) + ": too many vertices");
    const int vertices = static_cast<int>(adjacency.size());
    map<tuple<int, int, Cost>, pair<size_t, size_t>> counts;
    for (int from = 0; from < vertices; ++from) {
        for (const auto& item : adjacency[from]) {
            ll to;
            Cost cost = 1;
            if constexpr (std::integral<Item>) {
                to = item;
            } else {
                to = std::get<0>(item);
                const auto weight = std::get<1>(item);
                if constexpr (std::integral<Cost>) {
                    if (weight < numeric_limits<Cost>::min() || weight > numeric_limits<Cost>::max())
                        throw out_of_range(string(operation) + ": edge weight does not fit the element type");
                }
                cost = static_cast<Cost>(weight);
                if constexpr (std::floating_point<Cost>) {
                    if (!std::isfinite(cost)) throw domain_error(string(operation) + ": edge weight must be finite");
                }
            }
            if (to < 0 || to >= vertices) throw out_of_range(string(operation) + ": invalid neighbor");
            const int target = static_cast<int>(to);
            auto& count = counts[{std::min(from, target), std::max(from, target), cost}];
            if (from <= target) ++count.first;
            else ++count.second;
        }
    }
    vector<tuple<int, int, Cost>> edges;
    const auto limit = static_cast<size_t>(numeric_limits<int>::max());
    for (const auto& [edge, count] : counts) {
        const auto [from, to, cost] = edge;
        if (from == to ? count.first % 2 != 0 : count.first != count.second)
            throw invalid_argument(string(operation) + ": undirected adjacency must be reciprocal");
        const auto copies = from == to ? count.first / 2 : count.first;
        if (copies > limit - edges.size()) throw length_error(string(operation) + ": too many edges");
        for (size_t i = 0; i < copies; ++i) edges.emplace_back(from, to, cost);
    }
    return edges;
}

template<class Cost = ll, class ExactSum = void, class Item>
MinimumSpanningForest<Cost> checked_kruskal_adjacency(const vector<vector<Item>>& adjacency) {
    auto edges = checked_undirected_edges<Cost>(adjacency, "kruskal");
    return checked_kruskal<Cost, ExactSum>(static_cast<ll>(adjacency.size()), edges);
}
}

// @acf fn kruskal — (Graph) -> MinimumSpanningForest — 無向の最小全域森

/// 無向グラフの最小全域森を求める。
///
/// 引数 `graph`: 無向グラフ。内部頂点番号は0..N-1。
///
/// 戻り値: `MinimumSpanningForest<Cost>`。costは採用辺の重み和、edge_idsは採用順、componentsは残る連結成分数。非連結でも森を返し、空はcost=0/components=0。
///
/// 注意: 入力を変更せずstable_sortとDSU。時間O(M log M)、追加メモリO(N+M)。負重み可、自己ループは採用せず、同重みは入力順。64ビット以下の整数型はi128で集計し、最終的な重み和がCostの範囲外ならoverflow_errorを送出する。それ以外の型は集計途中もCostに収まること。有向入力はassert。
///
/// 呼び分け: 全域木が得られたかはis_spanning_tree()を確認します。
template <class Cost>
MinimumSpanningForest<Cost> kruskal(const Graph<Cost>& graph) {
    assert(!graph.directed && "kruskal requires an undirected graph");
    return ac_graph_detail::kruskal_edges(graph.n, graph.edges);
}

// @acf fn LowestCommonAncestor — (tree[, root]) -> LCA — 祖先・距離のダブリング

/// 根付き木を前処理し、共通祖先と木上の距離を繰り返し求める。
///
/// 引数 `tree`: N>=1の無向・連結・閉路なしの木。
///
/// 引数 `root`: 0..N-1の根。省略時は `0`。
///
/// 戻り値: `LowestCommonAncestor<Cost>`オブジェクト。query(a,b)はLCA、kth_ancestor(v,k)はk個上（不在は-1）、distance_edges/distance_costは辺数/重み和。空木は不可。
///
/// 注意: 木を変更せず表を構築。時間/メモリO(N log N)、各クエリO(log N)。is_tree条件はassert。重み和と距離式の中間値がCostに収まること。
///
/// 呼び分け: 既定構築は未構築状態でクエリ不可。クエリ頂点は0..N-1、kは非負。型とメンバの詳細は既存のLowestCommonAncestor型ページ。
template <class Cost = ll>
struct LowestCommonAncestor {
    /// up[k][v] は 2^k 個上の祖先頂点。存在しなければ -1。
    vector<vi> up;
    /// 根からの辺数（頂点番号を添字にする）。
    vi depth;
    /// 根からの辺重み和（頂点番号を添字にする）。
    vector<Cost> root_distance;

    /// 未構築のLCAオブジェクトを作る。
    LowestCommonAncestor() = default;

    /// 木を前処理し、祖先・距離クエリを準備する。
    explicit LowestCommonAncestor(const Graph<Cost>& tree, int root = 0)
        : LowestCommonAncestor(tree, root, [](Cost& prefix, const Cost& edge) -> decltype(auto) { return prefix + edge; }) {}

    template<class EdgeCost, class Add>
    LowestCommonAncestor(const Graph<EdgeCost>& tree, int root, Add add) {
        assert(is_tree(tree));
        int log = 1;
        while ((1ULL << log) <= static_cast<unsigned int>(tree.n)) ++log;
        up.assign(log, vi(tree.n, -1));
        depth.assign(tree.n, -1);
        root_distance.assign(tree.n, Cost{});
        vector<int> stack{root};
        depth[root] = 0;
        while (!stack.empty()) {
            int v = stack.back();
            stack.pop_back();
            for (const auto& e : tree[v]) {
                if (e.to == up[0][v]) continue;
                up[0][e.to] = v;
                depth[e.to] = depth[v] + 1;
                root_distance[e.to] = add(root_distance[v], e.cost);
                stack.push_back(e.to);
            }
        }
        for (int k = 1; k < log; ++k)
            for (int v = 0; v < tree.n; ++v)
                if (up[k - 1][v] != -1) up[k][v] = up[k - 1][up[k - 1][v]];
    }

    /// 頂点 `v` の `steps` 個上の祖先を返す。存在しなければ `-1`。
    int kth_ancestor(int v, int steps) const {
        assert(0 <= v && v < static_cast<int>(depth.size()) && steps >= 0);
        for (int k = 0; k < static_cast<int>(up.size()) && v != -1; ++k)
            if ((steps >> k) & 1) v = up[k][v];
        if ((static_cast<unsigned int>(steps) >> up.size()) != 0) return -1;
        return v;
    }

    /// 頂点 `a` と `b` の最小共通祖先を返す。
    int query(int a, int b) const {
        assert(0 <= a && a < static_cast<int>(depth.size()));
        assert(0 <= b && b < static_cast<int>(depth.size()));
        if (depth[a] < depth[b]) swap(a, b);
        a = kth_ancestor(a, depth[a] - depth[b]);
        if (a == b) return a;
        for (int k = static_cast<int>(up.size()) - 1; k >= 0; --k) {
            if (up[k][a] == up[k][b]) continue;
            a = up[k][a];
            b = up[k][b];
        }
        return up[0][a];
    }

    /// `a` と `b` の木上の辺数距離を返す。
    int distance_edges(int a, int b) const {
        int ancestor = query(a, b);
        return depth[a] + depth[b] - 2 * depth[ancestor];
    }

    /// `a` と `b` の木上の辺重み和を返す。
    Cost distance_cost(int a, int b) const {
        int ancestor = query(a, b);
        return root_distance[a] + root_distance[b] - Cost{2} * root_distance[ancestor];
    }
};

/// 木の中で距離が最も大きい2頂点と、その間の経路を保持する結果です。木の直径の長さだけでなく、その頂点列も取り出したいときに使います。
template <class Cost>
struct TreeDiameterResult {
    /// 直径経路の始点（0-indexed）。未計算の既定状態は -1。
    int from = -1;
    /// 直径経路の終点（0-indexed）。未計算の既定状態は -1。
    int to = -1;
    /// `from`から`to`の辺重み和。
    Cost distance{};
    /// `from`から`to`の頂点列。両端を含む。
    vi path;
};

// 非負重み木の直径。未重み木では各辺 cost=1。
// @acf fn tree_diameter — (tree) -> TreeDiameterResult — 非負重み木の直径

/// 非負重みの無向木で、最長の単純パスを求める。
///
/// 引数 `tree`: N>=1の無向木。全辺重みが非負、経路和がCostに収まること。
///
/// 戻り値: `TreeDiameterResult<Cost>`。distanceは重み和、from/toは両端、pathは両端を含む頂点列。1頂点は距離0、path={0}。最長パスが複数なら特定の選択順は契約にしません。
///
/// 注意: 入力を変更せず木を2回走査。時間/追加メモリO(N)。木でない入力と負重みはassert。
///
/// 呼び分け: 一般グラフの最長単純路を求める形式ではありません。
template <class Cost>
TreeDiameterResult<Cost> tree_diameter(const Graph<Cost>& tree) {
    assert(is_tree(tree));
    auto farthest = [&](int source) {
        vector<Cost> distance(tree.n);
        vi parent(tree.n, -1);
        vector<int> stack{source};
        vi seen(tree.n);
        seen[source] = 1;
        while (!stack.empty()) {
            int v = stack.back();
            stack.pop_back();
            for (const auto& e : tree[v]) {
                assert(!(e.cost < Cost{}) &&
                       "tree_diameter requires non-negative costs");
                if (seen[e.to]) continue;
                seen[e.to] = 1;
                parent[e.to] = v;
                distance[e.to] = distance[v] + e.cost;
                stack.push_back(e.to);
            }
        }
        int vertex = source;
        for (int v = 0; v < tree.n; ++v)
            if (distance[vertex] < distance[v]) vertex = v;
        return tuple{vertex, std::move(distance), std::move(parent)};
    };

    auto [from, ignored_distance, ignored_parent] = farthest(0);
    auto [to, distance, parent] = farthest(from);
    vi path;
    for (int v = to; v != -1; v = parent[v]) path.push_back(v);
    reverse(path.begin(), path.end());
    return {from, to, distance[to], std::move(path)};
}

/// グラフ内の1つの閉路を、周回する頂点列と各移動に使う辺 ID で表す値です。閉路があることの証拠や、その辺を取り出すときに使います。
struct GraphCycle {
    /// 閉路上の頂点（周回順）。
    vi vertices;
    /// 各ステップの辺ID。
    vi edge_ids;
};

// 有向・無向のどちらでも、最初に見つけた閉路を辺ID付きで返す。
// vertices[i] --edge_ids[i]--> vertices[(i+1)%k] の対応。
// @acf fn find_cycle — (Graph) -> optional<GraphCycle> — 閉路を1つ復元。なければ nullopt

/// 有向または無向グラフから閉路を1つ復元する。
///
/// 引数 `graph`: 内部頂点番号が0..N-1のグラフ。
///
/// 戻り値: `optional<GraphCycle>`。閉路ありはverticesとedge_ids、なければnullopt。頂点列は開始点を末尾へ繰り返さず、辺列は最後から最初へ戻る辺を含みます。空グラフはnullopt。
///
/// 注意: 入力を変更せず反復DFS。時間O(N+M)、追加メモリO(N)。
///
/// 呼び分け: 無向版は入力辺ごとの一意なIDが必要です。多重辺2本による閉路と自己ループも検出します。
template <class Cost>
optional<GraphCycle> find_cycle(const Graph<Cost>& graph) {
    vi state(graph.n), parent(graph.n, -1), parent_edge(graph.n, -1);
    for (int start = 0; start < graph.n; ++start) {
        if (state[start] != 0) continue;
        state[start] = 1;
        vector<pair<int, int>> stack{{start, 0}};
        while (!stack.empty()) {
            int v = stack.back().first;
            int& index = stack.back().second;
            if (index == static_cast<int>(graph[v].size())) {
                state[v] = 2;
                stack.pop_back();
                continue;
            }
            const auto& e = graph[v][index++];
            if (!graph.directed && e.id == parent_edge[v]) continue;
            if (state[e.to] == 0) {
                state[e.to] = 1;
                parent[e.to] = v;
                parent_edge[e.to] = e.id;
                stack.emplace_back(e.to, 0);
                continue;
            }
            if (state[e.to] != 1) continue;

            vi vertices{v};
            while (vertices.back() != e.to)
                vertices.push_back(parent[vertices.back()]);
            reverse(vertices.begin(), vertices.end());
            vi edge_ids;
            for (int i = 1; i < static_cast<int>(vertices.size()); ++i)
                edge_ids.push_back(parent_edge[vertices[i]]);
            edge_ids.push_back(e.id);
            return GraphCycle{std::move(vertices), std::move(edge_ids)};
        }
    }
    return nullopt;
}

/// グラフの全辺をちょうど1回ずつ通る道を、通る頂点と辺 ID の順序で表す値です。一筆書きの具体的な経路を出力するときに使います。
struct EulerTrail {
    /// 通る頂点列（辺数+1）。
    vi vertices;  // 辺数+1 個（辺がなく頂点もなければ空）
    /// 通る辺IDの順。
    vi edge_ids;
};

// 全辺をちょうど1回通る路。存在しなければ nullopt。
// start=-1 は次数条件から始点を自動選択する。
// @acf fn euler_trail — (Graph[, start]) -> optional<EulerTrail> — オイラー路。不可なら nullopt

/// 全ての辺をちょうど1回ずつ通る有向/無向のオイラー路を復元する。
///
/// 引数 `graph`: 内部頂点番号が0..N-1のグラフ。
///
/// 引数 `start`: 開始頂点0..N-1、または-1で自動選択。省略時は `-1`。
///
/// 戻り値: `optional<EulerTrail>`。成立ならvertices（M+1個）とedge_ids（M個）、次数条件/辺の接続/開始点が不適合ならnullopt。N>0,M=0は1頂点だけ。N=0で自動開始は値を持つ空列。
///
/// 注意: 元の辺は削除せず使用状態のコピーでHierholzer法。ハッシュ操作を含む期待時間O(N+M)、追加メモリO(N+M)。各入力辺IDは一意（assert）。
///
/// 呼び分け: 孤立頂点はあっても可。開始点自動は奇数次数/出入次数差を満たす頂点を優先し、全辺を通れない場合はnullopt。
template <class Cost>
optional<EulerTrail> euler_trail(const Graph<Cost>& graph, int start = -1) {
    if (graph.n == 0) {
        if (start != -1) return nullopt;
        return EulerTrail{};
    }
    if (start < -1 || start >= graph.n) return nullopt;

    if (graph.directed) {
        vi indegree(graph.n), outdegree(graph.n);
        for (const auto& e : graph.edges) {
            ++outdegree[e.from];
            ++indegree[e.to];
        }
        int required_start = -1, required_end = -1;
        for (int v = 0; v < graph.n; ++v) {
            int difference = outdegree[v] - indegree[v];
            if (difference == 1) {
                if (required_start != -1) return nullopt;
                required_start = v;
            } else if (difference == -1) {
                if (required_end != -1) return nullopt;
                required_end = v;
            } else if (difference != 0) {
                return nullopt;
            }
        }
        if ((required_start == -1) != (required_end == -1)) return nullopt;
        if (start == -1) {
            start = required_start;
            if (start == -1)
                for (int v = 0; v < graph.n && start == -1; ++v)
                    if (outdegree[v] > 0) start = v;
        } else if (required_start != -1 && start != required_start) {
            return nullopt;
        } else if (!graph.edges.empty() && outdegree[start] == 0) {
            return nullopt;
        }
    } else {
        vi odd;
        for (int v = 0; v < graph.n; ++v)
            if (graph[v].size() % 2 == 1) odd.push_back(v);
        if (odd.size() != 0 && odd.size() != 2) return nullopt;
        if (start == -1) {
            if (odd.size() == 2) start = odd[0];
            else
                for (int v = 0; v < graph.n && start == -1; ++v)
                    if (!graph[v].empty()) start = v;
        } else if (odd.size() == 2 && start != odd[0] && start != odd[1]) {
            return nullopt;
        } else if (!graph.edges.empty() && graph[start].empty()) {
            return nullopt;
        }
    }
    if (start == -1) start = 0;

    unordered_map<int, int> edge_index;
    edge_index.reserve(graph.edges.size() * 2 + 1);
    for (int i = 0; i < static_cast<int>(graph.edges.size()); ++i) {
        bool inserted = edge_index.emplace(graph.edges[i].id, i).second;
        assert(inserted && "edge ids must be unique");
    }
    vb used(graph.edges.size());
    vi next_index(graph.n), vertex_stack{start}, edge_stack;
    EulerTrail result;
    while (!vertex_stack.empty()) {
        int v = vertex_stack.back();
        while (next_index[v] < static_cast<int>(graph[v].size()) &&
               used[edge_index.at(graph[v][next_index[v]].id)])
            ++next_index[v];
        if (next_index[v] == static_cast<int>(graph[v].size())) {
            result.vertices.push_back(v);
            vertex_stack.pop_back();
            if (!edge_stack.empty()) {
                result.edge_ids.push_back(edge_stack.back());
                edge_stack.pop_back();
            }
            continue;
        }
        const auto& e = graph[v][next_index[v]++];
        int index = edge_index.at(e.id);
        if (used[index]) continue;
        used[index] = true;
        vertex_stack.push_back(e.to);
        edge_stack.push_back(e.id);
    }
    if (result.edge_ids.size() != graph.edges.size()) return nullopt;
    reverse(result.vertices.begin(), result.vertices.end());
    reverse(result.edge_ids.begin(), result.edge_ids.end());
    return result;
}

/// 各頂点から次の頂点が1つだけ決まるグラフを、周期部分とそこへ流れ込む部分に分解した結果です。どの周期へ何回の遷移で入るかをまとめて調べるときに使います。
struct FunctionalGraphInfo {
    /// 属するサイクル番号。
    vi cycle_id;
    /// サイクルまでの距離（上は0）。
    vi distance_to_cycle;
    /// 初めて乗るサイクル頂点。
    vi cycle_entry;
    /// 各サイクルの頂点列。
    vector<vi> cycles;
};

// @acf fn functional_graph_info — (next) -> FunctionalGraphInfo — 出次数1のサイクル構造

/// 出次数1のグラフを、サイクルとそこへ入る経路に分解する。
///
/// 引数 `next`: next[v]が0..N-1の遷移先。各頂点から必ず1本出る。
///
/// 戻り値: FunctionalGraphInfo。cycle_idは到達するサイクル番号、distance_to_cycleは入るまでの遷移数、cycle_entryは最初のサイクル頂点、cyclesは遷移順のサイクル列。空入力は全て空。
///
/// 注意: 入力を変更せず入次数0を除去後に逆伝播。時間/追加メモリO(N)。遷移先の範囲はassert。
///
/// 呼び分け: 1始点だけの周期分解はfunctional_graph_orbit。
inline FunctionalGraphInfo functional_graph_info(const vi& next) {
    const int n = static_cast<int>(next.size());
    vi indegree(n), cycle_id(n, -1), distance(n, -1), entry(n, -1), order;
    for (int v = 0; v < n; ++v) {
        assert(0 <= next[v] && next[v] < n);
        ++indegree[next[v]];
    }
    queue<int> que;
    for (int v = 0; v < n; ++v)
        if (indegree[v] == 0) que.push(v);
    while (!que.empty()) {
        int v = que.front();
        que.pop();
        order.push_back(v);
        if (--indegree[next[v]] == 0) que.push(next[v]);
    }

    vector<vi> cycles;
    for (int start = 0; start < n; ++start) {
        if (indegree[start] == 0 || cycle_id[start] != -1) continue;
        int id = static_cast<int>(cycles.size());
        cycles.push_back({});
        int v = start;
        do {
            cycle_id[v] = id;
            distance[v] = 0;
            entry[v] = v;
            cycles.back().push_back(v);
            v = next[v];
        } while (v != start);
    }
    for (auto it = order.rbegin(); it != order.rend(); ++it) {
        int v = *it, to = next[v];
        cycle_id[v] = cycle_id[to];
        distance[v] = distance[to] + 1;
        entry[v] = entry[to];
    }
    return {std::move(cycle_id), std::move(distance), std::move(entry),
            std::move(cycles)};
}

/// 1つの始点からの遷移列を、最初の一度だけ通る部分と繰り返す周期部分に分けた結果です。大きい回数の遷移先を、周期の余りで求めるときに使います。
struct FunctionalGraphOrbit {
    /// 再訪する頂点を除いた始点からの頂点列。
    vi route;
    /// `route` のサイクル開始位置。始点からサイクルまでの距離。
    int cycle_begin = 0;
    /// サイクルの長さ。
    int cycle_length = 0;

    /// `start` から `steps` 回遷移した頂点を返す。
    int at(ull steps) const {
        assert(!route.empty());
        if (steps < static_cast<ull>(cycle_begin))
            return route[static_cast<int>(steps)];
        const ull offset =
            (steps - static_cast<ull>(cycle_begin)) %
            static_cast<ull>(cycle_length);
        return route[cycle_begin + static_cast<int>(offset)];
    }
};

// @acf fn functional_graph_orbit — (next, start) -> FunctionalGraphOrbit — 1始点の軌跡を周期分解

/// 1つの始点からの遷移を、前半の非周期部分と周期に分ける。
///
/// 引数 `next`: next[v]が0..N-1の遷移先。各頂点から必ず1本出る。
///
/// 引数 `start`: N>=1、0..N-1の始点。
///
/// 戻り値: FunctionalGraphOrbit。routeは最初の重複直前までの頂点列、cycle_beginは周期開始の配列位置、cycle_lengthは正の周期長。at(k)はk回後の頂点でk=0は始点。
///
/// 注意: 入力を変更せず初訪問位置を記録。前処理の時間/追加メモリO(N)、at(k)はO(1)。空入力と範囲外遷移はassert。
///
/// 呼び分け: 全頂点の構造はfunctional_graph_info、複数始点からの遷移クエリはFunctionalGraphDoubling。
inline FunctionalGraphOrbit functional_graph_orbit(const vi& next, int start) {
    const int n = static_cast<int>(next.size());
    assert(n > 0 && 0 <= start && start < n);
    for (int to : next) assert(0 <= to && to < n);

    vi first_seen(n, -1), route;
    route.reserve(n);
    int vertex = start;
    while (first_seen[vertex] == -1) {
        first_seen[vertex] = static_cast<int>(route.size());
        route.push_back(vertex);
        vertex = next[vertex];
    }
    const int cycle_begin = first_seen[vertex];
    const int cycle_length = static_cast<int>(route.size()) - cycle_begin;
    return {std::move(route), cycle_begin, cycle_length};
}

// @acf fn FunctionalGraphDoubling — (next[, bits]) -> doubling — K 回遷移のダブリング

/// 出次数1のグラフを前処理し、任意始点からK回後の頂点を求める。
///
/// 引数 `next`: next[v]が0..N-1の遷移先。各頂点から必ず1本出る。
///
/// 引数 `bits`: 前処理する段数1..64。省略時は `60`。
///
/// 戻り値: FunctionalGraphDoublingオブジェクト。jump(v,steps)はsteps回後の頂点。bits<64ではsteps<2^bitsが必要、64ならull全域。空のnextの表は作れますが、有効なクエリ頂点はありません。
///
/// 注意: nextを変更せずbits*Nの表を構築。時間/メモリO(bits*N)、jumpはO(bits)。bits・遷移先・クエリ範囲はassert。
///
/// 呼び分け: 既定構築は未構築でjump不可。1始点の周期だけならfunctional_graph_orbit。
struct FunctionalGraphDoubling {
    vector<vi> jump_table;

    /// 未構築のダブリング表を作る。
    FunctionalGraphDoubling() = default;

    /// `next[v]` を `bits` 段前処理し、最大 `2^bits-1` 回の遷移に備える。
    explicit FunctionalGraphDoubling(const vi& next, int bits = 60) {
        assert(1 <= bits && bits <= 64);
        jump_table.assign(bits, vi(next.size()));
        jump_table[0] = next;
        for (int v : next) assert(0 <= v && v < static_cast<int>(next.size()));
        for (int k = 1; k < bits; ++k)
            for (int v = 0; v < static_cast<int>(next.size()); ++v)
                jump_table[k][v] = jump_table[k - 1][jump_table[k - 1][v]];
    }

    /// 頂点 `v` から `steps` 回遷移した頂点を返す。
    int jump(int v, ull steps) const {
        assert(!jump_table.empty());
        assert(0 <= v && v < static_cast<int>(jump_table[0].size()));
        if (jump_table.size() < 64)
            assert((steps >> jump_table.size()) == 0 &&
                   "steps does not fit the prepared doubling table");
        for (int k = 0; k < static_cast<int>(jump_table.size()); ++k)
            if ((steps >> k) & 1ULL) v = jump_table[k][v];
        return v;
    }
};

namespace ac_graph_detail {
template<class T>
decltype(auto) checked_functional_next(const vector<T>& next) {
    if (next.size() > static_cast<size_t>(numeric_limits<int>::max()))
        throw length_error("functional_graph: too many vertices");
    for (const auto to : next)
        if (to < 0 || to >= static_cast<ll>(next.size()))
            throw out_of_range("functional_graph: invalid destination");
    if constexpr (std::same_as<T, int>) return (next);
    else return vi(next.begin(), next.end());
}
}

class CheckedFunctionalGraphDoubling {
    FunctionalGraphDoubling graph_;

    static int checked_bits(ll bits) {
        if (bits < 1 || bits > 64) throw out_of_range("functional_graph_doubling: bits must be in [1, 64]");
        return static_cast<int>(bits);
    }

public:
    CheckedFunctionalGraphDoubling() = default;

    template<class T>
    explicit CheckedFunctionalGraphDoubling(const vector<T>& next, ll bits = 60)
        : graph_(ac_graph_detail::checked_functional_next(next), checked_bits(bits)) {}

    int size() const { return graph_.jump_table.empty() ? 0 : static_cast<int>(graph_.jump_table[0].size()); }
    int bits() const { return static_cast<int>(graph_.jump_table.size()); }
    vector<vi> jump_table() const { return graph_.jump_table; }

    int jump(ll vertex, ll steps) const {
        if (vertex < 0 || vertex >= size()) throw out_of_range("functional_graph_doubling: invalid vertex");
        if (steps < 0 || (bits() < 64 && (static_cast<ull>(steps) >> bits()) != 0))
            throw out_of_range("functional_graph_doubling: steps do not fit in the table");
        return graph_.jump(static_cast<int>(vertex), static_cast<ull>(steps));
    }
};

namespace ac_graph_detail {
template<class T>
FunctionalGraphOrbit checked_functional_orbit(const vector<T>& next, ll start) {
    const auto& converted = checked_functional_next(next);
    if (start < 0 || start >= static_cast<ll>(converted.size()))
        throw out_of_range("functional_graph_orbit: invalid start vertex");
    return ::functional_graph_orbit(converted, static_cast<int>(start));
}

inline int checked_functional_orbit_at(const FunctionalGraphOrbit& orbit, ll steps) {
    if (steps < 0) throw out_of_range("functional_graph_orbit: negative steps");
    if (orbit.route.empty()) throw invalid_argument("functional_graph_orbit: uninitialized orbit");
    return orbit.at(static_cast<ull>(steps));
}
}

// ---------------------------------------------------------------------------
// print / pr / cerr / ostringstream support for every public graph type.
// write_graph is the judge-input-like edge format; these operators are a
// descriptive representation intended for inspection and debugging.
// ---------------------------------------------------------------------------

template <class Cost>
ostream& operator<<(ostream& os, const Edge<Cost>& edge) {
    return os << "Edge{from=" << edge.from << ", to=" << edge.to
              << ", cost=" << edge.cost << ", id=" << edge.id << '}';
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

inline ostream& operator<<(ostream& os, const DfsResult& result) {
    return os << "DfsResult{preorder=" << result.preorder
              << ", postorder=" << result.postorder
              << ", parent=" << result.parent
              << ", parent_edge=" << result.parent_edge
              << ", depth=" << result.depth
              << ", root=" << result.root
              << ", component=" << result.component
              << ", entry_time=" << result.entry_time
              << ", exit_time=" << result.exit_time
              << ", roots=" << result.roots << '}';
}

inline ostream& operator<<(ostream& os, const ConnectedComponents& result) {
    return os << "ConnectedComponents{id=" << result.id
              << ", groups=" << result.groups << '}';
}

inline ostream& operator<<(ostream& os, const TreeInfo& result) {
    return os << "TreeInfo{parent=" << result.parent
              << ", parent_edge=" << result.parent_edge
              << ", depth=" << result.depth
              << ", order=" << result.order
              << ", subtree_size=" << result.subtree_size << '}';
}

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

inline ostream& operator<<(ostream& os,
                           const StronglyConnectedComponents& result) {
    return os << "StronglyConnectedComponents{id=" << result.id
              << ", groups=" << result.groups << '}';
}

inline ostream& operator<<(ostream& os, const LowLinkResult& result) {
    return os << "LowLinkResult{order=" << result.order
              << ", low=" << result.low
              << ", bridges=" << result.bridges
              << ", articulation_points=" << result.articulation_points << '}';
}

template <class Cost>
ostream& operator<<(ostream& os, const MinimumSpanningForest<Cost>& result) {
    return os << "MinimumSpanningForest{cost=" << result.cost
              << ", edge_ids=" << result.edge_ids
              << ", components=" << result.components << '}';
}

template <class Cost>
ostream& operator<<(ostream& os, const LowestCommonAncestor<Cost>& result) {
    return os << "LowestCommonAncestor{up=" << result.up
              << ", depth=" << result.depth
              << ", root_distance=" << result.root_distance << '}';
}

template <class Cost>
ostream& operator<<(ostream& os, const TreeDiameterResult<Cost>& result) {
    return os << "TreeDiameterResult{from=" << result.from
              << ", to=" << result.to
              << ", distance=" << result.distance
              << ", path=" << result.path << '}';
}

inline ostream& operator<<(ostream& os, const GraphCycle& result) {
    return os << "GraphCycle{vertices=" << result.vertices
              << ", edge_ids=" << result.edge_ids << '}';
}

inline ostream& operator<<(ostream& os, const EulerTrail& result) {
    return os << "EulerTrail{vertices=" << result.vertices
              << ", edge_ids=" << result.edge_ids << '}';
}

inline ostream& operator<<(ostream& os, const FunctionalGraphInfo& result) {
    return os << "FunctionalGraphInfo{cycle_id=" << result.cycle_id
              << ", distance_to_cycle=" << result.distance_to_cycle
              << ", cycle_entry=" << result.cycle_entry
              << ", cycles=" << result.cycles << '}';
}

inline ostream& operator<<(ostream& os, const FunctionalGraphOrbit& result) {
    return os << "FunctionalGraphOrbit{route=" << result.route
              << ", cycle_begin=" << result.cycle_begin
              << ", cycle_length=" << result.cycle_length << '}';
}

inline ostream& operator<<(ostream& os, const FunctionalGraphDoubling& result) {
    return os << "FunctionalGraphDoubling{jump_table=" << result.jump_table << '}';
}

#if defined(LOCAL) && defined(AC_VISUAL_HPP)
namespace ac_graph_detail {
template <class Cost>
void graphical_render_graph(const Graph<Cost>& graph, int width, int height,
                            ostream& os) {
    using namespace debug::graphical;
    Canvas canvas(max(width, 16), max(height, 8));
    const int n = graph.n;
    vector<pair<long double, long double>> position(n);
    if (n == 1) {
        position[0] = {0, 0};
    } else {
        for (int v = 0; v < n; ++v) {
            const long double angle = PI / 2 - 2 * PI * v / max(1, n);
            position[v] = {cosl(angle), sinl(angle)};
        }
    }
    canvas.expand(-1.35L, -1.35L);
    canvas.expand(1.35L, 1.35L);
    canvas.pad_bounds();

    map<pair<int, int>, int> parallel_count, parallel_seen;
    for (const auto& e : graph.edges)
        ++parallel_count[minmax(e.from, e.to)];

    auto point_on_curve = [](long double x0, long double y0,
                             long double cx, long double cy,
                             long double x1, long double y1, long double t) {
        const long double s = 1 - t;
        return pair{s * s * x0 + 2 * s * t * cx + t * t * x1,
                    s * s * y0 + 2 * s * t * cy + t * t * y1};
    };
    auto draw_curve = [&](const Edge<Cost>& e, int color) {
        auto [x0, y0] = position[e.from];
        auto [x1, y1] = position[e.to];
        if (e.from == e.to) {
            const long double center_x = x0 * 1.12L;
            const long double center_y = y0 * 1.12L;
            const long double radius = 0.16L;
            long double previous_x = center_x + radius, previous_y = center_y;
            for (int step = 1; step <= 32; ++step) {
                const long double angle = 2 * PI * step / 32;
                const long double x = center_x + radius * cosl(angle);
                const long double y = center_y + radius * sinl(angle);
                canvas.draw_segment(previous_x, previous_y, x, y, color);
                previous_x = x;
                previous_y = y;
            }
            return;
        }

        const auto key = minmax(e.from, e.to);
        const int index = parallel_seen[key]++;
        const int total = parallel_count[key];
        const long double dx = x1 - x0, dy = y1 - y0;
        const long double length = max(1e-18L, hypotl(dx, dy));
        const long double offset =
            (index - static_cast<long double>(total - 1) / 2) * 0.18L;
        const long double cx = (x0 + x1) / 2 - dy / length * offset;
        const long double cy = (y0 + y1) / 2 + dx / length * offset;
        auto previous = pair{x0, y0};
        for (int step = 1; step <= 40; ++step) {
            auto current = point_on_curve(x0, y0, cx, cy, x1, y1,
                                          static_cast<long double>(step) / 40);
            canvas.draw_segment(previous.first, previous.second,
                                current.first, current.second, color);
            previous = current;
        }
        if (graph.directed) {
            const long double t = 0.82L;
            auto tip = point_on_curve(x0, y0, cx, cy, x1, y1, t);
            const long double s = 1 - t;
            long double tx = 2 * s * (cx - x0) + 2 * t * (x1 - cx);
            long double ty = 2 * s * (cy - y0) + 2 * t * (y1 - cy);
            const long double norm = max(1e-18L, hypotl(tx, ty));
            tx /= norm;
            ty /= norm;
            const long double size = 0.12L;
            canvas.draw_segment(tip.first, tip.second,
                                tip.first - tx * size - ty * size * 0.55L,
                                tip.second - ty * size + tx * size * 0.55L, color);
            canvas.draw_segment(tip.first, tip.second,
                                tip.first - tx * size + ty * size * 0.55L,
                                tip.second - ty * size - tx * size * 0.55L, color);
        }
    };

    for (int i = 0; i < static_cast<int>(graph.edges.size()); ++i)
        draw_curve(graph.edges[i], i);
    for (int v = 0; v < n; ++v)
        canvas.plot_point(position[v].first, position[v].second, v);
    const int drawn_vertex_label_limit = min(n, 24);
    for (int v = 0; v < drawn_vertex_label_limit; ++v) {
        auto [col, row] = canvas.to_cell(position[v].first, position[v].second);
        const string label = to_string(v);
        const int label_col = position[v].first < -0.15L
                                  ? col - static_cast<int>(label.size())
                                  : col + 1;
        canvas.draw_overlay_text(label_col, row, label);
    }

    const char* connector = graph.directed ? " -> " : " -- ";
    const char* cost_name = [] {
        if constexpr (is_same_v<Cost, int>) return "int";
        else if constexpr (is_same_v<Cost, ll>) return "ll";
        else if constexpr (is_same_v<Cost, double>) return "double";
        else if constexpr (is_same_v<Cost, long double>) return "long double";
        else return "custom";
    }();
    os << kDim << "  graphical_print  Graph<" << cost_name << ">  "
       << (graph.directed ? "directed" : "undirected") << "  V=" << graph.n
       << " E=" << graph.edges.size() << "  index=0-based" << kReset << '\n';
    os << paint_axis("╭");
    for (int col = 0; col < canvas.width; ++col) os << paint_axis("─");
    os << paint_axis("╮") << '\n';
    for (int row = 0; row < canvas.height; ++row) {
        os << paint_axis("│");
        for (int col = 0; col < canvas.width; ++col)
            os << canvas.render_cell(canvas.grid[row][col]);
        os << paint_axis("│") << '\n';
    }
    os << paint_axis("╰");
    for (int col = 0; col < canvas.width; ++col) os << paint_axis("─");
    os << paint_axis("╯") << '\n';

    os << kDim << "  vertices (0-based)" << kReset << '\n';
    const int vertex_limit = min(n, 24);
    for (int v = 0; v < vertex_limit; ++v) {
        const char* color = kColors[static_cast<size_t>(v) %
                                    (sizeof(kColors) / sizeof(kColors[0]))];
        os << "  " << paint(color, "●") << " " << v
           << "  out=" << graph[v].size();
        if (graph.directed) {
            int indegree = 0;
            for (const auto& e : graph.edges) indegree += e.to == v;
            os << " in=" << indegree;
        }
        os << '\n';
    }
    if (n > vertex_limit) os << kDim << "  ... " << n - vertex_limit << " more" << kReset << '\n';

    os << kDim << "  edges" << kReset << '\n';
    const int edge_limit = min(static_cast<int>(graph.edges.size()), 32);
    for (int i = 0; i < edge_limit; ++i) {
        const auto& e = graph.edges[i];
        const char* color = kColors[static_cast<size_t>(i) %
                                    (sizeof(kColors) / sizeof(kColors[0]))];
        os << "  " << paint(color, "─") << " #" << e.id << "  " << e.from
           << connector << e.to << "  cost=" << e.cost << '\n';
    }
    if (static_cast<int>(graph.edges.size()) > edge_limit)
        os << kDim << "  ... " << graph.edges.size() - edge_limit << " more" << kReset << '\n';
    os.flush();
}
}  // namespace ac_graph_detail

template <class Cost>
void graphical_print(const Graph<Cost>& graph) {
    ac_graph_detail::graphical_render_graph(
        graph, debug::graphical::kDefaultWidth, debug::graphical::kDefaultHeight, cerr);
}

template <class Cost>
void graphical_print(int width, int height, const Graph<Cost>& graph) {
    ac_graph_detail::graphical_render_graph(graph, width, height, cerr);
}
#endif

namespace ac {

/// 標準入力から未重み辺 m 本を読み、0 始まりの端点の組を入力順に返す。
/// index_base は 1（既定）または 0。逆向きの辺は追加せず、重複・自己ループを保持する。
/// 頂点数は受け取らず、隣接リストも作らない。m=0 では標準入力を消費しない。
/// 端点は変換後に 0..INT_MAX。整数は std::cin の通常の書式で 2m 個読む。
/// 不正な辺数・起点は invalid_argument、容量超過は length_error、
/// 変換後の範囲外は out_of_range、読み取り失敗は runtime_error。
inline vector<pii> read_edges(ll m, ll index_base = 1) {
    if (m < 0 || (index_base != 0 && index_base != 1))
        throw std::invalid_argument("read_edges: invalid count or index base");

    vector<pii> edges;
    if (std::cmp_greater(m, edges.max_size()))
        throw std::length_error("read_edges: edge count too large");
    edges.reserve(static_cast<size_t>(m));
    const auto normalize = [index_base](ll endpoint) {
        // Reject negative input before subtraction, then check narrowing.
        if (endpoint < index_base || endpoint - index_base > std::numeric_limits<int>::max())
            throw std::out_of_range("read_edges: endpoint outside int range after normalization");
        return static_cast<int>(endpoint - index_base);
    };
    for (ll i = 0; i < m; ++i) {
        ll from, to;
        if (!(std::cin >> from >> to))
            throw std::runtime_error("read_edges: expected two integer endpoints");
        edges.emplace_back(normalize(from), normalize(to));
    }
    return edges;
}

}  // namespace ac

/// Heavy-light decomposition of a nonempty undirected tree.
/// Subtrees are contiguous; paths are ordered half-open intervals.
/// Build O(N) time and space, path/lca O(log N), position/subtree O(1).
class HeavyLightDecomposition {
public:
    /// Read [l, r) in descending index order when reversed is true.
    struct Segment {
        int l;
        int r;
        bool reversed;
    };

private:
    vi parent_, depth_, size_, head_, position_, vertex_;

    void check_vertex(int v) const {
        if (v < 0 || std::cmp_greater_equal(v, parent_.size()))
            throw std::out_of_range("HeavyLightDecomposition: vertex out of range");
    }

public:
    /// Edge weights are ignored. The tree is not retained.
    template <class Cost>
    explicit HeavyLightDecomposition(const Graph<Cost>& tree, int root = 0) {
        const int n = tree.n;
        if (n < 1 || tree.directed || std::cmp_not_equal(tree.adj.size(), n) ||
            std::cmp_not_equal(tree.edges.size(), n - 1))
            throw std::invalid_argument("HeavyLightDecomposition: expected a nonempty undirected tree");
        if (root < 0 || root >= n)
            throw std::out_of_range("HeavyLightDecomposition: root out of range");

        parent_.assign(n, -1);
        depth_.assign(n, -1);
        size_.assign(n, 1);
        head_.resize(n);
        position_.resize(n);
        vertex_.reserve(n);
        vi order{root}, heavy(n, -1);
        order.reserve(n);
        depth_[root] = 0;
        for (std::size_t i = 0; i < order.size(); ++i) {
            const int v = order[i];
            bool saw_parent = false;
            for (const auto& e : tree[v]) {
                const int u = e.to;
                if (v != root && u == parent_[v] && !saw_parent) {
                    saw_parent = true;
                    continue;
                }
                if (u < 0 || u >= n || depth_[u] >= 0)
                    throw std::invalid_argument("HeavyLightDecomposition: invalid tree edges");
                parent_[u] = v;
                depth_[u] = depth_[v] + 1;
                order.push_back(u);
            }
            if (v != root && !saw_parent)
                throw std::invalid_argument("HeavyLightDecomposition: missing reverse edge");
        }
        if (std::cmp_not_equal(order.size(), n))
            throw std::invalid_argument("HeavyLightDecomposition: disconnected tree");
        for (auto it = order.rbegin(); it != order.rend(); ++it) {
            const int v = *it, p = parent_[v];
            if (p < 0) continue;
            size_[p] += size_[v];
            if (heavy[p] < 0 || size_[heavy[p]] < size_[v]) heavy[p] = v;
        }

        vi pending{root};
        while (!pending.empty()) {
            const int top = pending.back();
            pending.pop_back();
            for (int v = top; v != -1; v = heavy[v]) {
                head_[v] = top;
                position_[v] = static_cast<int>(vertex_.size());
                vertex_.push_back(v);
                for (const auto& e : tree[v])
                    if (parent_[e.to] == v && e.to != heavy[v]) pending.push_back(e.to);
            }
        }
    }

    int position(int v) const {
        check_vertex(v);
        return position_[v];
    }

    int vertex_at(int i) const {
        if (i < 0 || std::cmp_greater_equal(i, vertex_.size()))
            throw std::out_of_range("HeavyLightDecomposition: position out of range");
        return vertex_[i];
    }

    std::pair<int, int> subtree(int v) const {
        check_vertex(v);
        return {position_[v], position_[v] + size_[v]};
    }

    int lca(int u, int v) const {
        check_vertex(u);
        check_vertex(v);
        while (head_[u] != head_[v]) {
            if (depth_[head_[u]] < depth_[head_[v]]) std::swap(u, v);
            u = parent_[head_[u]];
        }
        return depth_[u] < depth_[v] ? u : v;
    }

    /// Path from u to v. In edge mode an edge is stored at its deeper endpoint.
    std::vector<Segment> path(int u, int v, bool edges = false) const {
        check_vertex(u);
        check_vertex(v);
        std::vector<Segment> left, right;
        while (head_[u] != head_[v]) {
            if (depth_[head_[u]] >= depth_[head_[v]]) {
                left.push_back({position_[head_[u]], position_[u] + 1, true});
                u = parent_[head_[u]];
            } else {
                right.push_back({position_[head_[v]], position_[v] + 1, false});
                v = parent_[head_[v]];
            }
        }
        const int l = std::min(position_[u], position_[v]) + static_cast<int>(edges);
        const int r = std::max(position_[u], position_[v]) + 1;
        if (l < r) left.push_back({l, r, position_[u] > position_[v]});
        left.insert(left.end(), right.rbegin(), right.rend());
        return left;
    }
};

namespace ac_graph_detail {
inline int checked_heavy_light_index(long long value) {
    if (value < 0 || value > std::numeric_limits<int>::max())
        throw std::out_of_range("heavy_light: index out of range");
    return static_cast<int>(value);
}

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

template<class Vertex>
HeavyLightDecomposition checked_heavy_light(
        const std::vector<std::vector<Vertex>>& adjacency, long long root) {
    auto tree = checked_adjacency_tree(adjacency, root, "heavy_light", false);
    return HeavyLightDecomposition(tree, static_cast<int>(root));
}

template<class Vertex>
Graph<i128> checked_query_tree(const vector<vector<Vertex>>& adjacency, ll root, const char* operation) {
    auto tree = checked_adjacency_tree<Vertex, i128>(adjacency, root, operation, true);
    if (!is_tree(tree)) throw invalid_argument(string(operation) + ": expected a connected tree");
    return tree;
}

template<class Item>
requires requires { typename std::tuple_size<Item>::type; } && (std::tuple_size_v<Item> == 2)
auto checked_query_tree(const vector<vector<Item>>& adjacency,
                              ll root, const char* operation) {
    using Vertex = std::tuple_element_t<0, Item>;
    using Weight = std::tuple_element_t<1, Item>;
    using Cost = std::conditional_t<std::is_floating_point_v<Weight>, Weight, i128>;
    vector<vector<Vertex>> endpoints(adjacency.size());
    for (size_t from = 0; from < adjacency.size(); ++from) {
        endpoints[from].reserve(adjacency[from].size());
        for (const auto& edge : adjacency[from]) endpoints[from].push_back(std::get<0>(edge));
    }
    auto tree = checked_adjacency_tree<Vertex, Cost>(endpoints, root, operation, true);
    if (!is_tree(tree)) throw invalid_argument(string(operation) + ": expected a connected tree");
    for (int from = 0; from < tree.n; ++from)
        for (size_t index = 0; index < tree[from].size(); ++index) {
            auto& edge = tree[from][index];
            edge.cost = std::get<1>(adjacency[from][index]);
            if constexpr (std::is_floating_point_v<Cost>)
                if (!std::isfinite(edge.cost))
                    throw invalid_argument(string(operation) + ": expected finite edge weight");
            auto& original = tree.edges[edge.id];
            if (from < edge.to) original.cost = edge.cost;
            else if (original.cost != edge.cost)
                throw invalid_argument(string(operation) + ": reciprocal weights differ");
        }
    return tree;
}

template<class Row>
TreeInfo checked_tree_info(const vector<Row>& adjacency, ll root = 0) {
    const auto tree = checked_query_tree(adjacency, root, "tree_info");
    return ::tree_info(tree, static_cast<int>(root));
}

inline TreeDiameterResult<ll> checked_wide_tree_diameter(const Graph<i128>& tree) {
    for (const auto& edge : tree.edges)
        if (edge.cost < 0) throw invalid_argument("tree_diameter: negative edge weight");
    auto result = ::tree_diameter(tree);
    return {result.from, result.to, ac_detail::checked_ll(result.distance, "tree_diameter"),
            std::move(result.path)};
}

template<class Row>
TreeDiameterResult<ll> checked_tree_diameter(const vector<Row>& adjacency) {
    return checked_wide_tree_diameter(checked_query_tree(adjacency, 0, "tree_diameter"));
}

struct CheckedEulerTrailResult {
    bool found;
    vi vertices;
    vi edge_ids;
};
using CheckedCycleResult = CheckedEulerTrailResult;

inline int checked_walk_size(ll size, const char* operation) {
    if (size < 0 || size > numeric_limits<int>::max())
        throw out_of_range(string(operation) + ": invalid vertex count");
    return static_cast<int>(size);
}

template<class Cost>
class CheckedGraphAs {
    using Snapshot = tuple<int, int, Cost, int>;
    Graph<Cost> graph_;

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

    int vertex(ll value) const {
        if (value < 0 || value >= size()) throw out_of_range("graph: invalid vertex");
        return static_cast<int>(value);
    }

public:
    explicit CheckedGraphAs(ll n = 0, bool directed = false)
        : graph_(checked_walk_size(n, "graph"), directed) {}
    template<class Keep> CheckedGraphAs filtered_edges(Keep&& keep) const;
    const Graph<Cost>& native() const { return graph_; }
    int size() const { return graph_.n; }
    bool empty() const { return graph_.empty(); }
    bool directed() const { return graph_.directed; }
    CheckedGraphAs reversed() const {
        CheckedGraphAs result;
        result.graph_ = graph_.reversed();
        return result;
    }
    vector<Snapshot> edges() const { return snapshots(graph_.edges); }
    vector<Snapshot> adjacent(ll v) const { return snapshots(graph_[vertex(v)]); }
    vector<vector<Snapshot>> adj() const {
        vector<vector<Snapshot>> result;
        result.reserve(graph_.adj.size());
        for (const auto& row : graph_.adj) result.push_back(snapshots(row));
        return result;
    }

    int add_edge(ll from, ll to, Cost cost = Cost{1}, ll id = -1) {
        const int u = vertex(from), v = vertex(to);
        if constexpr (is_floating_point_v<Cost>) {
            if (!std::isfinite(cost)) throw invalid_argument("graph: expected finite edge weight");
        }
        if (id > numeric_limits<int>::max()) throw out_of_range("graph: invalid edge ID");
        reserve_edges(graph_.edges, 1);
        reserve_edges(graph_[u], !directed() && u == v ? 2 : 1);
        if (!directed() && u != v) reserve_edges(graph_[v], 1);
        const auto next = graph_.next_auto_edge_id;
        try {
            return graph_.add_edge(u, v, cost, id < 0 ? -1 : static_cast<int>(id));
        } catch (...) {
            graph_.next_auto_edge_id = next;
            throw;
        }
    }
};

template<class Cost>
const Graph<Cost>& checked_native_tree(const CheckedGraphAs<Cost>& tree, ll root, const char* operation) {
    if (tree.empty()) throw length_error(string(operation) + ": invalid vertex count");
    if (root < 0 || root >= tree.size()) throw out_of_range(string(operation) + ": root out of range");
    if (!::is_tree(tree.native())) throw invalid_argument(string(operation) + ": expected a connected undirected tree");
    return tree.native();
}

template<class Cost>
TreeInfo checked_tree_info(const CheckedGraphAs<Cost>& tree, ll root = 0) {
    const auto& native = checked_native_tree(tree, root, "tree_info");
    return ::tree_info(native, static_cast<int>(root));
}

inline TreeDiameterResult<ll> checked_tree_diameter(const CheckedGraph& tree) {
    const auto& native = checked_native_tree(tree, 0, "tree_diameter");
    return checked_wide_tree_diameter(widen_graph_costs(native));
}

template<class Cost>
HeavyLightDecomposition checked_heavy_light(const CheckedGraphAs<Cost>& tree, ll root) {
    const auto& native = checked_native_tree(tree, root, "heavy_light");
    return HeavyLightDecomposition(native, static_cast<int>(root));
}

inline int checked_grid_id(ll row, ll col, ll width) {
    const auto limit = numeric_limits<int>::max();
    if (width <= 0 || width > limit || row < 0 || col < 0 || col >= width
            || row > (limit - col) / width)
        throw out_of_range("grid_id: invalid coordinate or width");
    return ::grid_id(static_cast<int>(row), static_cast<int>(col), static_cast<int>(width));
}

inline pii checked_grid_rc(ll id, ll width) {
    const auto limit = numeric_limits<int>::max();
    if (id < 0 || id > limit || width <= 0 || width > limit)
        throw out_of_range("grid_rc: invalid vertex or width");
    return ::grid_rc(static_cast<int>(id), static_cast<int>(width));
}

inline int checked_grid_cell_count(ll height, ll width) {
    if (height <= 0 || width <= 0 || height > numeric_limits<int>::max() / width)
        throw out_of_range("grid: invalid shape or too many cells");
    return static_cast<int>(height * width);
}

template<class Row>
pii checked_grid_shape(const vector<Row>& board) {
    if (board.empty() || board.size() > static_cast<size_t>(numeric_limits<int>::max())
            || board.front().size() > static_cast<size_t>(numeric_limits<int>::max()))
        throw out_of_range("grid: invalid shape or too many cells");
    const int height = static_cast<int>(board.size()), width = static_cast<int>(board.front().size());
    checked_grid_cell_count(height, width);
    for (const auto& row : board)
        if (row.size() != static_cast<size_t>(width))
            throw invalid_argument("grid: rows must have equal length");
    return {height, width};
}

class CheckedGridBfs {
    ShortestPathResult<ll> result_;
    int height_, width_;

    int cell(ll r, ll c) const {
        if (out_grid(r, c, height_, width_)) throw out_of_range("grid_bfs: invalid cell");
        return ::grid_id(static_cast<int>(r), static_cast<int>(c), width_);
    }

public:
    CheckedGridBfs(ShortestPathResult<ll> result, int height, int width)
        : result_(std::move(result)), height_(height), width_(width) {}

    int height() const { return height_; }
    int width() const { return width_; }
    bool reachable(ll r, ll c) const { return result_.reachable(cell(r, c)); }

    pair<bool, ll> distance(ll r, ll c) const {
        const ll d = result_.dist[cell(r, c)];
        if (d == result_.inf) return {false, 0};
        return {true, d};
    }

    vector<pii> path_to(ll r, ll c) const {
        const auto path = result_.path_to(cell(r, c));
        vector<pii> coordinates;
        coordinates.reserve(path.size());
        for (int id : path) coordinates.push_back(::grid_rc(id, width_));
        return coordinates;
    }

    vi parent() const { return result_.parent; }
    vi parent_edge() const { return result_.parent_edge; }

    vector<pair<bool, ll>> distance_snapshot() const {
        vector<pair<bool, ll>> out;
        out.reserve(result_.dist.size());
        for (ll d : result_.dist) {
            const bool found = d != result_.inf;
            out.emplace_back(found, found ? d : 0);
        }
        return out;
    }

    vvll distances() const {
        vvll output(height_, vll(width_));
        for (int r = 0; r < height_; ++r)
            for (int c = 0; c < width_; ++c) {
                const ll d = result_.dist[::grid_id(r, c, width_)];
                output[r][c] = d == result_.inf ? -1 : d;
            }
        return output;
    }
};

template<class Point>
vi checked_grid_starts(const vector<Point>& starts, int height, int width) {
    vi ids;
    ids.reserve(starts.size());
    for (const auto& start : starts) {
        if constexpr (is_integral_v<Point>) {
            if (start < 0 || start >= height * width)
                throw out_of_range("grid_bfs: invalid source");
            ids.push_back(static_cast<int>(start));
        } else {
            const auto [r, c] = start;
            if (out_grid(r, c, height, width)) throw out_of_range("grid_bfs: invalid source");
            ids.push_back(::grid_id(static_cast<int>(r), static_cast<int>(c), width));
        }
    }
    return ids;
}

template<class Dirs>
vector<pair<ll, ll>> checked_grid_directions(const Dirs& dirs, int height, int width) {
    vector<pair<ll, ll>> offsets;
    for (const auto& [dr, dc] : dirs)
        if (-height < dr && dr < height && -width < dc && dc < width)
            offsets.emplace_back(dr, dc);
    return offsets;
}

template<class Grid, class Point, class Passable, class Dirs = decltype(kGrid4)>
CheckedGridBfs checked_grid_bfs(const Grid& board, const vector<Point>& starts,
                                Passable passable, const Dirs& dirs = kGrid4) {
    const auto [height, width] = checked_grid_shape(board);
    const auto ids = checked_grid_starts(starts, height, width);
    const auto offsets = checked_grid_directions(dirs, height, width);
    if constexpr (is_same_v<Passable, char>) {
        return CheckedGridBfs(grid_bfs_impl<true>(board, ids,
            [passable](char cell) { return cell != passable; }, offsets), height, width);
    } else {
        return CheckedGridBfs(grid_bfs_impl<true>(board, ids, passable, offsets), height, width);
    }
}

template<class Grid, class Passable, class Dirs = decltype(kGrid4)>
CheckedGridBfs checked_grid_bfs(const Grid& board, ll row, ll col,
                                Passable passable, const Dirs& dirs = kGrid4) {
    return checked_grid_bfs(board, vector<pair<ll, ll>>{{row, col}}, std::move(passable), dirs);
}

template<class Grid, class Passable, class Dirs = decltype(kGrid4)>
CheckedGraph checked_graph_from_grid(const Grid& board, Passable passable, const Dirs& dirs = kGrid4) {
    const auto [height, width] = checked_grid_shape(board);
    const auto offsets = checked_grid_directions(dirs, height, width);
    if constexpr (is_same_v<Passable, char>) {
        return graph_from_grid_impl<true, CheckedGraph>(board,
            [passable](char cell) { return cell != passable; }, offsets);
    } else {
        return graph_from_grid_impl<true, CheckedGraph>(board, passable, offsets);
    }
}

template<class Grid, class Passable>
vb checked_grid_passable(const Grid& board, Passable passable) {
    checked_grid_shape(board);
    return ::grid_passable(board, std::move(passable));
}

inline void check_grid_graph_shape(const CheckedGraph& graph, ll height, ll width) {
    if (checked_grid_cell_count(height, width) != graph.size())
        throw invalid_argument("grid_from_graph: shape does not match vertex count");
}

inline vs checked_grid_from_graph(const CheckedGraph& graph, ll height, ll width,
                                  char floor = '.', char wall = '#') {
    check_grid_graph_shape(graph, height, width);
    return ::grid_from_graph(graph.native(), static_cast<int>(height), static_cast<int>(width), floor, wall);
}

inline vs checked_grid_from_graph(const CheckedGraph& graph, ll height, ll width, const vb& mask,
                                  char floor = '.', char wall = '#') {
    check_grid_graph_shape(graph, height, width);
    if (mask.size() != static_cast<size_t>(graph.size()))
        throw invalid_argument("grid_from_graph: mask does not match vertex count");
    return ::grid_from_graph(graph.native(), static_cast<int>(height), static_cast<int>(width), mask, floor, wall);
}

template<class Passable>
    requires invocable<Passable&, int>
vs checked_grid_from_graph(const CheckedGraph& graph, ll height, ll width, Passable passable,
                           char floor = '.', char wall = '#') {
    check_grid_graph_shape(graph, height, width);
    return ::grid_from_graph(graph.native(), static_cast<int>(height), static_cast<int>(width),
                             std::move(passable), floor, wall);
}

inline vs checked_grid_from_graph(const CheckedGraph& graph, const vs& board,
                                  char wall = '#', char floor = '.') {
    const auto [height, width] = checked_grid_shape(board);
    check_grid_graph_shape(graph, height, width);
    return ::grid_from_graph(graph.native(), board, wall, floor);
}

template<class Components>
struct CheckedComponents : Components {
    explicit CheckedComponents(Components components) : Components(std::move(components)) {}

    bool same(ll a, ll b) const {
        const auto size = static_cast<int>(this->id.size());
        if (a < 0 || a >= size || b < 0 || b >= size)
            throw out_of_range("components: invalid vertex");
        return Components::same(static_cast<int>(a), static_cast<int>(b));
    }
};

using CheckedConnectedComponents = CheckedComponents<ConnectedComponents>;

template<class Cost>
CheckedConnectedComponents checked_connected_components(const CheckedGraphAs<Cost>& graph) {
    if (graph.directed()) throw invalid_argument("connected_components: expected an undirected graph");
    return CheckedConnectedComponents(::connected_components(graph.native()));
}

class CheckedStronglyConnectedComponents : public CheckedComponents<StronglyConnectedComponents> {
    vector<pair<int, int>> cross_edges_;

public:
    template<class Cost>
    explicit CheckedStronglyConnectedComponents(const CheckedGraphAs<Cost>& graph)
        : CheckedComponents(::strongly_connected_components(graph.native())) {
        for (const auto& edge : graph.native().edges) {
            const int from = id[edge.from], to = id[edge.to];
            if (from != to) cross_edges_.emplace_back(from, to);
        }
    }

    CheckedGraph condensation_graph() const {
        CheckedGraph dag(count(), true);
        set<pair<int, int>> added;
        for (const auto& [from, to] : cross_edges_)
            if (added.emplace(from, to).second) dag.add_edge(from, to);
        return dag;
    }
};

template<class Cost>
void checked_add_edge_with_base(CheckedGraphAs<Cost>& graph, ll source, ll target, type_identity_t<Cost> cost,
                                       ll id, ll index_base, const char* operation) {
    const i128 from = static_cast<i128>(source) - index_base;
    const i128 to = static_cast<i128>(target) - index_base;
    if (from < 0 || from >= graph.size() || to < 0 || to >= graph.size())
        throw out_of_range(string(operation) + ": invalid endpoint after subtracting index_base");
    graph.add_edge(static_cast<ll>(from), static_cast<ll>(to), cost, id);
}

template<class Cost = ll, class Item>
CheckedGraphAs<Cost> checked_graph_from_edges(ll size, const vector<Item>& edges, bool directed, ll index_base) {
    CheckedGraphAs<Cost> graph(size, directed);
    for (const auto& item : edges) {
        Cost cost = Cost{1};
        if constexpr (std::tuple_size_v<Item> >= 3) cost = std::get<2>(item);
        ll id = -1;
        if constexpr (std::tuple_size_v<Item> == 4) id = std::get<3>(item);
        checked_add_edge_with_base(graph, std::get<0>(item), std::get<1>(item), cost, id,
                                   index_base, "graph_from_edges");
    }
    return graph;
}

template<class Cost = ll, class Item>
CheckedGraphAs<Cost> checked_to_graph(const vector<vector<Item>>& input, bool directed) {
    if (input.size() > static_cast<size_t>(numeric_limits<int>::max()))
        throw length_error("to_graph: too many vertices");
    const int n = static_cast<int>(input.size());
    CheckedGraphAs<Cost> graph(n, directed);
    map<tuple<int, int, Cost>, pair<size_t, size_t>> counts;
    for (int from = 0; from < n; ++from) {
        for (const auto& item : input[from]) {
            ll target;
            Cost cost{1};
            if constexpr (std::integral<Item>) target = item;
            else std::tie(target, cost) = item;
            if (target < 0 || target >= n) throw out_of_range("to_graph: invalid neighbor");
            if constexpr (is_floating_point_v<Cost>)
                if (!std::isfinite(cost)) throw invalid_argument("to_graph: expected finite edge weight");
            const int to = static_cast<int>(target);
            if (directed) {
                graph.add_edge(from, to, cost);
            } else {
                auto& count = counts[{std::min(from, to), std::max(from, to), cost}];
                if (from <= to) ++count.first;
                else ++count.second;
            }
        }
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

template<class Cost>
vector<tuple<ll, ll, Cost>> checked_to_edge_list(const CheckedGraphAs<Cost>& graph, ll index_base = 0) {
    vector<tuple<ll, ll, Cost>> result;
    result.reserve(graph.native().edges.size());
    for (const auto& edge : graph.native().edges)
        result.emplace_back(ac_detail::checked_ll(static_cast<i128>(edge.from) + index_base, "to_edge_list"),
                            ac_detail::checked_ll(static_cast<i128>(edge.to) + index_base, "to_edge_list"), edge.cost);
    return result;
}

template<class Cost>
vvi checked_to_adjacency_list(const CheckedGraphAs<Cost>& graph) {
    return ::to_adjacency_list(graph.native());
}

template<class Cost>
void checked_write_graph(ostream& output, const CheckedGraphAs<Cost>& graph, ll index_base, bool with_cost) {
    int largest = 0;
    for (const auto& edge : graph.native().edges)
        largest = std::max({largest, edge.from, edge.to});
    (void)ac_detail::checked_ll(static_cast<i128>(largest) + index_base, "write_graph");
    for (const auto& edge : graph.native().edges) {
        output << index_base + edge.from << ' ' << index_base + edge.to;
        if (with_cost) {
            output << ' ';
            if constexpr (is_floating_point_v<Cost>) {
                // Shortest locale-independent decimal that round-trips.
                char text[64];
                const auto [end, error] = std::to_chars(text, text + sizeof(text), edge.cost, std::chars_format::general);
                if (error != std::errc{}) throw runtime_error("write_graph: cannot format edge weight");
                output.write(text, end - text);
            } else output << edge.cost;
        }
        output << '\n';
    }
}

template<class Item>
Graph<> checked_walk_graph(int size, const vector<Item>& edges, bool directed, const char* operation) {
    constexpr auto largest = numeric_limits<int>::max();
    if (edges.size() > static_cast<size_t>(largest)) throw length_error(string(operation) + ": too many edges");
    Graph<> graph(size, directed);
    for (const auto& edge : edges) {
        const ll source = std::get<0>(edge), target = std::get<1>(edge);
        if (source < 0 || source >= size || target < 0 || target >= size)
            throw out_of_range(string(operation) + ": invalid endpoint");
        const int from = static_cast<int>(source), to = static_cast<int>(target);
        const size_t entries = !directed && from == to ? 2 : 1;
        if (graph[from].size() > static_cast<size_t>(largest) - entries
                || (!directed && from != to && graph[to].size() >= static_cast<size_t>(largest)))
            throw length_error(string(operation) + ": too many incident edges");
        ll cost = 1, id = -1;
        if constexpr (std::tuple_size_v<Item> >= 3) cost = std::get<2>(edge);
        if constexpr (std::tuple_size_v<Item> == 4) id = std::get<3>(edge);
        if (id > largest) throw out_of_range(string(operation) + ": invalid edge ID");
        graph.add_edge(from, to, cost, id < 0 ? -1 : static_cast<int>(id));
    }
    return graph;
}

template<class Cost, class Item>
Graph<> checked_walk_adjacency(const vector<vector<Item>>& adjacency, bool directed, const char* operation) {
    if (adjacency.size() > static_cast<size_t>(numeric_limits<int>::max()))
        throw length_error(string(operation) + ": too many vertices");
    const int size = static_cast<int>(adjacency.size());
    if (!directed)
        return checked_walk_graph(size, checked_undirected_edges<Cost>(adjacency, operation), false, operation);
    vector<pair<int, int>> edges;
    const auto limit = static_cast<size_t>(numeric_limits<int>::max());
    for (int from = 0; from < size; ++from) {
        for (const auto& item : adjacency[from]) {
            ll to;
            if constexpr (std::integral<Item>) to = item;
            else {
                to = std::get<0>(item);
                if constexpr (std::floating_point<Cost>)
                    if (!std::isfinite(std::get<1>(item)))
                        throw domain_error(string(operation) + ": edge weight must be finite");
            }
            if (to < 0 || to >= size) throw out_of_range(string(operation) + ": invalid neighbor");
            if (edges.size() == limit) throw length_error(string(operation) + ": too many edges");
            edges.emplace_back(from, static_cast<int>(to));
        }
    }
    return checked_walk_graph(size, edges, true, operation);
}

template<class Cost, class Item>
CheckedCycleResult checked_find_cycle_adjacency(const vector<vector<Item>>& adjacency, bool directed) {
    const auto graph = checked_walk_adjacency<Cost>(adjacency, directed, "find_cycle");
    auto result = ::find_cycle(graph);
    if (!result) return {false, {}, {}};
    return {true, std::move(result->vertices), std::move(result->edge_ids)};
}

template<class Cost, class Item>
CheckedEulerTrailResult checked_euler_trail_adjacency(const vector<vector<Item>>& adjacency,
                                                       bool directed, ll start) {
    if (adjacency.size() > static_cast<size_t>(numeric_limits<int>::max()))
        throw length_error("euler_trail: too many vertices");
    const int vertices = static_cast<int>(adjacency.size());
    if (start < -1 || start >= vertices) throw out_of_range("euler_trail: invalid start");
    const auto graph = checked_walk_adjacency<Cost>(adjacency, directed, "euler_trail");
    auto result = ::euler_trail(graph, static_cast<int>(start));
    if (!result) return {false, {}, {}};
    return {true, std::move(result->vertices), std::move(result->edge_ids)};
}

template<class Item>
CheckedEulerTrailResult checked_euler_trail(ll size, const vector<Item>& edges, bool directed, ll start) {
    const int vertices = checked_walk_size(size, "euler_trail");
    if (start < -1 || start >= vertices) throw out_of_range("euler_trail: invalid start");
    const auto graph = checked_walk_graph(vertices, edges, directed, "euler_trail");
    auto result = ::euler_trail(graph, static_cast<int>(start));
    if (!result) return {false, {}, {}};
    return {true, std::move(result->vertices), std::move(result->edge_ids)};
}

template<class Item>
CheckedCycleResult checked_find_cycle(ll size, const vector<Item>& edges, bool directed) {
    const auto graph = checked_walk_graph(checked_walk_size(size, "find_cycle"), edges, directed, "find_cycle");
    auto result = ::find_cycle(graph);
    if (!result) return {false, {}, {}};
    return {true, std::move(result->vertices), std::move(result->edge_ids)};
}

template<class Item>
LowLinkResult checked_low_link(ll size, const vector<Item>& edges) {
    const auto graph = checked_walk_graph(checked_walk_size(size, "low_link"), edges, false, "low_link");
    return ::low_link(graph);
}

template<class Cost>
CheckedCycleResult checked_find_cycle(const CheckedGraphAs<Cost>& value) {
    auto result = ::find_cycle(value.native());
    if (!result) return {false, {}, {}};
    return {true, std::move(result->vertices), std::move(result->edge_ids)};
}

template<class Cost>
CheckedEulerTrailResult checked_euler_trail(const CheckedGraphAs<Cost>& value, ll start) {
    if (start < -1 || start >= value.size()) throw out_of_range("euler_trail: invalid start");
    auto result = ::euler_trail(value.native(), static_cast<int>(start));
    if (!result) return {false, {}, {}};
    return {true, std::move(result->vertices), std::move(result->edge_ids)};
}

template<class Cost>
LowLinkResult checked_low_link(const CheckedGraphAs<Cost>& value) {
    if (value.directed()) throw invalid_argument("low_link: expected an undirected graph");
    return ::low_link(value.native());
}

inline MinimumSpanningForest<ll> checked_kruskal(const CheckedGraph& value) {
    if (value.directed()) throw invalid_argument("kruskal: expected an undirected graph");
    return ::kruskal(value.native());
}

template<class Cost>
vi checked_connected_component_ids(const CheckedGraphAs<Cost>& value) {
    if (value.directed()) throw invalid_argument("connected_component_ids: expected an undirected graph");
    return ::connected_components(value.native()).id;
}

template<class Cost>
pair<bool, vi> checked_bipartite_colors(const CheckedGraphAs<Cost>& value) {
    if (value.directed()) throw invalid_argument("bipartite_colors: expected an undirected graph");
    auto result = ::bipartite_coloring(value.native());
    if (!result) return {false, {}};
    return {true, std::move(*result)};
}

template<class Cost>
optional<vi> checked_bipartite_coloring(const CheckedGraphAs<Cost>& value) {
    if (value.directed()) throw invalid_argument("bipartite_coloring: expected an undirected graph");
    return ::bipartite_coloring(value.native());
}

inline vi checked_path_sources(ll source, int size, const char* error = "shortest_path: invalid vertex") {
    return {checked_distance_vertex(source, size, error)};
}

template<class Vertex>
vi checked_path_sources(const vector<Vertex>& sources, int size, const char* error = "shortest_path: invalid vertex") {
    vi result;
    result.reserve(sources.size());
    for (const auto source : sources) result.push_back(checked_distance_vertex(source, size, error));
    return result;
}

inline void check_dfs_size(int size) {
    if (size > numeric_limits<int>::max() / 2)
        throw out_of_range("dfs: too many vertices for timestamps");
}

template<class Cost, class Sources>
DfsResult checked_dfs(const CheckedGraphAs<Cost>& graph, const Sources& sources) {
    check_dfs_size(graph.size());
    return ::dfs(graph.native(), checked_path_sources(sources, graph.size(), "dfs: invalid source"));
}

template<class Cost>
DfsResult checked_dfs_forest(const CheckedGraphAs<Cost>& graph) {
    check_dfs_size(graph.size());
    return ::dfs_forest(graph.native());
}

template<class Cost, class Sources>
CheckedShortestPath checked_bfs(const CheckedGraphAs<Cost>& value, const Sources& sources) {
    return CheckedShortestPath(::bfs(value.native(), checked_path_sources(sources, value.size())));
}

template<class Sources>
auto checked_real_dijkstra_result(const Graph<double>& graph, const Sources& sources, const char* operation) {
    const auto message = [operation](const char* reason) { return string(operation) + ": " + reason; };
    const auto starts = checked_path_sources(sources, graph.n, message("invalid source").c_str());
    for (const auto& edge : graph.edges)
        if (edge.cost < 0) throw invalid_argument(message("negative edge weight"));
    constexpr double inf = numeric_limits<double>::infinity();
    auto result = ::dijkstra(graph, starts, inf);
    // A reachable overflowing distance crosses from a finite vertex to the sentinel.
    for (int v = 0; v < graph.n; ++v) {
        if (result.dist[v] == inf) continue;
        for (const auto& edge : graph[v]) {
            if (result.dist[edge.to] == inf)
                throw overflow_error(message("shortest distance exceeds supported range"));
        }
    }
    return result;
}

template<bool WithPath>
auto checked_real_dijkstra_query(const Graph<double>& graph, ll source, ll target = 0) {
    constexpr const char* operation = WithPath ? "dijkstra_path" : "dijkstra_dist";
    if constexpr (WithPath)
        checked_distance_vertex(target, graph.n, "dijkstra_path: invalid target");
    auto result = checked_real_dijkstra_result(graph, source, operation);
    if constexpr (WithPath) return result.path_to(static_cast<int>(target));
    else {
        for (auto& distance : result.dist)
            if (distance == result.inf) distance = -1;
        return std::move(result.dist);
    }
}

template<class Sources>
CheckedShortestPathAs<double> checked_dijkstra(const CheckedGraphAs<double>& value, const Sources& sources) {
    return CheckedShortestPathAs<double>(checked_real_dijkstra_result(value.native(), sources, "dijkstra"));
}

template<bool WithPath, class EdgeRow>
auto checked_real_dijkstra_adjacency(const vector<vector<EdgeRow>>& input, ll source, ll target = 0) {
    const auto message = [](const char* reason) {
        return string(WithPath ? "dijkstra_path: " : "dijkstra_dist: ") + reason;
    };
    if (input.size() > static_cast<size_t>(numeric_limits<int>::max()))
        throw out_of_range(message("too many vertices"));
    const int n = static_cast<int>(input.size());
    if (source < 0 || source >= n) throw out_of_range(message("invalid source"));
    if constexpr (WithPath)
        if (target < 0 || target >= n) throw out_of_range(message("invalid target"));
    Graph<double> graph(n, true);
    for (int v = 0; v < n; ++v) {
        for (const auto& [to, cost] : input[v]) {
            if (to < 0 || to >= n) throw out_of_range(message("invalid neighbor"));
            if (!std::isfinite(cost))
                throw invalid_argument(message("expected finite edge weight"));
            if (cost < 0) throw invalid_argument(message("negative edge weight"));
            graph.add_edge(v, static_cast<int>(to), cost);
        }
    }
    return checked_real_dijkstra_query<WithPath>(graph, source, target);
}

template<class Sources>
CheckedShortestPath checked_dijkstra(const CheckedGraph& value, const Sources& sources) {
    for (const auto& edge : value.native().edges)
        if (edge.cost < 0) throw invalid_argument("dijkstra: expected non-negative weights");
    return CheckedShortestPath(dijkstra_with_distance(
        value.native(), checked_path_sources(sources, value.size()), kuma_distance_inf));
}

inline CheckedShortestPath checked_zero_one_bfs(const auto& value, ll source) {
    for (const auto& edge : value.native().edges)
        if (edge.cost != 0 && edge.cost != 1)
            throw invalid_argument("zero_one_bfs: expected weights 0 or 1");
    const int start = checked_distance_vertex(source, value.size());
    if constexpr (is_same_v<remove_cvref_t<decltype(value)>, CheckedGraph>)
        return CheckedShortestPath(::zero_one_bfs(value.native(), start));
    else {
        // A simple path has fewer than INT_MAX edges; all distances and this sentinel are exact in f64.
        constexpr ll inf = 1LL << 32;
        auto result = ::zero_one_bfs(value.native(), start, static_cast<double>(inf));
        return CheckedShortestPath(ShortestPathResult<i128>{vector<i128>(result.dist.begin(), result.dist.end()),
            std::move(result.parent), std::move(result.parent_edge), inf});
    }
}

template<class Item>
bool checked_is_tree(ll size, const vector<Item>& edges, bool directed) {
    const auto graph = checked_walk_graph(checked_walk_size(size, "is_tree"), edges, directed, "is_tree");
    return ::is_tree(graph);
}

template<class Row>
bool checked_is_tree(const vector<Row>& adjacency) {
    const auto n = adjacency.size();
    if (n == 0) return false;
    if (n > static_cast<size_t>(numeric_limits<int>::max()))
        throw length_error("is_tree: too many vertices");
    for (const auto& row : adjacency)
        for (const auto& entry : row) {
            const ll to = [&]() -> ll {
                if constexpr (std::integral<typename Row::value_type>) return entry;
                else return std::get<0>(entry);
            }();
            if (to < 0 || to >= static_cast<ll>(n)) throw out_of_range("is_tree: invalid neighbor");
        }
    try {
        (void)checked_query_tree(adjacency, 0, "is_tree");
        return true;
    } catch (const invalid_argument&) {
        return false;
    }
}

template<class Item>
bool checked_is_tree_real(const vector<vector<Item>>& adjacency) {
    if (adjacency.empty()) return false;
    try {
        auto edges = checked_undirected_edges<double>(adjacency, "is_tree");
        return checked_is_tree(static_cast<ll>(adjacency.size()), edges, false);
    } catch (const invalid_argument&) {
        return false;
    }
}

template<class Vertex>
Graph<> checked_directed_adjacency(const vector<vector<Vertex>>& input, const char* operation) {
    constexpr auto max_size = static_cast<size_t>(numeric_limits<int>::max());
    if (input.size() > max_size) throw length_error(string(operation) + ": too many vertices");
    const int vertices = static_cast<int>(input.size());
    Graph<> graph(vertices, true);
    for (int from = 0; from < vertices; ++from) {
        if (input[from].size() > max_size - graph.edges.size())
            throw length_error(string(operation) + ": too many edges");
        for (const auto to : input[from]) {
            if (to < 0 || to >= vertices) throw out_of_range(string(operation) + ": invalid neighbor");
            graph.add_edge(from, static_cast<int>(to));
        }
    }
    return graph;
}

template<class Cost>
pair<bool, vi> checked_topological_order(const CheckedGraphAs<Cost>& value) {
    if (!value.directed()) return {false, {}};
    auto result = ::topological_sort(value.native());
    if (!result) return {false, {}};
    return {true, std::move(*result)};
}

template<class Cost>
optional<vi> checked_topological_sort(const CheckedGraphAs<Cost>& value) {
    if (!value.directed()) return nullopt;
    return ::topological_sort(value.native());
}

template<class Cost>
pair<bool, vi> checked_grundy_dag(const Graph<Cost>& graph) {
    auto result = ::grundy_dag(graph);
    if (!result) return {false, {}};
    return {true, std::move(*result)};
}

template<class Vertex>
pair<bool, vi> checked_grundy_dag(const vector<vector<Vertex>>& input) {
    return checked_grundy_dag(checked_directed_adjacency(input, "grundy_dag"));
}

template<class Cost>
vvi checked_condensation_graph(const Graph<Cost>& graph) {
    return ::to_adjacency_list(::condensation_graph(graph, ::strongly_connected_components(graph)));
}

template<class Cost, class Index>
vvi checked_condensation_graph(const Graph<Cost>& graph, const vector<Index>& ids) {
    if (static_cast<size_t>(graph.n) != ids.size())
        throw invalid_argument("condensation_graph: expected one component ID per vertex");
    auto components = ::strongly_connected_components(graph);
    vi given_to_actual(components.count(), -1), actual_to_given(components.count(), -1);
    for (int v = 0; v < graph.n; ++v) {
        const auto given = ids[v];
        if (given < 0 || given >= components.count())
            throw out_of_range("condensation_graph: invalid component ID");
        const int actual = components.id[v];
        if ((given_to_actual[given] != -1 && given_to_actual[given] != actual)
                || (actual_to_given[actual] != -1 && actual_to_given[actual] != given))
            throw invalid_argument("condensation_graph: IDs do not describe the strong components");
        given_to_actual[given] = actual;
        actual_to_given[actual] = static_cast<int>(given);
        components.id[v] = static_cast<int>(given);
    }
    for (const auto& edge : graph.edges)
        if (components.id[edge.from] > components.id[edge.to])
            throw invalid_argument("condensation_graph: IDs must be in topological order");
    vvi groups(components.groups.size());
    for (int actual = 0; actual < components.count(); ++actual)
        groups[actual_to_given[actual]] = std::move(components.groups[actual]);
    components.groups = std::move(groups);
    return ::to_adjacency_list(::condensation_graph(graph, components));
}

template<class Vertex>
vvi checked_condensation_graph(const vector<vector<Vertex>>& input) {
    return checked_condensation_graph(checked_directed_adjacency(input, "condensation_graph"));
}

template<class Vertex, class Index>
vvi checked_condensation_graph(const vector<vector<Vertex>>& input, const vector<Index>& ids) {
    if (input.size() != ids.size())
        throw invalid_argument("condensation_graph: expected one component ID per vertex");
    return checked_condensation_graph(checked_directed_adjacency(input, "condensation_graph"), ids);
}
}  // namespace ac_graph_detail

class CheckedLowestCommonAncestor {
    LowestCommonAncestor<i128> ancestors_;

    int vertex(ll id) const { return ac_graph_detail::checked_distance_vertex(id, size()); }

public:
    CheckedLowestCommonAncestor() = default;

    template<class Row>
    explicit CheckedLowestCommonAncestor(const vector<Row>& adjacency, ll root = 0)
        : ancestors_(ac_graph_detail::checked_query_tree(adjacency, root, "lowest_common_ancestor"),
                     static_cast<int>(root)) {}

    explicit CheckedLowestCommonAncestor(const ac_graph_detail::CheckedGraph& tree, ll root = 0)
        : ancestors_(ac_graph_detail::widen_graph_costs(
                         ac_graph_detail::checked_native_tree(tree, root, "lowest_common_ancestor")),
                     static_cast<int>(root)) {}

    int size() const { return static_cast<int>(ancestors_.depth.size()); }
    vector<vi> up() const { return ancestors_.up; }
    vi depths() const { return ancestors_.depth; }
    vll root_distances() const {
        vll result;
        result.reserve(size());
        for (const auto distance : ancestors_.root_distance)
            result.push_back(ac_detail::checked_ll(distance, "lowest_common_ancestor"));
        return result;
    }
    int depth(ll v) const { return ancestors_.depth[vertex(v)]; }
    ll root_distance(ll v) const {
        return ac_detail::checked_ll(ancestors_.root_distance[vertex(v)], "lowest_common_ancestor");
    }

    int query(ll lhs, ll rhs) const { return ancestors_.query(vertex(lhs), vertex(rhs)); }

    int kth_ancestor(ll v, ll steps) const {
        const int id = vertex(v);
        if (steps < 0) throw out_of_range("lowest_common_ancestor: negative steps");
        if (steps > ancestors_.depth[id]) return -1;
        return ancestors_.kth_ancestor(id, static_cast<int>(steps));
    }

    int distance_edges(ll lhs, ll rhs) const {
        const int first = vertex(lhs), second = vertex(rhs);
        const int ancestor = ancestors_.query(first, second);
        return static_cast<int>(ll(ancestors_.depth[first]) + ancestors_.depth[second] - 2LL * ancestors_.depth[ancestor]);
    }

    ll distance_cost(ll lhs, ll rhs) const {
        const int first = vertex(lhs), second = vertex(rhs);
        return ac_detail::checked_ll(ancestors_.distance_cost(first, second), "lowest_common_ancestor");
    }
};

namespace ac_graph_detail {
template<class Sum>
class CheckedRealLowestCommonAncestor {
    LowestCommonAncestor<Sum> ancestors_;
    int vertex(ll v) const { return checked_distance_vertex(v, size()); }
    static double weight(const Sum& sum) { return sum.value("lowest_common_ancestor: distance does not fit in f64"); }

public:
    CheckedRealLowestCommonAncestor() = default;
    explicit CheckedRealLowestCommonAncestor(const CheckedGraphAs<double>& tree, ll root = 0)
        : ancestors_(checked_native_tree(tree, root, "lowest_common_ancestor"), static_cast<int>(root),
                     [](Sum prefix, double cost) { prefix += cost; return prefix; }) {}

    int size() const { return static_cast<int>(ancestors_.depth.size()); }
    vector<vi> up() const { return ancestors_.up; }
    vi depths() const { return ancestors_.depth; }
    vector<double> root_distances() const {
        vector<double> result;
        result.reserve(size());
        for (const auto& sum : ancestors_.root_distance) result.push_back(weight(sum));
        return result;
    }
    int depth(ll v) const { return ancestors_.depth[vertex(v)]; }
    double root_distance(ll v) const { return weight(ancestors_.root_distance[vertex(v)]); }
    int query(ll a, ll b) const { return ancestors_.query(vertex(a), vertex(b)); }
    int kth_ancestor(ll v, ll steps) const {
        const int id = vertex(v);
        if (steps < 0) throw out_of_range("lowest_common_ancestor: negative steps");
        if (steps > ancestors_.depth[id]) return -1;
        return ancestors_.kth_ancestor(id, static_cast<int>(steps));
    }
    int distance_edges(ll a, ll b) const {
        const int u = vertex(a), v = vertex(b), w = ancestors_.query(u, v);
        return (ancestors_.depth[u] - ancestors_.depth[w]) + (ancestors_.depth[v] - ancestors_.depth[w]);
    }
    double distance_cost(ll a, ll b) const {
        const int u = vertex(a), v = vertex(b), w = ancestors_.query(u, v);
        const auto& prefix = ancestors_.root_distance;
        Sum result = prefix[u] - prefix[w];
        result += prefix[v] - prefix[w];
        return weight(result);
    }
};
}  // namespace ac_graph_detail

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

template<class Item, class State, class Merge, class Lift, class Finish>
requires requires { typename std::tuple_size<Item>::type; } && (std::tuple_size_v<Item> == 2)
std::vector<State> checked_rerooting(const std::vector<std::vector<Item>>& adjacency,
                                    State identity, Merge merge, Lift lift, Finish finish,
                                    long long root) {
    using Weight = std::tuple_element_t<1, Item>;
    using CallbackCost = std::conditional_t<std::is_floating_point_v<Weight>, Weight, ll>;
    auto tree = checked_query_tree(adjacency, root, "rerooting");
    auto send = [&](const State& state, const typename decltype(tree)::edge_type& edge) {
        if constexpr (is_invocable_v<Lift&, const State&, int, int, CallbackCost, int>)
            return std::invoke(lift, state, edge.from, edge.to, static_cast<CallbackCost>(edge.cost), edge.id);
        else
            return std::invoke(lift, state, edge.from, edge.to);
    };
    return ::rerooting(tree, std::move(identity), std::move(merge), send,
                       std::move(finish), static_cast<int>(root));
}

template<class Cost, class State, class Merge, class Lift, class Finish>
std::vector<State> checked_rerooting(const CheckedGraphAs<Cost>& tree, State identity, Merge merge,
                                    Lift lift, Finish finish, ll root) {
    const auto& native = checked_native_tree(tree, root, "rerooting");
    auto send = [&](const State& state, const Edge<Cost>& edge) {
        if constexpr (is_invocable_v<Lift&, const State&, int, int, Cost, int>)
            return std::invoke(lift, state, edge.from, edge.to, edge.cost, edge.id);
        else
            return std::invoke(lift, state, edge.from, edge.to);
    };
    return ::rerooting(native, std::move(identity), std::move(merge), send,
                       std::move(finish), static_cast<int>(root));
}
}  // namespace ac_graph_detail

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
        // An int-sized number of i64 edge flows fits in a signed 128-bit balance.
        std::vector<__int128> balance(vertices_);
        for (int id = 0; id < edges_; ++id) {
            const auto edge = graph_.get_edge(id);
            balance[edge.from] += edge.flow;
            balance[edge.to] -= edge.flow;
        }
        for (int v = 0; v < vertices_; ++v) {
            if ((v == source && balance[v] < 0) || (v == sink && balance[v] > 0)
                    || (v != source && v != sink && balance[v] != 0))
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
        i128 leaving = 0, entering = 0;
        for (int id = 0; id < edges_; ++id) {
            const auto edge = graph_.get_edge(id);
            if (edge.from == edge.to) continue;
            if (edge.from == from) leaving += edge.cap;
            if (edge.to == to) entering += edge.cap;
        }
        const i128 bound = std::min(leaving, entering);
        if (bound > std::numeric_limits<Cap>::max())
            throw std::overflow_error(std::same_as<Cap, int> ? "min_cost_flow: inferred flow limit does not fit in i32" :
                                                            "min_cost_flow: inferred flow limit does not fit in i64");
        return static_cast<Cap>(bound);
    }

    std::pair<int, int> prepare_solve(long long source, long long sink, Cap limit) {
        check_unsolved();
        const int s = vertex(source), t = vertex(sink);
        if (s == t) throw std::invalid_argument("min_cost_flow: source and sink must differ");
        if (limit < 0) throw std::invalid_argument("min_cost_flow: negative flow limit");
        if (limit != 0) {
            // A conservative version of ACL's n*C bound protects distance arithmetic.
            // Each unit then costs at most (n-1)*C; bound the total before solving.
            constexpr long long acl_bound = std::same_as<Cost, int> ? 2'000'000'000LL : 8'000'000'000'000'000'000LL;
            if (max_cost_ > acl_bound / vertices_)
                throw std::overflow_error("min_cost_flow: vertex count times maximum cost exceeds ACL bound");
            const long long path_cost = (vertices_ - 1) * max_cost_;
            if (path_cost != 0 && limit > std::numeric_limits<Cost>::max() / path_cost)
                throw std::overflow_error(std::same_as<Cost, int> ? "min_cost_flow: total cost bound exceeds i32" :
                                                                 "min_cost_flow: total cost bound exceeds i64");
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

// Select registered edges in input order; keep the original IDs and direction mode.
template<class Cost> template<class Keep>
Graph<Cost> Graph<Cost>::filtered_edges(Keep&& keep) const {
    static_assert(same_as<decltype(keep(declval<const edge_type&>().from,
                                        declval<const edge_type&>().to,
                                        declval<const edge_type&>().cost,
                                        declval<const edge_type&>().id)), bool>);
    Graph result(n, directed);
    for (const auto& edge : edges)
        if (keep(edge.from, edge.to, edge.cost, edge.id))
            result.add_edge(edge.from, edge.to, edge.cost, edge.id);
    return result;
}

template<class Cost> template<class Keep>
ac_graph_detail::CheckedGraphAs<Cost> ac_graph_detail::CheckedGraphAs<Cost>::filtered_edges(Keep&& keep) const {
    CheckedGraphAs result;
    result.graph_ = graph_.filtered_edges(std::forward<Keep>(keep));
    return result;
}

namespace ac_graph_detail {
// Check before narrowing and keep the older grid and path helpers unchanged.
template<class Index>
requires (numeric_limits<Index>::is_integer)
int checked_if_vertex(Index v, int size, const char* operation) {
    if (v < 0 || v >= size) throw out_of_range(operation);
    return static_cast<int>(v);
}

template<class Sources>
vi checked_if_sources(const Sources& sources, int size, const char* operation) {
    if constexpr (numeric_limits<Sources>::is_integer) {
        return {checked_if_vertex(sources, size, operation)};
    } else {
        vi result;
        if constexpr (requires { sources.size(); }) result.reserve(sources.size());
        for (const auto& source : sources) result.push_back(checked_if_vertex(source, size, operation));
        return result;
    }
}

template <class Grid, class CanMove, class Dirs>
ShortestPathResult<ll> grid_bfs_move_impl(const Grid& grid, const vi& sources,
                                     CanMove& can_move, const Dirs& dirs) {
    const int h = grid_h(grid);
    const int w = grid_w(grid);
    assert(w > 0);
    const int n = h * w;
    constexpr ll INF = numeric_limits<ll>::max() / 4;
    ShortestPathResult<ll> result{vll(n, INF), vi(n, -1), vi(n, -1), INF};
    queue<int> que;
    for (int source : sources) {
        assert(0 <= source && source < n);
        if (result.dist[source] == 0) continue;
        result.dist[source] = 0;
        que.push(source);
    }
    while (!que.empty()) {
        const int u = que.front();
        que.pop();
        const auto [r, c] = grid_rc(u, w);
        for (const auto& [dr, dc] : dirs) {
            const ll nr = r + dr, nc = c + dc;
            if (out_grid(nr, nc, h, w)) continue;
            const int v = grid_id(nr, nc, w);
            if (result.dist[v] != INF) continue;
            if (!can_move(r, c, nr, nc)) continue;
            result.dist[v] = result.dist[u] + 1;
            result.parent[v] = u;
            que.push(v);
        }
    }
    return result;
}

template<class Starts>
vi checked_grid_if_starts(const Starts& starts, int height, int width) {
    vi result;
    if constexpr (requires { starts.size(); }) result.reserve(starts.size());
    for (const auto& start : starts) {
        if constexpr (numeric_limits<remove_cvref_t<decltype(start)>>::is_integer) {
            result.push_back(checked_if_vertex(start, height * width, "grid_bfs_if: invalid source"));
        } else {
            const auto [r, c] = start;
            const int row = checked_if_vertex(r, height, "grid_bfs_if: invalid source");
            const int col = checked_if_vertex(c, width, "grid_bfs_if: invalid source");
            result.push_back(::grid_id(row, col, width));
        }
    }
    return result;
}

template<class Grid, class Starts, class CanMove, class Dirs = decltype(kGrid4)>
requires (!numeric_limits<Starts>::is_integer)
CheckedGridBfs checked_grid_bfs_if(const Grid& board, const Starts& starts,
                                   CanMove can_move, const Dirs& dirs = kGrid4) {
    const auto [height, width] = checked_grid_shape(board);
    const auto ids = checked_grid_if_starts(starts, height, width);
    const auto offsets = checked_grid_directions(dirs, height, width);
    return CheckedGridBfs(grid_bfs_move_impl(board, ids, can_move, offsets), height, width);
}

template<class Grid, class Row, class Col, class CanMove, class Dirs = decltype(kGrid4)>
requires (numeric_limits<Row>::is_integer && numeric_limits<Col>::is_integer)
CheckedGridBfs checked_grid_bfs_if(const Grid& board, Row row, Col col,
                                   CanMove can_move, const Dirs& dirs = kGrid4) {
    return checked_grid_bfs_if(board, vector<pair<Row, Col>>{{row, col}}, std::move(can_move), dirs);
}

}  // namespace ac_graph_detail

// @acf fn grid_bfs_if — (盤面, 始点行, 始点列, 移動条件[, 方向]) -> CheckedGridBfs — 隣接マス間の条件付き最短路

/// 現在と移動先の座標を受け取る条件を使い、盤面を幅優先探索する。
/// 例: `grid_bfs_if(vector<string>{".."}, 0, 0, [](auto, auto x, auto, auto nx) { return x < nx; }).distance(0, 1)` は (true, 1)。
/// 盤面は空でない長方形。始点は0始まりの行と列。方向の既定は上下左右。
/// 条件は (行, 列, 次の行, 次の列) を受け取る。始点は条件で判定しない。
/// 戻り値では `distance(r, c)` や `path_to(r, c)` に座標を渡す。
template<class Grid, class Row, class Col, class CanMove, class Dirs = decltype(kGrid4)>
requires (numeric_limits<Row>::is_integer && numeric_limits<Col>::is_integer &&
          requires(CanMove& can_move, const int& y, const int& x, const ll& ny, const ll& nx) {
              { can_move(y, x, ny, nx) } -> same_as<bool>;
          })
auto grid_bfs_if(const Grid& board, Row row, Col col, CanMove can_move, const Dirs& dirs = kGrid4) {
    return ac_graph_detail::checked_grid_bfs_if(board, row, col, std::move(can_move), dirs);
}

namespace ac_graph_detail {
template<class T>
concept GridBfsStart = numeric_limits<T>::is_integer || requires(const T& start) {
    requires std::tuple_size<T>::value == 2;
    requires numeric_limits<std::remove_cvref_t<decltype(std::get<0>(start))>>::is_integer;
    requires numeric_limits<std::remove_cvref_t<decltype(std::get<1>(start))>>::is_integer;
};
}  // namespace ac_graph_detail

template<class Grid, class Starts, class CanMove, class Dirs = decltype(kGrid4)>
requires (std::ranges::input_range<const Starts> &&
          ac_graph_detail::GridBfsStart<std::ranges::range_value_t<const Starts>> &&
          requires(CanMove& can_move, const int& y, const int& x, const ll& ny, const ll& nx) {
              { can_move(y, x, ny, nx) } -> same_as<bool>;
          })
auto grid_bfs_if(const Grid& board, const Starts& starts, CanMove can_move, const Dirs& dirs = kGrid4) {
    return ac_graph_detail::checked_grid_bfs_if(board, starts, std::move(can_move), dirs);
}

// @acf fn grid_bfs_dist_if — (盤面, 始点, 移動条件[, 方向]) -> vvl — 条件付きBFSの距離だけを返す
/// 引数は `grid_bfs_if` と同じ。未到達のマスは -1。
template<class Grid, class... Args>
auto grid_bfs_dist_if(const Grid& board, Args&&... args)
    -> decltype(grid_bfs_if(board, std::forward<Args>(args)...).distances()) {
    return grid_bfs_if(board, std::forward<Args>(args)...).distances();
}

// @acf fn bfs_if — (Graph, 始点[, 複数始点], 通行条件) -> ShortestPathResult — 辺を選んで幅優先探索する
/// `keep(u, v, cost, id)` が真を返す辺だけを使う。元のグラフと辺IDは変えない。
template<class Cost, class Sources, class Keep>
auto bfs_if(const Graph<Cost>& graph, const Sources& sources, Keep&& keep) {
    const auto starts = ac_graph_detail::checked_if_sources(sources, graph.size(), "bfs_if: invalid source");
    return bfs(graph.filtered_edges(std::forward<Keep>(keep)), starts);
}

// @acf fn dfs_if — (Graph, 始点[, 複数始点], 通行条件) -> DfsResult — 辺を選んで深さ優先探索する
/// 通行条件の形式は `bfs_if` と同じ。戻り値は `dfs` と同じ。
template<class Cost, class Sources, class Keep>
auto dfs_if(const Graph<Cost>& graph, const Sources& sources, Keep&& keep) {
    const auto starts = ac_graph_detail::checked_if_sources(sources, graph.size(), "dfs_if: invalid source");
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
    const int start = ac_graph_detail::checked_if_vertex(source, graph.size(), "zero_one_bfs_if: invalid source");
    return zero_one_bfs(graph.filtered_edges(std::forward<Keep>(keep)), start, inf);
}

// @acf fn dijkstra_if — (Graph, 始点または始点列, 通行条件[, inf]) -> ShortestPathResult — 辺を選んでダイクストラ法を行う
/// 通過を許す辺の重みは非負。通行条件の形式は `bfs_if` と同じ。
template<class Cost, class Sources, class Keep>
auto dijkstra_if(const Graph<Cost>& graph, const Sources& sources, Keep&& keep,
                 std::type_identity_t<Cost> inf = std::numeric_limits<Cost>::max() / Cost{4}) {
    const auto starts = ac_graph_detail::checked_if_sources(sources, graph.size(), "dijkstra_if: invalid source");
    return dijkstra(graph.filtered_edges(std::forward<Keep>(keep)), starts, inf);
}

// @acf fn bellman_ford_if — (Graph, 始点, 通行条件[, inf]) -> BellmanFordResult — 選んだ辺で負辺を含む最短路を求める
/// 除外した辺は負閉路判定にも使わない。通行条件の形式は `bfs_if` と同じ。
template<class Cost, class Source, class Keep>
auto bellman_ford_if(const Graph<Cost>& graph, Source source, Keep&& keep,
                     std::type_identity_t<Cost> inf = std::numeric_limits<Cost>::max() / Cost{4}) {
    const int start = ac_graph_detail::checked_if_vertex(source, graph.size(), "bellman_ford_if: invalid source");
    return bellman_ford(graph.filtered_edges(std::forward<Keep>(keep)), start, inf);
}

// @acf fn floyd_warshall_if — (Graph, 通行条件[, inf]) -> AllPairsShortestPath — 選んだ辺で全点対最短路を求める
/// 通行条件の形式は `bfs_if` と同じ。戻り値は `floyd_warshall` と同じ。
template<class Cost, class Keep>
auto floyd_warshall_if(const Graph<Cost>& graph, Keep&& keep,
                       std::type_identity_t<Cost> inf = std::numeric_limits<Cost>::max() / Cost{4}) {
    return floyd_warshall(graph.filtered_edges(std::forward<Keep>(keep)), inf);
}
