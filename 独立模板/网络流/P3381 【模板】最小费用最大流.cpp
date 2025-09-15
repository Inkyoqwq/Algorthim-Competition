#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define llinf 0x3f3f3f3f3f3f3f3f
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

constexpr int mod = 998244353, N = 2e5 + 5, M = 2e5 + 5;

class MinCostMaxFlow {
private:
	using i64 = int64_t;
	static constexpr i64 INF = 1e18;
	
	struct Edge {
		int to, rev;
		i64 cap, cost;
		Edge(int to, int rev, i64 cap, i64 cost) : to(to), rev(rev), cap(cap), cost(cost) {}
	};
	
	int n;
	vector<vector<Edge>> G;
	vector<i64> dist;
	vector<int> cur;       // 当前弧
	vector<bool> vis;      // vis 在 bfs 和 dfs 中复用
	
	bool spfa(int s, int t) {
		dist.assign(n + 1, INF);
		queue<int> q;
		dist[s] = 0;
		q.push(s);
		vis[s] = true;
		
		while (!q.empty()) {
			int u = q.front(); q.pop();
			vis[u] = false;
			for (auto &e : G[u]) {
				if (e.cap > 0 && dist[e.to] > dist[u] + e.cost) {
					dist[e.to] = dist[u] + e.cost;
					if (!vis[e.to]) {
						q.push(e.to);
						vis[e.to] = true;
					}
				}
			}
		}
		vis.assign(n + 1, false);
		return dist[t] != INF;
	}
	
	i64 dfs(int u, int t, i64 flow) {
		if (u == t) return flow;
		vis[u] = true;
		i64 res = 0;
		for (int &i = cur[u]; i < (int)G[u].size(); i++) {
			auto &e = G[u][i];
			if (e.cap > 0 && !vis[e.to] && dist[e.to] == dist[u] + e.cost) {
				i64 f = dfs(e.to, t, min(flow - res, e.cap));
				if (f > 0) {
					e.cap -= f;
					G[e.to][e.rev].cap += f;
					res += f;
					if (res == flow) break;
				}
			}
		}
		vis[u] = false;
		return res;
	}
	
public:
	MinCostMaxFlow(int n_) : n(n_), G(n_ + 1) {}
	
	void addEdge(int from, int to, i64 cap, i64 cost) {
		G[from].emplace_back(to, G[to].size(), cap, cost);
		G[to].emplace_back(from, G[from].size() - 1, 0, -cost);
	}
	
	pair<i64, i64> dinic(int s, int t) {
		i64 maxflow = 0, mincost = 0;
		vis.assign(n + 1, false);
		while (spfa(s, t)) {
			cur.assign(n + 1, 0);
			i64 f;
			while((f = dfs(s, t, INF)) > 0){
				maxflow += f;
				mincost += f * dist[t];
			}
		}
		return {maxflow, mincost};
	}
};

void solve()
{
	int n, m, s, t; cin >> n >> m >> s >> t;
	
	MinCostMaxFlow MCMF(n);
	
	for(int i = 1; i <= m; i ++){
		int u, v, w, c; cin >> u >> v >> w >> c;
		MCMF.addEdge(u, v, w, c);
	}
	
	auto [mxflow, mncost] = MCMF.dinic(s, t);
	cout << mxflow << ' ' << mncost << endl;
	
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
