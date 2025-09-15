#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define maxn 1050
#define maxm 5050 
#define endl '\n'
#define ll long long
using namespace std;

int n, m, root;
int head[maxn], nxt[maxn], to[maxn], cnt;
int v[maxn], w[maxn], fa[maxn], dp[maxn][maxm], siz[maxn];
int tim, link[maxn];

void add_edge(int u, int v)
{
	nxt[++ cnt] = head[u];
	head[u] = cnt;
	to[cnt] = v;
}

void dfs(int x)
{
	siz[x] = 1;
	for(int i = head[x]; i; i = nxt[i])
	{
		int y = to[i];
		dfs(y);
		siz[x] += siz[y];
	}
	link[++ tim] = x;
}

int main()
{
	cin >> n >> m;
	for(int i = 1; i <= n; i ++)
	{
		cin >> v[i] >> w[i] >> fa[i];
		add_edge(fa[i], i);
	}
	dfs(0);
	for(int i = 1; i <= n + 1; i ++)
		for(int j = m; j >= 0; j --)
		{
			int ti = link[i];
			dp[i][j] = dp[i - siz[ti]][j];
			if(j >= v[ti])
				dp[i][j] = max(dp[i][j], dp[i - 1][j - v[ti]] + w[ti]);
		}
	cout << dp[n][m];
	return 0;
}
/*
用 dfs 出栈顺序标记每个点
这样可以保证子树的编号一定更小
编号为 i - size[i] + 1 ~ i 的都是 i 自己或自己的子节点

dp[i][j] = min dp[i - size[i]][j], dp[i - 1][j - v[i]] + w[i] （不选子树，或者选）
*/ 
