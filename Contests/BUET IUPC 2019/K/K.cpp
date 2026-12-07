#include <bits/stdc++.h>

using namespace std;

void solve() {
	string s;
	getline(cin, s);

	ranges::reverse(s);
	cout << s << "\n";
}

int32_t main() {
	cin.tie(0)->sync_with_stdio(0);

	int Q; cin >> Q;
	while (Q--) { solve(); }
}