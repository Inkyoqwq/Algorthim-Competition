#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define llinf 0x3f3f3f3f3f3f3f3f
#define endl '\n'
#define ll long long
using namespace std;

constexpr int mod = 998244353, N = 2e5 + 5, M = 2e5 + 5;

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

void solve()
{
	int n, m; cin >> n >> m;
	DSU dsu(n);
	for(int i = 1; i <= m; i ++){
		int op; cin >> op;
		if(op == 1){
			int x, y; cin >> x >> y;
			dsu.merge(x, y);
		}
		else if(op == 2){
			int x, y; cin >> x >> y;
			cout << (dsu.same(x, y) ? "Yes" : "No") << endl;
		}
		else{
			dsu.roll();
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
