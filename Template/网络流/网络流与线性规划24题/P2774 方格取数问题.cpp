#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define llinf 0x3f3f3f3f3f3f3f3f
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

const int mod = 998244353, N = 1e4 + 5, M = 1e6 + 5;

int n, m, s, t;
struct Edge
{
	int to, val, nxt;
} edges[M]; int head[N], cnt = 1;

void add(int u, int v, int w)
{
	edges[++ cnt] = {v, w, head[u]};
	head[u] = cnt;
}

void add_edge(int u, int v, int w)
{
	add(u, v, w); 
	add(v, u, 0);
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
		for(int i = head[u]; i; i = edges[i].nxt){
			int v = edges[i].to, w = edges[i].val;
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
	for(int i = cur[u]; i && rmn; i = edges[i].nxt){
		cur[u] = i;
		int v = edges[i].to, w = edges[i].val;
		if(w > 0 && lv[v] == lv[u] + 1){
			int c = dfs(v, min(rmn, w));
			rmn -= c;
			edges[i].val -= c;
			edges[i ^ 1].val += c;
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

int arr(int x, int y){return (x - 1) * m + y;}

void solve()
{
	cin >> n >> m;
	s = n * m + 1, t = n * m + 2;
	vvi a(n + 1, vi(m + 1));
	ll sum = 0;
	for(int i = 1; i <= n; i ++){
		for(int j = 1; j <= m; j ++){
			cin >> a[i][j];
			sum += a[i][j];
		}
	}
	vector <pair <int, int> > d = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
	for(int i = 1; i <= n; i ++){
		for(int j = 1; j <= m; j ++){
			if((i + j) & 1) add_edge(s, arr(i, j), a[i][j]);
			else add_edge(arr(i, j), t, a[i][j]);
			for(auto [dx, dy] : d){
				int tx = i + dx, ty = j + dy;
				if(tx > 0 && tx <= n && ty > 0 && ty <= m && (i + j) & 1) add_edge(arr(i, j), arr(tx, ty), inf);
			}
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
