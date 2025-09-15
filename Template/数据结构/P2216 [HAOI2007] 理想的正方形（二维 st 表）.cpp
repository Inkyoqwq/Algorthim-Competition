#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

int lg[105];
int dpmx[1050][1050][8], dpmn[1050][1050][8], mat[1050][1050];

void solve()
{
	int a, b, n; cin >> a >> b >> n;
	for(int i = 2; i <= n; i ++) lg[i] = lg[i >> 1] + 1;
	
	for(int i = 0; i < a; i ++){
		for(int j = 0; j < b; j ++)
			cin >> mat[i][j], dpmx[i][j][0] = dpmn[i][j][0] = mat[i][j];
	}
	
	for(int k = 1; k <= lg[n]; k ++){
		for(int i = 0; i + (1 << k) - 1 < a; i ++){
			for(int j = 0; j + (1 << k) - 1 < b; j ++){
				dpmx[i][j][k] = max({dpmx[i][j][k - 1], dpmx[i + (1 << k - 1)][j][k - 1], dpmx[i][j + (1 << k - 1)][k - 1], dpmx[i + (1 << k - 1)][j + (1 << k - 1)][k - 1]});
				dpmn[i][j][k] = min({dpmn[i][j][k - 1], dpmn[i + (1 << k - 1)][j][k - 1], dpmn[i][j + (1 << k - 1)][k - 1], dpmn[i + (1 << k - 1)][j + (1 << k - 1)][k - 1]});
			}
		}
	}
	int ans = inf;
	for(int i = 0; i + n - 1 < a; i ++){
		for(int j = 0; j + n - 1 < b; j ++){
			int k = lg[n];
			int ti = i + n - (1 << k), tj = j + n - (1 << k);
			int mxn = max({dpmx[i][j][k], dpmx[ti][j][k], dpmx[i][tj][k], dpmx[ti][tj][k]});
			int mnn = min({dpmn[i][j][k], dpmn[ti][j][k], dpmn[i][tj][k], dpmn[ti][tj][k]});
			ans = min(mxn - mnn, ans);
		}
	}
	cout << ans;
}

int main()
{
	ios::sync_with_stdio(false);
	cin.tie(0); cout.tie(0);
	
	int t = 1;
	//cin >> t; 
	while(t --) solve();
	
	return 0;
}
/*
  dp[i][j][k]：左上端点为 (i, j)，大小为 2^k 方阵的 max/min 值
  dp[i][j][k] = max{dp[i][j][k - 1], dp[i + 2^(k-1)][j][k - 1], dp[i][j + 2^(k-1)][k - 1], dp[i + 2^(k-1)][j + 2^(k-1)][k - 1]}
  
  二维 st 表
 */
