#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define llinf 0x3f3f3f3f3f3f3f3f
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

const int mod = 998244353, N = 2e5 + 5, M = 2e5 + 5;

int n, m;
ll sum[N << 2], tag[N << 2];
ll a[N];

int ls(int p) {return p << 1;}
int rs(int p) {return p << 1 | 1;}

void push_up(int p)
{
	sum[p] = sum[ls(p)] + sum[rs(p)];
}

void build(int p = 1, int l = 1, int r = n)
{
	if(l == r){
		sum[p] = a[l];
		return;
	}
	int mid = (l + r) >> 1;
	build(ls(p), l, mid);
	build(rs(p), mid + 1, r);
	push_up(p);
}

void f(int p, int l, int r, ll k)
{
	tag[p] += k;
	sum[p] += (r - l + 1) * k;
}

void push_down(int p, int l, int r)
{
	int mid = (l + r) >> 1;
	f(ls(p), l, mid, tag[p]);
	f(rs(p), mid + 1, r, tag[p]);
	tag[p] = 0;
}

void update(int ul, int ur, ll k, int p = 1, int l = 1, int r = n)
{
	if(ul <= l && ur >= r){
		f(p, l, r, k);
		return;
	}
	push_down(p, l, r);
	int mid = (l + r) >> 1;
	if(ul <= mid) update(ul, ur, k, ls(p), l, mid);
	if(ur > mid) update(ul, ur, k, rs(p), mid + 1, r);
	push_up(p);
}

int query(ll qk, int p = 1, int l = 1, int r = n)
{
	if(l == r) return l - (sum[p] > qk);
	push_down(p, l, r);
	int mid = (l + r) >> 1;
	if(qk <= sum[ls(p)]) return query(qk, ls(p), l, mid);
	else return query(qk - sum[ls(p)], rs(p), mid + 1, r);
}

void solve()
{
	cin >> n >> m;
	for(int i = 1; i <= n; i ++) cin >> a[i];
	build();
	for(int i = 1; i <= m; i ++){
		int op; cin >> op;
		if(op == 1){
			int l, r; ll k; cin >> l >> r >> k;
			update(l, r, k);
		}
		else{
			ll k; cin >> k;
			cout << query(k) << endl;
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
  5 5
  2 7 4 3 9
  2 14
  1 2 4 1
  2 14
  1 3 5 3
  2 36
  
  2 8 5 4 9
  2 8 8 7 12
  
  (2 9 13 16 25)
  (2 10 15 19 28)
  (2 10 18 25 37)
 */
