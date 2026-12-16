#include <bits/stdc++.h>
using namespace std;

void solve() {
	cout << "MUL 1" << endl;
	int l1; cin >> l1;
	cout << "MUL " << l1 << endl;
	int l2; cin >> l2;
	cout << "DIV " << l2 << endl;
	int l3; cin >> l3;
	cout << "ANS " << l2/l1 << " " << l3 << endl;
}

int32_t main() {
	cin.tie(0)->sync_with_stdio(0);

	int Q; cin >> Q;
	while (Q--) { solve(); }
}