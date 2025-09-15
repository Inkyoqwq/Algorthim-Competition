#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define maxn 500050
#define maxm 500050 
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

int n, mod;
int a[maxn];
ll sum[maxn << 2], tag[maxn << 2];

int ls(int p) {return p << 1;}
int rs(int p) {return p << 1 | 1;}

void push_up(int p)
{
	sum[p] = sum[ls(p)] + sum[rs(p)];
	sum[p] %= mod;
}

void build(int p, int l, int r)
{
	if(l == r) {sum[p] = a[l] % mod; return;}
	int mid = (l + r) >> 1;
	build(ls(p), l, mid);
	build(rs(p), mid + 1, r);
	push_up(p);
}

void f(int p, int l, int r, ll k)
{
	tag[p] += k;
	sum[p] += (r - l + 1) * k;
	tag[p] %= mod, sum[p] %= mod;
}

void push_down(int p, int l, int r)
{
	int mid = (l + r) >> 1;
	f(ls(p), l, mid, tag[p]);
	f(rs(p), mid + 1, r, tag[p]);
	tag[p] = 0;
}

void update(int ul, int ur, int p, int l, int r, ll k)
{
	if(ul <= l && ur >= r){
		f(p, l, r, k);
		return;
	}
	push_down(p, l, r);
	int mid = (l + r) >> 1;
	if(ul <= mid) update(ul, ur, ls(p), l, mid, k);
	if(ur > mid) update(ul, ur, rs(p), mid + 1, r, k);
	push_up(p);
}

ll query(int ql, int qr, int p, int l, int r)
{
	ll res = 0;
	if(ql <= l && qr >= r){
		return sum[p];
	}
	push_down(p, l, r);
	int mid = (l + r) >> 1;
	if(ql <= mid) res += query(ql, qr, ls(p), l, mid);
	if(qr > mid) res += query(ql, qr, rs(p), mid + 1, r);
	return res % mod;
}

//--- sgt ---

int head[maxn], nxt[maxm], to[maxm], cnt;
int dep[maxn], fa[maxn], siz[maxn], hson[maxn], tp[maxn];
int dfn[maxn], rdfn[maxn], tim;

void add_edge(int u, int v)
{
	nxt[++ cnt] = head[u];
	head[u] = cnt;
	to[cnt] = v;
}

void dfs1(int x, int ft, int d)
{
	dep[x] = d, fa[x] = ft, siz[x] = 1;
	int mxs = 0;
	for(int i = head[x]; i; i = nxt[i]){
		int y = to[i];
		if(y == fa[x]) continue;
		dfs1(y, x, d + 1);
		siz[x] += siz[y];
		if(siz[y] > mxs){
			mxs = siz[y], hson[x] = y;
		}
	}
}

void dfs2(int x)
{
	dfn[x] = ++ tim;
	if(hson[x]){
		tp[hson[x]] = tp[x];
		dfs2(hson[x]);
	}
	for(int i = head[x]; i; i = nxt[i]){
		int y = to[i];
		if(y == fa[x]) continue;
		if(!tp[y]){
			tp[y] = y;
			dfs2(y);
		}
	}
	rdfn[x] = tim;
}

void update_path(int a, int b, ll k)
{
	while(tp[a] != tp[b]){
		if(dep[tp[a]] > dep[tp[b]]){
			update(dfn[tp[a]], dfn[a], 1, 1, n, k);
			a = fa[tp[a]];
		}
		else{
			update(dfn[tp[b]], dfn[b], 1, 1, n, k);
			b = fa[tp[b]];
		}
	}
	if(dep[a] > dep[b]) update(dfn[b], dfn[a], 1, 1, n, k);
	else update(dfn[a], dfn[b], 1, 1, n, k);
}

ll query_path(int a, int b)
{
	ll res = 0;
	while(tp[a] != tp[b]){
		if(dep[tp[a]] > dep[tp[b]]){
			res += query(dfn[tp[a]], dfn[a], 1, 1, n);
			a = fa[tp[a]];
		}
		else{
			res += query(dfn[tp[b]], dfn[b], 1, 1, n);
			b = fa[tp[b]];
		}
	}
	if(dep[a] > dep[b]) res += query(dfn[b], dfn[a], 1, 1, n);
	else res += query(dfn[a], dfn[b], 1, 1, n);
	return res % mod;
}

void update_subtree(int x, ll k)
{
	update(dfn[x], rdfn[x], 1, 1, n, k);
}

ll query_subtree(int x)
{
	return query(dfn[x], rdfn[x], 1, 1, n);
}

//--- 树链剖分 ---

int b[maxn];

void solve()
{
	int m, s;
	cin >> n >> m >> s >> mod;
	for(int i = 1; i <= n; i ++) cin >> b[i];
	for(int i = 1; i < n; i ++){
		int u, v; cin >> u >> v;
		add_edge(u, v); add_edge(v, u);
	}
	dfs1(s, -1, 1);
	tp[s] = s;
	dfs2(s);
	for(int i = 1; i <= n; i ++) a[dfn[i]] = b[i];
	build(1, 1, n);
	for(int i = 1; i <= m; i ++){
		int op; cin >> op;
		if(op == 1){
			int x, y; ll z; cin >> x >> y >> z;
			update_path(x, y, z);
		}
		else if(op == 2){
			int x, y; cin >> x >> y;
			cout << query_path(x, y) << endl;
		}
		else if(op == 3){
			int x; ll z; cin >> x >> z;
			update_subtree(x, z);
		}
		else if(op == 4){
			int x; cin >> x;
			cout << query_subtree(x) << endl;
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
