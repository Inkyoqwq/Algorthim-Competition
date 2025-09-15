#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define maxn 1050
#define maxm 5050 
#define endl '\n'
#define ll long long
using namespace std;

int n, m;
int v[maxn], w[maxn], dp[maxn][maxm];

int main()
{
	ios::sync_with_stdio(false);
	cin.tie(0); cout.tie(0);
	
	cin >> n >> m;
	for(int i = 1; i <= n; i ++) cin >> v[i] >> w[i];
	for(int i = n; i >= 1; i --)
		for(int j = 0; j <= m; j ++)
		{
			dp[i][j] = dp[i + 1][j];
			if(j >= v[i]) dp[i][j] = max(dp[i][j], dp[i + 1][j - v[i]] + w[i]);
		}
	int tmpv = m;
	for(int i = 1; i <= n; i ++)
		if(dp[i][tmpv] == dp[i + 1][tmpv - v[i]] + w[i])
		{
			cout << i << ' ';
			tmpv -= v[i];
		}
	return 0;
}
/*
由于要输出字典序最小的方案，我们应使选取的物品尽可能靠前。
因此在枚举时，物品应从大到小枚举，编号小的物品放在最后更新
*/
