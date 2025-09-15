#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define llinf 0x3f3f3f3f3f3f3f3f
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

constexpr int mod = 998244353, N = 2e5 + 5, M = 2e5 + 5;

void solve()
{
	int n, m; cin >> n >> m;
	vector <vector <array <int, 2> > > adj(n + 1);
	for(int i = 1; i <= m; i ++){
		int u, v, w; cin >> u >> v >> w;
		adj[u].push_back({v, w}); adj[v].push_back({u, w});
	}
	
	vector <bool> vis(n + 1, false);
	priority_queue <array <int, 2> > pq;
	pq.push({0, 1});
	ll ans = 0;
	while(pq.size()){
		auto [val, u] = pq.top(); pq.pop();
		if(vis[u]) continue;
		vis[u] = true;
		ans += -val;
		for(auto [v, w] : adj[u]){
			if(!vis[v]) pq.push({-w, v});
		}
	}
	for(int i = 1; i <= n; i ++){
		if(!vis[i]){
			cout << "orz" << endl;
			return;
		}
	}
	cout << ans << endl;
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
