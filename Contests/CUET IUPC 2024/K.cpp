// Not a Giveway

#include <bits/stdc++.h>

using namespace std;

void solve() {
	int n; cin >> n;

	if (n > 4) {
		cout << "POWER";
		return;
	}
	
	if (n*n > (1<<n)) cout << "SQUARE";
	else if (n*n < (1<<n)) cout << "POWER";
	else cout << "SAME";
}

int32_t main() {
	cin.tie(0)->sync_with_stdio(0);

	solve();
}