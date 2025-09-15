#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define llinf 0x3f3f3f3f3f3f3f3f
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

const int mod = 998244353, N = 6e5 + 5, M = 2e5 + 5;

int n, m;
int root[N], ch[N * 33][2], val[N * 33], cnt;
int a[N], sum[N];

void ins(int p, int q, int k)
{
	for(int i = 28; i >= 0; i --){
		ch[p][0] = ch[q][0], ch[p][1] = ch[q][1];
		int u = (k >> i) & 1;
		ch[p][u] = ++ cnt;
		p = ch[p][u], q = ch[q][u];
		val[p] = val[q] + 1;
	}
}

int query(int p, int q, int k)
{
	int ret = 0;
	for(int i = 28; i >= 0; i --){
		int u = (k >> i) & 1;
		if(val[ch[p][!u]] - val[ch[q][!u]]) ret |= (1 << i), p = ch[p][!u], q = ch[q][!u];
		else p = ch[p][u], q = ch[q][u];
	}
	return ret;
}

void solve()
{
	cin >> n >> m;
	
	for(int i = 1; i <= n; i ++) cin >> a[i];
	for(int i = 1; i <= n; i ++){
		sum[i] = sum[i - 1] ^ a[i];
		root[i] = ++ cnt;
		ins(root[i], root[i - 1], sum[i]);
	}
	
	for(int i = 1; i <= m; i ++){
		char op; cin >> op;
		if(op == 'A'){
			int x; cin >> x;
			++ n;
			sum[n] = sum[n - 1] ^ x;
			root[n] = ++ cnt;
			ins(root[n], root[n - 1], sum[n]);
		}
		else{
			int l, r, x; cin >> l >> r >> x;
			int k = x ^ sum[n]; -- l, -- r;
			if(l == 0) cout << max(k, query(root[r], root[l], k)) << endl;
			else cout << query(root[r], root[l - 1], k) << endl;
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
