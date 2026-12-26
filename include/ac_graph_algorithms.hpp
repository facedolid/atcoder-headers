#pragma once
// Library: https://github.com/facedolid/atcoder-headers

#include "ac.hpp"
#ifndef kuma_gen_functional_graph_only
#ifndef kuma_gen_dfs_only
#ifndef kuma_gen_without_tree_validation
#include "ac_rerooting.hpp"
#endif
#endif // kuma_gen_dfs_only

#ifndef kuma_gen_tree_only
/// 深さ優先探索でできた木または森と、各頂点へ入る／出る順番を保持する結果です。DFS木上の親子関係、祖先判定、根からの経路を調べるときに使います。
struct DfsResult {

#ifdef kuma_gen_struct_format
    template<class F>
    friend void kuma_describe(const DfsResult& v, F&& visit) {
        visit("DfsResult", [&](auto field) {
            field("preorder", v.preorder);
            field("postorder", v.postorder);
            field("parent", v.parent);
            field("parent_edge", v.parent_edge);
            field("depth", v.depth);
            field("root", v.root);
            field("component", v.component);
            field("entry_time", v.entry_time);
            field("exit_time", v.exit_time);
            field("roots", v.roots);
        });
    }
#endif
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
inline void check_dfs_size(int size) {
    if (size > numeric_limits<int>::max() / 2)
        throw out_of_range("dfs: too many vertices for timestamps");
}

template<class Sources>
DfsResult checked_dfs(const auto& graph, const Sources& sources) {
    check_dfs_size(graph.size());
    return ::dfs(graph.native(), checked_path_sources(sources, graph.size(), "dfs: invalid source"));
}

inline DfsResult checked_dfs_forest(const auto& graph) {
    check_dfs_size(graph.size());
    return ::dfs_forest(graph.native());
}
} // namespace ac_graph_detail

#endif // kuma_gen_tree_only
#endif // kuma_gen_functional_graph_only

#ifndef kuma_gen_dfs_only
#ifndef kuma_gen_functional_graph_only
#ifndef kuma_gen_tree_only
/// 無向グラフを「互いに道でつながっている頂点のまとまり」へ分けた結果です。各頂点の成分番号と、各成分に属する頂点一覧を相互に参照できます。
struct ConnectedComponents {

#ifdef kuma_gen_struct_format
    template<class F>
    friend void kuma_describe(const ConnectedComponents& v, F&& visit) {
        visit("ConnectedComponents", [&](auto field) {
            field("id", v.id);
            field("groups", v.groups);
        });
    }
#endif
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
    vi order;
    order.reserve(graph.n);
    for (int v = 0; v < graph.n; ++v)
        if (indegree[v] == 0) order.push_back(v);
    for (size_t i = 0; i < order.size(); ++i)
        for (const auto& e : graph[order[i]])
            if (--indegree[e.to] == 0) order.push_back(e.to);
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

    vi result(graph.n);
    vector<char> seen;
    for (int v : *order | views::reverse) {
        auto n = graph[v].size();
        if (n >= numeric_limits<int>::max()) throw invalid_argument("mex: range is too large");
        seen.assign(n + 1, 0);
        for (const auto& e : graph[v])
            if (static_cast<size_t>(result[e.to]) < n) seen[result[e.to]] = 1;
        while (seen[result[v]]) ++result[v];
    }
    return result;
}

#endif // kuma_gen_tree_only

