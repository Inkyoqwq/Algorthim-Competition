#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define llinf 0x3f3f3f3f3f3f3f3f
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

const int mod = 998244353, N = 2e5 + 5, M = 2e5 + 5;

void solve()
{
	int n, m; cin >> n >> m;
	
	vvi adj(n + 1);
	vector <pair <int, int> > edges(m + 1);
	vi deg(n + 1, 0);
	for(int i = 1; i <= m; i ++){
		int u, v; cin >> u >> v;
		edges.push_back({u, v});
		deg[u] ++, deg[v] ++;
	}
	for(auto [u, v] : edges){
		if((deg[u] == deg[v] && u > v) || deg[u] > deg[v]) swap(u, v);
		adj[u].push_back(v);
	}
	vector <bool> vis(n + 1, false);
	int tot = 0;
	for(int u = 1; u <= n; u ++){
		for(int v : adj[u]) vis[v] = true;
		for(int v : adj[u]){
			for(int w : adj[v]){
				if(vis[w]) tot ++;
			}
		}
		for(int v : adj[u]) vis[v] = false;
	}
	cout << tot << endl;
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
