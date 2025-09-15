#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define maxn 2050
#define maxm 3050 
#define endl '\n'
#define ll long long
using namespace std;

int n, m;
int head[maxn], nxt[maxm << 1], to[maxm << 1], val[maxm << 1], cnt;
int dis[maxn];

void add_edge(int u, int v, int w)
{
	nxt[++ cnt] = head[u];
	head[u] = cnt;
	to[cnt] = v;
	val[cnt] = w;
}

void clean()
{
	memset(dis, inf, sizeof(dis));
	memset(head, 0, sizeof(head));
	cnt = 0;
}

bool Bellman_Ford(int x)
{
	dis[x] = 0;
	for(int k = 1; k <= n; k ++)
	{
		bool check = false;
		for(int u = 1; u <= n; u ++)
		{
			if(dis[u] == inf) continue; //题面要求要从 1 到达... 存在抵达不到的负环不算 
			for(int i = head[u]; i; i = nxt[i])
			{
				int v = to[i], w = val[i];
				if(dis[u] + w < dis[v])
				{
					if(k == n) return true;
					dis[v] = dis[u] + w;
					check = true;
				}
			}
		}	
		if(!check) return false;
	}
}

void run()
{
	clean();
	cin >> n >> m;
	for(int i = 1; i <= m; i ++)
	{
		int u, v, w; cin >> u >> v >> w;
		if(w < 0) add_edge(u, v, w);
		else 
		{
			add_edge(u, v, w);
			add_edge(v, u, w);
		}
	}
	if(Bellman_Ford(1)) cout << "YES" << endl;
	else cout << "NO" << endl;
	
}

int main()
{
	ios::sync_with_stdio(false);
	cin.tie(0); cout.tie(0);
	
	int t = 1;
	cin >> t;
	while(t --) run();
	
	return 0;
}

