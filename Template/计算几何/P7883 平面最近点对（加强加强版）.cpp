#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define llinf 0x3f3f3f3f3f3f3f3f
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

constexpr int mod = 998244353, N = 4e5 + 5, M = 2e5 + 5;

int n;
array <ll, 2> p[N], q[N];

ll squa(ll x) {return x * x;}

ll dist(array <ll, 2> A, array <ll, 2> B)
{
	return squa(A[0] - B[0]) + squa(A[1] - B[1]);
}

ll dfs(int l, int r)
{
	if(l == r) return llinf;
	ll d = llinf;
	int mid = l + r >> 1;
	array <ll, 2> pmid = p[mid];
	d = min(dfs(l, mid), dfs(mid + 1, r));
	vector <array <ll, 2> > t;
	int pl = l, pr = mid + 1;
	for(int i = l; i <= r; i++){
		if(pl > mid) q[i] = p[pr++];
		else if(pr > r) q[i] = p[pl++];
		else if(p[pl][1] < p[pr][1]) q[i] = p[pl++];
		else if(p[pl][1] >= p[pr][1]) q[i] = p[pr++];
	}
	for(int i = l; i <= r; i++) p[i] = q[i];
	
	for(int i = l; i <= r; i++){
		if(squa(pmid[0] - p[i][0]) < d) t.push_back(p[i]);
	}
	
	for(int i = 0; i < t.size(); i++){
		for(int j = i + 1; j < t.size() && squa(t[j][1] - t[i][1]) < d; j ++){
			d = min(d, dist(t[i], t[j]));
		}
	}
	return d;
}

void solve()
{
	cin >> n;
	for(int i = 1; i <= n; i++) cin >> p[i][0] >> p[i][1];
	sort(p + 1, p + 1 + n);
	cout << dfs(1, n) << endl;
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
