/**
 * Description: Bell nmbers modulo MOD using Bell Triangle
 * Time: O(N^2)
 * Verification: https://codeforces.com/contest/2283/problem/E
 * Usage: B.init(10); B[5]; // 52
 */

#include "ModIntShort.h"

struct {
	vector<mint> bn, p = {1};
	void init(int N) {
		bn.resize(N); bn[0] = 1;
		for (int i = 1; i < N; i++) {
			vector<mint> c(i+1);
			bn[i] = c[0] = p.back();
			for (int j = 1; j <= i; j++) c[j] = c[j-1] + p[j-1];
			swap(p, c);
		}
	}
	mint operator[](int x) const { return bn[x]; }
} B;