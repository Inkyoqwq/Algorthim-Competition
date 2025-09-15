#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define llinf 0x3f3f3f3f3f3f3f3f
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

constexpr int mod = 998244353, N = 2e5 + 5, M = 2e5 + 5;

ll w(int j, int i)
{
	ll ret = 0;
	
	return ret;
}

void solve()
{
	int n; cin >> n;
	vector <int> opt(n + 1);
	vector <ll> dp(n + 1);
	
	deque <array <int, 3> > dq; //[opt, l, r]
	dq.push_back({0, 1, n});
	for(int i = 1; i <= n; i ++){
		while(dq.front()[2] < i) dq.pop_front();
		dq.front()[1] = i;
		opt[i] = dq.front()[0], dp[i] = w(opt[i], i);
		while(dq.size() && w(dq.back()[0], dq.back()[1]) >= w(i, dq.back()[1])) dq.pop_back();
		if(!dq.size()) dq.push_back({i, i + 1, n});
		else if(w(dq.back()[0], dq.back()[2]) < w(i, dq.back()[2])){
			if(dq.back()[2] < n){
				dq.push_back({i, dq.back()[2] + 1, n});
			}
		}
		else{
			auto [j, lo, hi] = dq.back();
			int mid, x = -1;
			while(lo <= hi){
				mid = lo + hi >> 1;
				if(w(j, mid) >= w(i, mid)) x = mid, hi = mid - 1;
				else lo = mid + 1;
			}
			if(x == -1) continue;
			dq.back()[2] = x - 1;
			dq.push_back({i, x, n});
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
