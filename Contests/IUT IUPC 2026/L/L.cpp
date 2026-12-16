#include <bits/stdc++.h>
using namespace std;

void solve() {
	int n; cin >> n;

	int oc = 0, ec = 0;
	vector<int> a(n);
	for(auto& x: a) {
		cin >> x;
		x & 1 ? oc++ : ec++;
	}
	
	int i = n-1, mn = 1;
	while (i > 0 && a[i]%2 == a[i-1]%2) {
		mn++;
		i--;
	}

	if (a[n-1]&1) cout << oc-mn+1 << "\n";
	else cout << ec-mn+1 << "\n";
}

int32_t main() {
	cin.tie(0)->sync_with_stdio(0);

	int Q; cin >> Q;
	while (Q--) { solve(); }
}