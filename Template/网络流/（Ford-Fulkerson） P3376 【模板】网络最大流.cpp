#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define llinf 0x3f3f3f3f3f3f3f3f
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

const int mod = 998244353, N = 2e2 + 5, M = 1e4 + 5;

int n, m, s, t;
int head[N], nxt[M], to[M], val[M], cnt = 1;
bool vis[N];

void add_edge(int u, int v, int w)
{
	nxt[++ cnt] = head[u];
	head[u] = cnt;
	to[cnt] = v;
	val[cnt] = w;
}

inline int dfs(int u = s, int flow = inf)
{
	if(u == t){
		return flow;
	}
	vis[u] = true;
	for(int i = head[u]; i; i = nxt[i]){
		int v = to[i], w = val[i], c;
		if(w > 0 && !vis[v] && (c = dfs(v, min(flow, w))) != -1){
			val[i] -= c;
			val[i ^ 1] += c;
			return c;
		}
	}
	return -1;
}

ll Ford_Fulkerson()
{
	ll ans = 0, c;
	while((c = dfs()) != -1){
		memset(vis, false, sizeof(vis));
		ans += c;
	}
	return ans;
}

void solve()
{
	cin >> n >> m >> s >> t;
	for(int i = 1; i <= m; i ++){
		int u, v, w; cin >> u >> v >> w;
		add_edge(u, v, w); add_edge(v, u, 0);
	}
	cout << Ford_Fulkerson();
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
