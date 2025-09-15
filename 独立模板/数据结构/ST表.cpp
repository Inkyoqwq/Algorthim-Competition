/**
 * Author: Inkyo
 * Title: Sparse_Table
 * Date: 2024/3/11
 * 
 * Note:
 * 
 */

#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define llinf 0x3f3f3f3f3f3f3f3f
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

const int mod = 998244353, N = 2e5 + 5, M = 2e5 + 5;

class Sparse_Table
{
private:
	vector <ll> lg;
	vector <vector <ll> > f;
	ll merge(ll a, ll b){
		return max(a, b);
	}
public:
	Sparse_Table (){};
	Sparse_Table (int n, vector <ll> a){
		build(n, a);
	}
	void build(int n, vector <ll> a){
		lg.resize(n + 1);
		lg[1] = 0;
		for(int i = 2; i <= n; i ++) lg[i] = lg[i >> 1] + 1;
		f.resize(n + 1);
		for(int i = 1; i <= n; i ++) f[i].resize(lg[n] + 1);
		for(int i = 1; i <= n; i ++) f[i][0] = a[i];
		for(int j = 1; j <= lg[n]; j ++)
			for(int i = 1; i <= n - (1 << j) + 1; i ++)
				f[i][j] = merge(f[i][j - 1], f[i + (1 << (j - 1))][j - 1]);
	}
	ll query(int l, int r){
		int k = lg[r - l + 1];
		return merge(f[l][k], f[r - (1 << k) + 1][k]);
	}
};

void solve()
{
	int n, m; cin >> n >> m;
	vector <ll> a(n + 1);
	for(int i = 1; i <= n; i ++) cin >> a[i];
	Sparse_Table stb(n, a);
	for(int i = 1; i <= m; i ++){
		int l, r; cin >> l >> r;
		cout << stb.query(l, r) << endl;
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
