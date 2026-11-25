// Omicron Juice 2023

#include <bits/stdc++.h>

using namespace std;

void solve() {
	int a, b, c, k; 
	cin >> a >> b >> c >> k;

	int sum = a+b+c, per = sum / 3;
	bool ok = sum % 3 == 0;
	ok &= (per-a) % k == 0;
	ok &= (per-b) % k == 0;
	ok &= (per-c) % k == 0;

	cout << (ok ? "Peaceful" : "Fight") << "\n";
}

int32_t main() {
	cin.tie(0)->sync_with_stdio(0);

	int Q, cs = 0; cin >> Q;
	while (Q--) {
		cout << "Case " << ++cs << ": ";
		solve();
	}
}