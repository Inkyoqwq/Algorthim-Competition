#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define llinf 0x3f3f3f3f3f3f3f3f
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

const int mod = 998244353, N = 3e3 + 15, M = 2e6 + 5;

int n;
int head[N], nxt[M], to[M], val[M], cnt = 1;

void add_edge(int u, int v, int w)
{
	nxt[++ cnt] = head[u];
	head[u] = cnt;
	to[cnt] = v;
	val[cnt] = w;
}

int cur[N], lv[N];

int bfs()
{
	memset(lv, -1, sizeof(lv));
	memcpy(cur, head, sizeof(head));
	queue <int> q;
	q.push(1); lv[1] = 0;
	while(q.size()){
		int u = q.front(); q.pop();
		for(int i = head[u]; i; i = nxt[i]){
			int v = to[i], w = val[i];
			if(w > 0 && lv[v] == -1){
				lv[v] = lv[u] + 1;
				q.push(v);
			}
		}
	}
	return lv[2] != -1;
}

int dfs(int u = 1, int flow = inf)
{
	if(u == 2) return flow;
	int rmn = flow;
	for(int i = cur[u]; i; i = nxt[i]){
		cur[u] = i;
		int v = to[i], w = val[i];
		if(w > 0 && lv[v] == lv[u] + 1){
			int c = dfs(v, min(rmn, w));
			rmn -= c;
			val[i] -= c;
			val[i ^ 1] += c;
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
	cin >> n;
	int sum = 0;
	for(int i = 1; i <= n; i ++){
		int w; cin >> w;
		add_edge(1, i + 2, w); add_edge(i + 2, 1, 0);
		sum += w;
	}
	for(int i = 1; i <= n; i ++){
		int w; cin >> w;
		add_edge(2, i + 2, 0); add_edge(i + 2, 2, w);
		sum += w;
	}
	int m; cin >> m;
	int tot = n + 2;
	for(int i = 1; i <= m; i ++){
		int k, ca, cb; cin >> k >> ca >> cb;
		int xa = ++ tot, xb = ++ tot;
		sum += ca + cb;
		add_edge(1, xa, ca); add_edge(xa, 1, 0);
		add_edge(2, xb, 0); add_edge(xb, 2, cb);
		for(int j = 1; j <= k; j ++){
			int x; cin >> x;
			add_edge(xa, x + 2, inf); add_edge(x + 2, xa, 0);
			add_edge(xb, x + 2, 0); add_edge(x + 2, xb, inf);
		}
	}
	cout << sum - dinic();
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
