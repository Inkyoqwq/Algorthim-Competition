#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define maxn 500005
#define endl '\n'
using namespace std;

int tree[maxn];
int n, m;

int lowbit(int x)
{
	return x & (-x);
}

void _add(int x, int k)
{
	for(; x <= n; x += lowbit(x))
		tree[x] += k;
}

int _find(int x)
{
	int ans = 0;
	for(; x; x -= lowbit(x))
		ans += tree[x];
	return ans;
}

int main()
{
	ios::sync_with_stdio(false);
	cin.tie(0); cout.tie(0);
	
	cin >> n >> m;
	for(int i = 1; i <= n; i ++)
	{
		int k; cin >> k;
		_add(i, k);
	}
	for(int i = 1; i <= m; i ++)
	{
		int op; cin >> op;
		if(op == 1)
		{
			int x, k; cin >> x >> k;
			_add(x, k);
		}
		else if(op == 2)
		{
			int x, y; cin >> x >> y;
			cout << _find(y) - _find(x - 1) << endl;
		}
	}
	
	return 0;
} 
