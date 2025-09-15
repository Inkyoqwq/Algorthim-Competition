#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define llinf 0x3f3f3f3f3f3f3f3f
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

const int mod = 998244353, N = 1e5 + 5, M = 2e5 + 5;

int n;

struct Line{
	int l, r, h;
	bool type;
	bool operator < (const Line &A){
		return h < A.h;
	}
} line[N << 1];

int X[N << 1];
int mxp = 0;

struct Node{
	int l, r, cnt;
	ll len;
} tr[N << 3];

int ls(int p) {return p << 1;}
int rs(int p) {return p << 1 | 1;}

void pushup(int p)
{
	if(tr[p].cnt) tr[p].len = X[tr[p].r + 1] - X[tr[p].l];
	else if(tr[p].l != tr[p].r) tr[p].len = tr[ls(p)].len + tr[rs(p)].len;
	else tr[p].len = 0;
}

void build(int p, int l, int r)
{
	tr[p] = {l, r, 0, 0};
	if(l == r) return;
	int mid = l + r >> 1;
	build(ls(p), l, mid);
	build(rs(p), mid + 1, r);
}

void update(int p, int l, int r, int k)
{
	if(tr[p].l >= l && tr[p].r <= r){
		tr[p].cnt += k;
		pushup(p);
		return;
	}
	int mid = tr[p].l + tr[p].r >> 1;
	if(l <= mid) update(ls(p), l, r, k);
	if(r > mid) update(rs(p), l, r, k);
	pushup(p);
}

void solve()
{
	cin >> n;
	for(int i = 1; i <= n; i ++){
		int xa, ya, xb, yb; cin >> xa >> ya >> xb >> yb;
		if(ya > yb) swap(ya, yb);
		if(xa > xb) swap(xa, xb);
		X[i + i - 1] = xa, X[i + i] = xb;
		line[i + i - 1] = {xa, xb, ya, true};
		line[i + i] = {xa, xb, yb, false};
	}
	sort(line + 1, line + n + n + 1);
	sort(X + 1, X + n + n + 1);
	
	int tot = unique(X + 1, X + n + n + 1) - X - 1;
	map <int, int> mp;
	for(int i = 1; i <= tot; i ++) mp[X[i]] = i;
	
	build(1, 1, tot - 1);
	ll ans = 0;
	for(int i = 1; i < n + n; i ++){
		update(1, mp[line[i].l], mp[line[i].r] - 1, (line[i].type ? 1 : -1));
		ans += tr[1].len * (line[i + 1].h - line[i].h);
	}
	cout << ans << endl;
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
