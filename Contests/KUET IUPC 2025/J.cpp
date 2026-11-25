#include <bits/stdc++.h>

using namespace std;

struct DSU {
	vector<int> e;
	DSU(int N) { e = vector<int>(N, -1); }
	int get(int u) { return e[u] < 0 ? u : e[u] = get(e[u]); }
	bool sameSet(int u, int v) { return get(u) == get(v); }
	int size(int u) { return -e[get(u)]; }
	bool unite(int u, int v) { // union by size
		u = get(u), v = get(v); if (u == v) return false;
		if (e[u] > e[v]) swap(u, v);
		e[u] += e[v]; e[v] = u; return true;
	}
};

template <class T> vector<T> Kruskal(int N, vector<array<T, 3>> eg) {
	ranges::sort(eg, greater<>());
	DSU D(N);
	vector<T> ans(N); int i = N-1;
	for (auto &[w, u, v] : eg) if (D.unite(u, v)) {
		ans[i--] = w;
	}
	return ans;
}

void solve() {
	int n, m; cin >> n >> m;

	vector<array<int, 3>> eg(m);
	for (auto& [w, u, v]: eg) {
		cin >> u >> v >> w;
		u--, v--;
	}

	auto ans = Kruskal(n, eg);
	for (int i = 0; i < n; i++) {
		cout << ans[i] << " \n"[i == n-1];
	}
}

int32_t main() {
	cin.tie(0)->sync_with_stdio(0);

	int Q; cin >> Q;
	while (Q--) { solve(); }
}