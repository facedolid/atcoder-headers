#pragma once
// Library: https://github.com/facedolid/atcoder-headers

#include "ac.hpp"

/// ある始点、または始点集合から各頂点までの最短距離と、選ばれた経路の復元情報を表す結果です。reachable(v) で到達を判定してから dist[v] を使い、path_to(v) で始点からの頂点列を取り出します。
template <class Dist>
struct ShortestPathResult {

#ifdef kuma_gen_struct_format
    template<class F>
    friend void kuma_describe(const ShortestPathResult& v, F&& visit) {
        auto distances = std::views::iota(std::size_t{}, v.dist.size()) | std::views::transform([&](std::size_t i) {
            return v.dist[i] == v.inf ? std::optional<Dist>{} : std::optional<Dist>{v.dist[i]};
        });
        visit("ShortestPathResult", [&](auto field) {
            field("dist", distances);
            field("parent", v.parent);
            field("parent_edge", v.parent_edge);
        });
    }
#endif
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
