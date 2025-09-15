#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define llinf 0x3f3f3f3f3f3f3f3f
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

constexpr int mod = 998244353, N = 2e5 + 5, M = 2e5 + 5;

class Fenwick{
public:
	vector <ll> tree;
	int n;
	Fenwick (){}
	Fenwick (int x){
		init(x);
	}
	void init(int x){
		n = x;
		tree.resize(n + 1);
	}
	int lowbit(int x){
		return x & (-x);
	}
	void add(int x, ll k){
		for(; x <= n; x += lowbit(x))
			tree[x] += k;
	}
	ll qsum(int x){
		ll ans = 0;
		for(; x; x -= lowbit(x))
			ans += tree[x];
		return ans;
	}
} tr(N);

struct Node {
	int type, l, r, k, id;
};

int ans[N];

void dfs(int l, int r, vector <Node> q)
{
	if(!q.size()) return;
	if(l == r){
		for(auto [type, ql, qr, k, id] : q) 
			if(type) ans[id] = l;
		return;
	}
	int mid = l + r >> 1;
	vector <Node> q1, q2;
	for(auto [type, ql, qr, k, id] : q){
		if(!type){
			if(ql <= mid){
				tr.add(id, qr);
				q1.push_back({type, ql, qr, k, id});
			}
			else q2.push_back({type, ql, qr, k, id});
		}
		else{
			int t = tr.qsum(qr) - tr.qsum(ql - 1);
			if(k <= t) q1.push_back({type, ql, qr, k, id});
			else q2.push_back({type, ql, qr, k - t, id});
		}
	}
	for(auto [type, ql, qr, k, id] : q1){
		if(!type) tr.add(id, -qr);
	}
	dfs(l, mid, q1), dfs(mid + 1, r, q2);
}

void solve()
{
	int n, m; cin >> n >> m;
	vi a(n + 1);
	for(int i = 1; i <= n; i ++) cin >> a[i];
	vector <Node> q;
	for(int i = 1; i <= n; i ++){
		q.push_back({0, a[i], 1, -1, i});
	}
	int tot = 0;
	for(int i = 1; i <= m; i ++){
		char ch; cin >> ch;
		if(ch == 'Q'){
			int l, r, k; cin >> l >> r >> k;
			q.push_back({1, l, r, k, ++ tot});
		}
		else{
			int x, y; cin >> x >> y;
			q.push_back({0, a[x], -1, -1, x});
			a[x] = y;
			q.push_back({0, a[x], 1, -1, x});
		}
	}
	dfs(0, inf, q);
	for(int i = 1; i <= tot; i ++){
		cout << ans[i] << endl;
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
