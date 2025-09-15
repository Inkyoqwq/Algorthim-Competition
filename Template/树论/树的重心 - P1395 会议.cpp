#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define maxn 500050
#define maxm 500050 
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

vi edges[maxn];
void add_edge(int u, int v)
{
	edges[u].push_back(v);
}

int n;
int siz[maxn], mss[maxn], ctr = inf;
int dis[maxn];

void dfs(int p, int fa)
{
	siz[p] = 1, mss[p] = 0;
	for(int to : edges[p]){
		if(to == fa) continue;
		dfs(to, p);
		siz[p] += siz[to];
		mss[p] = max(mss[p], siz[to]);
	}
	mss[p] = max(mss[p], n - siz[p]);
	if(mss[p] <= n / 2) ctr = min(ctr, p);
}

void find_dis(int p, int fa)
{
	for(int to : edges[p]){
		if(to == fa) continue;
		dis[to] = dis[p] + 1;
		find_dis(to, p);
	}
}

void solve()
{
	cin >> n;
	for(int i = 1; i <= n - 1; i ++){
		int u, v; cin >> u >> v;
		add_edge(u, v);
		add_edge(v, u);
	}
	dfs(1, 0);
	dis[ctr] = 0;
	find_dis(ctr, 0);
	int ans = 0;
	for(int i = 1; i <= n; i ++){
		ans += dis[i];
	}
	cout << ctr << ' ' << ans;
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
