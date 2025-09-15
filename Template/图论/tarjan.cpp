#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define maxn 500050
#define maxm 500050 
#define endl '\n'
#define ll long long
using namespace std;

int n, m;
int dfn[maxn], low[maxn], tim, ds;
int head[maxn], nxt[maxm], to[maxm], cnt;
bool vis[maxn];
stack <int> s;
queue <int> q[maxn];

void add_edge(int u, int v)
{
	nxt[++ cnt] = head[u];
	head[u] = cnt;
	to[cnt] = v;
}

void tarjan(int u)
{
	dfn[u] = low[u] = ++ tim;
	vis[u] = true;
	s.push(u);
	for(int i = head[u]; i; i = nxt[i])
	{
		int v = to[i];
		if(!dfn[v])
		{
			tarjan(v);
			low[u] = min(low[u], low[v]);
		}
		if(vis[v]) low[u] = min(low[u], dfn[v]);
	}
	if(dfn[u] == low[u])
	{
		++ ds;
		while(s.size())
		{
			int x = s.top(); s.pop();
			vis[x] = false;
			q[ds].push(x);
			if(x == u) break;
		}
	}
}

int main()
{
	ios::sync_with_stdio(false);
	cin.tie(0); cout.tie(0);
	
	cin >> n >> m;
	for(int i = 1; i <= m; i ++)
	{
		int u, v; cin >> u >> v;
		add_edge(u, v);
	}
	
	for(int i = 1; i <= n; i ++)
		if(!dfn[i]) tarjan(i);
	
	for(int i = 1; i <= ds; i ++)
	{
		while(q[i].size())
		{
			cout << q[i].front() << ' ';
			q[i].pop();
		}
		cout << endl;
	}
	
	return 0;
}
/*
tarjan 算法，用于求强连通分量。
对于 u,v 两个点，若 u->v 且 v->u，则 u,v 形成强连通分量 
dfn：第一次 dfs 到时的时间，即时间戳
low：自己所有子节点中最小的 dfn 值
dfn == low 时，说明遍历回自己了，于是形成强连通分量
不断弹出栈中的元素，加入到同一个强连通分量中，直到弹出自己。
（栈中在自己之上的元素都是同一个强连通分量的） 
*/
