#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define maxn 500050
#define maxm 500050 
#define endl '\n'
#define ll long long
using namespace std;

int n, m, s;
int head[maxn], nxt[maxm], to[maxm], val[maxm], cnt;
int dis[maxn];

void add_edge(int u, int v, int w)
{
	nxt[++ cnt] = head[u];
	head[u] = cnt;
	to[cnt] = v;
	val[cnt] = w;
}

void Bellman_Ford(int x)
{
	dis[x] = 0;
	for(int k = 1; k < n; k ++)
	{
		bool check = false;
		for(int u = 1; u <= n; u ++)
			for(int i = head[u]; i; i = nxt[i])
			{
				int v = to[i], w = val[i];
				if(dis[u] + w < dis[v])
				{
					dis[v] = dis[u] + w;
					check = true;
				}
			}
		if(!check) break;
	}
}

int main()
{
	ios::sync_with_stdio(false);
	cin.tie(0); cout.tie(0);
	
	cin >> n >> m >> s;
	for(int i = 1; i <= m; i ++)
	{
		int u, v, w; cin >> u >> v >> w;
		add_edge(u, v, w);
	}
	memset(dis, inf, sizeof(dis));
	Bellman_Ford(s);
	for(int i = 1; i <= n; i ++) cout << dis[i] << ' ';
	
	return 0;
}
/*
Bellman_Ford 求最短路算法：
对图进行 N-1 次松弛操作。
若存在最短路，每次松弛必定会使一个点更新至最短。 
复杂度 O(NM)。很夸张，一般用来判负环。
判负环：若进行第 N 次松弛时还有点被更新，说明有负环。

复杂度的原因，所以甚至能用邻接矩阵。 
鉴于 SPFA 已死的状况，其实和 SPFA 判负环也没差多少。 
*/

