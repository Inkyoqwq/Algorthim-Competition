#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define maxn 50005
#define maxm 200050 
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

int head[maxn], nxt[maxm], to[maxm], cnt;
int d[maxn], f[maxn][23];
int diff[maxn], val[maxn];

void add_edge(int u, int v)
{
	nxt[++ cnt] = head[u];
	head[u] = cnt;
	to[cnt] = v;
}

void dfs(int x, int fa)
{
	d[x] = d[fa] + 1;
	f[x][0] = fa;
	for(int i = 1; (1 << i) <= d[x]; i ++){
		f[x][i] = f[f[x][i - 1]][i - 1];
	}
	for(int i = head[x]; i; i = nxt[i]){
		if(to[i] != fa) dfs(to[i], x);
	}
}

int lca(int x, int y)
{
	if(d[x] < d[y]) swap(x, y);
	for(int i = 22; i >= 0; i --){
		if(d[x] - (1 << i) >= d[y]) x = f[x][i];
	}
	if(x == y) return x;
	for(int i = 22; i >= 0; i --){
		if(f[x][i] != f[y][i]) x = f[x][i], y = f[y][i];
	}
	return f[x][0];
}

void dfs2(int x, int fa)
{
	val[x] = diff[x];
	for(int i = head[x]; i; i = nxt[i]){
		int y = to[i];
		if(y == fa) continue;
		dfs2(y, x);
		val[x] += val[y];
	}
}

void solve()
{
	int n, k; cin >> n >> k;
	for(int i = 1; i < n; i ++){
		int u, v; cin >> u >> v;
		add_edge(u, v); add_edge(v, u);
	}
	dfs(1, 0);
	for(int i = 1; i <= k; i ++){
		int u, v; cin >> u >> v;
		diff[u] ++, diff[v] ++;
		int p = lca(u, v);
		diff[p] --, diff[f[p][0]] --;
	}
	dfs2(1, 0);
	int ans = -inf;
	for(int i = 1; i <= n; i ++) ans = max(ans, val[i]);
	cout << ans;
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
