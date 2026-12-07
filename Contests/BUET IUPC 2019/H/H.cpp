#include <bits/stdc++.h>

using namespace std;

struct mint {
	inline static int MOD = 993344777;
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

template<int N> struct XorHash {
	int hash[N], b = 0;
	bitset<N> is_prime;
	XorHash() {
		is_prime.set(); is_prime[0] = is_prime[1] = 0;
		for (int i = 2; i < N; i++) if (is_prime[i]) {
			hash[i] = 1<<b; b++;
			for (int j = 2*i; j < N; j+=i) {
				is_prime[j] = false;
				hash[j] = hash[i] ^ hash[j/i];
			}
		}
	}
};
XorHash<64> h;

mint DP[2][1<<17], pre[2][1<<17];

void solve() {
	int n; cin >> n;

	vector<int> f(61);
	for (int i = 0; i < n; i++) {
		int x; cin >> x;
		f[x]++;
	}

	DP[0][0] = 1;
	for (int x = 1; x <= 60; x++) {
		if (!f[x]) continue;
		int H = h.hash[x];
		memcpy(pre, DP, sizeof DP);
		for (int m = 0; m < 1<<17; m++) {
			DP[0][m^H] += pre[1][m] * f[x];
			DP[1][m^H] += pre[0][m] * f[x];
		}
	}

	mint ans = DP[0][0]-mint(1);
	for (int m = 1; m < 1<<17; m++) {
		ans += DP[1][m];
	}

	cout << int(ans) << "\n";
}

int32_t main() {
	cin.tie(0)->sync_with_stdio(0);

	solve();
}