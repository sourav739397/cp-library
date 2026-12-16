#include <bits/stdc++.h>
using namespace std;

void solve() {
	int n; cin >> n;
	string s; cin >> s;
	
	if (string(n, s[0]) == s) {
		cout << "Bob\n";
		return;
	}
	
	auto r = s;
	ranges::reverse(r);
	
	if (ranges::is_sorted(s) && ranges::count(s, 'T') == 1) cout << "Bob\n";
	else if (ranges::is_sorted(r) && ranges::count(s, 'H') == 1) cout << "Bob\n";
	else cout << "Alice\n";
}

int32_t main() {
	cin.tie(0)->sync_with_stdio(0);

	int Q; cin >> Q;
	while (Q--) { solve(); }
}