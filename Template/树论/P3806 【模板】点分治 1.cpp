#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define llinf 0x3f3f3f3f3f3f3f3f
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

const int mod = 998244353, N = 2e5 + 5, M = 1e7 + 5;

int n, m;
vector <pair <int, int> > G[N];
int q[105];
int curn, ctr = -1, siz[N];
bool del[N];

void dfs(int p, int fa)
{
	int mss = 0;
	siz[p] = 1;
	for(auto [s, val] : G[p]){
		if(s == fa || del[s]) continue;
		dfs(s, p);
		if(~ctr) return;
		siz[p] += siz[s];
		mss = max(mss, siz[s]);
	}
	mss = max(curn - siz[p], mss);
	if(mss <= curn / 2){
		ctr = p;
		siz[fa] = curn - siz[p];
	}
}

int tmpl[M], ans[N];
vector <int> rc;
void dfs2(int p, int fa, int len)
{
	for(int i = 1; i <= m; i ++){
		if(len > q[i]) continue;
		ans[i] += tmpl[q[i] - len] + (len == q[i]);
	}
	if(len <= 1e7) rc.push_back(len);
	for(auto [s, val] : G[p]){
		if(s == fa || del[s]) continue;
		dfs2(s, p, len + val);
	}
}

set <int> st;
void run(int p)
{
	for(auto [s, val] : G[p]){
		if(del[s]) continue;
		dfs2(s, p, val);
		for(int e : rc){
			tmpl[e] ++;
			st.insert(e);
		}
		rc.clear();
	}
	for(int e : st) tmpl[e] = 0;
	st.clear();
	del[p] = true;
	for(auto [s, val] : G[p]){
		if(del[s]) continue;
		curn = siz[s];
		ctr = -1;
		dfs(s, 0);
		run(ctr);
	}
}

void solve()
{
	cin >> n >> m;
	for(int i = 1; i < n; i ++){
		int u, v, w; cin >> u >> v >> w;
		G[u].push_back({v, w}); G[v].push_back({u, w});
	}
	for(int i = 1; i <= m; i ++){
		cin >> q[i];
	}
	curn = n; ctr = -1;
	dfs(1, 0);
	run(ctr);
	for(int i = 1; i <= m; i ++){
		if(!ans[i]) cout << "NAY" << endl;
		else cout << "AYE" << endl;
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
//询问距离为 k 的点对
