#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define llinf 0x3f3f3f3f3f3f3f3f
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

const int mod = 998244353, N = 2e5 + 5, M = 2e5 + 5;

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

int n, m, s, t;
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

void solve()
{
	cin >> n >> m >> s >> t;
	for(int i = 1; i <= m; i ++){
		int u, v, w, c; cin >> u >> v >> w >> c;
		add_edge(u, v, w, c);
	}
	auto [mxflow, mncost] = dinic();
	cout << mxflow << ' ' << mncost;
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

