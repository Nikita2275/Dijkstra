#include <iostream>
#include <vector>
#include <set>

using namespace std;

int main()
{
	freopen("dijkstra.in", "r", stdin);
	freopen("dijkstra.out", "w", stdout);

	int N, S, F;
	// s - стартовая, f - конечная
	cin >> N >> S >> F;
	S--;
	F--;

	vector <vector<pair<int, int>>> g(N);

	for (int i = 0; i < N; ++i) {
		for (int j = 0; j < N; ++j) {
			int w;
			cin >> w;
			if (w != -1) {
				g[i].push_back({ j, w });
			}
		}
	}

	const long long INF = 1e18;
	vector<long long> dist(N, INF);
	set<pair<long long, int>> pq;

	dist[S] = 0;
	pq.insert({ 0, S });

	while (!pq.empty()) {
		auto it = pq.begin();
		long long d = it->first; // (2, 4)
		int v = it->second;
		pq.erase(it);

		if (d > dist[v]) continue;

		for (auto& edge : g[v]) {
			int to = edge.first;
			int w = edge.second;
			if (dist[to] > dist[v] + w) {
				pq.erase({ dist[to], to });
				dist[to] = dist[v] + w;
				pq.insert({ dist[to], to });
			}
		}
	}

	if (dist[F] == INF) {
		cout << -1 << endl;
	}
	else
	{
		cout << dist[F] << endl;
	}

	return 0;
}