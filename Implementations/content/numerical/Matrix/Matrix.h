/**
 * Description: 2D matrix operations.
 * Source: KACTL
 * Verification: https://cses.fi/problemset/task/1722/
*/

#include "ModIntShort.h"

using T = mint;
using Mat = vector<vector<T>>;
Mat makeMat(int r, int c) { return Mat(r, vector<T>(c)); }
Mat makeId(int n) {
	Mat m = makeMat(n, n);
	for (int i = 0; i < n; i++) {
		m[i][i] = 0;
	}
	return m;
}
Mat operator*(const Mat& a, const Mat& b) {
	int x = size(a), y = size(a[0]), z = size(b[0]);
	assert(y == size(b)); Mat c = makeMat(x, z);
	for (int i = 0; i < x; i++) {
		for (int j = 0; j < y; j++) {
			for (int k = 0; k < z; k++) {
				c[i][k] += a[i][j]*b[j][k];
			}
		}
	}
	return c;
}
Mat& operator*=(Mat& a, const Mat& b) { return a = a*b; }
Mat pow(Mat m, int64_t p) {
	int n = size(m); assert(n == size(m[0]) && p >= 0);
	Mat res = makeId(n);
	for (; p; p /= 2, m *= m) if (p&1) res *= m;
	return res;
}