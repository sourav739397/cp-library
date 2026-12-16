#include <bits/stdc++.h>

using namespace std;

struct BFS {
	int N;
	vector<int> dist, vis;
	vector<vector<int>> adj;
	BFS(int _N) : N(_N), dist(N, -1), vis(N, 0) {
		adj.resize(N);
	}
	void ae(int u, int v) {
		adj[u].push_back(v);
		adj[v].push_back(u);
	}
	void gen(int st) {
		dist[st] = 0; vis[st] = INT_MAX;
		queue<int> todo; todo.push(st);
		while (todo.size()) {
			int u = todo.front(); todo.pop();
			for (auto& v: adj[u]) {
				if (vis[v] == 0) vis[v]++;
				else if (vis[v] == 1) {
					vis[v]++;
					dist[v] = dist[u] + 1;
					todo.push(v);
				} 
			}
		}
	}
};

void solve() {
	int n, m, a, b;
	cin >> n >> m >> a >> b;
	a--, b--;

	BFS G(n);
	for (int i = 0; i < m; i++) {
		int u, v; cin >> u >> v;
		G.ae(u-1, v-1);
	}

	G.gen(b);

	cout << G.dist[a] << "\n";
}

int32_t main() {
	cin.tie(0)->sync_with_stdio(0);

	int Q; cin >> Q;
	while (Q--) { solve(); }
}