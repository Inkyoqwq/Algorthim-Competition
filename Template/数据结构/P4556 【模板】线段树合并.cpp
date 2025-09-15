#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define llinf 0x3f3f3f3f3f3f3f3f
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

constexpr int mod = 998244353, N = 1e5 + 5, M = N << 6;

int n, m;
vector <int> adj[N];

int root[N];
struct Node{
	int id, val;
	int ls, rs;
} tr[M]; int tot;
#define ls(p) tr[p].ls
#define rs(p) tr[p].rs
#define id(p) tr[p].id
#define val(p) tr[p].val

void push_up(int p)
{
	if(val(ls(p)) > val(rs(p)) || (val(ls(p)) == val(rs(p)) && id(ls(p)) < id(rs(p))))
		val(p) = val(ls(p)), id(p) = id(ls(p));
	else
		val(p) = val(rs(p)), id(p) = id(rs(p));
	if(!val(p)) id(p) = 0;
}

void update(int x, int k, int &p, int l = 1, int r = 1e5)
{
	if(!p) p = ++ tot;
	if(l == r){
		id(p) = l;
		val(p) += k;
		return;
	}
	int mid = l + r >> 1;
	if(x <= mid) update(x, k, ls(p), l, mid);
	else update(x, k, rs(p), mid + 1, r);
	push_up(p);
}

int query(int p)
{
	return id(p);
}

int merge(int p, int q, int l = 1, int r = 1e5)
{
	if(!p) return q;
	if(!q) return p;
	if(l == r){
		val(p) += val(q);
		return p;
	}
	int mid = l + r >> 1;
	ls(p) = merge(ls(p), ls(q), l, mid);
	rs(p) = merge(rs(p), rs(q), mid + 1, r);
	push_up(p);
	return p;
}

int dep[N], fa[N], hson[N], siz[N], tp[N];

void dfs(int u, int f)
{
	dep[u] = dep[f] + 1, fa[u] = f, siz[u] = 1;
	int mxs = 0;
	for(int v : adj[u]){
		if(v == f) continue;
		dfs(v, u);
		if(siz[v] > mxs) mxs = siz[v], hson[u] = v;
		siz[u] += siz[v];
	}
}

void dfs2(int u)
{
	for(int v : adj[u]){
		if(v == fa[u]) continue;
		if(v == hson[u]) tp[v] = tp[u];
		else tp[v] = v;
		dfs2(v);
	}
}

int lca(int a, int b)
{
	while(tp[a] != tp[b]){
		if(dep[tp[a]] > dep[tp[b]]) a = fa[tp[a]];
		else b = fa[tp[b]];
	}
	return dep[a] > dep[b] ? b : a;
}

int ans[N];

void dfs3(int u)
{
	for(int v : adj[u]){
		if(v == fa[u]) continue;
		dfs3(v);
		root[u] = merge(root[u], root[v]);
	}
	ans[u] = query(root[u]);
}

void solve()
{
	cin >> n >> m;
	for(int i = 1; i < n; i ++){
		int u, v; cin >> u >> v;
		adj[u].push_back(v); adj[v].push_back(u);
	}
	dfs(1, 0); dfs2(1);
	for(int i = 1; i <= m; i ++){
		int x, y, z; cin >> x >> y >> z;
		update(z, 1, root[x]);
		update(z, 1, root[y]);
		int lc = lca(x, y);
		update(z, -1, root[lc]);
		update(z, -1, root[fa[lc]]);
	}
	dfs3(1);
	for(int i = 1; i <= n; i ++) cout << ans[i] << endl;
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
