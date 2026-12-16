#include <bits/stdc++.h>

using namespace std;

template<class T> struct SegmentTree {
	const T ID{};
	T cmb(T a, T b) { return a + b; }
	int N = 1; vector<T> seg;
	SegmentTree(int _N) {
		while (N < _N) N *= 2;
		seg.assign(2*N, ID);
	}
	void pull(int p) { seg[p] = cmb(seg[2*p], seg[2*p+1]); }
	void update(int p, T val) { // [set/add] val at position p
		seg[p += N] = val;
		for (p /= 2; p > 0; p /= 2) pull(p);
	}
	T query(int l, int r) { // zero-indexed, inclusive
		T lf = ID, rf = ID;
		for (l += N, r += N+1; l < r; l /= 2, r /= 2) {
			if (l&1) lf = cmb(lf, seg[l++]);
			if (r&1) rf = cmb(seg[--r], rf);
		}
		return cmb(lf, rf);
	}
};

int a[10<<17];

void solve() {
	int n; cin >> n;

	for (int i = 1; i <= n; i++) cin >> a[i];

	SegmentTree<int> seg(n+1); // as an indexed set

	// fixed l (nearest smallest value < l)
	vector<vector<int>> R(n+1); // store left points, that end at i
	vector<pair<int, int>> stk; stk.push_back({0, n+1});
	for (int l = n; l > 0; l--) {
		while (a[l] <= stk.back().first) {
			stk.pop_back();
		}
		stk.push_back({a[l], l});
		while (l <= stk.back().first) {
			stk.pop_back();
		}

		int r = stk.back().second-1;
		if (l <= r) {
			seg.update(l, 1);
			R[r].push_back(l);
		}
	}

	while (stk.size()) stk.pop_back();
	stk.push_back({2E9, 0});

	// a[i] > r
	int64_t ans = 0;
	for (int r = 1; r <= n; r++) {
		while (a[r] >= stk.back().first) {
			stk.pop_back();
		}
		stk.push_back({a[r], r});

		while (r >= stk.back().first) {
			stk.pop_back();
		}
		int l = stk.back().second+1;

		ans += seg.query(l, r);
		for (auto& L: R[r]) {
			seg.update(L, 0);
		}
	}

	cout << ans << "\n";
}

int32_t main() {
	cin.tie(0)->sync_with_stdio(0);

	int Q; cin >> Q;
	while (Q--) { solve(); }
}