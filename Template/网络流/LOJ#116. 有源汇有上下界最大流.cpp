#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define llinf 0x3f3f3f3f3f3f3f3f
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

const int mod = 998244353, N = 3e2 + 5, M = 1e5 + 5;

int n, m, s, t;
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

int dinic()
{
	int mxflow = 0;
	while(bfs()){
		mxflow += dfs();
	}
	return mxflow;
}

int in[N], out[N];

void solve()
{
	int s1, t1;
	cin >> n >> m >> s1 >> t1;
	for(int i = 1; i <= m; i ++){
		int u, v, lb, ub; cin >> u >> v >> lb >> ub;
		add_edge(u, v, ub - lb); //作差网络
		in[v] += lb, out[u] += lb;
	}
	add_edge(t1, s1, inf);
	s = n + 1, t = n + 2;
	for(int i = 1; i <= n; i ++){
		if(in[i] > out[i]){
			add_edge(s, i, in[i] - out[i]);
		}
		else if(in[i] < out[i]){
			add_edge(i, t, out[i] - in[i]);
		}
	}
	dinic(); //跑一遍可行流
	for(int i = head[s]; i; i = edges[i].nxt){
		if(edges[i].val){
			cout << "please go home to sleep" << endl;
			return;
		}
	}
	s = s1, t = t1;
	int flow = 0;
	for(int i = head[t]; i; i = edges[i].nxt){
		if(edges[i].to == s){ //可行流，即 t->s 附加边的流量
			flow = edges[i ^ 1].val;
			edges[i ^ 1].val = 0; //删去附加边
		}
	}
	cout << flow + dinic() << endl; //榨干残余流量得到最大流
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
