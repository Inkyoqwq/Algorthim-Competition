#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define maxn 10000050
#define maxm 500050 
#define endl '\n'
#define ll long long
using namespace std;

int n, a[maxn];
int stk[maxn], top;
int ls[maxn], rs[maxn];

int main()
{
	ios::sync_with_stdio(false);
	cin.tie(0); cout.tie(0);
	
	cin >> n;
	for(int i = 1; i <= n; i ++) cin >> a[i];
	for(int i = 1; i <= n; i ++)
	{
		while(top && a[stk[top]] > a[i])
			ls[i] = stk[top --];
		if(top) rs[stk[top]] = i;
		stk[++ top] = i;
	}
	ll lxor = 0, rxor = 0;
	for(int i = 1; i <= n; i ++)
	{
		lxor ^= 1ll * i * (ls[i] + 1);
		rxor ^= 1ll * i * (rs[i] + 1);
	}
	cout << lxor << ' ' << rxor;
	return 0;
}
/*
  笛卡尔树的性质：下标满足二叉搜索树，权值满足堆
 */