#ifndef kuma_gen_without_tree_queries
/// 根を決めた木の親・根からの深さ・部分木の大きさ・走査順を表す前計算結果です。order を親から子へ、逆順を子から親へ処理して木DPに使います。
struct TreeInfo {

#ifdef kuma_gen_struct_format
    template<class F>
    friend void kuma_describe(const TreeInfo& v, F&& visit) {
        visit("TreeInfo", [&](auto field) {
            field("parent", v.parent);
            field("parent_edge", v.parent_edge);
            field("depth", v.depth);
            field("order", v.order);
            field("subtree_size", v.subtree_size);
        });
    }
#endif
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
#endif

#ifndef kuma_gen_tree_only
/// 有向グラフを「どの2頂点の間も互いに到達できるまとまり」へ分けた結果です。閉路のまとまりを1頂点へ縮約してDAGとして扱うときに使います。
struct StronglyConnectedComponents {

#ifdef kuma_gen_struct_format
    template<class F>
    friend void kuma_describe(const StronglyConnectedComponents& v, F&& visit) {
        visit("StronglyConnectedComponents", [&](auto field) {
            field("id", v.id);
            field("groups", v.groups);
        });
    }
#endif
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

namespace ac_graph_detail {
template<class Result, class Cost, class Index>
Result condensation_edges(const Graph<Cost>& graph, const vector<Index>& ids, int count) {
    Result dag(count, true);
    set<pair<int, int>> added;
    for (const auto& edge : graph.edges) {
        const int from = static_cast<int>(ids[edge.from]), to = static_cast<int>(ids[edge.to]);
        if (from != to && added.emplace(from, to).second) dag.add_edge(from, to);
    }
    return dag;
}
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
    return ac_graph_detail::condensation_edges<Graph<>>(graph, scc.id, scc.count());
}

/// 無向グラフの、取り除くと連結性が変わる辺（橋）と頂点（関節点）を保持する結果です。どこを切るとグラフが分断されるかを調べるときに使います。
struct LowLinkResult {

#ifdef kuma_gen_struct_format
    template<class F>
    friend void kuma_describe(const LowLinkResult& v, F&& visit) {
        visit("LowLinkResult", [&](auto field) {
            field("order", v.order);
            field("low", v.low);
            field("bridges", v.bridges);
            field("articulation_points", v.articulation_points);
        });
    }
#endif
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

#endif // kuma_gen_tree_only

#ifndef kuma_gen_without_weighted_tree_queries
/// 無向グラフの各連結成分を最小コストでつなぐ森と、その重み和を保持する結果です。連結なグラフなら最小全域木になります。
template <class Cost>
struct MinimumSpanningForest {

#ifdef kuma_gen_struct_format
    template<class F>
    friend void kuma_describe(const MinimumSpanningForest& v, F&& visit) {
        visit("MinimumSpanningForest", [&](auto field) {
            field("cost", v.cost);
            field("edge_ids", v.edge_ids);
            field("components", v.components);
        });
    }
#endif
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

template<class ExactSum = void, class Cost>
MinimumSpanningForest<Cost> checked_kruskal_edges(int vertices, const vector<Edge<Cost>>& edges) {
    if constexpr (std::same_as<ExactSum, void>) {
        if constexpr (std::same_as<Cost, i128> || std::same_as<Cost, u128>)
            return checked_kruskal_edges<ac_detail::algorithm::ExactInt128Sum<Cost>>(vertices, edges);
        else if constexpr (std::same_as<Cost, double> || std::same_as<Cost, long double>)
            return checked_kruskal_edges<ac_detail::algorithm::ExactBinaryFloatSum<Cost>>(vertices, edges);
        else return kruskal_edges(vertices, edges);
    } else {
        constexpr const char* overflow = std::same_as<Cost, i128> ? "kruskal: total weight does not fit in i128" :
            std::same_as<Cost, u128> ? "kruskal: total weight does not fit in u128" :
            std::same_as<Cost, long double> ? "kruskal: total weight does not fit in ld" :
                                             "kruskal: total weight does not fit in f64";
        return kruskal_edges_with_sum(vertices, edges, ExactSum{}, [](const ExactSum& total) {
            return total.value(overflow);
        });
    }
}

template<class Cost = ll, class ExactSum = void, class Range, class Size = ll, class Base = ll>
MinimumSpanningForest<Cost> checked_kruskal(Size count, const Range& input, Base index_base = 0) {
    const int vertices = checked_walk_size(count, "kruskal");
    constexpr auto limit = static_cast<size_t>(numeric_limits<int>::max());
    constexpr bool sized = requires { input.size(); };
    vector<Edge<Cost>> edges;
    if constexpr (sized) {
        if (input.size() > limit) throw length_error("kruskal: too many edges");
        edges.reserve(input.size());
    }
    unordered_set<int> used_ids;
    ll next_auto_id = 0;
    for (const auto& item : input) {
        if constexpr (!sized) {
            if (edges.size() == limit) throw length_error("kruskal: too many edges");
        }
        using Item = std::remove_cvref_t<decltype(item)>;
        const int from = checked_graph_endpoint(std::get<0>(item), index_base, vertices, "kruskal");
        const int to = checked_graph_endpoint(std::get<1>(item), index_base, vertices, "kruskal");
        Cost cost = 1;
        if constexpr (std::tuple_size_v<Item> >= 3) {
            const auto weight = std::get<2>(item);
            if constexpr (numeric_limits<Cost>::is_integer && numeric_limits<decltype(weight)>::is_integer) {
                const bool fits = weight < 0
                    ? numeric_limits<Cost>::is_signed
                        && static_cast<i128>(weight) >= static_cast<i128>(numeric_limits<Cost>::lowest())
                    : static_cast<u128>(weight) <= static_cast<u128>(numeric_limits<Cost>::max());
                if (!fits)
                    throw out_of_range("kruskal: edge weight does not fit the element type");
            }
            cost = static_cast<Cost>(weight);
            if constexpr (std::floating_point<Cost>) {
                if (!std::isfinite(cost))
                    throw domain_error("kruskal: edge weight must be finite");
            }
        }
        int id = static_cast<int>(edges.size());
        if constexpr (std::tuple_size_v<Item> == 4) {
            const auto requested = std::get<3>(item);
            if (requested < 0) {
                next_auto_id = std::max(next_auto_id, static_cast<ll>(edges.size()));
                while (next_auto_id <= numeric_limits<int>::max()
                       && used_ids.contains(static_cast<int>(next_auto_id)))
                    ++next_auto_id;
                if (next_auto_id > numeric_limits<int>::max())
                    throw overflow_error("kruskal: no automatic edge ID available");
                id = static_cast<int>(next_auto_id++);
            } else {
                if (requested > numeric_limits<int>::max()) throw out_of_range("kruskal: invalid edge ID");
                id = static_cast<int>(requested);
            }
            if (!used_ids.insert(id).second)
                throw invalid_argument("kruskal: edge ids must be unique");
        }
        edges.push_back({from, to, cost, id});
    }
    return checked_kruskal_edges<ExactSum>(vertices, edges);
}

inline auto checked_kruskal(const auto& value) {
    if (value.directed()) throw invalid_argument("kruskal: expected an undirected graph");
    return checked_kruskal_edges(value.size(), value.native().edges);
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
#endif

#ifndef kuma_gen_without_tree_queries
#ifndef kuma_gen_without_weighted_tree_queries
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
#ifdef kuma_gen_struct_format
    template<class F>
    friend void kuma_describe(const LowestCommonAncestor& v, F&& visit) {
        visit("LowestCommonAncestor", [&](auto field) {
            field("up", v.up);
            field("depth", v.depth);
            field("root_distance", v.root_distance);
        });
    }
#endif
    /// up[k][v] は 2^k 個上の祖先頂点。存在しなければ -1。
    vector<vi> up;
    /// 根からの辺数（頂点番号を添字にする）。
    vi depth;
    /// 根からの辺重み和（頂点番号を添字にする）。
    vector<Cost> root_distance;

    /// 未構築のLCAオブジェクトを作る。
    LowestCommonAncestor() = default;

    /// 木を前処理し、祖先・距離クエリを準備する。
    explicit LowestCommonAncestor(const Graph<Cost>& tree, int root = 0) {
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
                root_distance[e.to] = root_distance[v] + e.cost;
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

#ifdef kuma_gen_struct_format
    template<class F>
    friend void kuma_describe(const TreeDiameterResult& v, F&& visit) {
        visit("TreeDiameterResult", [&](auto field) {
            field("from", v.from);
            field("to", v.to);
            field("distance", v.distance);
            field("path", v.path);
        });
    }
#endif
    /// 直径経路の始点（0-indexed）。未計算の既定状態は -1。
    int from = -1;
    /// 直径経路の終点（0-indexed）。未計算の既定状態は -1。
    int to = -1;
    /// `from`から`to`の辺重み和。
    Cost distance{};
    /// `from`から`to`の頂点列。両端を含む。
    vi path;
};

namespace ac_graph_detail {
template<class Distance, class Cost>
TreeDiameterResult<Distance> tree_diameter_with_distance(const Graph<Cost>& tree) {
    assert(is_tree(tree));
    auto farthest = [&](int source) {
        vector<Distance> distance(tree.n);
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
                if constexpr (std::same_as<Distance, Cost>) distance[e.to] = distance[v] + e.cost;
                else {
                    distance[e.to] = distance[v];
                    distance[e.to] += e.cost;
                }
                stack.push_back(e.to);
            }
        }
        int vertex = source;
        for (int v = 0; v < tree.n; ++v) {
            if constexpr (std::same_as<Distance, Cost>) {
                if (distance[vertex] < distance[v]) vertex = v;
            } else if ((distance[vertex] - distance[v]).is_negative()) vertex = v;
        }
        return tuple{vertex, std::move(distance), std::move(parent)};
    };

    auto [from, ignored_distance, ignored_parent] = farthest(0);
    auto [to, distance, parent] = farthest(from);
    vi path;
    for (int v = to; v != -1; v = parent[v]) path.push_back(v);
    reverse(path.begin(), path.end());
    return {from, to, distance[to], std::move(path)};
}
}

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
template<class Cost>
TreeDiameterResult<Cost> tree_diameter(const Graph<Cost>& tree) {
    return ac_graph_detail::tree_diameter_with_distance<Cost>(tree);
}
#endif
#endif

#ifndef kuma_gen_tree_only
/// グラフ内の1つの閉路を、周回する頂点列と各移動に使う辺 ID で表す値です。閉路があることの証拠や、その辺を取り出すときに使います。
struct GraphCycle {

#ifdef kuma_gen_struct_format
    template<class F>
    friend void kuma_describe(const GraphCycle& v, F&& visit) {
        visit("GraphCycle", [&](auto field) {
            field("vertices", v.vertices);
            field("edge_ids", v.edge_ids);
        });
    }
#endif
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

#endif // kuma_gen_tree_only

#endif

#ifndef kuma_gen_tree_only
#ifndef kuma_gen_without_functional_graph
/// 各頂点から次の頂点が1つだけ決まるグラフを、周期部分とそこへ流れ込む部分に分解した結果です。どの周期へ何回の遷移で入るかをまとめて調べるときに使います。
struct FunctionalGraphInfo {

#ifdef kuma_gen_struct_format
    template<class F>
    friend void kuma_describe(const FunctionalGraphInfo& v, F&& visit) {
        visit("FunctionalGraphInfo", [&](auto field) {
            field("cycle_id", v.cycle_id);
            field("distance_to_cycle", v.distance_to_cycle);
            field("cycle_entry", v.cycle_entry);
            field("cycles", v.cycles);
        });
    }
#endif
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

#ifdef kuma_gen_struct_format
    template<class F>
    friend void kuma_describe(const FunctionalGraphOrbit& v, F&& visit) {
        visit("FunctionalGraphOrbit", [&](auto field) {
            field("route", v.route);
            field("cycle_begin", v.cycle_begin);
            field("cycle_length", v.cycle_length);
        });
    }
#endif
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

namespace ac_graph_detail {
inline vector<vi> functional_jump_table(const vi& next, int bits) {
    vector<vi> table(bits, vi(next.size()));
    table[0] = next;
    for (int k = 1; k < bits; ++k)
        for (int v = 0; v < static_cast<int>(next.size()); ++v)
            table[k][v] = table[k - 1][table[k - 1][v]];
    return table;
}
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
#ifdef kuma_gen_struct_format
    template<class F>
    friend void kuma_describe(const FunctionalGraphDoubling& v, F&& visit) {
        visit("FunctionalGraphDoubling", [&](auto field) {
            field("jump_table", v.jump_table);
        });
    }
#endif
    vector<vi> jump_table;

