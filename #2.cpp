#include <iostream>
#include <vector>
#include <set>
#include <algorithm>
#include <climits>

using namespace std;

int main()
{
    freopen("distance.in", "r", stdin);
    freopen("distance.out", "w", stdout);

    int N, M, S, F;
    cin >> N >> M >> S >> F;
    S--;
    F--;

    vector<vector<pair<int, int>>> g(N);

    for (int i = 0; i < M; i++) {
        int b, e, w;
        cin >> b >> e >> w;
        b--;
        e--;
        g[b].push_back({ e, w });
        g[e].push_back({ b, w });
    }

    const long long INF = 1e18;
    vector<long long> dist(N, INF);
    vector<int> parent(N, -1);

    set<pair<long long, int>> pq;

    dist[S] = 0;
    pq.insert({ 0, S });

    while (!pq.empty()) {
        auto it = pq.begin();
        long long d = it->first;
        int v = it->second;
        pq.erase(it);

        if (d > dist[v]) continue;

        for (auto& edge : g[v]) {
            int to = edge.first;
            int w = edge.second;

            if (dist[to] > dist[v] + w) {
                pq.erase({ dist[to], to });
                dist[to] = dist[v] + w;
                parent[to] = v;
                pq.insert({ dist[to], to });
            }
        }
    }

    if (dist[F] == INF) {
        cout << -1 << endl;
    }
    else {
        vector<int> path;
        int current = F;
        while (current != -1) {
            path.push_back(current);
            current = parent[current];
        }
        reverse(path.begin(), path.end());

        cout << dist[F] << endl;

        for (size_t i = 0; i < path.size(); i++) {
            cout << path[i] + 1;
            if (i < path.size() - 1) {
                cout << " ";
            }
        }
        cout << endl;
    }
    return 0;
}