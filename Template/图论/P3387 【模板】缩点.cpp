#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define maxn 10050
#define maxm 100050 
#define endl '\n'
#define ll long long
using namespace std;

int n, m;
int val[maxn];
int dfn[maxn], low[maxn], tim, belong[maxn];
int rd[maxn], dp[maxn], ans;
bool vis[maxn];
queue <int> q;
stack <int> s;

struct EDGE
{
	int head[maxn], nxt[maxm], to[maxm], cnt;
} e1, e2;

void add_edge(EDGE &E, int u, int v)
{
	E.nxt[++ E.cnt] = E.head[u];
	E.head[u] = E.cnt;
	E.to[E.cnt] = v;
}

void tarjan(int u)
{
	dfn[u] = low[u] = ++ tim;
	vis[u] = true;
	s.push(u);
	for(int i = e1.head[u]; i; i = e1.nxt[i])
	{
		int v = e1.to[i];
		if(!dfn[v])
		{
			tarjan(v);
			low[u] = min(low[u], low[v]);
		}
		if(vis[v]) low[u] = min(low[u], dfn[v]);
	}
	if(dfn[u] == low[u])
	{
		while(s.size())
		{
			int x = s.top(); s.pop();
			vis[x] = false;
			belong[x] = u;
			if(x == u) break;
			val[u] += val[x];
		}
	}
}

void topu(int x)
{
	q.push(x);
	dp[x] = val[x];
	while(q.size())
	{
		int u = q.front(); q.pop();
		ans = max(ans, dp[u]);
		for(int i = e2.head[u]; i; i = e2.nxt[i])
		{
			int v = e2.to[i];
			dp[v] = max(dp[v], dp[u] + val[v]);
			rd[v] --;
			if(rd[v] == 0) q.push(v);
		}
	}
}

void run()
{
	cin >> n >> m;
	for(int i = 1; i <= n; i ++) cin >> val[i];
	for(int i = 1; i <= m; i ++)
	{
		int u, v; cin >> u >> v;
		add_edge(e1, u, v);
	}
	
	for(int i = 1; i <= n; i ++)
		if(!dfn[i]) tarjan(i);
	
//	for(int i = 1; i <= n; i ++) cout << belong[i] << ' ';
//	cout << endl;
	
	for(int k = 1; k <= n; k ++)
	{
		int u = belong[k];
		for(int i = e1.head[k]; i; i = e1.nxt[i])
		{
			int v = belong[e1.to[i]];
			if(u == v) continue;
			add_edge(e2, u, v);
			rd[v] ++;
		}
	}
	
	for(int i = 1; i <= n; i ++)
		if(i == belong[i] && !rd[i]) topu(i);
	
	cout << ans;
}

int main()
{
	ios::sync_with_stdio(false);
	cin.tie(0); cout.tie(0);
	
	int t = 1;
//	cin >> t; 
	while(t --) run();
	
	return 0;
}
/*
tarjan 求出强连通分量后重新建图
然后 topu 跑 dp 解决

下面这种写法也许更容易理解和调试
  
void tarjan(int x)
{
	vis[x] = true;
	dfn[x] = low[x] = ++ tim;
	s.push(x);
	for(int i = e1.head[x]; i; i = e1.nxt[i]){
		int y = e1.to[i];
		if(!dfn[y]){
			tarjan(y);
			low[x] = min(low[x], low[y]);
		}
		if(vis[y]) low[x] = min(low[x], low[y]);
	}
	if(dfn[x] == low[x]){
		++ kn;
		while(s.size()){
			int y = s.top(); s.pop();
			vis[y] = false;
			belong[y] = kn;
			vol[kn] += w[y], val[kn] += v[y];
			if(y == x) break;
		}
	}
}
*/