    /// 未構築のダブリング表を作る。
    FunctionalGraphDoubling() = default;

    /// `next[v]` を `bits` 段前処理し、最大 `2^bits-1` 回の遷移に備える。
    explicit FunctionalGraphDoubling(const vi& next, int bits = 60) {
        assert(1 <= bits && bits <= 64);
        for (int v : next) assert(0 <= v && v < static_cast<int>(next.size()));
        jump_table = ac_graph_detail::functional_jump_table(next, bits);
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
inline int checked_functional_vertex(ll vertex, int size, const char* error) {
    if (vertex < 0 || vertex >= size) throw out_of_range(error);
    return static_cast<int>(vertex);
}

template<class Vertex>
requires (numeric_limits<Vertex>::is_integer && numeric_limits<Vertex>::digits > numeric_limits<ll>::digits)
int checked_functional_vertex(Vertex vertex, int size, const char* error) {
    if (vertex < 0 || size <= 0 || static_cast<u128>(vertex) >= static_cast<u128>(size))
        throw out_of_range(error);
    return static_cast<int>(vertex);
}

template<class Range>
decltype(auto) checked_functional_next(const Range& next, i128 count) {
    if (count < 0 || count > numeric_limits<int>::max())
        throw length_error("functional_graph: too many vertices");
    for (const auto to : next)
        if (to < 0 || to >= static_cast<ll>(count))
            throw out_of_range("functional_graph: invalid destination");
    if constexpr (std::same_as<Range, vi>) return (next);
    else {
        vi converted;
        converted.reserve(static_cast<size_t>(count));
        for (const auto to : next) converted.push_back(static_cast<int>(to));
        return converted;
    }
}

template<class Range>
decltype(auto) checked_functional_next(const Range& next) {
    return checked_functional_next(next, next.size());
}
}

class CheckedFunctionalGraphDoubling {
    vector<vi> table_;

