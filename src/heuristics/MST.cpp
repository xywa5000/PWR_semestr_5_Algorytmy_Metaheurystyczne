#include "tsp/heuristics/MST.hpp"
#include <limits>

namespace tsp::heuristics {

MSTResult MST::compute_prim(const core::DistanceMatrix& dist) {
    const std::size_t n = dist.dimension();
    if (n == 0) return {};

    std::vector<core::NodeId> parent(n, 0);
    std::vector<core::Distance> key(n, std::numeric_limits<core::Distance>::infinity());
    std::vector<bool> in_mst(n, false);

    key[0] = 0.0;
    parent[0] = 0;

    for (std::size_t count = 0; count < n; ++count) {
        core::Distance min_key = std::numeric_limits<core::Distance>::infinity();
        core::NodeId u = 0;

        for (core::NodeId v = 0; v < n; ++v) {
            if (!in_mst[v] && key[v] < min_key) {
                min_key = key[v];
                u = v;
            }
        }

        in_mst[u] = true;

        for (core::NodeId v = 0; v < n; ++v) {
            if (u != v && !in_mst[v]) {
                const auto d = dist.get(u, v);
                if (d < key[v]) {
                    parent[v] = u;
                    key[v] = d;
                }
            }
        }
    }

    core::Distance total_weight = 0.0;
    for (std::size_t i = 1; i < n; ++i) {
        total_weight += dist.get(i, parent[i]);
    }

    return {std::move(parent), total_weight};
}

static void dfs_preorder(
    core::NodeId u,
    const std::vector<std::vector<core::NodeId>>& adj,
    std::vector<bool>& visited,
    std::vector<core::NodeId>& order) {
    visited[u] = true;
    order.push_back(u);

    for (core::NodeId v : adj[u]) {
        if (!visited[v]) {
            dfs_preorder(v, adj, visited, order);
        }
    }
}

core::Tour MST::create_2approx_tour(const core::DistanceMatrix& dist) {
    const std::size_t n = dist.dimension();
    if (n == 0) return core::Tour{};
    if (n == 1) return core::Tour({0});

    const auto mst = compute_prim(dist);

    std::vector<std::vector<core::NodeId>> adj(n);
    for (std::size_t i = 1; i < n; ++i) {
        adj[mst.parent[i]].push_back(i);
        adj[i].push_back(mst.parent[i]);
    }

    std::vector<bool> visited(n, false);
    std::vector<core::NodeId> order;
    order.reserve(n);

    dfs_preorder(0, adj, visited, order);

    return core::Tour(std::move(order));
}

} // namespace tsp::heuristics
