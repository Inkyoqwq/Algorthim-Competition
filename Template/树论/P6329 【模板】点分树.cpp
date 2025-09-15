#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define llinf 0x3f3f3f3f3f3f3f3f
#define endl '\n'
#define ll long long
using namespace std;

constexpr int mod = 998244353, N = 1e5 + 5, M = 2e5 + 5;

class Fenwick{
public:
	vector <ll> tree;
	int n = 0;
	Fenwick (){}
	Fenwick (int x){
		init(x);
	}
	void init(int x){ //动态开点
		if(n >= x) return;
		tree.resize(x + 1);
		for(int i = n + 1; i <= x; i ++){
			tree[i] = query(i - lowbit(i), i - 1);
		}
		n = x;
	}
	int lowbit(int x){
		return x & (-x);
	}
	void add(int x, ll k){
		x ++;
		init(x);
		for(; x <= n; x += lowbit(x))
			tree[x] += k;
	}
	ll qsum(int x){
		x ++;
		if(x <= 0) return 0;
		x = min(x, n);
		ll ans = 0;
		for(; x; x -= lowbit(x))
			ans += tree[x];
		return ans;
	}
	ll query(int l, int r) {return qsum(r) - qsum(l - 1);}
};

int n, q;
int val[N];
vector <int> adj[N];

int dep[N], f[N][20];
void dfs(int u, int fa)
{
	dep[u] = dep[fa] + 1;
	f[u][0] = fa;
	for(int i = 1; (1 << i) <= dep[u]; i ++){
		f[u][i] = f[f[u][i - 1]][i - 1];
	}
	for(int v : adj[u]){
		if(v == fa) continue;
		dfs(v, u);
	}
}
int lca(int a, int b)
{
	if(dep[a] < dep[b]) swap(a, b);
	for(int i = 19; i >= 0; i --){
		if(dep[a] - (1 << i) >= dep[b]) a = f[a][i];
	}
	if(a == b) return a;
	for(int i = 19; i >= 0; i --){
		if(f[a][i] != f[b][i]) a = f[a][i], b = f[b][i];
	}
	return f[a][0];
}
int dis(int a, int b) {return dep[a] + dep[b] - 2 * dep[lca(a, b)];}
/* 处理原树用于计算距离 */

int curn, ctr, siz[N];
bool del[N];
void findctr(int u, int fa)
{
	int mss = 0;
	siz[u] = 1;
	for(int v : adj[u]){
		if(del[v] || v == fa) continue;
		findctr(v, u);
		if(~ctr) return;
		siz[u] += siz[v];
		mss = max(mss, siz[v]);
	}
	mss = max(mss, curn - siz[u]);
	if(mss <= curn / 2){
		ctr = u;
		siz[fa] = curn - siz[u];
	}
}
int fath[N];
vector <int> son[N];
void build(int u, int fa)
{
	findctr(u, 0);
	int cctr = ctr;
	del[cctr] = true;
	for(int v : adj[cctr]){
		if(del[v]) continue;
		curn = siz[v], ctr = -1;
		build(v, cctr);
	}
	if(fa){
		fath[cctr] = fa;
		for(int v : son[cctr]) son[fa].push_back(v);
		son[fa].push_back(cctr);
	}
}
/* 建立点分树 */

Fenwick tr[N], trfa[N];
void modify(int x, int k)
{
	for(int i = x; i; i = fath[i]) tr[i].add(dis(i, x), k);
	for(int i = x; fath[i]; i = fath[i]) trfa[i].add(dis(fath[i], x), k);
}
int query(int x, int y)
{
	int ans = tr[x].qsum(y);
	for(int i = x; fath[i]; i = fath[i]){
		int d = dis(fath[i], x);
		if(y >= d) ans += tr[fath[i]].qsum(y - d) - trfa[i].qsum(y - d);
	}
	return ans;
}

void solve()
{
	cin >> n >> q;
	for(int i = 1; i <= n; i ++) cin >> val[i];
	for(int i = 1; i < n; i ++){
		int u, v; cin >> u >> v;
		adj[u].push_back(v);
		adj[v].push_back(u);
	}
	
	dfs(1, 0);
	
	curn = n, ctr = -1;
	build(1, 0);
	
	for(int i = 1; i <= n; i ++) modify(i, val[i]);
	
	int lastans = 0;
	while(q --){
		int op; cin >> op;
		if(!op){
			int x, y; cin >> x >> y;
			x ^= lastans, y ^= lastans;
			int ans = query(x, y);
			cout << ans << endl;
			lastans = ans;
		}
		else{
			int x, k; cin >> x >> k;
			x ^= lastans, k ^= lastans;
			modify(x, k - val[x]);	
			val[x] = k;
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
/*
  对于任意两点 u,v，唯一可以确定的是 u,v 在点分树上的 LCA 一定在 u→v 的路径上。
 */
