#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define llinf 0x3f3f3f3f3f3f3f3f
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

const int mod = 998244353, N = 405, M = 2e4 + 5;

int head[N], nxt[M], to[M], val[M], cnt = 1;

void add_edge(int u, int v, int w)
{
	nxt[++ cnt] = head[u];
	head[u] = cnt;
	to[cnt] = v;
	val[cnt] = w;
}

int n, m, s, t;
int cur[N], lv[N], nxtp[N];

int bfs()
{
	memset(lv, -1, sizeof(lv));
	memcpy(cur, head, sizeof(head));
	queue <int> q;
	q.push(s); lv[s] = 0;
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
	int rmn = flow;
	for(int i = cur[u]; i; i = nxt[i]){
		cur[u] = i;
		int v = to[i], w = val[i];
		if(w > 0 && lv[v] == lv[u] + 1){
			int c = dfs(v, min(rmn, w));
			rmn -= c;
			val[i] -= c;
			val[i ^ 1] += c;
			if(c) nxtp[u] = v - n; //增广成功则记录路径
		}
	}
	return flow - rmn;
}

int dinic()
{
	int mxflow = 0;
	while(bfs()){
		mxflow += dfs();
	}
	return mxflow;
}

void solve()
{
	cin >> n >> m;
	for(int i = 1; i <= m; i ++){
		int u, v; cin >> u >> v;
		add_edge(u, v + n, 1); add_edge(v + n, u, 0);
	}
	s = n + n + 1, t = n + n + 2;
	for(int i = 1; i <= n; i ++){
		add_edge(s, i, 1); add_edge(i, s, 0);
		add_edge(i + n, t, 1); add_edge(t, i + n, 0);
	}
	int ans = n - dinic();
	for(int i = head[t]; i; i = nxt[i]){
		if(!val[i]){
			int p = to[i] - n;
			while(p){
				cout << p << ' ';
				p = nxtp[p];
			}
			cout << endl;
		}
	}
	cout << ans;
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
