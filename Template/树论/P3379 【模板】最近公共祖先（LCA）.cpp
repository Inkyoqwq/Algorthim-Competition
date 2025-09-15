#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define maxn 500005
#define maxm 500005
#define endl '\n'
#define ll long long
using namespace std;

int n, m, s;
int head[maxn], nxt[maxm << 1], to[maxm << 1], cnt;
int f[maxn][22], d[maxn];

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
	for(int i = 1; (1 << i) <= d[x]; i ++)
		f[x][i] = f[f[x][i - 1]][i - 1];
	for(int i = head[x]; i; i = nxt[i])
		if(to[i] != fa) dfs(to[i], x);
}

int lca(int a, int b)
{
	if(d[a] < d[b]) swap(a, b);
	for(int i = 20; i >= 0; i --)
		if(d[a] - (1 << i) >= d[b]) a = f[a][i];
	if(a == b) return a;
	for(int i = 20; i >= 0; i --)
		if(f[a][i] != f[b][i]) a = f[a][i], b = f[b][i];
	return f[a][0];
}

int main()
{
	ios::sync_with_stdio(false);
	cin.tie(0); cout.tie(0);
	
	cin >> n >> m >> s;
	for(int i = 1; i < n; i ++)
	{
		int u, v; cin >> u >> v;
		add_edge(u, v);
		add_edge(v, u);
	}
	dfs(s, 0);
	for(int i = 1; i <= m; i ++)
	{
		int a, b; cin >> a >> b;
		cout << lca(a, b) << endl;
	}
	
	return 0;
}
