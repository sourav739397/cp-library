#include <bits/stdc++.h>
using namespace std;

void solve() {
	int n; cin >> n;
	string s; cin >> s;

	if (s[0] == '0') {
		cout << -1 << "\n";
		return;
	}

	if (string(n, '1') == s) {
		cout << string(n, 'a') << "\n";
		return;
	}

	int c1 = ranges::count(s, '1');

	if (c1 == 1) {
		cout << string(n-1, 'a') << 'b' << "\n";
		return;
	}

	if (c1 == 2 && s[n-1] == '1') {
		cout << string((n-1)/2, 'a') << (n&1 ? "b" : "bb") << string((n-1)/2, 'a') << "\n";
		return;
	}

	bool ok = 1;
	for (int i = 0; i < n; i++) {
		if (i%2 == 0) {
			if (s[i] == '0') {
				ok = false;
				break;
			}
		}
		else {
			if (s[i] == '1') {
				ok = false;
				break;
			}
		}
	}
	if (ok) {
		for (int i = 0; i < n; i++) {
			cout << (i&1 ? 'b' : 'a');
		}
		cout << "\n";
		return;
	}

	cout << "-1\n";
}

int32_t main() {
	cin.tie(0)->sync_with_stdio(0);

	int Q; cin >> Q;
	while (Q--) { solve(); }
}