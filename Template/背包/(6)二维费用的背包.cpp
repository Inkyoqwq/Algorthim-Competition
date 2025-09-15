#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define maxn 1050
#define maxm 5050 
#define endl '\n'
#define ll long long
using namespace std;

int n, ma, mb;
int va[maxn], vb[maxn], w[maxn], dp[maxm][maxm];

int main()
{
	ios::sync_with_stdio(false);
	cin.tie(0); cout.tie(0);
	
	cin >> n >> ma >> mb;
	for(int i = 1; i <= n; i ++) cin >> va[i] >> vb[i] >> w[i];
	for(int i = 1; i <= n; i ++)
		for(int j = ma; j >= va[i]; j --)
			for(int k = mb; k >= vb[i]; k --) //不就是 01 背包再加一维吗... 
			dp[j][k] = max(dp[j][k], dp[j - va[i]][k - vb[i]] + w[i]);
	cout << dp[ma][mb];
	return 0;
}

