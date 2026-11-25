// Solo Leveling

#include <bits/stdc++.h>

using namespace std;

template <typename T, typename U>
T lstTrue(T lo, T hi, U f) {
	--lo;
	while (lo < hi) {
		T mid = lo + (hi-lo+1) / 2;
		f(mid) ? lo = mid : hi = mid-1;
	}
	return lo;
};

void solve() {
	int n, p, x, y;
	cin >> n >> p >> x >> y;

	vector<int> a(n);
	for(auto& _: a) cin >> _;

/*	TLE:
	auto ans = lstTrue(0, n, [&](int m) {
		vector<int> b(a.begin(), a.begin()+m);
		ranges::sort(b);
		int hp = p + x, rem = m;
		for (int i = 0; i < m && hp >= b[i]; i++) {
			rem--;
 			hp -= b[i];
		}
		return rem <= y;
	});
	cout << ans << "\n";
*/
	priority_queue<int> pq;
	int ans = 0, hp = p + x;
	for (int i = 0; i < n; i++) {
		if (hp >= a[i]) {
			hp -= a[i];
			pq.push(a[i]);
		}
		else if (y > 0) {
			y--;
			if (pq.size() && pq.top() > a[i]) {
				hp += pq.top(); pq.pop();
				hp -= a[i];
				pq.push(a[i]);
			}
		}
		else break;
		ans++;
	}
	cout << ans << "\n";
}

int32_t main() {
	cin.tie(0)->sync_with_stdio(0);

	int Q; cin >> Q;
	while (Q--) { solve(); }
}