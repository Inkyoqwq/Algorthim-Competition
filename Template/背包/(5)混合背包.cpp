#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define maxn 1050
#define maxm 5050 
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
	for(int i = 1; i <= n; i ++) 
	{
		int tmpq;
		cin >> v[i] >> w[i] >> tmpq;
		if(tmpq == -1) q[i] = 1;
		else if(tmpq == 0) q[i] = m / v[i];
		else q[i] = tmpq;
	}
	for(int i = 1; i <= n; i ++)
		for(int j = 0; j <= m; j ++)
			for(int k = 0; k <= q[i] && k * v[i] <= j; k ++) 
				dp[i][j] = max(dp[i][j], dp[i - 1][j - k * v[i]] + k * w[i]);
			
	cout << dp[n][m];
	return 0;
}
*/

//-- 朴素版本 --


int n, m;
int v[maxn], w[maxn], dp[maxm], tot;

int main()
{
	ios::sync_with_stdio(false);
	cin.tie(0); cout.tie(0);
	
	cin >> n >> m;
	for(int i = 1; i <= n; i ++)
	{
		int vol, wor, tmpq, q; cin >> vol >> wor >> tmpq;
		if(tmpq == -1) q = 1;
		else if(tmpq == 0) q = m / vol;
		else q = tmpq;
		//混合背包，就是多重背包特殊处理... 
		for(int k = 15; k >= 0 && q; k --) //运用倍增思想 
			if((1 << k) <= q) 
			{
				q -= (1 << k);
				v[++ tot] = (1 << k) * vol;
				w[tot] = (1 << k) * wor;
//				cout << v[tot] << ' ' << w[tot] << endl;
			}
	}
	
	for(int i = 1; i <= tot; i ++)
		for(int j = m; j >= v[i]; j --)
			dp[j] = max(dp[j], dp[j - v[i]] + w[i]);
	cout << dp[m];
	return 0;
}


//-- 二进制优化 -- 


