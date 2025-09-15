#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define maxn 500050
#define maxm 1000050 
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

int head[maxn], nxt[maxm], to[maxm], cnt;
int dep[maxn], siz[maxn], fa[maxn], hson[maxn], tp[maxn];

void add_edge(int u, int v)
{
	nxt[++ cnt] = head[u];
	head[u] = cnt;
	to[cnt] = v;
}

void dfs1(int x, int f, int d)
{
	dep[x] = d, siz[x] = 1, fa[x] = f;
	int mxs = 0;
	for(int i = head[x]; i; i = nxt[i]){
		int y = to[i];
		if(y == f) continue;
		dfs1(y, x, d + 1);
		siz[x] += siz[y];
		if(mxs < siz[y]){
			mxs = siz[y], hson[x] = y;
		}
	}
}

void dfs2(int x)
{
	for(int i = head[x]; i; i = nxt[i]){
		int y = to[i];
		if(y == fa[x]) continue;
		if(y == hson[x]) tp[y] = tp[x];
		else tp[y] = y;
		dfs2(y);
	}
}

int lca(int a, int b)
{
	while(tp[a] != tp[b]){
		if(dep[tp[a]] > dep[tp[b]]) a = fa[tp[a]];
		else b = fa[tp[b]];
	}
	return (dep[a] > dep[b] ? b : a);
}

void solve()
{
	int n, m, s; cin >> n >> m >> s;
	for(int i = 1; i < n; i ++){
		int u, v; cin >> u >> v;
		add_edge(u, v);
		add_edge(v, u);
	}
	dfs1(s, -1, 1);
	tp[s] = s;
	dfs2(s);
	for(int i = 1; i <= m; i ++){
		int a, b; cin >> a >> b;
		cout << lca(a, b) << endl;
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
