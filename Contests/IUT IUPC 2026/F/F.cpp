#include <bits/stdc++.h>
using namespace std;

void solve() {
	int n; cin >> n;

	if (n == 1) cout << "3 3 3\n";
	else if (n == 2) cout << "1 2 2\n";
	else if (n == 3) cout << "1 1 1\n";
	else cout << "-1\n";
}

int32_t main() {
	cin.tie(0)->sync_with_stdio(0);

	int Q; cin >> Q;
	while (Q--) { solve(); }
}