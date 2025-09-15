#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define llinf 0x3f3f3f3f3f3f3f3f
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

constexpr int mod = 998244353, N = 2e5 + 5, M = 2e5 + 5;

/*
  SegmentTreeBeats（吉司机线段树）
  支持以下六种操作：
  - 给一个区间 [l,r] 加上一个整数 x；
  - 把一个区间 [l,r] 内小于 x 的数都变成 x；
  - 把一个区间 [l,r] 内大于 x 的数都变成 x；
  - 求区间 [l,r] 的和；
  - 求区间 [l,r] 的最大值；
  - 求区间 [l,r] 的最小值。
  复杂度 O(q(logn)^2)，实际上接近 O(qlogn)。
 */

class SegmentTreeBeats {
private:
	struct Node {
		Node () {init();}
		Node (ll x): mx(x), mx2(-llinf), cmx(1), mn(x), mn2(llinf), cmn(1), sum(x) {}
		ll mx, mx2, cmx, mn, mn2, cmn, sum;
		void init(){
			mx = mx2 = -llinf, mn = mn2 = llinf;
			cmx = cmn = sum = 0;
		}
	};
	struct Tag {
		Tag () {init();}
		ll mx, mn, ad;
		void init(){
			mx = -llinf, mn = llinf, ad = 0;
		}
	};
	
	int n;
	vector <Node> tr;
	vector <Tag> tag;
	
	friend Node operator + (const Node A, const Node B){
		Node p;
		p.sum = A.sum + B.sum;
		if(A.mx == B.mx){
			p.mx = A.mx, p.cmx = A.cmx + B.cmx;
			p.mx2 = max(A.mx2, B.mx2);
		}
		else if(A.mx > B.mx){
			p.mx = A.mx, p.cmx = A.cmx;
			p.mx2 = max(A.mx2, B.mx);
		}
		else{
			p.mx = B.mx, p.cmx = B.cmx;
			p.mx2 = max(A.mx, B.mx2);
		}
		if(A.mn == B.mn){
			p.mn = A.mn, p.cmn = A.cmn + B.cmn;
			p.mn2 = min(A.mn2, B.mn2);
		}
		else if(A.mn < B.mn){
			p.mn = A.mn, p.cmn = A.cmn;
			p.mn2 = min(A.mn2, B.mn);
		}
		else{
			p.mn = B.mn, p.cmn = B.cmn;
			p.mn2 = min(A.mn, B.mn2);
		}
		return p;
	}
	int ls(int p) {return p << 1;}
	int rs(int p) {return p << 1 | 1;}
	void pull(int p){
		tr[p] = tr[ls(p)] + tr[rs(p)];
	}
	void pushAdd(int p, int l, int r, ll x){
		tr[p].sum += (r - l + 1ll) * x;
		tr[p].mx += x, tr[p].mn += x;
		if(tr[p].mx2 != -llinf) tr[p].mx2 += x;
		if(tr[p].mn2 != llinf) tr[p].mn2 += x;
		if(tag[p].mx != -llinf) tag[p].mx += x;
		if(tag[p].mn != llinf) tag[p].mn += x;
		tag[p].ad += x;
	}
	void pushMin(int p, ll x){
		if(tr[p].mx <= x) return;
		tr[p].sum += (x - tr[p].mx) * tr[p].cmx;
		if(tr[p].mn2 == tr[p].mx) tr[p].mn2 = x;		
		if(tr[p].mn == tr[p].mx) tr[p].mn = x;		
		if(tag[p].mx > x) tag[p].mx = x;
		tr[p].mx = x, tag[p].mn = x;
	}
	void pushMax(int p, ll x){
		if(tr[p].mn >= x) return;
		tr[p].sum += (x - tr[p].mn) * tr[p].cmn;
		if(tr[p].mx2 == tr[p].mn) tr[p].mx2 = x;		
		if(tr[p].mx == tr[p].mn) tr[p].mx = x;		
		if(tag[p].mn < x) tag[p].mn = x;
		tr[p].mn = x, tag[p].mx = x;
	}
	void pushDown(int p, int l, int r){
		int mid = l + r >> 1;
		if(tag[p].ad) pushAdd(ls(p), l, mid, tag[p].ad), pushAdd(rs(p), mid + 1, r, tag[p].ad);
		if(tag[p].mx != -llinf) pushMax(ls(p), tag[p].mx), pushMax(rs(p), tag[p].mx);
		if(tag[p].mn != llinf) pushMin(ls(p), tag[p].mn), pushMin(rs(p), tag[p].mn);
		tag[p].ad = 0, tag[p].mx = -llinf, tag[p].mn = llinf;
	}
	void add(int L, int R, ll x, int p, int l, int r){
		if(L > r || R < l) return;
		if(L <= l && R >= r) return pushAdd(p, l, r, x); 
		int mid = l + r >> 1;
		pushDown(p, l, r);
		add(L, R, x, ls(p), l, mid); add(L, R, x, rs(p), mid + 1, r);
		pull(p);
	}
	void toMin(int L, int R, ll x, int p, int l, int r){
		if(L > r || R < l || tr[p].mx <= x) return;
		if(L <= l && R >= r && tr[p].mx2 < x) return pushMin(p, x); 
		int mid = l + r >> 1;
		pushDown(p, l, r);
		toMin(L, R, x, ls(p), l, mid); toMin(L, R, x, rs(p), mid + 1, r);
		pull(p);
	}
	void toMax(int L, int R, ll x, int p, int l, int r){
		if(L > r || R < l || tr[p].mn >= x) return;
		if(L <= l && R >= r && tr[p].mn2 > x) return pushMax(p, x); 
		int mid = l + r >> 1;
		pushDown(p, l, r);
		toMax(L, R, x, ls(p), l, mid); toMax(L, R, x, rs(p), mid + 1, r);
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
	SegmentTreeBeats (): n(0) {}
	SegmentTreeBeats (int _n, ll x){
		init(vector (_n + 1, x));
	}
	SegmentTreeBeats (vector <ll> vec){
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
	void add(int L, int R, ll x) {add(L, R, x, 1, 1, n);}
	void toMin(int L, int R, ll x) {toMin(L, R, x, 1, 1, n);}
	void toMax(int L, int R, ll x) {toMax(L, R, x, 1, 1, n);}
	Node query(int L, int R) {return query(L, R, 1, 1, n);}
};

void solve()
{
	int n; cin >> n;
	vector <ll> a(n + 1);
	for(int i = 1; i <= n; i ++) cin >> a[i];
	SegmentTreeBeats stb(a);
	int m; cin >> m;
	for(int i = 1; i <= m; i ++){
		int op; cin >> op;
		int l, r; cin >> l >> r;
		if(op >= 1 && op <= 3){
			ll x; cin >> x;
			if(op == 1) stb.add(l, r, x);
			else if(op == 2) stb.toMax(l, r, x);
			else if(op == 3) stb.toMin(l, r, x);
		}
		else{
			auto ans = stb.query(l, r);
			if(op == 4) cout << ans.sum << endl;
			else if(op == 5) cout << ans.mx << endl;
			else if(op == 6) cout << ans.mn << endl;
		}
	}
}

int main()
{
	ios::sync_with_stdio(false);
	cin.tie(0); //cout.tie(0);
	
	int t = 1;
//	cin >> t; 
	while(t --) solve();
	
	return 0;
}

