/**
 * Description: MEX of a dynamic multiset of non-negative integers with insert/erase.
 * Time: $O(\log N)$ per \texttt{modify}/\texttt{query}.
 * Verification: https://toph.co/p/meximum
 * Usage: mq.modify(x,+1); mq.modify(x,-1);
*/

struct MEXQuery {
	int N;
	set<int> can; vector<int> f;
	void init(int _N) {
		N = _N; f.resize(N);
		for (int i = 0; i <= N; i++) can.insert(i);
	}
	void modify(int64_t val, int inc) {
		if (val >= N) return;
		f[val] += inc;
		if (!f[val]) can.insert(val);
		if (inc == 1 && f[val] == 1) can.erase(val);
	}
	int mex() { return *can.begin(); }
};