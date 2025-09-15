#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define llinf 0x3f3f3f3f3f3f3f3f
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

const int mod = 998244353, N = 2e5 + 5, M = 2e5 + 5;

int n, m, s, t, lst[N], flow[N];

int head[N], nxt[M], to[M], val[M], cnt = 1;

void add_edge(int u, int v, int w)
{
	nxt[++ cnt] = head[u];
	head[u] = cnt;
	to[cnt] = v;
	val[cnt] = w;
}

inline bool bfs()
{
	memset(lst, -1, sizeof(lst));
	queue <int> q;
	q.push(s); flow[s] = inf;
	while(q.size()){
		int u = q.front(); q.pop();
		if(u == t) break;
		for(int i = head[u]; i; i = nxt[i]){
			int v = to[i], w = val[i];
			if(w > 0 && lst[v] == -1){
				lst[v] = i;
				flow[v] = min(flow[u], w);
				q.push(v);
			}
		}
	}
	return lst[t] != -1;
}

ll Edmond_Karp()
{
	ll mxflow = 0;
	while(bfs()){
		mxflow += flow[t];
		for(int i = t; i != s; i = to[lst[i] ^ 1]){
			val[lst[i]] -= flow[t];
			val[lst[i] ^ 1] += flow[t];
		}
	}
	return mxflow;
}

void solve()
{
	cin >> n >> m >> s >> t;
	for(int i = 1; i <= m; i ++){
		int u, v, w; cin >> u >> v >> w;
		add_edge(u, v, w); add_edge(v, u, 0);
	}
	cout << Edmond_Karp();
}

int main()
{
	ios::sync_with_stdio(false);
	cin.tie(0); //cout.tie(0);
	cout << fixed << setprecision(5);
	
	int t = 1;
	//cin >> t; 
	while(t --) solve();
	
	return 0;
}
