#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define maxn 100050
#define maxm 100050 
#define endl '\n'
#define ll long long
using namespace std;

int n, m, root;
int head[maxn], nxt[maxn], to[maxn], cnt;
int v[maxn], w[maxn], fa[maxn], siz[maxn];
vector <vector <int> > dp;

void add_edge(int u, int v)
{
	nxt[++ cnt] = head[u];
	head[u] = cnt;
	to[cnt] = v;
}

void dfs(int x)
{
	dp[x][v[x]] = w[x];
	siz[x] = v[x];
	for(int i = head[x]; i; i = nxt[i])
	{
		int y = to[i];
		dfs(y);
		for(int j = min(m, siz[x]); j >= 0; j --) 
			for(int k = 1; k <= siz[y] && j + k <= m; k ++)
				dp[x][j + k] = max(dp[x][j + k], dp[x][j] + dp[y][k]);
		siz[x] += siz[y];
	}
}

int main()
{
	n = 5000, m = 5000;
//	cin >> n >> m;
	dp.assign(n + 1, vector <int> (m + 1, 0));
	for(int i = 1; i <= n; i ++)
	{
		v[i] = 1, w[i] = 1, fa[i] = i - 1;
//		cin >> v[i] >> w[i] >> fa[i];
		if(fa[i] == -1) root = i;
		else add_edge(fa[i], i);
	}
	dfs(root);
	cout << dp[root][min(m, siz[root])];
	
	return 0;
}
/*
5 7
2 3 -1
2 2 1
3 5 1
4 7 2
3 6 2
*/
