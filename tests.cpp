#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "Algorithms.h"
#include <algorithm>
#include <functional>
#include <optional>
#include <set>

using namespace std;

static void checkMST(const Graph& g,
                     const MSTResult& r) {
    REQUIRE(r.exists);
    int n = static_cast<int>(g.names.size());

    REQUIRE(r.selectedEdges.size() == g.names.size() - 1);

    vector<int> parent(n);
    for (int i = 0; i < n; ++i)
        parent[i] = i;

    auto root = [&](int x) {
        while (parent[x] != x)
            x = parent[x];
        return x;
    };

    long long sum = 0;
    set<pair<int, int>> used;

    for (const Edge& e : r.selectedEdges) {
        bool found = false;

        for (const Edge& original : g.edges) {
            if (((e.u == original.u && e.v == original.v) ||
                 (e.u == original.v && e.v == original.u)) &&
                e.weight == original.weight)
                found = true;
        }

        REQUIRE(found);
        CHECK(used.insert({min(e.u, e.v),
                           max(e.u, e.v)}).second);

        int a = root(e.u);
        int b = root(e.v);

        REQUIRE(a != b);
        parent[a] = b;
        sum += e.weight;
    }

    for (int i = 0; i < n; ++i)
        CHECK(root(i) == root(0));

    CHECK(sum == r.totalWeight);
}

static void checkPath(const Graph& g,
                      const PathResult& r,
                      int s, int t) {
    REQUIRE(r.exists);
    REQUIRE_FALSE(r.vertices.empty());
    CHECK(r.vertices.front() == s);
    CHECK(r.vertices.back() == t);

    set<int> used;
    long long sum = 0;

    for (int v : r.vertices) {
        REQUIRE(v >= 0);
        REQUIRE(v < static_cast<int>(g.names.size()));
        CHECK(used.insert(v).second);
    }

    for (size_t i = 1; i < r.vertices.size(); ++i) {
        int a = r.vertices[i - 1];
        int b = r.vertices[i];
        bool found = false;

        for (const Edge& e : g.edges) {
            if ((e.u == a && e.v == b) ||
                (e.u == b && e.v == a)) {
                sum += e.weight;
                found = true;
                break;
            }
        }

        REQUIRE(found);
    }

    CHECK(sum == r.totalWeight);
}

static optional<long long> exhaustive(
    const Graph& g, int s, int t) {

    optional<long long> best;
    vector<bool> visited(g.names.size(), false);

    function<void(int, long long)> search =
        [&](int u, long long cost) {
            if (u == t) {
                if (!best || cost < *best)
                    best = cost;
                return;
            }

            visited[u] = true;

            for (const Edge& e : g.edges) {
                int v = -1;

                if (e.u == u)
                    v = e.v;
                else if (e.v == u)
                    v = e.u;

                if (v != -1 && !visited[v])
                    search(v, cost + e.weight);
            }

            visited[u] = false;
        };

    search(s, 0);
    return best;
}

static void checkOptimalPath(
    const Graph& g, int s, int t) {

    auto expected = exhaustive(g, s, t);
    auto actual = shortestPath(g, s, t);

    REQUIRE(actual.exists == expected.has_value());

    if (expected) {
        CHECK(actual.totalWeight == *expected);
        checkPath(g, actual, s, t);
    } else {
        CHECK(actual.totalWeight == 0);
        CHECK(actual.vertices.empty());
    }
}

static Graph sampleGraph() {
    return {
        {"A", "B", "C", "D"},
        {{0,1,2}, {1,2,2}, {0,2,3},
         {2,3,1}, {0,3,9}, {1,3,7}}
    };
}

TEST_CASE("Sample graph legality") {
    Graph g = sampleGraph();
    checkMST(g, minimumSpanningTree(g));
    checkPath(g, shortestPath(g, 0, 3), 0, 3);
}

TEST_CASE("Sample graph optimality") {
    Graph g = sampleGraph();
    CHECK(minimumSpanningTree(g).totalWeight == 5);
    CHECK(shortestPath(g, 0, 3).totalWeight == 4);
    checkOptimalPath(g, 0, 3);
}

TEST_CASE("Single vertex") {
    Graph g{{"A"}, {}};

    auto mst = minimumSpanningTree(g);
    checkMST(g, mst);
    CHECK(mst.totalWeight == 0);

    checkOptimalPath(g, 0, 0);
}

TEST_CASE("Disconnected different components") {
    Graph g{
        {"A", "B", "C", "D"},
        {{0,1,3}, {2,3,4}}
    };

    auto mst = minimumSpanningTree(g);

    CHECK_FALSE(mst.exists);
    CHECK(mst.totalWeight == 0);
    CHECK(mst.selectedEdges.empty());

    checkOptimalPath(g, 0, 2);
}

TEST_CASE("Disconnected same component") {
    Graph g{
        {"A", "B", "C", "D"},
        {{0,1,3}, {2,3,4}}
    };

    auto mst = minimumSpanningTree(g);
    CHECK_FALSE(mst.exists);
    CHECK(mst.totalWeight == 0);
    CHECK(mst.selectedEdges.empty());

    checkOptimalPath(g, 0, 1);
    CHECK(shortestPath(g, 0, 1).totalWeight == 3);
}

TEST_CASE("Multiple optimal solutions") {
    Graph g{
        {"A", "B", "C", "D"},
        {{0,1,1}, {1,3,1},
         {0,2,1}, {2,3,1}}
    };

    auto mst = minimumSpanningTree(g);
    checkMST(g, mst);
    CHECK(mst.totalWeight == 3);

    checkOptimalPath(g, 0, 3);
    CHECK(shortestPath(g, 0, 3).totalWeight == 2);
}

TEST_CASE("Indirect path beats direct edge") {
    Graph g{
        {"A", "B", "C"},
        {{0,1,2}, {1,2,3}, {0,2,10}}
    };

    auto mst = minimumSpanningTree(g);
    checkMST(g, mst);
    CHECK(mst.totalWeight == 5);

    checkOptimalPath(g, 0, 2);
    CHECK(shortestPath(g, 0, 2).totalWeight == 5);
}

TEST_CASE("Source equals target") {
    Graph g = sampleGraph();
    checkOptimalPath(g, 2, 2);
}

TEST_CASE("Closing edge A-C") {
    Graph g = sampleGraph();

    g.edges.erase(
        remove_if(g.edges.begin(), g.edges.end(),
            [](const Edge& e) {
                return e.u == 0 && e.v == 2;
            }),
        g.edges.end());

    auto mst = minimumSpanningTree(g);
    checkMST(g, mst);
    CHECK(mst.totalWeight == 5);

    checkOptimalPath(g, 0, 3);
    CHECK(shortestPath(g, 0, 3).totalWeight == 5);
}
