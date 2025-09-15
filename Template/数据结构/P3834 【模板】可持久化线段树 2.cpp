#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define maxn 200050
#define maxm 500050 
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

int n, m;

int a[maxn], c[maxn];
unordered_map <int, int> mp; int cnt;
int fmp[maxn];

int roots[maxn];

struct Node
{
	int sum;
	int ls, rs;
} tree[maxn << 6]; int tot;
#define sum(p) tree[p].sum
#define ls(p) tree[p].ls
#define rs(p) tree[p].rs

void push_up(int p)
{
	sum(p) = sum(ls(p)) + sum(rs(p));
}

void build(int p = 1, int l = 1, int r = n)
{
	sum(p) = 0;
	if(l == r) return;
	int mid = (l + r) >> 1;
	ls(p) = ++ tot, rs(p) = ++ tot;
	build(ls(p), l, mid);
	build(rs(p), mid + 1, r);
}

void update(int x, int p, int q, int k, int l = 1, int r = n)
{
	if(l == x && r == x){
		sum(q) = sum(p) + k;
		return;
	}
	int mid = (l + r) >> 1;
	ls(q) = ls(p), rs(q) = rs(p);
	if(x <= mid){
		ls(q) = ++ tot;
		update(x, ls(p), ls(q), k, l, mid);
	}
	else{
		rs(q) = ++ tot;
		update(x, rs(p), rs(q), k, mid + 1, r);
	}
	push_up(q);
}

int query(int x, int p, int q, int l = 1, int r = n)
{
	if(l == r){
		return fmp[l];
	}
	int mid = (l + r) >> 1;
	if(sum(ls(q)) - sum(ls(p)) >= x) return query(x, ls(p), ls(q), l, mid);
	else return query(x - (sum(ls(q)) - sum(ls(p))), rs(p), rs(q), mid + 1, r);
}

void solve()
{
	cin >> n >> m;
	for(int i = 1; i <= n; i ++) cin >> a[i];
	memcpy(c, a, sizeof(a));
	sort(c + 1, c + 1 + n);
	for(int i = 1; i <= n; i ++){
		if(!mp[c[i]]) mp[c[i]] = ++ cnt;
		fmp[cnt] = c[i];
	}
	roots[0] = 1; ++ tot;
	build();
	for(int i = 1; i <= n; i ++){
		roots[i] = ++ tot;
		update(mp[a[i]], roots[i - 1], roots[i], 1);
	}
	
	for(int i = 1; i <= m; i ++){
		int l, r, k; cin >> l >> r >> k;
		cout << query(k, roots[l - 1], roots[r]) << endl;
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
