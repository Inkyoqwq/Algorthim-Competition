#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define llinf 0x3f3f3f3f3f3f3f3f
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

constexpr int mod = 998244353, N = 2e5 + 5, M = 2e5 + 5;

int n, m;
int sum[4005][4005];
int dp[805][4005];

void Read(int &x) 
{
	x = 0; int f = 1;
	char s = getchar();
	for(; s < '0' || s > '9'; s = getchar()) f = s == '-' ? -f : f;
	for(; s >= '0' && s <= '9'; s = getchar()) x = x * 10 + s - '0';
	x *= f;
}

int calc(int x, int y)
{
	return (sum[y][y] - sum[x - 1][y] - sum[y][x - 1] + sum[x - 1][x - 1]) / 2;
}

int w(int s, int j, int i)
{
	return dp[s - 1][j] + calc(j + 1, i);
}

void dfs(int s, int l = 1, int r = n, int optl = 1, int optr = n)
{
	if(l > r) return;
	int mid = l + r >> 1, opt = 0;
	for(int i = optl; i <= min(mid, optr); i ++){
		if(w(s, opt, mid) > w(s, i, mid)) opt = i;
	}
	dp[s][mid] = w(s, opt, mid);
	dfs(s, l, mid - 1, optl, opt);
	dfs(s, mid + 1, r, opt, optr);
}

void solve()
{
	cin >> n >> m;
	for(int i = 1; i <= n; i ++){
		for(int j = 1; j <= n; j ++){
			int x; Read(x);
			sum[i][j] = sum[i][j - 1] + x;
		}
	}
	
	for(int i = 1; i <= n; i ++){
		for(int j = 1; j <= n; j ++){
			sum[i][j] += sum[i - 1][j];
		}
	}
	
	memset(dp, inf, sizeof(dp));
	dp[0][0] = 0;
	
	for(int i = 1; i <= m; i ++) dfs(i);
	cout << dp[m][n] << endl;
}

int main()
{
//	ios::sync_with_stdio(false);
//	cin.tie(0); //cout.tie(0);
	
	int t = 1;
	//cin >> t; 
	while(t --) solve();
	
	return 0;
}
/*
  dp[i][j] <- dp[i-1][k] + calc(k+1, j)
  
 */
