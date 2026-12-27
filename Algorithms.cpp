#include "Algorithms.h"
#include <algorithm>
#include <queue>
#include <tuple>
#include <functional>
#include <limits>
#include <utility>

using namespace std;

using AdjList = vector<vector<pair<int, long long>>>;

static AdjList buildAdjList(const Graph& graph) {
    AdjList adj(graph.names.size());

    for (const Edge& e : graph.edges) {
        adj[e.u].push_back({e.v, e.weight});
        adj[e.v].push_back({e.u, e.weight});
    }

    return adj;
}

MSTResult minimumSpanningTree(const Graph& graph) {
    int n = static_cast<int>(graph.names.size());
    auto adj = buildAdjList(graph);

    vector<bool> visited(n, false);

    using Item = tuple<long long, int, int>;
    priority_queue<Item, vector<Item>,
                   greater<Item>> pq;

    MSTResult result{true, 0, {}};

    pq.push({0, -1, 0});
    int count = 0;

    while (!pq.empty() && count < n) {
        auto [weight, from, to] = pq.top();
        pq.pop();

        if (visited[to])
            continue;

        visited[to] = true;
        ++count;

        if (from != -1) {
            result.selectedEdges.push_back(
                {from, to, weight});
            result.totalWeight += weight;
        }

        for (auto [next, w] : adj[to]) {
            if (!visited[next])
                pq.push({w, to, next});
        }
    }

    if (count != n)
        return {false, 0, {}};

    return result;
}

PathResult shortestPath(const Graph& graph,
                        int source, int target) {
    int n = static_cast<int>(graph.names.size());
    auto adj = buildAdjList(graph);

    const long long INF =
        numeric_limits<long long>::max();

    vector<long long> dist(n, INF);
    vector<bool> reached(n, false);
    vector<int> parent(n, -1);

    using Item = pair<long long, int>;
    priority_queue<Item, vector<Item>,
                   greater<Item>> pq;

    dist[source] = 0;
    reached[source] = true;
    pq.push({0, source});

    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();

        if (d != dist[u])
            continue;

        if (u == target)
            break;

        for (auto [v, w] : adj[u]) {
            if (d > INF - w)
                continue;

            long long candidate = d + w;

            if (!reached[v] || candidate < dist[v]) {
                dist[v] = candidate;
                reached[v] = true;
                parent[v] = u;
                pq.push({dist[v], v});
            }
        }
    }

    if (!reached[target])
        return {false, 0, {}};

    vector<int> path;

    for (int v = target; v != -1; v = parent[v])
        path.push_back(v);

    reverse(path.begin(), path.end());

    return {true, dist[target], path};
}
