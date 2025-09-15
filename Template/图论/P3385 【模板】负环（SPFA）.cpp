#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define maxn 2050
#define maxm 3050 
#define endl '\n'
#define ll long long
using namespace std;

int n, m;
int head[maxn], nxt[maxm << 1], to[maxm << 1], val[maxm << 1], cnt;
int dis[maxn], ncnt[maxn];
bool vis[maxn];
queue <int> q;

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
	memset(ncnt, 0, sizeof(ncnt));
	memset(vis, false, sizeof(vis));
	while(q.size()) q.pop();
	cnt = 0;
}

bool spfa(int x)
{
	dis[x] = 0;
	q.push(x);
	++ ncnt[x];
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
					q.push(v);
					vis[v] = true;
					if(++ ncnt[v] >= n) return true;
				}
			}
		}
	}
	return false;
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
	if(spfa(1)) cout << "YES" << endl;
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
/*
SPFA 判负环：
记录每个点的入队次数，当某个点超过 N-1 次说明有负环。 
*/
