#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define maxn 6050
#define maxm 12050 
#define endl '\n'
#define ll long long
using namespace std;

int n, m;
int head[maxn], nxt[maxm], to[maxm], val[maxm], cnt; 
int dis[maxn], ncnt[maxn];
bool vis[maxn], check;
queue <int> q;

void add_edge(int u, int v, int w)
{
	nxt[++ cnt] = head[u];
	head[u] = cnt;
	to[cnt] = v;
	val[cnt] = w;
}

void spfa(int x)
{
	memset(dis, inf, sizeof(dis));
	dis[x] = 0;
	q.push(x); ++ ncnt[x];
	while(q.size())
	{
		int u = q.front(); q.pop();
		vis[u] = false;
		for(int i = head[u]; i; i = nxt[i])
		{
			int v = to[i], w = val[i];
			if(dis[u] + w < dis[v])
			{
				dis[v] = dis[u] + w;
				if(!vis[v])
				{
					vis[v] = true;
					q.push(v);
					if(++ ncnt[v] >= n + 1)
					{
						check = true;
						return;
					}
				}
			}
		}
	}
}

int main()
{
	ios::sync_with_stdio(false);
	cin.tie(0); cout.tie(0);
	
	memset(dis, -inf, sizeof(dis));
	cin >> n >> m;
	for(int i = 1; i <= m; i ++)
	{
		int u, v, w; cin >> u >> v >> w;
		add_edge(v, u, w);
	}
	for(int i = 1; i <= n; i ++)
		add_edge(0, i, 0);
	spfa(0);
	if(check) cout << "NO";
	else
		for(int i = 1; i <= n; i ++) cout << dis[i] << ' ';
	
	return 0;
}
/*
对于一组 x - y <= c
可看成 x <= y + c
这近似于最短路中的松弛三角不等式：dis[u] + w >= dis[v]
当 dis[v] > dis[u] + w，与条件矛盾，就调小 dis[v] 的值（松弛），满足条件。 
于是按 add_edge(y, x, c) 建图，再建立一个超级源点，连接所有点的边权为 0。 
跑 spfa 即可。不跑 dij 的原因是这里可能会矛盾（有负环）
最后的 dis 值就是解之一 
*/

