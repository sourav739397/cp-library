#include <bits/stdc++.h>

using namespace std;

struct mint {
	inline static int MOD = 1000000007;
	int v; explicit operator int() const { return v; }
	mint() : v(0) {}
	mint(int64_t _v) : v(int(_v % MOD)) { v += (v<0)*MOD; }
	mint& operator+=(mint o) {
		if ((v += o.v) >= MOD) v -= MOD;
		return *this; }
	mint& operator-=(mint o) {
		if ((v -= o.v) < 0) v += MOD;
		return *this; }
	mint& operator*=(mint o) {
		v = int((int64_t)v*o.v % MOD);
		return *this; }
	friend mint pow(mint o, int64_t p) {
		return p==0?1:pow(o*o,p/2)*(p&1?o:1); }
	friend mint inv(mint o) { return pow(o, MOD - 2); }
	friend mint operator+(mint a, const mint& b) { return a += b; }
	friend mint operator-(mint a, const mint& b) { return a -= b; }
	friend mint operator*(mint a, const mint& b) { return a *= b; }
};

struct {
	vector<mint> invs, fac, ifac;
	void init(int N) {
		fac.resize(N, 1); invs.resize(N); ifac.resize(N);
		for (int i = 1; i < N; i++) fac[i] = fac[i-1] * i;
		ifac[N-1] = inv(fac[N-1]);
		for (int i = N-1; i > 0; i--) {
			ifac[i-1] = ifac[i] * i;
			invs[i] = ifac[i] * fac[i-1];
		}
	}
} F;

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

void solve() {
	int n, m; cin >> n >> m;

	DSU G(n);
	for (int i = 0; i < m; i++) {
		int u, v; cin >> u >> v;
		G.unite(u-1, v-1);
	}

	mint P = F.fac[n], invQ = 1;
	for (int u = 0; u < n; u++) {
		if (G.e[u] < 0) invQ *= F.ifac[-G.e[u]];
	}

	cout << int(P*invQ) << "\n";
}

int32_t main() {
	cin.tie(0)->sync_with_stdio(0);

	F.init(5<<15);

	solve();
}