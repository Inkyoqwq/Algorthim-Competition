#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define llinf 0x3f3f3f3f3f3f3f3f
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

constexpr int mod = 998244353, N = 2e5 + 5, M = 2e5 + 5;

class LazySegmentTree {
private:
	struct Node {
		Node () {init();}
		Node (ll x) {sum = x;}
		ll sum;
		void init(){
			sum = 0;
		}
	};
	struct Tag {
		Tag () {init();}
		ll add;
		void init(){
			add = 0;
		}
	};
	
	int n;
	vector <Node> tr;
	vector <Tag> tag;
	
	friend Node operator + (const Node A, const Node B){
		Node p;
		p.sum = A.sum + B.sum;
		return p;
	}
	int ls(int p) {return p << 1;}
	int rs(int p) {return p << 1 | 1;}
	void pull(int p){
		tr[p] = tr[ls(p)] + tr[rs(p)];
	}
	void push(int p, int l, int r, ll x){
		tag[p].add += x;
		tr[p].sum += (r - l + 1) * x;
	}
	void pushDown(int p, int l, int r){
		int mid = l + r >> 1;
		push(ls(p), l, mid, tag[p].add);
		push(rs(p), mid + 1, r, tag[p].add);
		tag[p].add = 0;
	}
	void modify(int L, int R, ll x, int p, int l, int r){
		if(L > r || R < l) return;
		if(L <= l && R >= r) return push(p, l, r, x); 
		int mid = l + r >> 1;
		pushDown(p, l, r);
		modify(L, R, x, ls(p), l, mid); modify(L, R, x, rs(p), mid + 1, r);
		pull(p);
	}
	Node query(int L, int R, int p, int l, int r){
		if(L > r || R < l) return Node();
		if(L <= l && R >= r) return tr[p];
		int mid = l + r >> 1;
		pushDown(p, l, r);
		return query(L, R, ls(p), l, mid) + query(L, R, rs(p), mid + 1, r);
	}
	
public:
	LazySegmentTree (): n(0) {}
	LazySegmentTree (int _n, ll x){
		init(vector (_n + 1, x));
	}
	LazySegmentTree (vector <ll> vec){
		init(vec);
	}
	void init(vector <ll> vec){
		n = vec.size() - 1;
		tr.assign(4 << __lg(n), Node());
		tag.assign(4 << __lg(n), Tag());
		auto build = [&](auto&& build, int p, int l, int r) -> void {
			if(l == r){
				assert(l <= n);
				tr[p] = Node(vec[l]);
				return;
			}
			int mid = l + r >> 1;
			build(build, ls(p), l, mid);
			build(build, rs(p), mid + 1, r);
			pull(p);
		};
		build(build, 1, 1, n);
	}
	void modify(int L, int R, ll x) {modify(L, R, x, 1, 1, n);}
	Node query(int L, int R) {return query(L, R, 1, 1, n);}
};

void solve()
{
	int n, m; cin >> n >> m;
	vector <ll> a(n + 1);
	for(int i = 1; i <= n; i ++) cin >> a[i];
	LazySegmentTree tr(a);
	for(int i = 1; i <= m; i ++){
		int op, l, r; cin >> op >> l >> r;
		if(op == 1){
			ll x; cin >> x;
			tr.modify(l, r, x);
		}
		else{
			cout << tr.query(l, r).sum << endl;
		}
	}
}

int main()
{
	ios::sync_with_stdio(false);
	cin.tie(0); //cout.tie(0);
	
	int t = 1;
	//cin >> t; 
	while(t --) solve();
	
	return 0;
}
