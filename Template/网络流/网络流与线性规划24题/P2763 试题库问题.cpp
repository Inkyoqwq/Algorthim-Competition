#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define llinf 0x3f3f3f3f3f3f3f3f
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

const int mod = 998244353, N = 2e3 + 5, M = 1e5 + 5;

int s, t;
struct Edge
{
	int to, val, nxt;
} edges[M]; int head[N], cnt = 1;

void add(int u, int v, int w)
{
	edges[++ cnt] = {v, w, head[u]};
	head[u] = cnt;
}

void add_edge(int u, int v, int w)
{
	add(u, v, w); 
	add(v, u, 0);
}
int cur[N], lv[N];

bool bfs()
{
	memset(lv, -1, sizeof(lv));
	memcpy(cur, head, sizeof(head));
	queue <int> q;
	q.push(s);
	lv[s] = 0;
	while(q.size()){
		int u = q.front(); q.pop();
		for(int i = head[u]; i; i = edges[i].nxt){
			int v = edges[i].to, w = edges[i].val;
			if(w > 0 && lv[v] == -1){
				q.push(v);
				lv[v] = lv[u] + 1;
			}
		}
	}
	return lv[t] != -1;
}

int dfs(int u = s, int flow = inf)
{
	if(u == t) return flow;
	int rmn = flow; //remain：当前流量余量
	for(int i = cur[u]; i && rmn; i = edges[i].nxt){
		cur[u] = i;
		int v = edges[i].to, w = edges[i].val;
		if(w > 0 && lv[v] == lv[u] + 1){
			int c = dfs(v, min(rmn, w));
			rmn -= c;
			edges[i].val -= c;
			edges[i ^ 1].val += c;
		}
	}
	return flow - rmn; //返回传递出去的量
}

ll dinic()
{
	ll mxflow = 0;
	while(bfs()){
		mxflow += dfs();
	}
	return mxflow;
}

void solve()
{
	int k, n; cin >> k >> n;
	s = k + n + 1, t = s + 1;
	int sum = 0;
	for(int i = 1; i <= k; i ++){
		int x; cin >> x;
		sum += x;
		add_edge(n + i, t, x);
	}
	for(int i = 1; i <= n; i ++){
		int p; cin >> p;
		for(int j = 1; j <= p; j ++){
			int pi; cin >> pi;
			add_edge(i, n + pi, 1);
		}
	}
	for(int i = 1; i <= n; i ++){
		add_edge(s, i, 1);
	}
	if(dinic() != sum) {cout << "No Solution!"; return;}
	for(int u = 1; u <= k; u ++){
		cout << u << ": ";
		for(int i = head[n + u]; i; i = edges[i].nxt){
			int v = edges[i].to, w = edges[i].val;
			if(v != t && w){
				cout << v << ' ';
			}
		}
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
