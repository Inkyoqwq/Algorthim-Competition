#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define llinf 0x3f3f3f3f3f3f3f3f
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

constexpr int mod = 998244353, N = 2e5 + 5, M = 2e5 + 5;

class MaxFlow {
	using i64 = int64_t;
	
	struct Edge {
		int to, rev;                   // rev 是反向边在邻接表中的下标
		i64 cap;                       // 剩余容量
		Edge(int to, int rev, i64 cap) : to(to), rev(rev), cap(cap) {}
	};
	
	int n;                             // 节点个数
	vector<vector<Edge>> G;            // 邻接表
	vector<int> level;                 // 分层图中的层数
	vector<int> cur;                   // 当前弧优化
	
	// 构建分层图
	bool bfs(int s, int t) {
		level.assign(n + 1, -1);
		queue<int> que;
		level[s] = 0;
		que.push(s);
		while (!que.empty()) {
			int v = que.front(); que.pop();
			for (auto &e : G[v]) {
				if (e.cap > 0 && level[e.to] < 0) {
					level[e.to] = level[v] + 1;
					que.push(e.to);
				}
			}
		}
		return level[t] != -1;
	}
	
	// 在分层图上增广
	i64 dfs(int v, int t, i64 upTo) {
		if (v == t) return upTo;
		for (int &i = cur[v]; i < (int)G[v].size(); ++i) {
			Edge &e = G[v][i];
			if (e.cap > 0 && level[v] < level[e.to]) {
				i64 d = dfs(e.to, t, min(upTo, e.cap));
				if (d > 0) {
					e.cap -= d;
					G[e.to][e.rev].cap += d;
					return d;
				}
			}
		}
		return 0;
	}
	
public:
	MaxFlow(int n_) : n(n_), G(n_ + 1) {}
	
	// 添加从 from 到 to 的容量为 cap 的边
	void addEdge(int from, int to, i64 cap) {
		G[from].emplace_back(to, G[to].size(), cap);
		G[to].emplace_back(from, G[from].size() - 1, 0); // 反向边初始容量为 0
	}
	
	// 求 s 到 t 的最大流
	i64 dinic(int s, int t) {
		i64 flow = 0;
		const i64 INF = 1LL << 60;
		while (bfs(s, t)) {
			cur.assign(n + 1, 0);
			i64 f;
			while ((f = dfs(s, t, INF)) > 0) {
				flow += f;
			}
		}
		return flow;
	}
};

void solve()
{
	int n, m, s, t; cin >> n >> m >> s >> t;
	
	MaxFlow MF(n);
	
	for(int i = 1; i <= m; i ++){
		int u, v, w; cin >> u >> v >> w;
		MF.addEdge(u, v, w);
	}

	cout << MF.dinic(s, t) << endl;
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
