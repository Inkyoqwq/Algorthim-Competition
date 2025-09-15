#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define maxn 500050
#define maxm 500050 
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

struct Node
{
	ll sum, tag;
	int ls, rs;
} tree[maxn << 6]; int tot;
#define sum(x) tree[x].sum
#define tag(x) tree[x].tag
#define ls(x) tree[x].ls
#define rs(x) tree[x].rs

int n, m;
int a[maxn], roots[maxn];

void build(int p = 1, int l = 1, int r = n)
{
	sum(p) = tag(p) = 0;
	if(l == r){
		sum(p) = a[l];
		return;
	}
	int mid = (l + r) >> 1;
	ls(p) = ++ tot, rs(p) = ++ tot;
	build(ls(p), l, mid);
	build(rs(p), mid + 1, r);
	sum(p) = sum(ls(p)) + sum(rs(p));
}

void update(int ul, int ur, ll k, int p, int q, int l = 1, int r = n)
{
	ls(q) = ls(p), rs(q) = rs(p), tag(q) = tag(p);
	sum(q) = sum(p) + (min(ur, r) - max(ul, l) + 1) * k;
	if(ul <= l && ur >= r){
		tag(q) += k;
		return;
	}
	int mid = (l + r) >> 1;
	if(ul <= mid){
		ls(q) = ++ tot;
		update(ul, ur, k, ls(p), ls(q), l, mid);
	}
	if(ur > mid){
		rs(q) = ++ tot;
		update(ul, ur, k, rs(p), rs(q), mid + 1, r);
	}
}

ll query(int ql, int qr, int p, int l = 1, int r = n, ll tg = 0)
{
	ll res = 0;
	if(ql <= l && qr >= r){
		return sum(p) + (r - l + 1) * tg;
	}
	int mid = (l + r) >> 1;
	if(ql <= mid) res += query(ql, qr, ls(p), l, mid, tg + tag(p));
	if(qr > mid) res += query(ql, qr, rs(p), mid + 1, r, tg + tag(p));
	return res;
}

void solve()
{
	cin >> n >> m;
	for(int i = 1; i <= n; i ++) cin >> a[i];
	roots[0] = ++ tot;
	build();
	for(int i = 1; i <= m; i ++){
		int op; cin >> op;
		if(op == 1){
			int l, r; ll k; cin >> l >> r >> k;
			roots[i] = ++ tot;
			update(l, r, k, roots[i - 1], roots[i]);
		}
		else{
			int l, r; cin >> l >> r;
			roots[i] = roots[i - 1];
			cout << query(l, r, roots[i]) << endl;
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
  标记永久化
  
 */
