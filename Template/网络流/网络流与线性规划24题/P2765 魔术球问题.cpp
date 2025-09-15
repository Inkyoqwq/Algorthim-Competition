#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define llinf 0x3f3f3f3f3f3f3f3f
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

const int mod = 998244353, N = 1e4 + 5, M = 7e4 + 5, eps = 5000;

int head[N], nxt[M], to[M], val[M], cnt = 1;

void add_edge(int u, int v, int w)
{
	nxt[++ cnt] = head[u];
	head[u] = cnt;
	to[cnt] = v;
	val[cnt] = w;
}

int n, s, t;
int cur[N], lv[N], nxtp[N];

int bfs()
{
	memset(lv, -1, sizeof(lv));
	memcpy(cur, head, sizeof(head));
	queue <int> q;
	q.push(s); lv[s] = 0;
	while(q.size()){
		int u = q.front(); q.pop();
		for(int i = head[u]; i; i = nxt[i]){
			int v = to[i], w = val[i];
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
	int rmn = flow;
	for(int i = cur[u]; i; i = nxt[i]){
		cur[u] = i;
		int v = to[i], w = val[i];
		if(w > 0 && lv[v] == lv[u] + 1){
			int c = dfs(v, min(rmn, w));
			rmn -= c;
			val[i] -= c;
			val[i ^ 1] += c;
			if(c) nxtp[u] = v - eps; //增广成功则记录路径
		}
	}
	return flow - rmn;
}

int dinic()
{
	int mxflow = 0;
	while(bfs()){
		mxflow += dfs();
	}
	return mxflow;
}

void solve()
{
	cin >> n;
	int cur = 1, sum = 0;
	s = eps + eps + 1, t = eps + eps + 2;
	while(true){
		for(int i = 2; ; i ++){
			int d = i * i - cur;
			if(d >= cur) break;
			if(d <= 0) continue;
			add_edge(d, cur + eps, 1); add_edge(cur + eps, d, 0);
		}
		add_edge(s, cur, 1); add_edge(cur, s, 0);
		add_edge(cur + eps, t, 1); add_edge(t, cur + eps, 0);
		sum += dinic();
		if(cur - sum > n) break;
		++ cur;
	}
	cout << cur - 1 << endl;
	for(int i = head[t]; i; i = nxt[i]){
		if(!val[i]){
			int p = to[i] - eps;
			if(p == cur) continue;
			while(p){
				cout << p << ' ';
				p = nxtp[p];
			}
			cout << endl;
		}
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
/*
  1: 3 8 15 24 35 48 63
  2: 7 14 23
  3: 6 13 22
  4: 5 12 21
  ...
 */
