#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define maxn 1000050
#define maxm 500050 
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

struct Node
{
	int sum;
	int ls, rs;
} tree[maxn << 6]; int tot;
#define ls(x) tree[x].ls
#define rs(x) tree[x].rs
#define sum(x) tree[x].sum

int a[maxn], roots[maxn];

void push_up(int p)
{
	sum(p) = sum(ls(p)) + sum(rs(p));
}

void build(int p, int l, int r)
{
	if(l == r){
		sum(p) = a[l];
		return;
	}
	int mid = (l + r) >> 1;
	ls(p) = ++ tot, rs(p) = ++ tot;
	build(ls(p), l, mid);
	build(rs(p), mid + 1, r);
	push_up(p);
}

void update(int x, int p, int q, int l, int r, int k)
{
	if(l == x && r == x){
		sum(q) = k;
		return;
	}
	int mid = (l + r) >> 1;
	ls(q) = ls(p), rs(q) = rs(p);
	if(x <= mid){
		ls(q) = ++ tot;
		update(x, ls(p), ls(q), l, mid, k);
	}
	else{
		rs(q) = ++ tot;
		update(x, rs(p), rs(q), mid + 1, r, k);
	}
	push_up(q);
}

int query(int x, int p, int l, int r)
{
	if(l == x && r == x){
		return sum(p);
	}
	int mid = (l + r) >> 1;
	if(x <= mid) return query(x, ls(p), l, mid);
	else return query(x, rs(p), mid + 1, r);
}

void solve()
{
	int n, m; cin >> n >> m;
	for(int i = 1; i <= n; i ++) cin >> a[i];
	roots[0] = 1; ++ tot;
	build(1, 1, n);
	for(int i = 1; i <= m; i ++){
		int v, op; cin >> v >> op;
		if(op == 1){
			int pos, k; cin >> pos >> k;
			roots[i] = ++ tot;
			update(pos, roots[v], roots[i], 1, n, k);
		}
		else{
			int pos; cin >> pos;
			roots[i] = roots[v];
			cout << query(pos, roots[v], 1, n) << endl;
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
