#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define maxn 150050
#define maxm 1000050 
#define maxq 150050
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

int n, m;
int sq;
struct Query
{
	int l, r, t, id;
	bool operator < (const Query &A){
		if(l / sq != A.l / sq) return l < A.l;
		if(r / sq != A.r / sq) return r < A.r;
		return t < A.t;
	}
} q[maxq];

struct fix
{
	int p, x;
} f[maxq];

int cntq, cntf;
int a[maxn], cnt[maxm], cur, ans[maxq];

void _add(int p)
{
	if(cnt[p] == 0) cur ++;
	cnt[p] ++;
}

void _del(int p)
{
	cnt[p] --;
	if(cnt[p] == 0) cur --;
}

void solve()
{
	int n, m; cin >> n >> m;
	sq = pow(n, 2.0 / 3.0);
	for(int i = 1; i <= n; i ++) cin >> a[i];
	for(int i = 1; i <= m; i ++){
		char op; cin >> op;
		if(op == 'Q'){
			cin >> q[++ cntq].l >> q[cntq].r;
			q[cntq].id = cntq, q[cntq].t = cntf;
		}
		else{
			cin >> f[++ cntf].p >> f[cntf].x;
		}
	}
	sort(q + 1, q + cntq + 1);
	int l = 1, r = 0, lst = 0;
	for(int i = 1; i <= cntq; i ++){
		while(l > q[i].l) _add(a[-- l]);
		while(r < q[i].r) _add(a[++ r]);
		while(l < q[i].l) _del(a[l ++]);
		while(r > q[i].r) _del(a[r --]);
		while(lst < q[i].t){
			++ lst;
			if(f[lst].p >= l && f[lst].p <= r){
				_add(f[lst].x);
				_del(a[f[lst].p]);
			}
			swap(f[lst].x, a[f[lst].p]);
		}
		while(lst > q[i].t){
			if(f[lst].p >= l && f[lst].p <= r){
				_add(f[lst].x);
				_del(a[f[lst].p]);
			}
			swap(f[lst].x, a[f[lst].p]);
			-- lst;
		}
		ans[q[i].id] = cur;
	}
	for(int i = 1; i <= cntq; i ++){
		cout << ans[i] << endl;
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
