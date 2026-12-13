#pragma once
// Library: https://github.com/facedolid/atcoder-headers

#include "ac_graph_path.hpp"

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

template <bool WideOffsets = false, bool ByMove = false, class Grid, class Passable, class Dirs>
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
        if constexpr (!ByMove)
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
            if (out_grid(nr, nc, h, w)) continue;
            if constexpr (!ByMove)
                if (!passable(grid[nr][nc])) continue;
            const int v = grid_id(nr, nc, w);
            if (result.dist[v] != INF) continue;
            if constexpr (ByMove)
                if (!passable(r, c, nr, nc)) continue;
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

namespace ac_graph_detail {
template<class Row = ll, class Col = ll, class Width = ll>
inline int checked_grid_id(Row row, Col col, Width width) {
    const auto limit = numeric_limits<int>::max();
    if (width <= 0 || width > limit || row < 0 || col < 0 || col >= width
            || row > (limit - col) / width)
        throw out_of_range("grid_id: invalid coordinate or width");
    return ::grid_id(static_cast<int>(row), static_cast<int>(col), static_cast<int>(width));
}

template<class Vertex = ll, class Width = ll>
inline pii checked_grid_rc(Vertex id, Width width) {
    const auto limit = numeric_limits<int>::max();
    if (id < 0 || id > limit || width <= 0 || width > limit)
        throw out_of_range("grid_rc: invalid vertex or width");
    return ::grid_rc(static_cast<int>(id), static_cast<int>(width));
}

inline int checked_grid_cell_count(auto height, auto width) {
    if (height <= 0 || width <= 0 || height > numeric_limits<int>::max() / width)
        throw out_of_range("grid: invalid shape or too many cells");
    return static_cast<int>(height * width);
}

template<class Row>
pii checked_grid_shape(const vector<Row>& board, bool distances_only = false) {
    const size_t height = board.size();
    const char* invalid_shape = "grid: invalid shape or too many cells";
    if (height == 0 || height > static_cast<size_t>(numeric_limits<int>::max()))
        throw out_of_range(distances_only ? "grid_bfs_dist: invalid height" : invalid_shape);
    const size_t width = board.front().size();
    if (width == 0 || width > static_cast<size_t>(numeric_limits<int>::max()) / height)
        throw out_of_range(distances_only ? "grid_bfs_dist: invalid width or too many cells" : invalid_shape);
    for (const auto& row : board)
        if (row.size() != width)
            throw invalid_argument(distances_only ? "grid_bfs_dist: rows must have equal length"
                                                  : "grid: rows must have equal length");
    return {static_cast<int>(height), static_cast<int>(width)};
}

class CheckedGridBfs {

#ifdef kuma_gen_struct_format
    template<class F>
    friend void kuma_describe(const CheckedGridBfs& v, F&& visit) {
        auto rows = std::views::iota(0, v.height_) | std::views::transform([&](int row) {
            return std::views::iota(0, v.width_) | std::views::transform([&, row](int col) {
                const ll d = v.result_.dist[row * v.width_ + col];
                return d == v.result_.inf ? std::optional<ll>{} : std::optional<ll>{d};
            });
        });
        visit("GridBfsResult", [&](auto field) {
            field("height", v.height_);
            field("width", v.width_);
            field("dist", rows);
            field("parent", v.result_.parent);
            field("parent_edge", v.result_.parent_edge);
        });
    }
#endif
    ShortestPathResult<ll> result_;
    int height_, width_;

    int cell(auto r, auto c) const {
        const int row = checked_distance_vertex(r, height_, "grid_bfs: invalid cell");
        const int col = checked_distance_vertex(c, width_, "grid_bfs: invalid cell");
        return ::grid_id(row, col, width_);
    }

public:
    CheckedGridBfs(ShortestPathResult<ll> result, int height, int width)
        : result_(std::move(result)), height_(height), width_(width) {}

    const auto& native() const { return result_; }
    int height() const { return height_; }
    int width() const { return width_; }
    vi parent() const { return result_.parent; }
    vi parent_edge() const { return result_.parent_edge; }
    bool reachable(auto r, auto c) const { return result_.reachable(cell(r, c)); }

    pair<bool, ll> distance(auto r, auto c) const {
        const ll d = result_.dist[cell(r, c)];
        if (d == result_.inf) return {false, 0};
        return {true, d};
    }

