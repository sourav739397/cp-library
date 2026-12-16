#include <bits/stdc++.h>

using namespace std;

int a[10<<17];

void solve() {
	int n; cin >> n;
	
	for (int i = 1; i <= n; i++) cin >> a[i];

	int64_t ans = 0;
	for (int l = 1; l <= n; l++) {
		int mx = INT_MIN, mn = INT_MAX;
		for (int r = l; r <= n; r++) {
			mx = max(mx, a[r]), mn = min(mn, a[r]);
			ans += (l <= mn && mx <= r);
		}
	}

	cout << ans << "\n";
}

int32_t main() {
	cin.tie(0)->sync_with_stdio(0);

	int Q; cin >> Q;
	while (Q--) { solve(); }
}