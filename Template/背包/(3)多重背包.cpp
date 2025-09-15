#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define maxn 10050
#define maxm 100050
#define endl '\n'
#define ll long long
using namespace std;

/*
int n, m;
int v[maxn], w[maxn], q[maxn], dp[maxn][maxm];

int main()
{
	ios::sync_with_stdio(false);
	cin.tie(0); cout.tie(0);
	
	cin >> n >> m;
	for(int i = 1; i <= n; i ++) cin >> v[i] >> w[i] >> q[i];
	for(int i = 1; i <= n; i ++)
		for(int j = 0; j <= m; j ++)
			for(int k = 0; k <= q[i] && k * v[i] <= j; k ++) //本质是完全背包加个限制 
				dp[i][j] = max(dp[i][j], dp[i - 1][j - k * v[i]] + k * w[i]);
			
	cout << dp[n][m];
	return 0;
}
*/

//-- 朴素版本 --

int n, m;
ll v[maxn], w[maxn], dp[maxm];
int tot;

int main()
{
	ios::sync_with_stdio(false);
	cin.tie(0); cout.tie(0);
	
	cin >> n >> m;
	for(int i = 1; i <= n; i ++)
	{
		int vol, wor, q; cin >> wor >> vol >> q;
		for(int j = 1; j <= q; j <<= 1){
			v[++ tot] = vol * j;
			w[tot] = wor * j;
			q -= j;
		}
		if(q) v[++ tot] = vol * q, w[tot] = wor * q;
	}
	
	for(int i = 1; i <= tot; i ++)
		for(int j = m; j >= v[i]; j --)
			dp[j] = max(dp[j], dp[j - v[i]] + w[i]);
	cout << dp[m];
	return 0;
}

//-- 二进制优化 -- 


