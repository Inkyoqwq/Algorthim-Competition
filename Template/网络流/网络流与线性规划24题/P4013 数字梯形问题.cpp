#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define llinf 0x3f3f3f3f3f3f3f3f
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

const int mod = 998244353, N = 2005, M = 2e5 + 5;

struct Edge
{
	int to, val, cst, nxt;
} edges[M]; int head[N], cnt = 1;

void add(int u, int v, int w, int c)
{
	edges[++ cnt] = {v, w, c, head[u]};
	head[u] = cnt;
}

void add_edge(int u, int v, int w, int c)
{
	add(u, v, w, c); 
	add(v, u, 0, -c);
}

int s, t;
int dis[N], cur[N];
bool vis[N], inq[N];

bool spfa()
{
	memset(dis, inf, sizeof(dis));
	memcpy(cur, head, sizeof(head));
	queue <int> q;
	q.push(s); dis[s] = 0;
	while(q.size()){
		int u = q.front(); q.pop();
		inq[u] = false;
		for(int i = head[u]; i; i = edges[i].nxt){
			int v = edges[i].to, w = edges[i].val, c = edges[i].cst;
			if(w > 0 && dis[v] > dis[u] + c){
				dis[v] = dis[u] + c;
				if(!vis[v]){
					q.push(v);
					inq[v] = true;
				}
			}
		}
	}
	return dis[t] != inf;
}

int dfs(int u = s, int flow = inf)
{
	if(u == t) return flow;
	vis[u] = true;
	int rmn = flow;
	for(int i = cur[u]; i; i = edges[i].nxt){
		cur[u] = i;
		int v = edges[i].to, w = edges[i].val, c = edges[i].cst;
		if(w > 0 && !vis[v] && dis[v] == dis[u] + c){
			int cst = dfs(v, min(rmn, w));
			rmn -= cst;
			edges[i].val -= cst;
			edges[i ^ 1].val += cst;
		}
	}
	vis[u] = false;
	return flow - rmn;
}

pair <int, int> dinic()
{
	int mxflow = 0, mncost = 0;
	while(spfa()){
		int flow = dfs();
		mxflow += flow;
		mncost += flow * dis[t];
	}
	return {mxflow, mncost};
}

void clean()
{
	memset(head, 0, sizeof(head)); cnt = 1;
}

int n, m;
int a[55][55];

void solve1()
{
	vvi id(n + m + 1, vi(n + m + 1));
	int tot = 0;
	for(int i = 1; i <= m; i ++){
		for(int j = 1; j <= n + i - 1; j ++){
			id[i][j] = ++ tot;
		}
	}
	for(int i = 1; i <= m; i ++){
		for(int j = 1; j <= n + i - 1; j ++){
			add_edge(id[i][j] * 2 - 1, id[i][j] * 2, 1, -a[i][j]);
			if(i != m){
				add_edge(id[i][j] * 2, id[i + 1][j] * 2 - 1, 1, 0);
				add_edge(id[i][j] * 2, id[i + 1][j + 1] * 2 - 1, 1, 0);
			}
		}
	}
	s = tot * 2 + 1, t = s + 1;
	for(int i = 1; i <= n; i ++) add_edge(s, id[1][i] * 2 - 1, 1, 0);
	for(int i = 1; i <= n + m - 1; i ++) add_edge(id[m][i] * 2, t, inf, 0);
	auto [mxflow, mncost] = dinic();
	cout << -mncost << endl;
	clean();
}

void solve2()
{
	vvi id(n + m + 1, vi(n + m + 1));
	int tot = 0;
	for(int i = 1; i <= m; i ++){
		for(int j = 1; j <= n + i - 1; j ++){
			id[i][j] = ++ tot;
		}
	}
	for(int i = 1; i < m; i ++){
		for(int j = 1; j <= n + i - 1; j ++){
			add_edge(id[i][j], id[i + 1][j], 1, -a[i + 1][j]);
			add_edge(id[i][j], id[i + 1][j + 1], 1, -a[i + 1][j + 1]);
		}
	}
	s = tot + 1, t = s + 1;
	for(int i = 1; i <= n; i ++) add_edge(s, id[1][i], 1, -a[1][i]);
	for(int i = 1; i <= n + m - 1; i ++) add_edge(id[m][i], t, inf, 0);
	auto [mxflow, mncost] = dinic();
	cout << -mncost << endl;
	clean();
}

void solve3()
{
	auto cal = [&](int st) -> int {
		vvi dp(n + m + 1, vi(n + m + 1, -inf));
		dp[1][st] = a[1][st];
		for(int i = 2; i <= m; i ++){
			for(int j = 1; j <= n + i - 1; j ++){
				dp[i][j] = max(dp[i - 1][j], dp[i - 1][j - 1]) + a[i][j];
			}
		}
		int ret = -inf;
		for(int i = 1; i <= n + m - 1; i ++) ret = max(ret, dp[m][i]);
		return ret;
	};
	int sum = 0;
	for(int i = 1; i <= n; i ++){
		sum += cal(i);
	}
	cout << sum << endl;
}

void solve()
{
	cin >> n >> m;
	for(int i = 1; i <= m; i ++){
		for(int j = 1; j <= n + i - 1; j ++){
			cin >> a[i][j];
		}
	}
	solve1(); solve2(); solve3();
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
  对于点的一些限制，可以考虑拆点。
 */
