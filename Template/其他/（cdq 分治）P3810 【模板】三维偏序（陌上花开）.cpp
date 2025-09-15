#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define llinf 0x3f3f3f3f3f3f3f3f
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

const int mod = 998244353, N = 2e5 + 5, M = 2e5 + 5;

struct Node{
	int a, b, c, cnt, res;
	bool operator != (const Node &A) {
		if(a != A.a) return true;
		if(b != A.b) return true;
		if(c != A.c) return true;
		return false;
	}
} e[N], ue[N];

struct Fenwick{
	int n;
	vector <ll> a;
	Fenwick () {};
	Fenwick (int len){
		init(len);
	}
	void init(int len){
		n = len;
		a.resize(n + 1);
		for(int i = 1; i <= n; i ++) a[i] = 0;
	}
	int lowbit(int x) {return x & (-x);}
	void add(int x, ll k){
		for(; x <= n; x += lowbit(x)) a[x] += k;
	}
	ll qsum(int x){
		ll ret = 0;
		for(; x; x -= lowbit(x)) ret += a[x];
		return ret;
	}
} tr;

bool cmp1(Node A, Node B)
{
	if(A.a != B.a) return A.a < B.a;
	if(A.b != B.b) return A.b < B.b;
	return A.c < B.c;
}

bool cmp2(Node A, Node B)
{
	if(A.b != B.b) return A.b < B.b;
	return A.c < B.c;
}

int mp[N], ans[N];

void cdq(int l, int r)
{
	if(l == r){
		ue[l].res += ue[l].cnt - 1;
		return;
	}
	int mid = l + r >> 1;
	cdq(l, mid), cdq(mid + 1, r);
	sort(ue + l, ue + mid + 1, cmp2); sort(ue + mid + 1, ue + r + 1, cmp2);
	int i = l, j = mid + 1;
	for(; j <= r; j ++){
		while(i <= mid && ue[i].b <= ue[j].b) tr.add(ue[i].c, ue[i].cnt), i ++;
		ue[j].res += tr.qsum(ue[j].c);
	}
	for(int k = l; k < i; k ++) tr.add(ue[k].c, -ue[k].cnt);
}

void solve()
{
	int n, k; cin >> n >> k;
	
	for(int i = 1; i <= n; i ++){
		cin >> e[i].a >> e[i].b >> e[i].c;
	}
	sort(e + 1, e + n + 1, cmp1);
	int m = 0, t = 0;
	for(int i = 1; i <= n; i ++){
		++ t;
		if(e[i] != e[i + 1]){
			ue[++ m] = e[i];
			ue[m].cnt = t;
			t = 0;
		}
	}
	tr.init(k);
	cdq(1, m);
	for(int i = 1; i <= m; i ++) ans[ue[i].res] += ue[i].cnt;
	for(int i = 0; i < n; i ++) cout << ans[i] << endl;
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
