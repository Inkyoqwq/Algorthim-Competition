#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define maxn 100005
#define endl '\n'
using namespace std;

int lg[maxn], f[maxn][20];
int n, m;

int main()
{
	ios::sync_with_stdio(false);
	cin.tie(0); cout.tie(0);
	
	cin >> n >> m;
	for(int i = 1; i <= n; i ++) cin >> f[i][0];
	
	for(int i = 2; i <= n; i ++) lg[i] = lg[i >> 1] + 1; //计算log2值 
	
	for(int j = 1; j <= lg[n]; j ++)
		for(int i = 1; i <= n - (1 << j) + 1; i ++)
			f[i][j] = max(f[i][j - 1], f[i + (1 << (j - 1))][j - 1]);
	
	for(int i = 1; i <= m; i ++)
	{
		int l, r; cin >> l >> r;
		int k = lg[r - l + 1];
		cout << max(f[l][k], f[r - (1 << k) + 1][k]) << endl;
	}
	
	return 0;
}

/*
ST表 (Sparse Table / 稀疏表)，适用于静态区间与可重复贡献的运算 （取最值，&，| 等）
本质是区间 dp，运用倍增思想。

定义 f[i][j] 为 i ~ i + (1 << j) - 1 的最大值。 
初始化 f[i][0] = a[i] 
状态转移方程为 f[i][j] = max(f[i][j - 1], f[i + (1 << (j - 1))][j - 1]);
边界条件为 i <= n - (1 << j) + 1。 

对于每个询问，将 l ~ r 拆分为两个区块计算最大值
ans = max(f[l][k], f[r - (1 << k) + 1][k])
其中 k = log(r - l + 1)
由于两区块可能有重叠部分，所以仅适用于可重复贡献的运算
*/ 
