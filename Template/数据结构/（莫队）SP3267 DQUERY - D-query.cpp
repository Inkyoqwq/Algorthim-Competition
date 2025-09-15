#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define maxn 300050
#define maxm 1000050
#define maxq 200050
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

int n, m;
int sq;
int a[maxn];

struct Query
{
	int l, r, id;
	bool operator < (const Query &A){
		if(l / sq != A.l / sq) return l < A.l;
		if(l / sq & 1) return r < A.r;
		return r > A.r;
	}
} q[maxq];

int cnt[maxm], ans[maxq], cur, l = 1, r = 0;

void add(int p)
{
	if(cnt[a[p]] == 0) cur ++;
	cnt[a[p]] ++;
}

void del(int p)
{
	cnt[a[p]] --;
	if(cnt[a[p]] == 0) cur --;
}

void solve()
{
	cin >> n;
	sq = sqrt(n);
	for(int i = 1; i <= n; i ++) cin >> a[i];
	cin >> m;
	for(int i = 1; i <= m; i ++){
		cin >> q[i].l >> q[i].r;
		q[i].id = i;
	}
	sort(q + 1, q + 1 + m);
	for(int i = 1; i <= m; i ++){
		while(l > q[i].l) add(-- l);
		while(r < q[i].r) add(++ r);
		while(l < q[i].l) del(l ++);
		while(r > q[i].r) del(r --);
		ans[q[i].id] = cur;
	}
	for(int i = 1; i <= m; i ++){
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
