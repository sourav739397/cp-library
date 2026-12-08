/**
 * Description: Implicit Treap with lazy propagation.
 * Supports insert, erase, reverse, rotate, range add/set, sum query and indexing.
 * Time: O(log N) expected per operation.
 * Source: USACO Guide, CP-Algorithms.
 * Verification: https://cses.fi/problemset/task/2074, stress tested
*/

struct ImplicitTreap {
private:
	struct tnode {
		uint32_t pri = rng(), sz = 1;
		tnode* c[2] = {NULL, NULL};
		int64_t val, sum, lazy_add = 0, lazy_set = 0;
		bool flip = false, has_set = false;
		tnode(int64_t _val) : val(_val), sum(_val) {}
		~tnode() { delete c[0]; delete c[1]; }
	};

	using pt = tnode*;
	pt root = NULL;

	int getsz(pt t) { return t?t->sz:0; }
	int64_t getsum(pt t) { return t?t->sum:0; }

	void apply_flip(pt t) {
		if (!t) return;
		t->flip ^= 1;
	}
	void apply_set(pt t, int64_t val) {
		if (!t) return;
		t->val = t->lazy_set = val;
		t->sum = val*t->sz;
		t->has_set = true;
		t->lazy_add = 0;
	}
	void apply_add(pt t, int64_t val) {
		if (!t) return;
		t->val += val;
		t->sum += val*t->sz;
		if (t->has_set) t->lazy_set += val;
		else t->lazy_add += val;
	}
	pt push(pt t) {
		if (!t) return nullptr;
		if (t->flip) {
			swap(t->c[0], t->c[1]);
			apply_flip(t->c[0]), apply_flip(t->c[1]);
			t->flip = false;
		}
		if (t->has_set) {
			apply_set(t->c[0], t->lazy_set);
			apply_set(t->c[1], t->lazy_set);
			t->has_set = false, t->lazy_set = 0;
		}
		if (t->lazy_add) {
			apply_add(t->c[0], t->lazy_add);
			apply_add(t->c[1], t->lazy_add);
			t->lazy_add = 0;
		}
		return t;
	}
	pt pull(pt t) {
		pt l = t->c[0], r = t->c[1];
		t->sz = 1+getsz(l)+getsz(r);
		t->sum = t->val+getsum(l)+getsum(r); // operations
		return t;
	}
	pair<pt, pt> split(pt t, int sz) { // sz nodes go to left
		if (!t) return {t, t};
		push(t);
		if (getsz(t->c[0]) >= sz) {
			auto [l, r] = split(t->c[0], sz);
			t->c[0] = r;
			return {l, pull(t)};
		} else {
			auto [l, r] = split(t->c[1], sz-getsz(t->c[0])-1);
			t->c[1] = l;
			return {pull(t), r};
		}
	}
	tuple<pt, pt, pt> split(pt t, int l, int r) {
		auto [t12, t3] = split(t, r + 1);
		auto [t1, t2] = split(t12, l);
		return {t1, t2, t3};
	}
	pt merge(pt l, pt r) { // keys in l < keys in r
		if (!l || !r) return l?:r;
		push(l), push(r); pt t;
		if (l->pri > r->pri) l->c[1] = merge(l->c[1], r), t = l;
		else r->c[0] = merge(l, r->c[0]), t = r;
		return pull(t);
	}
	void tour(pt x, vector<int64_t>& v) {
		if (!x) return;
		push(x);
		tour(x->c[0], v);
		v.push_back(x->val);
		tour(x->c[1], v);
	}
public:
	~ImplicitTreap() { delete root; }
	int size() { return getsz(root); }
	void insert(int p, int64_t val) {
		auto [l, r] = split(root, p);
		root = merge(l, merge(new tnode(val), r));
	}
	void erase(int l, int r) {
		auto [t1, t2, t3] = split(root, l, r);
		delete t2;
		root = merge(t1, t3);
	}
	void reverse(int l, int r) {
		auto [t1, t2, t3] = split(root, l, r);
		apply_flip(t2);
		root = merge(t1, merge(t2, t3));
	}
	void rotate(int l, int r, int k) { // +k: left shift, -k: right shift
		int len = r-l+1;
		if (len <= 1 || !(k = (k%len+len)%len)) return;
		auto [t1, t2, t3] = split(root, l, r);
		auto [t21, t22] = split(t2, k);
		root = merge(t1, merge(t22, merge(t21, t3)));
	}
	void add(int l, int r, int64_t val) {
		auto [t1, t2, t3] = split(root, l, r);
		apply_add(t2, val);
		root = merge(t1, merge(t2, t3));
	}
	void set(int l, int r, int64_t val) {
		auto [t1, t2, t3] = split(root, l, r);
		apply_set(t2, val);
		root = merge(t1, merge(t2, t3));
	}
	int64_t sum(int l, int r) {
		auto [t1, t2, t3] = split(root, l, r);
		int64_t ans = getsum(t2);
		root = merge(t1, merge(t2, t3));
		return ans;
	}
	vector<int64_t> get_array() {
		vector<int64_t> v; tour(root, v);
		return v;
	}
	int64_t operator[](int i) { return sum(i, i); }
};