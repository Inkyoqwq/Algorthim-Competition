#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define maxn 1050
#define maxm 5050 
#define endl '\n'
#define ll long long
using namespace std;

/*
int n, m;
int v[maxn], w[maxn], dp[maxn][maxm];

int main()
{
	ios::sync_with_stdio(false);
	cin.tie(0); cout.tie(0);
	
	cin >> n >> m;
	for(int i = 1; i <= n; i ++) cin >> v[i] >> w[i];
	for(int i = 1; i <= n; i ++)
		for(int j = 0; j <= m; j ++)
		{
			dp[i][j] = dp[i - 1][j];
			if(j >= v[i]) dp[i][j] = max(dp[i][j], dp[i - 1][j - v[i]] + w[i]);
		}
			
	cout << dp[n][m];
	return 0;
}
*/

//-- 朴素版本 --

int n, m;
int v[maxn], w[maxn], dp[maxm];

int main()
{
	ios::sync_with_stdio(false);
	cin.tie(0); cout.tie(0);
	
	cin >> n >> m;
	for(int i = 1; i <= n; i ++) cin >> v[i] >> w[i];
	for(int i = 1; i <= n; i ++)
		for(int j = m; j >= v[i]; j --) //注意是反向枚举，使每个物品只被选 1 次 
			dp[j] = max(dp[j], dp[j - v[i]] + w[i]);
	cout << dp[m];
	return 0;
}

//-- 滚动数组优化 --

