#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define llinf 0x3f3f3f3f3f3f3f3f
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

constexpr int mod = 998244353, N = 2e5 + 5, M = 2e5 + 5;

class Fenwick{
public:
	vector <ll> tree;
	int n;
	Fenwick (){}
	Fenwick (int x){
		init(x);
	}
	void init(int x){
		n = x;
		tree.resize(n + 1);
	}
	int lowbit(int x){
		return x & (-x);
	}
	void add(int x, ll k){
		for(; x <= n; x += lowbit(x))
			tree[x] += k;
	}
	ll qsum(int x){
		ll ans = 0;
		for(; x; x -= lowbit(x))
			ans += tree[x];
		return ans;
	}
};

void solve()
{
	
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
