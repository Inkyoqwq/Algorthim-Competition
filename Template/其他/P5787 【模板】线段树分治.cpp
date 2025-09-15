#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define llinf 0x3f3f3f3f3f3f3f3f
#define endl '\n'
#define ll long long
using namespace std;

constexpr int mod = 998244353, N = 1e5 + 5, M = 2e5 + 5;

class DSU {
private:
	int n;
	vector <int> fa;
	vector <int> siz;
	vector <array <int, 2> > pre;
	
public:
	DSU () {}
	DSU (int _n) {
		init(_n);
	}
	void init(int _n) {
		n = _n;
		fa.resize(n + 1);
		siz.assign(n + 1, 1);
		iota(fa.begin() + 1, fa.end(), 1);
	}
	int find(int x){
		while(x != fa[x]) x = fa[x];
		return x;
	}
	void merge(int x, int y){ //启发式合并，复杂度 O(logn)
		x = find(x), y = find(y);
		if(x == y) return;
		if(siz[x] < siz[y]) swap(x, y);
		fa[y] = x, siz[x] += siz[y];
		pre.push_back({x, y});
	}
	void roll(){ //rollback 一次
		assert(pre.size());
		auto [x, y] = pre.back(); pre.pop_back();
		fa[y] = y, siz[x] -= siz[y];
	}
	int presiz() {return pre.size();} //返回当前时间
	void roll(int sz){ //rollback 至指定时间
		assert(sz >= 0 && pre.size() >= sz);
		while(pre.size() > sz) roll();
	}
	bool same(int x, int y){
		return find(x) == find(y);
	}
};

int n, m, k;
vector <array <int, 2> > tr[N << 2];
DSU dsu;

int ls(int p) {return p << 1;}
int rs(int p) {return p << 1 | 1;}
void modify(int ml, int mr, array <int, 2> edge, int p = 1, int l = 1, int r = k)
{
	if(ml > mr) return;
	if(ml <= l && mr >= r){
		tr[p].push_back(edge);
		return;
	}
	int mid = l + r >> 1;
	if(ml <= mid) modify(ml, mr, edge, ls(p), l, mid);
	if(mr > mid) modify(ml, mr, edge, rs(p), mid + 1, r);
}

bool ans[N];
void dfs(int p = 1, int l = 1, int r = k)
{
	int cur = dsu.presiz();
	bool flag = l != r;
	for(auto [u, v] : tr[p]){
		if(dsu.same(u, v)){
			for(int i = l; i <= r; i ++) ans[i] = true;
			flag = false;
			break;
		}
		dsu.merge(u, v + n);
		dsu.merge(v, u + n);
	}
	if(flag){
		int mid = l + r >> 1;
		dfs(ls(p), l, mid);
		dfs(rs(p), mid + 1, r);
	}
	dsu.roll(cur);
}

void solve()
{
	cin >> n >> m >> k;
	dsu.init(n + n);
	for(int i = 1; i <= m; i ++){
		int u, v, l, r; cin >> u >> v >> l >> r;
		modify(l + 1, r, {u, v});
	}
	dfs();
	for(int i = 1; i <= k; i ++){
		cout << (ans[i] ? "No" : "Yes") << endl;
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
