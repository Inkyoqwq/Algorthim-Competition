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
	int n, m, k; cin >> n >> m >> k;
	vector <vector <array <int, 2> > > adj(n + 1);
	for(int i = 1; i <= m; i ++){
		int u, v, w; cin >> u >> v >> w;
		adj[u].push_back({v, w});
		adj[v].push_back({u, w});
	}
	vector <int> S(k + 1);
	vector <vector <int> > dp(1 << k, vector <int> (n + 1, inf));
	
	for(int i = 1; i <= k; i ++){
		cin >> S[i];
		dp[1 << (i - 1)][S[i]] = 0;
	}
	for(int i = 1; i <= n; i ++) dp[0][i] = 0;
	for(int s = 1; s < (1 << k); s ++){
		priority_queue <array <int, 2> > pq;
		for(int i = 1; i <= n; i ++){
			for(int t = s; t > 0; t = (t ? (t - 1) & s : -1)){
				dp[s][i] = min(dp[s][i], dp[t][i] + dp[s - t][i]);
			}
			if(dp[s][i] < inf) pq.push({-dp[s][i], i});
		}
		while(pq.size()){
			auto [val, u] = pq.top(); pq.pop();
			if(dp[s][u] > -val) continue;
			for(auto [v, w] : adj[u]){
				if(dp[s][v] > dp[s][u] + w){
					dp[s][v] = dp[s][u] + w;
					pq.push({-dp[s][v], v});
				}
			}
		}
	}
	int ans = inf;
	for(int i = 1; i <= n; i ++){
		ans = min(ans, dp[(1 << k) - 1][i]);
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