    template<class Bits>
    static int checked_bits(Bits bits) {
        if (bits < 1 || bits > 128) throw out_of_range("functional_graph_doubling: bits must be in [1, 128]");
        return static_cast<int>(bits);
    }

    int checked_jump(auto vertex, u128 steps, bool negative) const {
        int result = ac_graph_detail::checked_functional_vertex(vertex, size(), "functional_graph_doubling: invalid vertex");
        if (negative || (bits() < 128 && (steps >> bits()) != 0))
            throw out_of_range("functional_graph_doubling: steps do not fit in the table");
        for (int k = 0; steps != 0; ++k, steps >>= 1)
            if (steps & 1) result = table_[k][result];
        return result;
    }

public:
    CheckedFunctionalGraphDoubling() = default;

    template<class Range, class Bits = ll>
    explicit CheckedFunctionalGraphDoubling(const Range& next, Bits bits = 60)
        : table_(ac_graph_detail::functional_jump_table(ac_graph_detail::checked_functional_next(next),
                                                        checked_bits(bits))) {}

    int size() const { return table_.empty() ? 0 : static_cast<int>(table_[0].size()); }
    int bits() const { return static_cast<int>(table_.size()); }
    vector<vi> jump_table() const { return table_; }

    template<class Vertex = ll>
    int jump(Vertex vertex, ll steps) const {
        return checked_jump(vertex, static_cast<ull>(steps), steps < 0);
    }

