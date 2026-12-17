#include "bits/stdc++.h"
#include "assert.h"
using namespace	std;

mt19937 rng(0); // or mt19937_64 rng(0);

int rng_int(int L, int R) { assert(L <= R);
	return uniform_int_distribution<int>(L, R)(rng);
}
// flip a coin which is heads with probability p until you flip heads
// mean value of c is 1/p-1
int rng_geo(double p) { assert(0 < p && p <= 1); // p large -> closer to 0
	return geometric_distribution<int>(p)(rng); 
}
// shuffle a vector
template<class T> void randShuffle(vector<T>& v) {
	shuffle(begin(v), end(v), rng);
}
// generate random permutation of [0,N-1]
vector<int> randPermutation(int N) {
	vector<int> v(N); iota(begin(v), end(v), 0);
	randShuffle(v); return v;
}
// generate edges of tree with verts [0,N-1]
// smaller back -> taller tree
vector<pair<int, int>> treeRand(int N, int back) { 
	assert(N >= 1 && back >= 0);
	vector<pair<int, int>> ed;
	for (int i = 1; i < N; i++) {
		ed.push_back({i, i-1-rng_int(0,min(back,i-1))});
	}
	return ed; 
}

int main(int, char* argv[]) {
	int tc; sscanf(argv[1],"%d",&tc); rng.seed(tc);
}