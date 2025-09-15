#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define llinf 0x3f3f3f3f3f3f3f3f
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

const int mod = 998244353, N = 2e5 + 5, M = 2e5 + 5;

vi adj[N];
int dfn[N], low[N], dfc, kn;
bool vis[N];
stack <int> stk;
int root;
vi col[N];

void tarjan(int p)
{
	dfn[p] = low[p] = ++ dfc;
	if(p == root && !adj[p].size()) {col[++ kn].push_back(p); return;}
	stk.push(p);
	vis[p] = true;
	for(int s : adj[p]){
		if(!dfn[s]){
			tarjan(s);
			low[p] = min(low[p], low[s]);
			if(low[s] >= dfn[p]){
				kn ++;
				while(stk.size()){
					int x = stk.top(); stk.pop();
					col[kn].push_back(x);
					if(x == s) break;
				}
				col[kn].push_back(p);
			}
		}
		else low[p] = min(low[p], dfn[s]);
	}
}

void solve()
{
	int n, m; cin >> n >> m;
	for(int i = 1; i <= m; i ++){
		int u, v; cin >> u >> v;
		if(u == v) continue;
		adj[u].push_back(v), adj[v].push_back(u);
	}
	for(int i = 1; i <= n; i ++){
		if(!dfn[i]){
			root = i; tarjan(i);
		}
	}
	cout << kn << endl;
	for(int i = 1; i <= kn; i ++){
		cout << col[i].size() << ' ';
		for(int e : col[i]) cout << e << ' ';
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