    template<class Vertex = ll>
    int jump_unsigned(Vertex vertex, ull steps) const {
        return checked_jump(vertex, steps, false);
    }

    template<class Vertex, class Steps>
    int jump_wide(Vertex vertex, Steps steps) const {
        return checked_jump(vertex, static_cast<u128>(steps), steps < 0);
    }
};

namespace ac_graph_detail {
template<class Range, class Vertex = ll>
FunctionalGraphOrbit checked_functional_orbit(const Range& next, Vertex start) {
    const auto& converted = checked_functional_next(next);
    const int origin = checked_functional_vertex(start, static_cast<int>(converted.size()),
                                               "functional_graph_orbit: invalid start vertex");
    return ::functional_graph_orbit(converted, origin);
}

inline int checked_functional_orbit_at_unsigned(const FunctionalGraphOrbit& orbit, ull steps) {
    if (orbit.route.empty()) throw out_of_range("functional_graph_orbit: no start vertex");
    return orbit.at(steps);
}

inline int checked_functional_orbit_at(const FunctionalGraphOrbit& orbit, ll steps) {
    if (steps < 0) throw out_of_range("functional_graph_orbit: negative steps");
    return checked_functional_orbit_at_unsigned(orbit, static_cast<ull>(steps));
}

template<class Steps>
int checked_functional_orbit_at_wide(const FunctionalGraphOrbit& orbit, Steps steps) {
    if (steps < 0) throw out_of_range("functional_graph_orbit: negative steps");
    const auto count = static_cast<u128>(steps);
    if (count <= numeric_limits<ull>::max())
        return checked_functional_orbit_at_unsigned(orbit, static_cast<ull>(count));
    if (orbit.route.empty()) throw out_of_range("functional_graph_orbit: no start vertex");
    const auto offset = (count - static_cast<u128>(orbit.cycle_begin)) % static_cast<u128>(orbit.cycle_length);
    return orbit.route[orbit.cycle_begin + static_cast<int>(offset)];
}
}

#endif // kuma_gen_without_functional_graph
#endif // kuma_gen_tree_only

#ifndef kuma_gen_functional_graph_only
// ---------------------------------------------------------------------------
// print / pr / cerr / ostringstream support for every public graph type.
// write_graph is the judge-input-like edge format; these operators are a
// descriptive representation intended for inspection and debugging.
// ---------------------------------------------------------------------------

#ifndef kuma_gen_tree_only
template <class Cost>
ostream& operator<<(ostream& os, const Edge<Cost>& edge) {
    return os << "Edge{from=" << edge.from << ", to=" << edge.to
              << ", cost=" << edge.cost << ", id=" << edge.id << '}';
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

#endif // kuma_gen_tree_only

#ifndef kuma_gen_without_tree_queries
inline ostream& operator<<(ostream& os, const TreeInfo& result) {
    return os << "TreeInfo{parent=" << result.parent
              << ", parent_edge=" << result.parent_edge
              << ", depth=" << result.depth
              << ", order=" << result.order
              << ", subtree_size=" << result.subtree_size << '}';
}
#endif

#ifndef kuma_gen_tree_only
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

#endif // kuma_gen_tree_only

#ifndef kuma_gen_without_weighted_tree_queries
template <class Cost>
ostream& operator<<(ostream& os, const MinimumSpanningForest<Cost>& result) {
    return os << "MinimumSpanningForest{cost=" << result.cost
              << ", edge_ids=" << result.edge_ids
              << ", components=" << result.components << '}';
}
#endif

#ifndef kuma_gen_without_tree_queries
#ifndef kuma_gen_without_weighted_tree_queries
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
#endif
#endif

#ifndef kuma_gen_tree_only
inline ostream& operator<<(ostream& os, const GraphCycle& result) {
    return os << "GraphCycle{vertices=" << result.vertices
              << ", edge_ids=" << result.edge_ids << '}';
}

inline ostream& operator<<(ostream& os, const EulerTrail& result) {
    return os << "EulerTrail{vertices=" << result.vertices
              << ", edge_ids=" << result.edge_ids << '}';
}

#endif // kuma_gen_tree_only

#endif

#ifndef kuma_gen_tree_only
#ifndef kuma_gen_without_functional_graph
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

#endif // kuma_gen_without_functional_graph
#endif // kuma_gen_tree_only
#endif // kuma_gen_dfs_only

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

#ifndef kuma_gen_dfs_only
#ifndef kuma_gen_functional_graph_only
#ifndef kuma_gen_tree_only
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

#endif // kuma_gen_tree_only

#ifndef kuma_gen_without_tree_queries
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
#endif

namespace ac_graph_detail {
#ifndef kuma_gen_without_tree_queries
template<class Index>
requires numeric_limits<Index>::is_integer
inline int checked_heavy_light_index(Index value) {
    if (value < 0 || value > std::numeric_limits<int>::max())
        throw std::out_of_range("heavy_light: index out of range");
    return static_cast<int>(value);
}

template<class Vertex>
HeavyLightDecomposition checked_heavy_light(
        const std::vector<std::vector<Vertex>>& adjacency, long long root) {
    auto tree = checked_adjacency_tree(adjacency, root, "heavy_light", false);
    return HeavyLightDecomposition(tree, static_cast<int>(root));
}
#endif

#ifndef kuma_gen_without_tree_validation
template<class Vertex>
Graph<i128> checked_query_tree(const vector<vector<Vertex>>& adjacency, ll root, const char* operation) {
    auto tree = checked_adjacency_tree<Vertex, i128>(adjacency, root, operation, true);
    if (!is_tree(tree)) throw invalid_argument(string(operation) + ": expected a connected tree");
    return tree;
}

template<class Vertex, class Cost>
Graph<i128> checked_query_tree(const vector<vector<pair<Vertex, Cost>>>& adjacency,
                              ll root, const char* operation) {
    vector<vector<Vertex>> endpoints(adjacency.size());
    for (size_t from = 0; from < adjacency.size(); ++from) {
        endpoints[from].reserve(adjacency[from].size());
        for (const auto& edge : adjacency[from]) endpoints[from].push_back(edge.first);
    }
    auto tree = checked_query_tree(endpoints, root, operation);
    for (int from = 0; from < tree.n; ++from)
        for (size_t index = 0; index < tree[from].size(); ++index) {
            auto& edge = tree[from][index];
            edge.cost = adjacency[from][index].second;
            auto& original = tree.edges[edge.id];
            if (from < edge.to) original.cost = edge.cost;
            else if (original.cost != edge.cost)
                throw invalid_argument(string(operation) + ": reciprocal weights differ");
        }
    return tree;
}
#endif

#ifndef kuma_gen_without_tree_queries
template<class Row>
TreeInfo checked_tree_info(const vector<Row>& adjacency, ll root = 0) {
    const auto tree = checked_query_tree(adjacency, root, "tree_info");
    return ::tree_info(tree, static_cast<int>(root));
}

#ifndef kuma_gen_without_weighted_tree_queries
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
#endif
#endif

#ifndef kuma_gen_tree_only
struct CheckedEulerTrailResult {

#ifdef kuma_gen_struct_format
    template<class F>
    friend void kuma_describe(const CheckedEulerTrailResult& v, F&& visit) {
        visit("CheckedEulerTrailResult", [&](auto field) {
            field("found", v.found);
            field("vertices", v.vertices);
            field("edge_ids", v.edge_ids);
        });
    }
#endif
    bool found;
    vi vertices;
    vi edge_ids;
};
using CheckedCycleResult = CheckedEulerTrailResult;

#endif // kuma_gen_tree_only

#ifndef kuma_gen_without_tree_queries
inline TreeInfo checked_tree_info(const auto& tree, ll root = 0) {
    const auto& native = checked_native_tree(tree, root, "tree_info");
    return ::tree_info(native, static_cast<int>(root));
}

#ifndef kuma_gen_without_weighted_tree_queries
inline TreeDiameterResult<ll> checked_tree_diameter(const auto& tree) {
    const auto& native = checked_native_tree(tree, 0, "tree_diameter");
    return checked_wide_tree_diameter(widen_graph_costs(native));
}
#endif

inline HeavyLightDecomposition checked_heavy_light(const auto& tree, ll root) {
    const auto& native = checked_native_tree(tree, root, "heavy_light");
    return HeavyLightDecomposition(native, static_cast<int>(root));
}
#endif

#ifndef kuma_gen_tree_only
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

inline CheckedConnectedComponents checked_connected_components(const auto& graph) {
    if (graph.directed()) throw invalid_argument("connected_components: expected an undirected graph");
    return CheckedConnectedComponents(::connected_components(graph.native()));
}

class CheckedStronglyConnectedComponents : public CheckedComponents<StronglyConnectedComponents> {
    vector<pair<int, int>> cross_edges_;

public:
    explicit CheckedStronglyConnectedComponents(const auto& graph)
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

template<class Range, class Base>
Graph<> checked_walk_graph(int size, const Range& edges, bool directed, Base index_base, const char* operation) {
    constexpr auto largest = numeric_limits<int>::max();
    constexpr bool sized = requires { edges.size(); };
    if constexpr (sized) {
        if (edges.size() > static_cast<size_t>(largest)) throw length_error(string(operation) + ": too many edges");
    }
    Graph<> graph(size, directed);
    for (const auto& edge : edges) {
        if constexpr (!sized) {
            if (graph.edges.size() == static_cast<size_t>(largest)) throw length_error(string(operation) + ": too many edges");
        }
        using Item = std::remove_cvref_t<decltype(edge)>;
        if constexpr (std::tuple_size_v<Item> >= 3) {
            const auto& weight = std::get<2>(edge);
            if constexpr (std::floating_point<std::remove_cvref_t<decltype(weight)>>)
                if (!std::isfinite(weight))
                    throw invalid_argument(string(operation) + ": expected finite edge weight");
        }
        const int from = checked_graph_endpoint(std::get<0>(edge), index_base, size, operation);
        const int to = checked_graph_endpoint(std::get<1>(edge), index_base, size, operation);
        const size_t entries = !directed && from == to ? 2 : 1;
        if (graph[from].size() > static_cast<size_t>(largest) - entries
                || (!directed && from != to && graph[to].size() >= static_cast<size_t>(largest)))
            throw length_error(string(operation) + ": too many incident edges");
        const auto id = [&] {
            if constexpr (std::tuple_size_v<Item> == 4) return std::get<3>(edge);
            else return -1;
        }();
        if (id > largest) throw out_of_range(string(operation) + ": invalid edge ID");
        graph.add_edge(from, to, 1, id < 0 ? -1 : static_cast<int>(id));
    }
    return graph;
}

template<class Vertex>
int checked_euler_start(Vertex start, int size) {
    if constexpr (numeric_limits<Vertex>::is_signed)
        if (start == -1) return -1;
    return checked_distance_vertex(start, size, "euler_trail: invalid start");
}

template<class Range, class Size = ll, class Vertex = ll, class Base = ll>
CheckedEulerTrailResult checked_euler_trail(Size size, const Range& edges, bool directed, Vertex start, Base index_base = 0) {
    const int vertices = checked_walk_size(size, "euler_trail");
    const int origin = checked_euler_start(start, vertices);
    const auto graph = checked_walk_graph(vertices, edges, directed, index_base, "euler_trail");
    auto result = ::euler_trail(graph, origin);
    if (!result) return {false, {}, {}};
    return {true, std::move(result->vertices), std::move(result->edge_ids)};
}

template<class Range, class Size = ll, class Base = ll>
CheckedCycleResult checked_find_cycle(Size size, const Range& edges, bool directed, Base index_base = 0) {
    const auto graph = checked_walk_graph(checked_walk_size(size, "find_cycle"), edges, directed, index_base, "find_cycle");
    auto result = ::find_cycle(graph);
    if (!result) return {false, {}, {}};
    return {true, std::move(result->vertices), std::move(result->edge_ids)};
}

template<class Range, class Size = ll, class Base = ll>
LowLinkResult checked_low_link(Size size, const Range& edges, Base index_base = 0) {
    const auto graph = checked_walk_graph(checked_walk_size(size, "low_link"), edges, false, index_base, "low_link");
    return ::low_link(graph);
}

inline CheckedCycleResult checked_find_cycle(const auto& value) {
    auto result = ::find_cycle(value.native());
    if (!result) return {false, {}, {}};
    return {true, std::move(result->vertices), std::move(result->edge_ids)};
}

template<class Vertex = ll>
inline CheckedEulerTrailResult checked_euler_trail(const auto& value, Vertex start) {
    const int origin = checked_euler_start(start, value.size());
    auto result = ::euler_trail(value.native(), origin);
    if (!result) return {false, {}, {}};
    return {true, std::move(result->vertices), std::move(result->edge_ids)};
}

inline LowLinkResult checked_low_link(const auto& value) {
    if (value.directed()) throw invalid_argument("low_link: expected an undirected graph");
    return ::low_link(value.native());
}

inline vi checked_connected_component_ids(const auto& value) {
    if (value.directed()) throw invalid_argument("connected_component_ids: expected an undirected graph");
    return ::connected_components(value.native()).id;
}

inline pair<bool, vi> checked_bipartite_colors(const auto& value) {
    if (value.directed()) throw invalid_argument("bipartite_colors: expected an undirected graph");
    auto result = ::bipartite_coloring(value.native());
    if (!result) return {false, {}};
    return {true, std::move(*result)};
}

inline optional<vi> checked_bipartite_coloring(const auto& value) {
    if (value.directed()) throw invalid_argument("bipartite_coloring: expected an undirected graph");
    return ::bipartite_coloring(value.native());
}

template<class Range, class Size = ll, class Base = ll>
bool checked_is_tree(Size size, const Range& edges, bool directed, Base index_base = 0) {
    const auto graph = checked_walk_graph(checked_walk_size(size, "is_tree"), edges, directed, index_base, "is_tree");
    return ::is_tree(graph);
}

#ifndef kuma_gen_without_tree_validation
template<class Row>
bool checked_is_tree(const vector<Row>& adjacency) {
    const auto n = adjacency.size();
    if (n == 0) return false;
    if (n > static_cast<size_t>(numeric_limits<int>::max()))
        throw length_error("is_tree: too many vertices");
    for (const auto& row : adjacency)
        for (const auto& entry : row) {
            const auto to = [&] {
                if constexpr (numeric_limits<typename Row::value_type>::is_integer) return entry;
                else return std::get<0>(entry);
            }();
            (void)checked_distance_vertex(to, static_cast<int>(n), "is_tree: invalid neighbor");
        }
    try {
        (void)checked_query_tree(adjacency, 0, "is_tree");
        return true;
    } catch (const invalid_argument&) {
        return false;
    }
}
#endif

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

inline pair<bool, vi> checked_topological_order(const auto& value) {
    if (!value.directed()) return {false, {}};
    auto result = ::topological_sort(value.native());
    if (!result) return {false, {}};
    return {true, std::move(*result)};
}

inline optional<vi> checked_topological_sort(const auto& value) {
    if (!value.directed()) return nullopt;
    return ::topological_sort(value.native());
}

inline pair<bool, vi> checked_grundy_dag(const auto& graph) {
    auto result = ::grundy_dag(graph);
    if (!result) return {false, {}};
    return {true, std::move(*result)};
}

template<class Vertex>
pair<bool, vi> checked_grundy_dag(const vector<vector<Vertex>>& input) {
    return checked_grundy_dag(checked_directed_adjacency(input, "grundy_dag"));
}

inline vvi checked_condensation_graph(const auto& graph) {
    return ::to_adjacency_list(::condensation_graph(graph, ::strongly_connected_components(graph)));
}

template<class Index>
int check_condensation_ids(const auto& graph, const vector<Index>& ids) {
    if (static_cast<size_t>(graph.n) != ids.size())
        throw invalid_argument("condensation_graph: expected one component ID per vertex");
    const auto components = ::strongly_connected_components(graph);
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
    }
    for (const auto& edge : graph.edges)
        if (ids[edge.from] > ids[edge.to])
            throw invalid_argument("condensation_graph: IDs must be in topological order");
    return components.count();
}

template<class Index>
vvi checked_condensation_graph(const auto& graph, const vector<Index>& ids) {
    return ::to_adjacency_list(condensation_edges<Graph<>>(graph, ids, check_condensation_ids(graph, ids)));
}

inline CheckedGraph checked_condensation_graph(const auto& graph,
                                              const CheckedStronglyConnectedComponents& scc) {
    if (!graph.directed())
        throw invalid_argument("condensation_graph: expected a directed graph");
    const auto& input = graph.native();
    return condensation_edges<CheckedGraph>(input, scc.id, check_condensation_ids(input, scc.id));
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
#endif // kuma_gen_tree_only

}  // namespace ac_graph_detail

#ifndef kuma_gen_without_tree_queries
#ifndef kuma_gen_without_weighted_tree_queries
class CheckedLowestCommonAncestor {
#ifdef kuma_gen_struct_format
    template<class F>
    friend void kuma_describe(const CheckedLowestCommonAncestor& v, F&& visit) {
        kuma_describe(v.ancestors_, visit);
    }
#endif
    LowestCommonAncestor<i128> ancestors_;

    int vertex(ll id) const { return ac_graph_detail::checked_distance_vertex(id, size()); }

public:
    CheckedLowestCommonAncestor() = default;

    template<class Row>
    explicit CheckedLowestCommonAncestor(const vector<Row>& adjacency, ll root = 0)
        : ancestors_(ac_graph_detail::checked_query_tree(adjacency, root, "lowest_common_ancestor"),
                     static_cast<int>(root)) {}

    template<std::integral Cost>
    explicit CheckedLowestCommonAncestor(const ac_graph_detail::CheckedGraphAs<Cost>& tree, ll root = 0)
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

    template<class Steps>
    requires (numeric_limits<Steps>::is_integer && numeric_limits<Steps>::digits > numeric_limits<ll>::digits)
    int kth_ancestor(ll v, Steps steps) const {
        const ll bounded = steps < 0 ? -1 : static_cast<ll>(
            std::min<u128>(static_cast<u128>(steps), numeric_limits<ll>::max()));
        return kth_ancestor(v, bounded);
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
#endif

#endif // kuma_gen_without_tree_queries
#endif // kuma_gen_functional_graph_only
#endif // kuma_gen_dfs_only
