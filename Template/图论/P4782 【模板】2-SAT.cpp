#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define maxn 1000050
#define maxm 1000050 
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

int head[maxn << 1], nxt[maxm << 1], to[maxm << 1], cnt;
int dfn[maxn << 1], low[maxn << 1], col[maxn << 1], tim, kn;
bool vis[maxn << 1];
stack <int> s;

void add_edge(int u, int v)
{
	nxt[++ cnt] = head[u];
	head[u] = cnt;
	to[cnt] = v;
}

void tarjan(int x)
{
	dfn[x] = low[x] = ++ tim;
	vis[x] = true;
	s.push(x);
	for(int i = head[x]; i; i = nxt[i]){
		int y = to[i];
		if(!dfn[y]){
			tarjan(y);
			low[x] = min(low[x], low[y]);
		}
		if(vis[y]) low[x] = min(low[x], dfn[y]);
	}
	if(dfn[x] == low[x]){
		kn ++;
		while(s.size()){
			int y = s.top(); s.pop();
			vis[y] = false;
			col[y] = kn;
			if(x == y) break;
		}
	}
}

void solve()
{
	int n, m; cin >> n >> m;
	for(int i = 1; i <= m; i ++){
		int a, va, b, vb; cin >> a >> va >> b >> vb;
//		add_edge(a + n * (va ^ 1), b + n * (vb & 1)); //(1)
//		add_edge(b + n * (vb ^ 1), a + n * (va & 1));
		
		add_edge(a + n * (va & 1), b + n * (vb ^ 1)); //(2)
		add_edge(b + n * (vb & 1), a + n * (va ^ 1));
	}
	for(int i = 1; i <= 2 * n; i ++){
		if(!dfn[i]) tarjan(i);
	}
	for(int i = 1; i <= n; i ++){
		if(col[i] == col[n + i]) {cout << "IMPOSSIBLE"; return;}
	}
	cout << "POSSIBLE\n";
	for(int i = 1; i <= n; i ++){
//		cout << (col[i] > col[i + n]) << ' '; //(1)
		cout << (col[i] < col[i + n]) << ' '; //(2)
	}
}

int main()
{
	ios::sync_with_stdio(false);
	cin.tie(0); //cout.tie(0);
	
	int t = 1;
	//cin >> t; 
	while(t --) solve();
	
	return 0;
}
/*
  a 1 b 1 -- !a -> b, !b -> a
  a 1 b 0 -- !a -> !b, b -> a
  a 0 b 0 -- a -> !b, b -> !a
  a 0 b 1 -- a -> b, !b -> !a
  A->B 这样连边的含义为，如果满足 A，则 B 一定要满足。
  所以为满足正确性，染色应该取拓扑序更大的
  而 tarjan 过程中，缩点的编号其实是个反拓扑序
  所以染色取编号更小的
  col[true] < col[false] 取 true，否则选 false
  
  add_edge(a + n * (va & 1), b + n * (vb ^ 1));
  add_edge(b + n * (vb & 1), a + n * (va ^ 1));
 */
