#include<bits/stdc++.h>
#define inf 1 << 30
#define llinf 1ll << 60
#define maxn 100050
#define maxm 100050 
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

int n, q, s;
int roota, rootb;
int ls[maxn << 4], rs[maxn << 4], tot;

vector <pair <int, int> > G[maxn << 4];

void add_edge(int u, int v, int w)
{
	G[u].push_back({v, w});
}

void buildin(int &p, int l = 1, int r = n)
{
	if(l == r){
		p = l;
		return;
	}
	p = ++ tot;
	int mid = (l + r) >> 1;
	buildin(ls[p], l, mid);
	buildin(rs[p], mid + 1, r);
	add_edge(ls[p], p, 0), add_edge(rs[p], p, 0);
}

void buildout(int &p, int l = 1, int r = n)
{
	if(l == r){
		p = l;
		return;
	}
	p = ++ tot;
	int mid = (l + r) >> 1;
	buildout(ls[p], l, mid);
	buildout(rs[p], mid + 1, r);
	add_edge(p, ls[p], 0), add_edge(p, rs[p], 0);
}

void init()
{
	tot = n;
	buildout(roota); buildin(rootb);
}

void modify(int u, int ql, int qr, int w, bool type, int p, int l = 1, int r = n)
{
	if(ql <= l && qr >= r){
		if(!type) add_edge(u, p, w);
		else add_edge(p, u, w);
		return;
	}
	int mid = (l + r) >> 1;
	if(ql <= mid) modify(u, ql, qr, w, type, ls[p], l, mid);
	if(qr > mid) modify(u, ql, qr, w, type, rs[p], mid + 1, r);
}

void modify2(int la, int ra, int lb, int rb, int w)
{
	int p = ++ tot;
	modify(p, la, ra, w, true, rootb);
	modify(p, lb, rb, 0, false, roota);
}

ll dis[maxn << 4];
bool vis[maxn << 4];
priority_queue <pair <ll, int> > pq;

void dij()
{
	memset(dis, -1, sizeof(dis));
	pq.push({0, s});
	dis[s] = 0;
	while(pq.size()){
		int x = pq.top().second; pq.pop();
		if(vis[x]) continue;
		vis[x] = true;
		for(auto [y, w] : G[x]){
			if(dis[y] == -1 || dis[y] > dis[x] + w){
				dis[y] = dis[x] + w;
				pq.push({-dis[y], y});
			}
		}
	}
}

void solve()
{
	cin >> n >> q >> s;
	init();
	for(int i = 1; i <= q; i ++){
		int op; cin >> op;
		if(op == 1){
			int u, v, w; cin >> u >> v >> w;
			add_edge(u, v, w);
		}
		else if(op == 4){
			int la, ra, lb, rb, w; cin >> la >> ra >> lb >> rb >> w;
			modify2(la, ra, lb, rb, w);
		}
		else{
			int u, l, r, w; cin >> u >> l >> r >> w;
			modify(u, l, r, w, (op == 2) ? false : true, (op == 2) ? roota : rootb);
		}
	}
	dij();
	for(int i = 1; i <= n; i ++){
		cout << dis[i] << ' ';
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
