#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define llinf 0x3f3f3f3f3f3f3f3f
#define endl '\n'
#define ll long long
using namespace std;

constexpr int mod = 998244353, N = 2e5 + 5, M = 2e5 + 5;

class EdgeBCC {
private:
	struct Edge {
		int to, id;
	};
	int n, eid;
	vector <vector <Edge> > G;
	vector <int> dfn, low;
	int tim;
	stack <int> st;
	
	void tarjan(int u, int pid){
		dfn[u] = low[u] = ++ tim;
		st.push(u);
		for (auto [v, id] : G[u]){
			if(!dfn[v]){
				tarjan(v, id);
				low[u] = min(low[u], low[v]);
			}
			else if(id != pid){
				low[u] = min(low[u], dfn[v]);
			}
		}
		if(low[u] == dfn[u]){
			++ cnt;
			while (true){
				int v = st.top(); st.pop();
				comp[v] = cnt;
				if (v == u) break;
			}
		}
	}
	
public:
	int cnt;
	vector <int> comp;
	vector <vector <int> > comps;
	vector <vector <int> > tree;
	
	EdgeBCC(int n) : n(n){
		G.assign(n + 1, {});
		dfn.assign(n + 1, 0);
		low.assign(n + 1, 0);
		comp.assign(n + 1, 0);
		tim = 0;
		cnt = 0;
		eid = 0;
	}
	
	void addEdge(int u, int v){
		eid ++;
		G[u].push_back({v, eid});
		G[v].push_back({u, eid});
	}
	
	void build() {
		for(int i = 1; i <= n; i++){
			if(!dfn[i]) tarjan(i, -1);
		}
		tree.assign(cnt + 1, {});
		comps.assign(cnt + 1, {});
		for(int u = 1; u <= n; u++){
			comps[comp[u]].push_back(u);
			for(auto [v, id] : G[u]){
				if(comp[u] != comp[v]){
					tree[comp[u]].push_back(comp[v]);
				}
			}
		}
	}
};

void solve()
{
	int n, m; cin >> n >> m;
	EdgeBCC bcc(n);
	for(int i = 1; i <= m; i ++){
		int u, v; cin >> u >> v;
		bcc.addEdge(u, v);
	}
	bcc.build();
	
	cout << bcc.cnt << endl;
	for(int i = 1; i <= bcc.cnt; i ++){
		cout << bcc.comps[i].size() << ' ';
		for(int e : bcc.comps[i]) cout << e << ' ';
		cout << endl;
	}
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
