#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define llinf 0x3f3f3f3f3f3f3f3f
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

const int mod = 998244353, N = 5e3 + 5, M = 1e5 + 5;

struct Edge
{
	int to, val, cst, nxt;
} edges[M]; int head[N], cnt = 1;

void add(int u, int v, int w, int c)
{
	edges[++ cnt] = {v, w, c, head[u]};
	head[u] = cnt;
}

void add_edge(int u, int v, int w, int c)
{
	add(u, v, w, c); 
	add(v, u, 0, -c);
}

int n, m, s, t;
int flow[N], lst[N], dis[N];
bool vis[N];

bool spfa()
{
	memset(vis, false, sizeof(vis));
	memset(dis, inf, sizeof(dis));
	memset(lst, -1, sizeof(lst));
	queue <int> q;
	q.push(s); flow[s] = inf, dis[s] = 0;
	while(q.size()){
		int u = q.front(); q.pop();
		vis[u] = false;
		for(int i = head[u]; i; i = edges[i].nxt){
			int v = edges[i].to, w = edges[i].val, c = edges[i].cst;
			if(w > 0 && dis[v] > dis[u] + c){
				lst[v] = i;
				flow[v] = min(w, flow[u]);
				dis[v] = dis[u] + c;
				if(!vis[v]){
					q.push(v);
					vis[v] = true;
				}
			}
		}
	}
	return lst[t] != -1;
}

pair <ll, ll> Edmond_Karp()
{
	ll mxflow = 0, mncost = 0;
	while(spfa()){
		mxflow += flow[t];
		mncost += flow[t] * dis[t];
		for(int i = t; i != s; i = edges[lst[i] ^ 1].to){
			edges[lst[i]].val -= flow[t];
			edges[lst[i] ^ 1].val += flow[t];
		}
	}
	return {mxflow, mncost};
}

void solve()
{
	cin >> n >> m >> s >> t;
	for(int i = 1; i <= m; i ++){
		int u, v, w, c; cin >> u >> v >> w >> c;
		add_edge(u, v, w, c);
	}
	auto [mxflow, mncost] = Edmond_Karp();
	cout << mxflow << ' ' << mncost;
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
