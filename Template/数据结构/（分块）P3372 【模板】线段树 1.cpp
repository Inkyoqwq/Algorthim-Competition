#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define maxn 100050
#define maxm 500050 
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

int n, m;
ll a[maxn];
int st[405], ed[405], siz[405], bel[maxn];
ll sum[405], tag[405];

void init()
{
	int sq = sqrt(n);
	for(int i = 1; i <= sq; i ++){
		st[i] = ed[i - 1] + 1;
		ed[i] = st[i] + sq - 1;
	}
	ed[sq] = n;
	for(int i = 1; i <= sq; i ++){
		for(int j = st[i]; j <= ed[i]; j ++){
			bel[j] = i;
			sum[i] += a[j];
		}
		siz[i] = ed[i] - st[i] + 1;
	}
}

void update(int l, int r, int k)
{
	if(bel[l] == bel[r]){
		for(int i = l; i <= r; i ++){
			a[i] += k;
			sum[bel[i]] += k;
		}
	}
	else{
		for(int i = l; i <= ed[bel[l]]; i ++){
			a[i] += k;
			sum[bel[i]] += k;
		}
		for(int i = st[bel[r]]; i <= r; i ++){
			a[i] += k;
			sum[bel[i]] += k;
		}
		for(int i = bel[l] + 1; i < bel[r]; i ++){
			tag[i] += k;
		}
	}
}

ll query(int l, int r)
{
	ll res = 0;
	if(bel[l] == bel[r]){
		for(int i = l; i <= r; i ++){
			res += a[i] + tag[bel[i]];
		}
	}
	else{
		for(int i = l; i <= ed[bel[l]]; i ++){
			res += a[i] + tag[bel[i]];
		}
		for(int i = st[bel[r]]; i <= r; i ++){
			res += a[i] + tag[bel[i]];
		}
		for(int i = bel[l] + 1; i < bel[r]; i ++){
			res += sum[i] + tag[i] * siz[i];
		}
	}
	return res;
}

void solve()
{
	cin >> n >> m;
	for(int i = 1; i <= n; i ++) cin >> a[i];
	init();
	for(int i = 1; i <= m; i ++){
		int op; cin >> op;
		if(op == 1){
			int l, r, k; cin >> l >> r >> k;
			update(l, r, k);
		}
		else{
			int l, r; cin >> l >> r;
			cout << query(l, r) << endl;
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
