#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define maxn 1050
#define maxm 5050 
#define endl '\n'
#define ll long long
using namespace std;

const int mod = 1e9 + 7;
int n, m;
int v[maxn], w[maxn], dp[maxm], c[maxm];

int main()
{
	ios::sync_with_stdio(false);
	cin.tie(0); cout.tie(0);
	
	memset(dp, -inf, sizeof(dp));
	dp[0] = 0, c[0] = 1;
	
	cin >> n >> m;
	for(int i = 1; i <= n; i ++) cin >> v[i] >> w[i];
	for(int i = 1; i <= n; i ++)
		for(int j = m; j >= v[i]; j --)
		{
			int mx, cnt = 0;
			mx = max(dp[j], dp[j - v[i]] + w[i]);
			if(mx == dp[j]) cnt += c[j];
			if(mx == dp[j - v[i]] + w[i]) cnt += c[j - v[i]];
			c[j] = cnt % mod;
			dp[j] = mx;
		}
	int mxw = -inf, ans = 0;
	for(int i = 0; i <= m; i ++) mxw = max(mxw, dp[i]);
	for(int i = 0; i <= m; i ++)
		if(mxw == dp[i]) ans += c[i];
	cout << ans;
	return 0;
}

/*
与 01 背包定义不同，dp[j] 代表的是恰占了 j 容量时的最大价值
c[j] 为此状态下时的方案总数。
所以需要初始化 
*/ 