    vector<pii> path_to(auto r, auto c) const {
        const auto path = result_.path_to(cell(r, c));
        vector<pii> coordinates;
        coordinates.reserve(path.size());
        for (int id : path) coordinates.push_back(::grid_rc(id, width_));
        return coordinates;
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

template<class Starts>
vi checked_grid_starts(const Starts& starts, int height, int width,
                       const char* error = "grid_bfs: invalid source") {
    vi ids;
    if constexpr (requires { starts.size(); }) ids.reserve(starts.size());
    for (const auto& start : starts) {
        if constexpr (numeric_limits<std::remove_cvref_t<decltype(start)>>::is_integer) {
            ids.push_back(checked_distance_vertex(start, height * width, error));
        } else {
            const auto [r, c] = start;
            const int row = checked_distance_vertex(r, height, error);
            const int col = checked_distance_vertex(c, width, error);
            ids.push_back(::grid_id(row, col, width));
        }
    }
    return ids;
}

template<class Dirs>
vector<pair<ll, ll>> checked_grid_directions(const Dirs& dirs, int height, int width) {
    vector<pair<ll, ll>> offsets;
    const auto usable = [](auto offset, int extent) {
        if constexpr (numeric_limits<decltype(offset)>::is_signed)
            return -extent < offset && offset < extent;
        else
            return offset < static_cast<unsigned int>(extent);
    };
    for (const auto& [dr, dc] : dirs)
        if (usable(dr, height) && usable(dc, width))
            offsets.emplace_back(dr, dc);
    return offsets;
}

template<class Grid, class Starts, class Passable, class Dirs = decltype(kGrid4)>
requires (!numeric_limits<Starts>::is_integer)
CheckedGridBfs checked_grid_bfs(const Grid& board, const Starts& starts,
                                Passable passable, const Dirs& dirs = kGrid4, bool distances_only = false) {
    const auto [height, width] = checked_grid_shape(board, distances_only);
    const auto ids = checked_grid_starts(starts, height, width, distances_only
        ? "grid_bfs_dist: invalid source" : "grid_bfs: invalid source");
    const auto offsets = checked_grid_directions(dirs, height, width);
    if constexpr (is_same_v<Passable, char>) {
        return CheckedGridBfs(grid_bfs_impl<true>(board, ids,
            [passable](char cell) { return cell != passable; }, offsets), height, width);
    } else {
        return CheckedGridBfs(grid_bfs_impl<true>(board, ids, passable, offsets), height, width);
    }
}

template<class Grid, class Passable, class Dirs = decltype(kGrid4), class Row = ll, class Col = ll>
requires (numeric_limits<Row>::is_integer && numeric_limits<Col>::is_integer)
CheckedGridBfs checked_grid_bfs(const Grid& board, Row row, Col col,
                                Passable passable, const Dirs& dirs = kGrid4, bool distances_only = false) {
    return checked_grid_bfs(board, vector<pair<Row, Col>>{{row, col}}, std::move(passable), dirs, distances_only);
}

template<class Grid, class Starts, class CanMove, class Dirs = decltype(kGrid4)>
requires (!numeric_limits<Starts>::is_integer)
CheckedGridBfs checked_grid_bfs_if(const Grid& board, const Starts& starts,
                                   CanMove can_move, const Dirs& dirs = kGrid4) {
    const auto [height, width] = checked_grid_shape(board);
    const auto ids = checked_grid_starts(starts, height, width, "grid_bfs_if: invalid source");
    const auto offsets = checked_grid_directions(dirs, height, width);
    return CheckedGridBfs(grid_bfs_impl<true, true>(board, ids, can_move, offsets), height, width);
}

template<class Grid, class Row, class Col, class CanMove, class Dirs = decltype(kGrid4)>
requires (numeric_limits<Row>::is_integer && numeric_limits<Col>::is_integer)
CheckedGridBfs checked_grid_bfs_if(const Grid& board, Row row, Col col,
                                   CanMove can_move, const Dirs& dirs = kGrid4) {
    return checked_grid_bfs_if(board, vector<pair<Row, Col>>{{row, col}}, std::move(can_move), dirs);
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

inline void check_grid_graph_shape(const auto& graph, auto height, auto width) {
    if (checked_grid_cell_count(height, width) != graph.size())
        throw invalid_argument("grid_from_graph: shape does not match vertex count");
}

template<class Height, class Width>
requires (numeric_limits<Height>::is_integer && numeric_limits<Width>::is_integer)
inline vs checked_grid_from_graph(const auto& graph, Height height, Width width,
                                  char floor = '.', char wall = '#') {
    check_grid_graph_shape(graph, height, width);
    return ::grid_from_graph(graph.native(), static_cast<int>(height), static_cast<int>(width), floor, wall);
}

template<class Height, class Width>
requires (numeric_limits<Height>::is_integer && numeric_limits<Width>::is_integer)
inline vs checked_grid_from_graph(const auto& graph, Height height, Width width, const vb& mask,
                                  char floor = '.', char wall = '#') {
    check_grid_graph_shape(graph, height, width);
    if (mask.size() != static_cast<size_t>(graph.size()))
        throw invalid_argument("grid_from_graph: mask does not match vertex count");
    return ::grid_from_graph(graph.native(), static_cast<int>(height), static_cast<int>(width), mask, floor, wall);
}

template<class Height, class Width, class Passable>
requires (numeric_limits<Height>::is_integer && numeric_limits<Width>::is_integer && invocable<Passable&, int>)
vs checked_grid_from_graph(const auto& graph, Height height, Width width, Passable passable,
                           char floor = '.', char wall = '#') {
    check_grid_graph_shape(graph, height, width);
    return ::grid_from_graph(graph.native(), static_cast<int>(height), static_cast<int>(width),
                             std::move(passable), floor, wall);
}

inline vs checked_grid_from_graph(const auto& graph, const vs& board,
                                  char wall = '#', char floor = '.') {
    const auto [height, width] = checked_grid_shape(board);
    check_grid_graph_shape(graph, height, width);
    return ::grid_from_graph(graph.native(), board, wall, floor);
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
