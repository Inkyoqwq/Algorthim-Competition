#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define maxn 20005
#define maxm 200050 
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

int head[maxn], nxt[maxm], to[maxm], cnt;
int dfn[maxn], low[maxn], tim;
set <int> cut;

void add_edge(int u, int v)
{
	nxt[++ cnt] = head[u];
	head[u] = cnt;
	to[cnt] = v;
}

void tarjan(int x, int s)
{
	int son = 0;
	dfn[x] = low[x] = ++ tim;
	for(int i = head[x]; i; i = nxt[i]){
		int y = to[i];
		if(!dfn[y]){
			tarjan(y, s);
			low[x] = min(low[x], low[y]);
			if(low[y] >= dfn[x] && x != s) cut.insert(x);
			else if(x == s) son ++;
		}
		else low[x] = min(low[x], dfn[y]);
	}
	if(x == s && son >= 2) cut.insert(s);
}

int main()
{
	ios::sync_with_stdio(false);
	cin.tie(0); //cout.tie(0);
	
	int n, m; cin >> n >> m;
	for(int i = 1; i <= m; i ++){
		int u, v; cin >> u >> v;
		add_edge(u, v); add_edge(v, u);
	}
	for(int i = 1; i <= n; i ++){
		if(!dfn[i]) tarjan(i, i);
	}
	cout << cut.size() << endl;
	for(int e : cut) cout << e << ' ';
	
	return 0;
}
/*
  1. 与缩点不同，在找到已有 dfn 值的点时，更新为 low[x] = min(low[x], dfn[y]);
  2. 某个割点可能会被多次统计，所以要去重。这里用了 set
 */
