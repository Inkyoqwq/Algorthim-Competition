#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define llinf 0x3f3f3f3f3f3f3f3f
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

constexpr int mod = 998244353, N = 2e5 + 5, M = 2e5 + 5;

class LCA {
public:
	int root;
	vvi adj;
	vi dep, siz, fa, hson, tp;
	LCA (){}
	LCA (int n, int root){
		init(n, root);
	}
	void init(int n, int root){
		adj.resize(n + 1); 
		dep.resize(n + 1); siz.resize(n + 1), fa.resize(n + 1), hson.resize(n + 1), tp.resize(n + 1);
		this -> root = root;
	}
	void add_edge(int u, int v){
		adj[u].push_back(v);
		adj[v].push_back(u);
	}
	void work(){
		dfs(root); dfs2(root);
	}
	void dfs(int p){
		dep[p] = dep[fa[p]] + 1, siz[p] = 1;
		int mxs = 0;
		for(int s : adj[p]){
			if(s == fa[p]) continue;
			fa[s] = p;
			dfs(s);
			siz[p] += siz[s];
			if(mxs < siz[s]){
				mxs = siz[s], hson[p] = s;
			}
		}
	}
	void dfs2(int p){
		for(int s : adj[p]){
			if(s == fa[p]) continue;
			if(s == hson[p]) tp[s] = tp[p];
			else tp[s] = s;
			dfs2(s);
		}
	}
	int lca(int a, int b){
		while(tp[a] != tp[b]){
			if(dep[tp[a]] > dep[tp[b]]) a = fa[tp[a]];
			else b = fa[tp[b]];
		}
		return (dep[a] > dep[b] ? b : a);
	}
};

void solve()
{
	int n, m, s; cin >> n >> m >> s;
	LCA t(n, s);
	for(int i = 1; i < n; i ++){
		int u, v; cin >> u >> v;
		t.add_edge(u, v);
	}
	t.work();
	for(int i = 1; i <= m; i ++){
		int a, b; cin >> a >> b;
		cout << t.lca(a, b) << endl;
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
