#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define llinf 0x3f3f3f3f3f3f3f3f
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

const int mod = 998244353, N = 2e5 + 5, M = 2e5 + 5;

int n, m, s, t;
int head[N], nxt[M], to[M], val[M], cnt = 1;
int lst[N];

void add_edge(int u, int v, int w)
{
	nxt[++ cnt] = head[u];
	head[u] = cnt;
	to[cnt] = v;
	val[cnt] = w;
}

int cur[N], lv[N];

bool bfs()
{
	memset(lv, -1, sizeof(lv));
	memcpy(cur, head, sizeof(head));
	queue <int> q;
	q.push(s);
	lv[s] = 0;
	while(q.size()){
		int u = q.front(); q.pop();
		for(int i = head[u]; i; i = nxt[i]){
			int v = to[i], w = val[i];
			if(w > 0 && lv[v] == -1){
				q.push(v);
				lv[v] = lv[u] + 1;
			}
		}
	}
	return lv[t] != -1;
}

int dfs(int u = s, int flow = inf)
{
	if(u == t) return flow;
	int rmn = flow; //remain：当前流量余量
	for(int i = cur[u]; i && rmn; i = nxt[i]){
		cur[u] = i;
		int v = to[i], w = val[i];
		if(w > 0 && lv[v] == lv[u] + 1){
			int c = dfs(v, min(rmn, w));
			rmn -= c;
			val[i] -= c;
			val[i ^ 1] += c;
			if(c) lst[u] = v;
		}
	}
	return flow - rmn; //返回传递出去的量
}

ll dinic()
{
	ll mxflow = 0;
	while(bfs()){
		mxflow += dfs();
	}
	return mxflow;
}

void solve()
{
	cin >> m >> n;
	s = n + 1, t = n + 2;
	for(int i = 1; i <= m; i ++){
		add_edge(s, i, 1); add_edge(i, s, 0);
	}
	for(int i = m + 1; i <= n; i ++){
		add_edge(i, t, 1); add_edge(t, i, 0);
	}
	int u, v;
	while(cin >> u >> v && u != -1 && v != -1){
		add_edge(u, v, 1); add_edge(v, u, 0);
	}
	cout << dinic() << endl;
	for(int i = 1; i <= m; i ++){
		if(lst[i]) cout << i << ' ' << lst[i] << endl;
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
