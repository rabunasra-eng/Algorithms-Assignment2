#include "Algorithms.h"
#include <iostream>
#include <algorithm>
#include <unordered_map>
#include <tuple>

using namespace std;

int main() {
    int n, m;
    cin >> n >> m;

    Graph graph;
    graph.names.resize(n);

    unordered_map<string, int> ids;

    for (int i = 0; i < n; ++i) {
        cin >> graph.names[i];
        ids[graph.names[i]] = i;
    }

    for (int i = 0; i < m; ++i) {
        string a, b;
        long long w;

        cin >> a >> b >> w;
        graph.edges.push_back({ids.at(a), ids.at(b), w});
    }

    string s, t;
    cin >> s >> t;

    MSTResult mst = minimumSpanningTree(graph);

    cout << "MST\n";

    if (!mst.exists) {
        cout << "NONE\n";
    } else {
        vector<tuple<long long, string, string>> edges;

        for (const Edge& e : mst.selectedEdges) {
            string a = graph.names[e.u];
            string b = graph.names[e.v];

            if (a > b)
                swap(a, b);

            edges.push_back({e.weight, a, b});
        }

        sort(edges.begin(), edges.end());

        cout << mst.totalWeight << " "
             << edges.size() << "\n";

        for (const auto& [w, a, b] : edges)
            cout << a << " " << b << " " << w << "\n";
    }

    PathResult path = shortestPath(
        graph, ids.at(s), ids.at(t));

    cout << "DIJKSTRA\n";

    if (!path.exists) {
        cout << "NO_PATH\n";
    } else {
        cout << path.totalWeight << " "
             << path.vertices.size() - 1 << "\n";

        for (size_t i = 0; i < path.vertices.size(); ++i) {
            if (i > 0)
                cout << " ";

            cout << graph.names[path.vertices[i]];
        }

        cout << "\n";
    }

    return 0;
}
