#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define llinf 0x3f3f3f3f3f3f3f3f
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

constexpr int mod = 998244353, N = 2e5 + 5, M = 2e5 + 5;

void solve()
{
	string s; cin >> s;
	int n = s.size();
	s = " " + s;
	map <char, int> lst;
	vector <ll> dp(n + 1, 0);
	dp[0] = 1;
	for(int i = 1; i <= n; i ++){
		dp[i] = dp[i - 1] * 2;
		if(lst.count(s[i])) dp[i] -= dp[lst[s[i]] - 1];
		lst[s[i]] = i;
	}
	cout << dp[n] << endl;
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
